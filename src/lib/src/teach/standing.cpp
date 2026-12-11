// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// Turns the cube as a whole into the frame the method is written in, asks the
// method (method.hpp) how it stands, and says the answer back in the frame the
// cube came in.
#include "standing.hpp"

#include "method.hpp"

#include <cube/nxn/geometry.hpp>
#include <cube/nxn/validate.hpp>

#include <algorithm>
#include <ranges>
#include <utility>
#include <vector>

namespace cube::teach::detail {

namespace {

// The ways there are of holding a cube.
constexpr std::size_t kHolds = 24;

// A cube turned as a whole, and how to read what is said about it back into the
// frame it was in before.
class Framed {
public:
    Framed(const NCube& cube, std::size_t rotation)
        : cube_(cube), permutation_(&cube.geometry().rotation_permutation(rotation)) {
        cube_.apply(*permutation_);
    }

    [[nodiscard]] const NCube& cube() const noexcept { return cube_; }

    [[nodiscard]] Step back(Step step) const {
        for (std::size_t& facelet : step.piece) {
            facelet = permutation_->at(facelet);
        }
        step.front = side_back(step.front);
        step.up = side_back(Face::U);
        for (Move& move : step.turns) {
            move.face = side_back(move.face);
        }
        return step;
    }

private:
    [[nodiscard]] Face side_back(Face side) const {
        const nxn::Geometry& geometry = cube_.geometry();
        return geometry.face_of(permutation_->at(geometry.index(side, 0, 0)));
    }

    NCube cube_;
    const nxn::Permutation* permutation_;
};

// A 3x3's centres say how it is to be held. None of the ways fits stickers whose
// centres are in a mirror image of a real cube's.
[[nodiscard]] std::optional<std::size_t> hold_by_centres(const NCube& cube) {
    const nxn::Geometry& geometry = cube.geometry();
    for (std::size_t rotation = 0; rotation < kHolds; ++rotation) {
        const nxn::Permutation& permutation = geometry.rotation_permutation(rotation);
        if (std::ranges::all_of(solver::kAllFaces, [&](Face face) {
                return cube.facelet(permutation.at(geometry.face_centre(face))) ==
                       solver::canonical_color(face);
            })) {
            return rotation;
        }
    }
    return std::nullopt;
}

// Whether every corner of a 2x2 is one a real cube could show there: a cube with
// two colours named the wrong way round is a cube, but a mirror image of ours.
[[nodiscard]] bool has_our_colours(const NCube& cube) {
    static const std::vector<NCube> held = [] {
        std::vector<NCube> all;
        all.reserve(kHolds);
        const NCube solved = NCube::solved(2).value();
        for (std::size_t rotation = 0; rotation < kHolds; ++rotation) {
            all.push_back(Framed(solved, rotation).cube());
        }
        return all;
    }();
    return std::ranges::all_of(cube.geometry().corners(), [&cube](const auto& corner) {
        return std::ranges::any_of(held, [&](const NCube& solved) {
            return std::ranges::all_of(
                corner, [&](std::size_t i) { return cube.facelet(i) == solved.facelet(i); });
        });
    });
}

// How well a way of holding a 2x2 suits making the white side: how many white
// corners are together underneath, then whether the white, green and orange one
// is among them.
//
// Each white corner is in its place in just one of the ways of holding the cube,
// so the ways share the four corners out between them, and this picks one and
// only one: the same however the cube was handed over. And it stays picked while
// the learner works at it, there being nothing a step takes from it. The engine,
// which remembers nothing from one step to the next, so never changes its mind
// about which way up the cube goes, except for a bigger group.
[[nodiscard]] std::pair<int, bool> white_side_score(const NCube& cube) {
    return {4 - pieces_left(cube, LessonId::WhiteSide2),
            is_home(cube, bottom_corner(cube, Face::F))};
}

[[nodiscard]] Standing nothing_to_do(const Framed& framed, LessonId lesson) {
    return {.step = framed.back(Step{.front = Face::F, .lesson = lesson})};
}

// The lessons one after another, stopping at the first that is not made.
[[nodiscard]] Standing in_order(const Framed& framed, LessonId lesson) {
    const NCube& cube = framed.cube();
    for (const LessonId each : lessons_of(course_of(lesson))) {
        if (each > lesson) {
            break;
        }
        if (each == LessonId::Daisy && lesson != LessonId::Daisy) {
            // The cross takes the daisy apart, so all it asks is that no white
            // edge has strayed; the lessons after it do not ask for it at all.
            if (lesson == LessonId::WhiteCross && !petals_held(cube)) {
                return {
                    .undone = each,
                    .pieces_left = strayed_petals(cube),
                    .step = framed.back(bring_back_petal(cube)),
                };
            }
            continue;
        }
        if (!made(cube, each)) {
            return {
                .undone = each,
                .pieces_left = pieces_left(cube, each),
                .step = framed.back(step_towards(cube, each)),
            };
        }
    }
    return nothing_to_do(framed, lesson);
}

// Part way through the last lesson.
[[nodiscard]] Standing part_twisted(const Framed& framed, const Twisting& at, LessonId lesson) {
    const NCube& cube = framed.cube();
    if (all_home(cube)) {
        return nothing_to_do(framed, lesson);
    }
    return {
        .undone = lesson,
        .pieces_left = corners_left_to_twist(cube),
        .step = framed.back(twist_step(cube, at)),
    };
}

// Part way through the last lesson, with the whole cube turned round on the way:
// the next thing is to take back the Twists made since.
[[nodiscard]] Standing turned_on_the_way(const Framed& framed, const Twisting& since,
                                         LessonId lesson) {
    return {
        .undone = lesson,
        // All the top corners can be the right way up and the cube still out.
        .pieces_left = std::max(1, corners_left_to_twist(framed.cube())),
        .step = framed.back(turn_back_step(framed.cube(), since)),
    };
}

[[nodiscard]] Result<Standing> standing_of_3x3(const NCube& cube, LessonId lesson) {
    const std::optional<std::size_t> hold = hold_by_centres(cube);
    if (!hold) {
        return std::unexpected(CubeError::invalid_cube_state);
    }
    const Framed framed(cube, *hold);
    if (lesson == LessonId::TwistCorners3) {
        if (const std::optional<Twisting> at = twisting(framed.cube())) {
            return part_twisted(framed, *at, lesson);
        }
        if (may_have_been_turned_round(framed.cube())) {
            for (int times = 1; times <= kMostTimesTurnedRound; ++times) {
                if (const std::optional<Twisting> since = turned_round(framed.cube(), times)) {
                    return turned_on_the_way(framed, *since, lesson);
                }
            }
        }
    }
    return in_order(framed, lesson);
}

// The same for a 2x2, which has to be held some way first: of the ways of holding
// it that explain it by the fewest turns of the cube, the one whose stickers come
// first in order, so that it is the same however the cube was handed over.
[[nodiscard]] std::optional<Standing> turned_on_the_way_2x2(const NCube& cube, LessonId lesson) {
    std::vector<Framed> possible;
    for (std::size_t rotation = 0; rotation < kHolds; ++rotation) {
        Framed framed(cube, rotation);
        if (may_have_been_turned_round(framed.cube())) {
            possible.push_back(std::move(framed));
        }
    }
    std::ranges::sort(possible, [](const Framed& one, const Framed& other) {
        return std::ranges::lexicographical_compare(one.cube().facelets(), other.cube().facelets());
    });
    for (int times = 1; times <= kMostTimesTurnedRound; ++times) {
        for (const Framed& framed : possible) {
            if (const std::optional<Twisting> since = turned_round(framed.cube(), times)) {
                return turned_on_the_way(framed, *since, lesson);
            }
        }
    }
    return std::nullopt;
}

[[nodiscard]] Result<Standing> standing_of_2x2(const NCube& cube, LessonId lesson) {
    if (!has_our_colours(cube)) {
        return std::unexpected(CubeError::invalid_cube_state);
    }
    if (lesson == LessonId::TwistCorners2) {
        // A way of holding it in which it is part way through the Twist, if
        // there is one: best, one in which the lower layer is whole.
        std::optional<std::pair<std::size_t, Twisting>> found;
        for (std::size_t rotation = 0; rotation < kHolds; ++rotation) {
            const std::optional<Twisting> at = twisting(Framed(cube, rotation).cube());
            if (at && (!found || (at->twists == 0 && found->second.twists != 0))) {
                found = {rotation, *at};
            }
        }
        if (found) {
            return part_twisted(Framed(cube, found->first), found->second, lesson);
        }
        if (std::optional<Standing> turned = turned_on_the_way_2x2(cube, lesson)) {
            return *std::move(turned);
        }
    }
    // Otherwise white underneath, the way that has the most of the white side
    // made.
    std::size_t best = 0;
    std::pair<int, bool> best_score{-1, false};
    for (std::size_t rotation = 0; rotation < kHolds; ++rotation) {
        const std::pair<int, bool> score = white_side_score(Framed(cube, rotation).cube());
        if (score > best_score) {
            best = rotation;
            best_score = score;
        }
    }
    return in_order(Framed(cube, best), lesson);
}

}  // namespace

Result<Standing> standing_of(const nxn::NCube& cube, LessonId lesson) {
    const CourseId course = course_of(lesson);
    if (cube.size() != cube_size(course)) {
        return std::unexpected(CubeError::invalid_cube_state);
    }
    if (const nxn::Verdict verdict = nxn::validate(cube); !verdict.ok()) {
        const bool turned_or_swapped = verdict.fault == nxn::Fault::TwistedCorner ||
                                       verdict.fault == nxn::Fault::FlippedEdge ||
                                       verdict.fault == nxn::Fault::SwappedPieces;
        return std::unexpected(turned_or_swapped ? CubeError::unsolvable_state
                                                 : CubeError::invalid_cube_state);
    }
    return course == CourseId::Cube3 ? standing_of_3x3(cube, lesson)
                                     : standing_of_2x2(cube, lesson);
}

}  // namespace cube::teach::detail
