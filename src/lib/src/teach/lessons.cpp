// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include <cube/teach/teach.hpp>

#include <array>

namespace cube::teach {

namespace {

constexpr std::array kCube3Lessons = {
    LessonId::Meet3,        LessonId::Daisy,         LessonId::WhiteCross,
    LessonId::WhiteCorners, LessonId::MiddleLayer,   LessonId::YellowCross,
    LessonId::MatchEdges,   LessonId::PlaceCorners3, LessonId::TwistCorners3,
};

constexpr std::array kCube2Lessons = {
    LessonId::Meet2,
    LessonId::WhiteSide2,
    LessonId::PlaceCorners2,
    LessonId::TwistCorners2,
};

static_assert(kCube3Lessons.size() + kCube2Lessons.size() == kLessonCount);

}  // namespace

std::span<const LessonId> lessons_of(CourseId course) noexcept {
    if (course == CourseId::Cube2) {
        return kCube2Lessons;
    }
    return kCube3Lessons;
}

CourseId course_of(LessonId lesson) noexcept {
    return lesson >= LessonId::Meet2 ? CourseId::Cube2 : CourseId::Cube3;
}

int cube_size(CourseId course) noexcept {
    return course == CourseId::Cube2 ? 2 : 3;
}

}  // namespace cube::teach
