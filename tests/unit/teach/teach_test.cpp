// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// Teaching mode's engine (cube/teach/teach.hpp).
#include <cube/teach/teach.hpp>

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <cstddef>
#include <functional>

#include "support.hpp"

using cube::teach::CourseId;
using cube::teach::LessonId;

TEST_CASE("every lesson is in one course, in the order the courses teach them", "[teach]") {
    std::size_t next = 0;
    for (const CourseId course : {CourseId::Cube3, CourseId::Cube2}) {
        for (const LessonId lesson : cube::teach::lessons_of(course)) {
            CHECK(static_cast<std::size_t>(lesson) == next);
            CHECK(cube::teach::course_of(lesson) == course);
            ++next;
        }
    }
    CHECK(next == cube::teach::kLessonCount);
}

TEST_CASE("each course is about its own cube", "[teach]") {
    CHECK(cube::teach::cube_size(CourseId::Cube3) == 3);
    CHECK(cube::teach::cube_size(CourseId::Cube2) == 2);
}

TEST_CASE("each lesson's goal is shown on its course's cube", "[teach]") {
    for (const CourseId course : {CourseId::Cube3, CourseId::Cube2}) {
        for (const LessonId lesson : cube::teach::lessons_of(course)) {
            const cube::teach::Goal goal = cube::teach::goal(lesson);
            CHECK(goal.cube.size() == cube::teach::cube_size(course));
            CHECK_FALSE(goal.facelets.empty());
        }
    }
}

TEST_CASE("each lesson's goal has what the lesson makes", "[teach]") {
    for (const CourseId course : {CourseId::Cube3, CourseId::Cube2}) {
        for (const LessonId lesson : cube::teach::lessons_of(course)) {
            INFO("lesson " << static_cast<int>(lesson));
            const cube::teach::Goal goal = cube::teach::goal(lesson);
            CHECK(cube::test::teach::has_made(goal.cube, lesson));
            const auto report = cube::teach::check(goal.cube, lesson);
            REQUIRE(report.has_value());
            CHECK(report->verdict == cube::teach::Report::Verdict::Done);
            // Each sticker once, and on the cube.
            CHECK(std::ranges::adjacent_find(goal.facelets, std::greater_equal{}) ==
                  goal.facelets.end());
            CHECK(goal.facelets.back() < goal.cube.facelets().size());
        }
    }
}

TEST_CASE("the daisy's goal is a daisy, not a solved cube", "[teach]") {
    const cube::teach::Goal goal = cube::teach::goal(LessonId::Daisy);
    CHECK_FALSE(goal.cube.is_solved());
    // The yellow centre and four white petals.
    REQUIRE(goal.facelets.size() == 5);
    CHECK(std::ranges::count(goal.facelets, cube::solver::Color::White,
                             [&goal](std::size_t i) { return goal.cube.facelet(i); }) == 4);
    CHECK(std::ranges::count(goal.facelets, cube::solver::Color::Yellow,
                             [&goal](std::size_t i) { return goal.cube.facelet(i); }) == 1);
}
