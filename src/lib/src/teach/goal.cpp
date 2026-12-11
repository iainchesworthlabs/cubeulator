// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// What each lesson makes (cube/teach/teach.hpp).
#include <cube/teach/teach.hpp>

#include "model.hpp"

#include <cube/nxn/geometry.hpp>

#include <algorithm>

namespace cube::teach {

namespace {

using detail::Face;
using detail::NCube;
using nxn::Role;

// Which layer the cubie a sticker is on belongs to: 0 the top.
[[nodiscard]] int layer_of(const NCube& cube, std::size_t facelet) {
    const nxn::Position at = cube.geometry().position(facelet);
    if (at.face == Face::U) {
        return 0;
    }
    if (at.face == Face::D) {
        return cube.size() - 1;
    }
    return at.row;
}

// Whether a sticker of the solved 3x3 or 2x2 is part of what `lesson` makes.
[[nodiscard]] bool matters(const NCube& cube, std::size_t i, LessonId lesson) {
    const Role role = cube.geometry().role(i);
    const Face face = cube.geometry().face_of(i);
    const int layer = layer_of(cube, i);
    const bool bottom = layer == cube.size() - 1;
    const bool below_top = layer > 0;
    const bool side_centre = role == Role::FaceCentre && face != Face::U && face != Face::D;
    switch (lesson) {
        case LessonId::Daisy:
            // The yellow centre and the four white petals round it.
            return face == Face::U && role != Role::Corner;
        case LessonId::WhiteCross:
            return side_centre || (bottom && role != Role::Corner);
        case LessonId::WhiteCorners:
            return side_centre || bottom;
        case LessonId::MiddleLayer:
            return below_top;
        case LessonId::YellowCross:
            return below_top || (face == Face::U && role != Role::Corner);
        case LessonId::MatchEdges:
            return below_top || role != Role::Corner;
        case LessonId::WhiteSide2:
            return bottom;
        case LessonId::Meet3:
        case LessonId::PlaceCorners3:
        case LessonId::TwistCorners3:
        case LessonId::Meet2:
        case LessonId::PlaceCorners2:
        case LessonId::TwistCorners2:
            break;
    }
    return true;
}

}  // namespace

Goal goal(LessonId lesson) {
    // A course's size is 2 or 3, which solved() always has.
    Goal made{.cube = NCube::solved(cube_size(course_of(lesson))).value()};
    if (lesson == LessonId::Daisy) {
        for (const Face side : detail::kSides) {
            made.cube.apply(solver::Move{.face = side, .turns = 2});
        }
    } else if (lesson == LessonId::PlaceCorners3 || lesson == LessonId::PlaceCorners2) {
        // In their places and two of them twisted, which the lesson allows.
        detail::turn_by(made.cube, detail::pattern_moves(Pattern::Twist, Face::F, 2));
        made.cube.apply(solver::Move{.face = Face::U, .turns = 1});
        detail::turn_by(made.cube, detail::undo_pattern_moves(Pattern::Twist, Face::F, 2));
        made.cube.apply(solver::Move{.face = Face::U, .turns = 3});
    }
    for (std::size_t i = 0; i < made.cube.facelets().size(); ++i) {
        if (matters(made.cube, i, lesson)) {
            made.facelets.push_back(i);
        }
    }
    return made;
}

}  // namespace cube::teach
