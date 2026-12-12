// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The Twist lesson's common slip: the whole cube turned round to reach the next
// corner, instead of only its top, and the Twists carried on. Turning the cube
// round changes nothing on it, so a slip here is simply a Twist made with another
// side in front than the one before.
#include <cube/teach/teach.hpp>

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <random>
#include <set>
#include <string>
#include <vector>

#include "support.hpp"

namespace {

using namespace cube::test::teach;
using cube::teach::CourseId;
using cube::teach::lessons_of;
using Verdict = cube::teach::Report::Verdict;

constexpr std::array kFronts{Face::F, Face::R, Face::B, Face::L};

[[nodiscard]] LessonId twist_lesson(int size) {
    return size == 3 ? LessonId::TwistCorners3 : LessonId::TwistCorners2;
}

[[nodiscard]] std::vector<Color> stickers(const NCube& cube) {
    return {cube.facelets().begin(), cube.facelets().end()};
}

[[nodiscard]] std::vector<Move> twist(Face front, int times) {
    return as_held(Pattern::Twist, {.up = Face::U, .front = front}, times);
}

[[nodiscard]] Report report_on(const NCube& cube, LessonId lesson) {
    const auto report = cube::teach::check(cube, lesson);
    REQUIRE(report.has_value());
    return report.value_or(Report{});
}

// Every cube a learner who never turns the cube round can have during the Twist,
// whichever side they started with. A 2x2 can be handed over any way round; a
// 3x3 is read by its centres.
[[nodiscard]] std::set<std::vector<Color>> without_a_slip(int size) {
    std::set<std::vector<Color>> cubes;
    for (const Face front : kFronts) {
        for (const NCube& cube : during_the_twist(size, front)) {
            const std::size_t holds = size == 2 ? 24 : 1;
            for (std::size_t rotation = 0; rotation < holds; ++rotation) {
                cubes.insert(stickers(rotated(cube, rotation)));
            }
        }
    }
    return cubes;
}

// Whether the corner at the front right is one from underneath, which it is
// after an odd number of Twists.
[[nodiscard]] bool part_way_through_a_corner(const NCube& cube, Face front) {
    const cube::nxn::Geometry& geometry = cube.geometry();
    const Face right = cube::solver::right_of(front);
    return std::ranges::any_of(geometry.corners(), [&](const auto& corner) {
        const bool there = std::ranges::all_of(corner, [&](std::size_t i) {
            const Face face = geometry.face_of(i);
            return face == Face::U || face == front || face == right;
        });
        return there && std::ranges::any_of(
                            corner, [&](std::size_t i) { return cube.facelet(i) == Color::White; });
    });
}

// What is wrong with a step, and with what check() says beside it, in the Twist
// lesson, or nothing.
[[nodiscard]] std::string fault_beside(const Step& step, const Report& report, LessonId lesson) {
    if (report.verdict != Verdict::Nearly || step.lesson != lesson) {
        return "left the Twist lesson";
    }
    if (report.turned_whole_cube != step.turned_whole_cube || report.pieces_left < 1 ||
        report.facelets != step.piece) {
        return "check and next_step disagree";
    }
    if (step.turned_whole_cube && step.pattern != Pattern::Twist) {
        return "taking back with something but the Twist";
    }
    return fault_in(step);
}

// Follows next_step from a cube in the Twist lesson, which it must never leave:
// every step the lesson's own, nothing earlier said to be broken, and the steps
// that take Twists back, three at most, all before the lesson carries on. Cubes
// already seen to finish are not followed again.
class Finisher {
public:
    explicit Finisher(LessonId lesson) : lesson_(lesson) {}

    [[nodiscard]] std::string finish(NCube cube) {
        std::vector<std::vector<Color>> passed;
        int taken_back = 0;
        bool carried_on = false;
        for (int steps = 0; steps < kMostSteps; ++steps) {
            passed.push_back(stickers(cube));
            if (finished_.contains(passed.back())) {
                remember(passed);
                return "";
            }
            const auto report = cube::teach::check(cube, lesson_);
            const auto step = cube::teach::next_step(cube, lesson_);
            if (!report || !step) {
                return "the cube was refused";
            }
            if (step->turns.empty()) {
                if (!cube.is_solved()) {
                    return "stopped short";
                }
                remember(passed);
                return "";
            }
            if (std::string fault = fault_beside(*step, *report, lesson_); !fault.empty()) {
                return fault;
            }
            taken_back += step->turned_whole_cube ? 1 : 0;
            if (taken_back > 3 || (carried_on && step->turned_whole_cube)) {
                return "taking back that does not end";
            }
            carried_on = carried_on || !step->turned_whole_cube;
            cube.apply(step->turns);
        }
        return "never finished";
    }

    // The cube is in the Twist lesson, and can be finished from here. Returns
    // whether it is said to have been turned round.
    bool require_finishes(const NCube& cube) {
        const Report report = report_on(cube, lesson_);
        REQUIRE(report.verdict == (cube.is_solved() ? Verdict::Done : Verdict::Nearly));
        const std::string fault = finish(cube);
        INFO(fault);
        REQUIRE(fault.empty());
        return report.turned_whole_cube;
    }

private:
    void remember(const std::vector<std::vector<Color>>& passed) {
        finished_.insert(passed.begin(), passed.end());
    }

    LessonId lesson_;
    std::set<std::vector<Color>> finished_;
};

// The cube turned round to have `other` in front at this moment of the lesson,
// and one to five Twists made. Returns how many of those cubes are said to have
// been turned: exactly the ones no single side in front explains.
[[nodiscard]] int slip_at(NCube cube, Face other, const std::set<std::vector<Color>>& ordinary,
                          Finisher& finisher) {
    int spotted = 0;
    for (int twists = 1; twists <= 5; ++twists) {
        cube.apply(twist(other, 1));
        INFO("then " << twists << " Twists");
        const bool turned_round = finisher.require_finishes(cube);
        REQUIRE(turned_round == !ordinary.contains(stickers(cube)));
        spotted += turned_round ? 1 : 0;
    }
    return spotted;
}

// A learner who turns the cube round for each next corner: two or four Twists to
// a corner, the top spun now and then, and the last corner left anywhere from one
// Twist to five. Every way of the first two turns, and a third of the third.
class Turner {
public:
    explicit Turner(int size) : finisher_(twist_lesson(size)) {}

    // `cube` has just had a corner done with `front` in front, having been turned
    // round `turns - 1` times.
    void turn_round(const NCube& cube, Face front, int turns) {
        for (const Face other : kFronts) {
            if (other != front) {
                twist_corner(cube, other, turns);
            }
        }
    }

    [[nodiscard]] int spotted() const { return spotted_; }

private:
    void twist_corner(NCube cube, Face front, int turns) {
        if (rng_() % 2U == 0) {
            cube.apply(Move{.face = Face::U, .turns = 1 + static_cast<int>(rng_() % 3U)});
        }
        for (int twists = 1; twists <= 5; ++twists) {
            cube.apply(twist(front, 1));
            if (turns < 3 || rng_() % 3U == 0) {
                INFO("turned " << turns << " times, then " << twists << " Twists");
                spotted_ += finisher_.require_finishes(cube) ? 1 : 0;
            }
            if (turns < 3 && twists % 2 == 0) {
                turn_round(cube, front, turns + 1);
            }
        }
    }

    Finisher finisher_;
    std::mt19937 rng_ = cube::test::deterministic_rng(11);
    int spotted_ = 0;
};

// A cube at the start of the Twist lesson with all four top corners twisted.
[[nodiscard]] NCube four_twisted(int size) {
    for (const NCube& cube : during_the_twist(size, Face::F)) {
        const bool lower_whole =
            size == 3 ? cube::solver::f2l_solved(as_3x3(cube)) : has_white_side(cube);
        const bool all_twisted = std::ranges::all_of(std::array{0, 1, 2, 3}, [&](int i) {
            return cube.at(Face::U, (i / 2) * (size - 1), (i % 2) * (size - 1)) != Color::Yellow;
        });
        if (lower_whole && all_twisted) {
            return cube;
        }
    }
    FAIL("no cube with four twisted corners");
    return solved(size);
}

}  // namespace

TEST_CASE("turning the whole cube is spotted wherever in the Twist lesson it happens",
          "[teach][slow]") {
    for (const int size : {3, 2}) {
        const std::set<std::vector<Color>> ordinary = without_a_slip(size);
        Finisher finisher(twist_lesson(size));
        int spotted = 0;
        // Every moment of the lesson, to each of the other sides.
        for (const Face front : kFronts) {
            const std::vector<NCube> moments = during_the_twist(size, front);
            // Green in front in full; the others are the same turned round.
            const std::size_t stride = front == Face::F ? 1 : 11;
            for (std::size_t i = 0; i < moments.size(); i += stride) {
                // A 2x2 turned round part way through a corner is not
                // recognised: see teach.hpp.
                if (size == 2 && part_way_through_a_corner(moments.at(i), front)) {
                    continue;
                }
                for (const Face other : kFronts) {
                    if (other != front) {
                        INFO("size " << size << ", moment " << i);
                        spotted += slip_at(moments.at(i), other, ordinary, finisher);
                    }
                }
            }
        }
        CHECK(spotted > (size == 3 ? 4000 : 2000));
    }
}

TEST_CASE("turning the whole cube again and again, up to three times, is put right",
          "[teach][slow]") {
    for (const int size : {3, 2}) {
        Turner turner(size);
        const NCube start = four_twisted(size);
        INFO("size " << size);
        for (const int twists : {2, 4}) {
            turner.turn_round(turned(start, twist(Face::F, twists)), Face::F, 1);
        }
        CHECK(turner.spotted() > 200);
    }
}

TEST_CASE("a 2x2 turned round gets the same turns however the scan holds it", "[teach][slow]") {
    const std::vector<NCube> moments = during_the_twist(2, Face::F);
    for (std::size_t i = 0; i < moments.size(); i += 13) {
        NCube cube = turned(moments.at(i), twist(Face::R, 2));
        cube.apply(twist(Face::B, 1 + static_cast<int>(i % 5)));
        const auto step = cube::teach::next_step(cube, LessonId::TwistCorners2);
        REQUIRE(step.has_value());
        const NCube after = turned(cube, step->turns);
        for (std::size_t rotation = 1; rotation < 24; ++rotation) {
            const NCube held = rotated(cube, rotation);
            const auto same = cube::teach::next_step(held, LessonId::TwistCorners2);
            REQUIRE(same.has_value());
            INFO("moment " << i << ", held way " << rotation);
            REQUIRE(same->turned_whole_cube == step->turned_whole_cube);
            REQUIRE(turned(held, same->turns) == rotated(after, rotation));
        }
    }
}

TEST_CASE("a cube broken some other way is not taken for a turned one", "[teach][slow]") {
    SECTION("scrambled cubes") {
        int taken_3x3 = 0;
        int taken_2x2 = 0;
        for (std::uint32_t seed = 0; seed < 2000; ++seed) {
            taken_3x3 +=
                report_on(scrambled_3x3(seed), LessonId::TwistCorners3).turned_whole_cube ? 1 : 0;
            taken_2x2 +=
                report_on(scrambled_2x2(seed), LessonId::TwistCorners2).turned_whole_cube ? 1 : 0;
        }
        CHECK(taken_3x3 == 0);
        // Those with every corner in its place but twisted: see teach.hpp. About
        // 23 in 2000.
        CHECK(taken_2x2 <= 45);
    }
    SECTION("a wrong turn during the lesson") {
        // Any turn but of the top, at any moment.
        for (const int size : {3, 2}) {
            const std::set<std::vector<Color>> ordinary = without_a_slip(size);
            const std::vector<NCube> moments = during_the_twist(size, Face::F);
            int tried = 0;
            int taken = 0;
            for (std::size_t i = 0; i < moments.size(); i += 3) {
                for (const Face face : {Face::D, Face::F, Face::R, Face::B, Face::L}) {
                    for (int quarters = 1; quarters <= 3; ++quarters) {
                        NCube cube = moments.at(i);
                        cube.apply(Move{.face = face, .turns = quarters});
                        // On a 2x2 some turns only look wrong: the bottom turned
                        // is the top turned, and the cube held another way.
                        if (ordinary.contains(stickers(cube))) {
                            continue;
                        }
                        ++tried;
                        taken += report_on(cube, twist_lesson(size)).turned_whole_cube ? 1 : 0;
                    }
                }
            }
            INFO("size " << size << ": " << taken << " of " << tried);
            CHECK(tried > 1000);
            CHECK(taken == 0);
        }
    }
    SECTION("the cubes the earlier lessons are practised on") {
        for (const LessonId lesson : lessons_of(CourseId::Cube3)) {
            if (lesson == LessonId::Meet3 || lesson == LessonId::TwistCorners3) {
                continue;
            }
            for (std::uint32_t seed = 0; seed < 20; ++seed) {
                const auto drill = cube::teach::make_drill(lesson, seed);
                REQUIRE(drill.has_value());
                INFO("lesson " << static_cast<int>(lesson) << ", drill " << seed);
                REQUIRE_FALSE(report_on(drill->start, LessonId::TwistCorners3).turned_whole_cube);
            }
        }
    }
}
