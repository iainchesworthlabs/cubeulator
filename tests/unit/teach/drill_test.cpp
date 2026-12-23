// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// Every situation there is to practise, for every lesson that has one.
#include <cube/teach/teach.hpp>

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <string>
#include <vector>

#include "support.hpp"

namespace {

using namespace cube::test::teach;
using cube::teach::CourseId;
using cube::teach::lessons_of;
using Verdict = cube::teach::Report::Verdict;

// All of a lesson's drills: seed after seed until the first comes round again.
[[nodiscard]] std::vector<cube::teach::Drill> all_drills(LessonId lesson) {
    std::vector<cube::teach::Drill> drills;
    for (std::uint32_t seed = 0; seed < 5000; ++seed) {
        auto drill = cube::teach::make_drill(lesson, seed);
        REQUIRE(drill.has_value());
        if (!drills.empty() && drill->start == drills.front().start) {
            break;
        }
        drills.push_back(*drill);
    }
    return drills;
}

}  // namespace

TEST_CASE("every drill can be done with what has been taught", "[teach]") {
    for (const CourseId course : {CourseId::Cube3, CourseId::Cube2}) {
        const int size = cube::teach::cube_size(course);
        LessonId before = lessons_of(course).front();
        // The first lesson of a course, "Look at your cube", has no drill.
        for (const LessonId lesson : lessons_of(course).subspan(1)) {
            const std::vector<cube::teach::Drill> drills = all_drills(lesson);
            INFO("lesson " << static_cast<int>(lesson) << ", " << drills.size() << " drills");
            // Enough of them that one is not much like the last.
            CHECK(drills.size() >= 6);
            for (const cube::teach::Drill& drill : drills) {
                REQUIRE(drill.start == turned(solved(size), drill.setup_from_solved));
                // A few turns.
                REQUIRE(drill.setup_from_solved.size() <= 30);
                REQUIRE(has_made(drill.start, before));
                REQUIRE_FALSE(has_made(drill.start, lesson));
                const auto report = cube::teach::check(drill.start, lesson);
                REQUIRE(report.has_value());
                REQUIRE(report->verdict == Verdict::Nearly);

                NCube cube = drill.start;
                require_follows(cube, lesson);
                if (lesson == LessonId::Daisy) {
                    REQUIRE(has_made(cube, LessonId::Daisy));
                    require_follows(cube, LessonId::WhiteCross);
                }
                REQUIRE(cube == solved(size));
            }
            before = lesson;
        }
    }
}

TEST_CASE("a drill is the same for the same seed, and not the same for the next", "[teach]") {
    for (const LessonId lesson :
         {LessonId::Daisy, LessonId::WhiteCorners, LessonId::MatchEdges, LessonId::TwistCorners2}) {
        INFO("lesson " << static_cast<int>(lesson));
        for (const std::uint32_t seed :
             {0U, 1U, 12345U, std::numeric_limits<std::uint32_t>::max() - 1U}) {
            const auto one = cube::teach::make_drill(lesson, seed);
            const auto again = cube::teach::make_drill(lesson, seed);
            const auto next = cube::teach::make_drill(lesson, seed + 1U);
            REQUIRE(one.has_value());
            REQUIRE(again.has_value());
            REQUIRE(next.has_value());
            CHECK(one->start == again->start);
            CHECK(one->setup_from_solved == again->setup_from_solved);
            CHECK_FALSE(one->start == next->start);
        }
    }
}
