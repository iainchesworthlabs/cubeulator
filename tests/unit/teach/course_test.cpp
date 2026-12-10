// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The whole of each course, on ten thousand scrambled cubes: what the learner
// who does exactly as next_step() says would go through.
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

constexpr std::uint32_t kScrambles = 10000;

// What the run as a whole came across, so that a case nobody reached shows.
struct Seen {
    std::array<int, cube::teach::kLessonCount> most_steps{};
    std::array<bool, 7> patterns{};
    int taken_out = 0;
};

// What is wrong with one step of a lesson taken in order, and with what check()
// says beside it, or nothing.
[[nodiscard]] std::string fault_beside(const Step& step, const Report& report, LessonId lesson) {
    if (report.verdict != Report::Verdict::Nearly || report.first_undone != lesson) {
        return "an earlier lesson came undone";
    }
    if (report.pieces_left < 1 || report.pieces_left > 4) {
        return "an odd count of pieces left";
    }
    if (report.facelets != step.piece || report.misplaced != step.takes_out) {
        return "check and next_step point at different things";
    }
    if (step.lesson != lesson) {
        return "a step of another lesson";
    }
    if (report.turned_whole_cube || step.turned_whole_cube) {
        return "said to have turned the cube, having done as told";
    }
    // "It takes two or four goes."
    if (step.pattern == Pattern::Twist && step.turns.size() != 8 && step.turns.size() != 16) {
        return "a Twist step that is not two or four goes";
    }
    return fault_in(step);
}

// What is wrong with a step and what it does to this cube, or nothing.
[[nodiscard]] std::string fault_of(const NCube& cube, const Step& step, const Report& report,
                                   LessonId lesson) {
    std::string fault = fault_beside(step, report, lesson);
    return fault.empty() ? fault_in_petals(cube, step) : fault;
}

void note(const Step& step, Seen& seen) {
    if (step.pattern) {
        seen.patterns.at(static_cast<std::size_t>(*step.pattern)) = true;
    }
    seen.taken_out += step.takes_out ? 1 : 0;
}

// Takes the cube through one lesson, the ones before it being made. Returns what
// went wrong, or nothing.
[[nodiscard]] std::string learn(NCube& cube, LessonId lesson, LessonId before, Seen& seen) {
    // No step undoes the lesson before. The Twist is the exception: its lower
    // layers are broken until its last corner, which check() allows for.
    const bool twisting = lesson == LessonId::TwistCorners3 || lesson == LessonId::TwistCorners2;
    int doors = 0;
    for (int steps = 0; steps < kMostSteps; ++steps) {
        const auto report = cube::teach::check(cube, lesson);
        const auto step = cube::teach::next_step(cube, lesson);
        if (!report || !step) {
            return "the cube was refused";
        }
        if (step->turns.empty()) {
            if (report->verdict != Report::Verdict::Done || report->pieces_left != 0) {
                return "nothing to do, and not done";
            }
            auto& most = seen.most_steps.at(static_cast<std::size_t>(lesson));
            most = std::max(most, steps);
            return has_made(cube, lesson) ? "" : "done, but the cube has not got it";
        }
        if (std::string fault = fault_of(cube, *step, *report, lesson); !fault.empty()) {
            return fault;
        }
        // "You will never need the Door more than three times."
        doors += step->pattern == Pattern::Door ? 1 : 0;
        if (doors > 3) {
            return "a fourth Door";
        }
        note(*step, seen);
        cube.apply(step->turns);
        if (!twisting && !has_made(cube, before)) {
            return "a step undid the lesson before";
        }
    }
    return "never finished";
}

[[nodiscard]] std::string take_course(NCube cube, CourseId course, Seen& seen) {
    LessonId before = cube::teach::lessons_of(course).front();
    for (const LessonId lesson : cube::teach::lessons_of(course)) {
        if (std::string fault = learn(cube, lesson, before, seen); !fault.empty()) {
            return "lesson " + std::to_string(static_cast<int>(lesson)) + ": " + fault;
        }
        before = lesson;
    }
    return cube.is_solved() ? "" : "the course is over and the cube is not solved";
}

}  // namespace

TEST_CASE("following the lessons solves ten thousand scrambled 3x3s", "[teach][slow]") {
    Seen seen;
    for (std::uint32_t seed = 0; seed < kScrambles; ++seed) {
        const std::string fault = take_course(scrambled_3x3(seed), CourseId::Cube3, seen);
        INFO("scramble " << seed);
        INFO(fault);
        REQUIRE(fault.empty());
    }
    // Every pattern was needed, and so was getting unstuck.
    CHECK(std::ranges::count(seen.patterns, true) == 7);
    CHECK(seen.taken_out > 0);
    // No lesson goes on and on.
    for (const LessonId lesson : cube::teach::lessons_of(CourseId::Cube3)) {
        const int most = seen.most_steps.at(static_cast<std::size_t>(lesson));
        INFO("lesson " << static_cast<int>(lesson) << " took " << most);
        CHECK(most <= 16);
    }
}

TEST_CASE("following the lessons solves ten thousand scrambled 2x2s", "[teach][slow]") {
    Seen seen;
    for (std::uint32_t seed = 0; seed < kScrambles; ++seed) {
        const std::string fault = take_course(scrambled_2x2(seed), CourseId::Cube2, seen);
        INFO("scramble " << seed);
        INFO(fault);
        REQUIRE(fault.empty());
    }
    CHECK(seen.patterns.at(static_cast<std::size_t>(Pattern::Lift)));
    CHECK(seen.patterns.at(static_cast<std::size_t>(Pattern::Chase)));
    CHECK(seen.patterns.at(static_cast<std::size_t>(Pattern::Twist)));
    CHECK(seen.taken_out > 0);
    for (const LessonId lesson : cube::teach::lessons_of(CourseId::Cube2)) {
        const int most = seen.most_steps.at(static_cast<std::size_t>(lesson));
        INFO("lesson " << static_cast<int>(lesson) << " took " << most);
        CHECK(most <= 16);
    }
}
