// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The engine does what the lessons' words tell the learner to do: before every
// pattern, the cube as the learner is holding it looks the way
// docs/design/teaching/lessons.md says it should.
#include <cube/teach/teach.hpp>

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "support.hpp"

namespace {

using namespace cube::test::teach;
using cube::teach::CourseId;

// The cube as the learner sees it: their top is U, what faces them is F.
[[nodiscard]] NCube as_seen(const NCube& cube, const Step& step) {
    const cube::nxn::Geometry& geometry = cube.geometry();
    for (std::size_t rotation = 0; rotation < 24; ++rotation) {
        const cube::nxn::Permutation& turn = geometry.rotation_permutation(rotation);
        if (geometry.face_of(turn.at(geometry.index(Face::U, 0, 0))) == step.up &&
            geometry.face_of(turn.at(geometry.index(Face::F, 0, 0))) == step.front) {
            return rotated(cube, rotation);
        }
    }
    FAIL("no one can hold a cube like that");
    return cube;
}

// The sticker of a side at its top edge, and the top sticker beside it.
struct TopEdge {
    Color side{};
    Color top{};
};
[[nodiscard]] TopEdge top_edge(const NCube& seen, Face side) {
    // Where each side's edge is on U: at the back, at the front, to the left or
    // to the right.
    int row = 1;
    int col = 1;
    if (side == Face::B) {
        row = 0;
    } else if (side == Face::F) {
        row = 2;
    } else if (side == Face::L) {
        col = 0;
    } else {
        col = 2;
    }
    return {.side = seen.at(side, 0, 1), .top = seen.at(Face::U, row, col)};
}

// The colours of the corner in the top or bottom layer between two sides, the U
// or D sticker first.
[[nodiscard]] std::vector<Color> corner(const NCube& seen, Face level, Face one, Face other) {
    const cube::nxn::Geometry& geometry = seen.geometry();
    for (const auto& stickers : geometry.corners()) {
        std::array<int, 3> found{-1, -1, -1};
        for (const std::size_t sticker : stickers) {
            const Face face = geometry.face_of(sticker);
            const std::array wanted{level, one, other};
            for (std::size_t i = 0; i < wanted.size(); ++i) {
                if (face == wanted.at(i)) {
                    found.at(i) = static_cast<int>(sticker);
                }
            }
        }
        if (std::ranges::none_of(found, [](int i) { return i < 0; })) {
            std::vector<Color> colours;
            colours.reserve(found.size());
            for (const int i : found) {
                colours.push_back(seen.facelet(static_cast<std::size_t>(i)));
            }
            return colours;
        }
    }
    return {};
}

[[nodiscard]] bool has(const std::vector<Color>& colours, Color colour) {
    return std::ranges::find(colours, colour) != colours.end();
}

constexpr std::array kRound = {Face::F, Face::R, Face::B, Face::L};

// "Spin the top until the corner is right above that space. Hold your cube so
// the space is at the front, on the right." Or, stuck at the bottom: "hold it at
// the front right and do the Lift once."
[[nodiscard]] bool held_for_the_lift(const NCube& seen, const Step& step) {
    if (step.takes_out) {
        return has(corner(seen, Face::D, Face::F, Face::R), Color::White) && step.turns.size() == 4;
    }
    const std::vector<Color> above = corner(seen, Face::U, Face::F, Face::R);
    if (!has(above, Color::White)) {
        return false;
    }
    // On a 3x3 the centres say which space that is.
    return seen.size() == 2 ||
           (has(above, seen.at(Face::F, 1, 1)) && has(above, seen.at(Face::R, 1, 1)));
}

// "Make the upside-down T, then slide it towards its other colour." Or, stuck:
// "hold it at the front right and do the Slide to the right once."
[[nodiscard]] bool held_for_the_slide(const NCube& seen, const Step& step) {
    if (step.takes_out) {
        // The front right edge shows on the right-hand column of the front and
        // the front column of the right side, which is its right-hand one too.
        const bool home = seen.at(Face::F, 1, 2) == seen.at(Face::F, 1, 1) &&
                          seen.at(Face::R, 1, 2) == seen.at(Face::R, 1, 1);
        return step.pattern == Pattern::SlideRight && !home;
    }
    const TopEdge edge = top_edge(seen, Face::F);
    const Face towards = step.pattern == Pattern::SlideRight ? Face::R : Face::L;
    return edge.top != Color::Yellow && edge.side == seen.at(Face::F, 1, 1) &&
           edge.top == seen.at(towards, 1, 1);
}

// "A bent line: spin the top until the L points to the back and to the left. A
// straight line: spin the top until it goes from left to right."
[[nodiscard]] bool held_for_the_door(const NCube& seen) {
    std::vector<Face> yellow;
    for (const Face side : kRound) {
        if (top_edge(seen, side).top == Color::Yellow) {
            yellow.push_back(side);
        }
    }
    const auto both = [&yellow](Face one, Face other) {
        return yellow.size() == 2 && std::ranges::find(yellow, one) != yellow.end() &&
               std::ranges::find(yellow, other) != yellow.end();
    };
    return yellow.empty() || both(Face::B, Face::L) || both(Face::L, Face::R);
}

// "Two next to each other match? Hold them at the back and on the right. Two
// opposite each other match? Do the Fish from any side."
[[nodiscard]] bool held_for_the_fish(const NCube& seen) {
    std::vector<Face> matching;
    for (const Face side : kRound) {
        if (top_edge(seen, side).side == seen.at(side, 1, 1)) {
            matching.push_back(side);
        }
    }
    if (matching.size() != 2) {
        return false;
    }
    const auto is = [&matching](Face side) {
        return std::ranges::find(matching, side) != matching.end();
    };
    return (is(Face::B) && is(Face::R)) || (is(Face::F) && is(Face::B)) ||
           (is(Face::L) && is(Face::R));
}

// The corners in their places, 0 the front right one and on round to the
// right. On a 2x2 the right place is told by the colours underneath.
[[nodiscard]] std::vector<std::size_t> placed_corners(const NCube& seen) {
    constexpr std::array kCorners = {
        std::array{Face::F, Face::R},
        std::array{Face::R, Face::B},
        std::array{Face::B, Face::L},
        std::array{Face::L, Face::F},
    };
    std::vector<std::size_t> placed;
    for (std::size_t i = 0; i < kCorners.size(); ++i) {
        const Face one = kCorners.at(i).at(0);
        const Face other = kCorners.at(i).at(1);
        const std::vector<Color> top = corner(seen, Face::U, one, other);
        const std::vector<Color> under = corner(seen, Face::D, one, other);
        const bool here = seen.size() == 3
                              ? has(top, seen.at(one, 1, 1)) && has(top, seen.at(other, 1, 1))
                              : has(top, under.at(1)) && has(top, under.at(2));
        if (here) {
            placed.push_back(i);
        }
    }
    return placed;
}

// "Hold [the corner that is in the right place] at the front, on the right. No
// corner in the right place? Do the Chase once from any side." A 2x2: "Spin the
// top until exactly one corner is in the right place. Can't get exactly one? Do
// the Chase once."
[[nodiscard]] bool held_for_the_chase(const NCube& seen) {
    const std::vector<std::size_t> placed = placed_corners(seen);
    if (placed.size() == 1) {
        return placed.front() == 0;
    }
    if (seen.size() == 3) {
        return placed.empty();
    }
    return std::ranges::all_of(std::array{"U", "U2", "U'"}, [&seen](const char* spin) {
        const std::size_t then = placed_corners(turned(seen, algorithm(spin))).size();
        return then != 1 && then != 4;
    });
}

// "Hold a twisted corner at the front, on the right."
[[nodiscard]] bool held_for_the_twist(const NCube& seen) {
    return corner(seen, Face::U, Face::F, Face::R).front() != Color::Yellow;
}

[[nodiscard]] bool held_as_the_lesson_says(const NCube& cube, const Step& step) {
    if (!step.pattern) {
        return true;
    }
    const NCube seen = as_seen(cube, step);
    switch (*step.pattern) {
        case Pattern::Lift:
            return held_for_the_lift(seen, step);
        case Pattern::SlideRight:
        case Pattern::SlideLeft:
            return held_for_the_slide(seen, step);
        case Pattern::Door:
            return held_for_the_door(seen);
        case Pattern::Fish:
            return held_for_the_fish(seen);
        case Pattern::Chase:
            return held_for_the_chase(seen);
        case Pattern::Twist:
            return held_for_the_twist(seen);
    }
    return false;
}

}  // namespace

TEST_CASE("before every pattern the cube is held the way the lesson says", "[teach][slow]") {
    for (const CourseId course : {CourseId::Cube3, CourseId::Cube2}) {
        for (std::uint32_t seed = 0; seed < 500; ++seed) {
            NCube cube = course == CourseId::Cube3 ? scrambled_3x3(seed) : scrambled_2x2(seed);
            for (const LessonId lesson : cube::teach::lessons_of(course)) {
                for (int i = 0; i < kMostSteps; ++i) {
                    const auto step = cube::teach::next_step(cube, lesson);
                    REQUIRE(step.has_value());
                    if (step->turns.empty()) {
                        break;
                    }
                    INFO("scramble " << seed << ", lesson " << static_cast<int>(lesson));
                    REQUIRE(held_as_the_lesson_says(cube, *step));
                    cube.apply(step->turns);
                }
            }
            REQUIRE(cube.is_solved());
        }
    }
}
