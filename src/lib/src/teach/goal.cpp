// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// What each lesson makes (cube/teach/teach.hpp). A stub until package P1 writes
// it: a solved cube, with every sticker mattering.
#include <cube/teach/teach.hpp>

#include <numeric>

namespace cube::teach {

Goal goal(LessonId lesson) {
    // A course's size is 2 or 3, which solved() always has.
    Goal made{nxn::NCube::solved(cube_size(course_of(lesson))).value()};
    made.facelets.resize(made.cube.facelets().size());
    std::iota(made.facelets.begin(), made.facelets.end(), std::size_t{0});
    return made;
}

}  // namespace cube::teach
