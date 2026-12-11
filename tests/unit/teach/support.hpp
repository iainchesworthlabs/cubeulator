// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

// What the teaching engine's tests judge it by. Nothing here asks the engine
// whether it is right: the patterns are written out again from
// docs/design/teaching/lessons.md, and what each lesson makes is read straight
// off the stickers, with the 3x3 solvers' own tests of a layer where they have
// one.

#include <cube/nxn/cube.hpp>
#include <cube/nxn/geometry.hpp>
#include <cube/solver/corners.hpp>
#include <cube/solver/cross.hpp>
#include <cube/solver/cube.hpp>
#include <cube/solver/hold.hpp>
#include <cube/solver/middle_edges.hpp>
#include <cube/solver/notation.hpp>
#include <cube/teach/teach.hpp>

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <random>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "../deterministic_rng.hpp"

namespace cube::test::teach {

using cube::nxn::NCube;
using cube::solver::Color;
using cube::solver::Face;
using cube::solver::Hold;
using cube::solver::Move;
using cube::solver::Place;
using cube::teach::LessonId;
using cube::teach::Pattern;
using cube::teach::Report;
using cube::teach::Step;

[[nodiscard]] inline std::vector<Move> algorithm(std::string_view text) {
    return cube::solver::parse_algorithm(text).value();
}

[[nodiscard]] inline NCube solved(int size) {
    return NCube::solved(size).value();
}

[[nodiscard]] inline NCube turned(NCube cube, const std::vector<Move>& moves) {
    cube.apply(moves);
    return cube;
}

// The cube held another of the 24 ways.
[[nodiscard]] inline NCube rotated(NCube cube, std::size_t rotation) {
    cube.apply(cube.geometry().rotation_permutation(rotation));
    return cube;
}

// A 3x3 with its centres where they always are: face turns only.
[[nodiscard]] inline NCube scrambled_3x3(std::uint32_t seed) {
    std::mt19937 rng = cube::test::deterministic_rng(seed);
    NCube cube = solved(3);
    for (int i = 0; i < 30; ++i) {
        const auto face = static_cast<Face>(rng() % 6U);
        cube.apply(Move{.face = face, .turns = 1 + static_cast<int>(rng() % 3U)});
    }
    return cube;
}

// A 2x2 as a scan might hand it over: any layer turned, so held any way.
[[nodiscard]] inline NCube scrambled_2x2(std::uint32_t seed) {
    return cube::nxn::random_scramble({.size = 2, .seed = seed, .moves = 30});
}

// lessons.md, "The six patterns".
[[nodiscard]] inline std::string_view written(Pattern pattern) {
    switch (pattern) {
        case Pattern::Lift:
            return "R U R' U'";
        case Pattern::SlideRight:
            return "U R U' R' U' F' U F";
        case Pattern::SlideLeft:
            return "U' L' U L U F U' F'";
        case Pattern::Door:
            return "F R U R' U' F'";
        case Pattern::Fish:
            return "R U R' U R U2 R' U";
        case Pattern::Chase:
            return "U R U' L' U R' U' L";
        case Pattern::Twist:
            return "R' D' R D";
    }
    return "";
}

// The side of the cube that is where a letter points, for someone holding it so.
[[nodiscard]] inline Face side_for(const Hold& hold, Face letter) {
    constexpr std::array kPlaces = {Place::Top,   Place::Bottom, Place::Left,
                                    Place::Right, Place::Front,  Place::Back};
    return cube::solver::side_at(hold, kPlaces.at(static_cast<std::size_t>(letter)));
}

// `pattern` done `times` times by someone holding the cube so.
[[nodiscard]] inline std::vector<Move> as_held(Pattern pattern, const Hold& hold, int times) {
    std::vector<Move> moves;
    for (int i = 0; i < times; ++i) {
        for (const Move move : algorithm(written(pattern))) {
            moves.push_back({.face = side_for(hold, move.face), .turns = move.turns});
        }
    }
    return moves;
}

// The patterns a lesson teaches.
[[nodiscard]] inline bool teaches(LessonId lesson, Pattern pattern) {
    switch (lesson) {
        case LessonId::WhiteCorners:
        case LessonId::WhiteSide2:
            return pattern == Pattern::Lift;
        case LessonId::MiddleLayer:
            return pattern == Pattern::SlideRight || pattern == Pattern::SlideLeft;
        case LessonId::YellowCross:
            return pattern == Pattern::Door;
        case LessonId::MatchEdges:
            return pattern == Pattern::Fish;
        case LessonId::PlaceCorners3:
        case LessonId::PlaceCorners2:
            return pattern == Pattern::Chase;
        case LessonId::TwistCorners3:
        case LessonId::TwistCorners2:
            return pattern == Pattern::Twist;
        case LessonId::Meet3:
        case LessonId::Daisy:
        case LessonId::WhiteCross:
        case LessonId::Meet2:
            break;
    }
    return false;
}

// What is wrong with a step as something the lessons teach: empty when it is
// turns of the top, or the step's lesson's pattern, held as the step says, as
// many times as the lesson allows. The daisy and the cross are free turns.
[[nodiscard]] inline std::string fault_in(const Step& step) {
    const Hold hold{.up = step.up, .front = step.front};
    if (!cube::solver::is_valid(hold)) {
        return "no one can hold a cube like that";
    }
    if (step.lesson == LessonId::Daisy || step.lesson == LessonId::WhiteCross) {
        return step.pattern ? "a pattern before any is taught" : "";
    }
    if (!step.pattern) {
        const bool top_only =
            std::ranges::all_of(step.turns, [&](Move move) { return move.face == step.up; });
        return top_only && step.turns.size() == 1 ? "" : "turns that are neither pattern nor top";
    }
    if (!teaches(step.lesson, *step.pattern)) {
        return "a pattern the lesson does not teach";
    }
    const std::size_t length = algorithm(written(*step.pattern)).size();
    const auto times = static_cast<int>(step.turns.size() / length);
    if (times < 1 || step.turns != as_held(*step.pattern, hold, times)) {
        return "turns that are not the pattern as held";
    }
    if (*step.pattern == Pattern::Lift) {
        return times == 1 || times == 3 || times == 5 ? "" : "an even number of Lifts";
    }
    if (*step.pattern == Pattern::Twist) {
        return times <= 5 ? "" : "six Twists, which are none";
    }
    return times == 1 ? "" : "a pattern more than once";
}

// --- What a 3x3 has, held as solver::Cube::solved() is ----------------------

[[nodiscard]] inline cube::solver::Cube as_3x3(const NCube& cube) {
    return cube.to_cube3_as_held().value();
}

// Every white edge is a petal, or already in its place in the cross.
[[nodiscard]] inline bool has_daisy(const cube::solver::Cube& cube) {
    return std::ranges::all_of(std::array{Face::F, Face::R, Face::B, Face::L}, [&cube](Face side) {
        const auto at = cube.locate_edge(Color::White, cube::solver::canonical_color(side));
        return at.face_a == Face::U || (at.face_a == Face::D && at.face_b == side);
    });
}

[[nodiscard]] inline bool has_yellow_cross(const cube::solver::Cube& cube) {
    return cube::solver::f2l_solved(cube) &&
           std::ranges::all_of(std::array{1, 3, 5, 7},
                               [&cube](int i) { return cube.at(Face::U, i) == Color::Yellow; });
}

[[nodiscard]] inline bool has_matched_edges(const cube::solver::Cube& cube) {
    return has_yellow_cross(cube) &&
           std::ranges::all_of(std::array{Face::F, Face::R, Face::B, Face::L}, [&cube](Face side) {
               return cube.at(side, 1) == cube::solver::canonical_color(side);
           });
}

[[nodiscard]] inline bool has_placed_corners(const cube::solver::Cube& cube) {
    constexpr std::array kPairs = {std::array{Face::F, Face::R}, std::array{Face::R, Face::B},
                                   std::array{Face::B, Face::L}, std::array{Face::L, Face::F}};
    return has_matched_edges(cube) && std::ranges::all_of(kPairs, [&cube](const auto& pair) {
               const auto at =
                   cube.locate_corner(Color::Yellow, cube::solver::canonical_color(pair.at(0)),
                                      cube::solver::canonical_color(pair.at(1)));
               const std::array found{at.face_a, at.face_b, at.face_c};
               return std::ranges::all_of(
                   std::array{Face::U, pair.at(0), pair.at(1)},
                   [&found](Face face) { return std::ranges::find(found, face) != found.end(); });
           });
}

// --- What a 2x2 has, however it is held -------------------------------------

// A way of holding it with white all underneath and each pair of side colours
// matching; with `placed`, each top corner over the pair it belongs between.
[[nodiscard]] inline bool has_white_side(const NCube& cube, bool placed = false) {
    constexpr std::array kSides = {Face::F, Face::R, Face::B, Face::L};
    for (std::size_t rotation = 0; rotation < 24; ++rotation) {
        const NCube held = rotated(cube, rotation);
        const bool white = std::ranges::all_of(std::array{0, 1, 2, 3}, [&held](int i) {
            return held.at(Face::D, i / 2, i % 2) == Color::White;
        });
        const bool matched = std::ranges::all_of(
            kSides, [&held](Face side) { return held.at(side, 1, 0) == held.at(side, 1, 1); });
        if (!white || !matched) {
            continue;
        }
        if (!placed) {
            return true;
        }
        const nxn::Geometry& geometry = held.geometry();
        bool all = true;
        for (const auto& corner : geometry.corners()) {
            std::vector<Color> sides;
            std::vector<Color> below;
            bool on_top = false;
            for (const std::size_t sticker : corner) {
                const Face face = geometry.face_of(sticker);
                if (face == Face::U) {
                    on_top = true;
                } else if (face != Face::D) {
                    below.push_back(held.at(face, 1, 0));
                }
                if (held.facelet(sticker) != Color::Yellow) {
                    sides.push_back(held.facelet(sticker));
                }
            }
            std::ranges::sort(sides);
            std::ranges::sort(below);
            all = all && (!on_top || sides == below);
        }
        return all;
    }
    return false;
}

// Whether the cube has what `lesson` makes. Not for the "Meet" lessons.
[[nodiscard]] inline bool has_made(const NCube& cube, LessonId lesson) {
    switch (lesson) {
        case LessonId::Daisy:
            return has_daisy(as_3x3(cube));
        case LessonId::WhiteCross:
            return cube::solver::cross_solved(as_3x3(cube));
        case LessonId::WhiteCorners:
            return cube::solver::first_layer_solved(as_3x3(cube));
        case LessonId::MiddleLayer:
            return cube::solver::f2l_solved(as_3x3(cube));
        case LessonId::YellowCross:
            return has_yellow_cross(as_3x3(cube));
        case LessonId::MatchEdges:
            return has_matched_edges(as_3x3(cube));
        case LessonId::PlaceCorners3:
            return has_placed_corners(as_3x3(cube));
        case LessonId::WhiteSide2:
            return has_white_side(cube);
        case LessonId::PlaceCorners2:
            return has_white_side(cube, true);
        case LessonId::TwistCorners3:
        case LessonId::TwistCorners2:
            return cube.is_solved();
        case LessonId::Meet3:
        case LessonId::Meet2:
            break;
    }
    return true;
}

// --- The Twist lesson -------------------------------------------------------

// Every cube a learner can have in hand during the Twist lesson with `front` in
// front: any number of Twists, the top spun whenever a whole number of pairs of
// them is done, which is when the corner at the front right is one from the top.
[[nodiscard]] inline std::vector<NCube> during_the_twist(int size, Face front) {
    const std::vector<Move> twist = as_held(Pattern::Twist, {.up = Face::U, .front = front}, 1);
    std::set<std::pair<std::vector<Color>, bool>> seen;
    std::vector<std::pair<NCube, bool>> todo{{solved(size), false}};  // cube, odd number done
    std::vector<NCube> cubes;
    std::set<std::vector<Color>> listed;
    while (!todo.empty()) {
        const auto [cube, odd] = todo.back();
        todo.pop_back();
        const std::vector<Color> stickers(cube.facelets().begin(), cube.facelets().end());
        if (!seen.emplace(stickers, odd).second) {
            continue;
        }
        if (listed.insert(stickers).second) {
            cubes.push_back(cube);
        }
        todo.emplace_back(turned(cube, twist), !odd);
        if (!odd) {
            todo.emplace_back(turned(cube, algorithm("U")), false);
        }
    }
    return cubes;
}

// --- Doing what the engine says ---------------------------------------------

// The petals of a 3x3, each by its other colour: edges with white facing up on
// the side held on top.
[[nodiscard]] inline std::vector<Color> petals(const NCube& cube, Face up) {
    const nxn::Geometry& geometry = cube.geometry();
    std::vector<Color> others;
    for (std::size_t location = 0; location < nxn::Geometry::kEdgeLocations; ++location) {
        const auto& edge = geometry.mid_edge(location);
        for (std::size_t i = 0; i < edge.size(); ++i) {
            if (geometry.face_of(edge.at(i)) == up && cube.facelet(edge.at(i)) == Color::White) {
                others.push_back(cube.facelet(edge.at(1 - i)));
            }
        }
    }
    std::ranges::sort(others);
    return others;
}

// "If a turn would knock off a petal you already have, spin the top first": a
// step of the daisy's keeps every petal there was and makes at least one more.
[[nodiscard]] inline std::string fault_in_petals(const NCube& before, const Step& step) {
    if (step.lesson != LessonId::Daisy) {
        return "";
    }
    const std::vector<Color> had = petals(before, step.up);
    const std::vector<Color> has = petals(turned(before, step.turns), step.up);
    return has.size() > had.size() && std::ranges::includes(has, had) ? "" : "a petal knocked off";
}

// More steps than any lesson takes.
inline constexpr int kMostSteps = 60;

// Follows next_step(cube, lesson) until it has nothing more, whatever lessons it
// goes back to on the way. Returns what went wrong, or nothing.
[[nodiscard]] inline std::string follow(NCube& cube, LessonId lesson) {
    for (int i = 0; i < kMostSteps; ++i) {
        const auto step = cube::teach::next_step(cube, lesson);
        if (!step) {
            return "no step";
        }
        if (step->turns.empty()) {
            const auto report = cube::teach::check(cube, lesson);
            return report && report->verdict == Report::Verdict::Done
                       ? ""
                       : "nothing to do, and not done";
        }
        if (std::string fault = fault_in(*step); !fault.empty()) {
            return fault;
        }
        if (std::string fault = fault_in_petals(cube, *step); !fault.empty()) {
            return fault;
        }
        cube.apply(step->turns);
    }
    return "never finished";
}

// follow(), failing the test with what went wrong.
inline void require_follows(NCube& cube, LessonId lesson) {
    const std::string fault = follow(cube, lesson);
    INFO(fault);
    REQUIRE(fault.empty());
}

}  // namespace cube::test::teach
