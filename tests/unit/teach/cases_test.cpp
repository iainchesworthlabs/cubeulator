// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The cubes a learner turns up with: part done, come undone, half twisted, held
// some other way, or not a cube at all.
#include <cube/teach/teach.hpp>

#include <catch2/catch_test_macros.hpp>

#include <cstddef>
#include <cstdint>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "support.hpp"

namespace {

using namespace cube::test::teach;
using cube::CubeError;
using cube::teach::CourseId;
using cube::teach::lessons_of;
using Verdict = cube::teach::Report::Verdict;

[[nodiscard]] Report report_on(const NCube& cube, LessonId lesson) {
    const auto report = cube::teach::check(cube, lesson);
    REQUIRE(report.has_value());
    return report.value_or(Report{});
}

[[nodiscard]] Step step_for(const NCube& cube, LessonId lesson) {
    const auto step = cube::teach::next_step(cube, lesson);
    REQUIRE(step.has_value());
    return step.value_or(Step{});
}

// Every cube a learner can have in hand during the Twist lesson with `front` in
// front: any number of Twists, the top spun whenever a whole number of pairs of
// them is done, which is when the corner at the front right is one from the top.
[[nodiscard]] std::vector<NCube> during_the_twist(int size, Face front) {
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

// The corners and edges below the top layer are all where they belong.
[[nodiscard]] bool lower_layers_whole(const NCube& cube) {
    return cube.size() == 3 ? cube::solver::f2l_solved(as_3x3(cube)) : has_white_side(cube);
}

}  // namespace

TEST_CASE("a solved cube has done every lesson", "[teach]") {
    for (const LessonId lesson : lessons_of(CourseId::Cube3)) {
        INFO("lesson " << static_cast<int>(lesson));
        CHECK(report_on(solved(3), lesson).verdict == Verdict::Done);
        CHECK(step_for(solved(3), lesson).turns.empty());
    }
    for (std::size_t rotation = 0; rotation < 24; ++rotation) {
        for (const LessonId lesson : lessons_of(CourseId::Cube2)) {
            INFO("lesson " << static_cast<int>(lesson) << ", held way " << rotation);
            CHECK(report_on(rotated(solved(2), rotation), lesson).verdict == Verdict::Done);
        }
    }
}

TEST_CASE("the Meet lessons ask nothing of the cube", "[teach]") {
    for (const LessonId lesson : {LessonId::Meet3, LessonId::Meet2}) {
        const NCube cube = lesson == LessonId::Meet3 ? scrambled_3x3(1) : scrambled_2x2(1);
        CHECK(report_on(cube, lesson).verdict == Verdict::Done);
        const Step step = step_for(cube, lesson);
        CHECK(step.turns.empty());
        CHECK(step.lesson == lesson);
        const auto drill = cube::teach::make_drill(lesson, 0);
        REQUIRE_FALSE(drill.has_value());
        CHECK(drill.error() == CubeError::no_solution);
    }
}

TEST_CASE("a lesson that is nearly done says what is left and where", "[teach]") {
    // One Lift takes the front right corner and its middle edge out.
    const NCube cube = turned(solved(3), algorithm(written(Pattern::Lift)));
    const Report corners = report_on(cube, LessonId::WhiteCorners);
    CHECK(corners.verdict == Verdict::Nearly);
    CHECK(corners.first_undone == LessonId::WhiteCorners);
    CHECK(corners.pieces_left == 1);
    CHECK(corners.facelets.size() == 3);
    CHECK_FALSE(corners.misplaced);
    CHECK(report_on(cube, LessonId::WhiteCross).verdict == Verdict::Done);
}

TEST_CASE("an earlier lesson that came undone is named, and put right first", "[teach]") {
    SECTION("a white corner") {
        const NCube cube = turned(solved(3), algorithm(written(Pattern::Lift)));
        const Report report = report_on(cube, LessonId::YellowCross);
        CHECK(report.verdict == Verdict::EarlierBroken);
        CHECK(report.first_undone == LessonId::WhiteCorners);
        CHECK(report.pieces_left == 1);
        CHECK(step_for(cube, LessonId::YellowCross).lesson == LessonId::WhiteCorners);
    }
    SECTION("a middle edge") {
        const NCube cube = turned(solved(3), algorithm(written(Pattern::SlideRight)));
        CHECK(report_on(cube, LessonId::WhiteCorners).verdict == Verdict::Done);
        const Report report = report_on(cube, LessonId::MatchEdges);
        CHECK(report.verdict == Verdict::EarlierBroken);
        CHECK(report.first_undone == LessonId::MiddleLayer);
        CHECK(report.pieces_left == 1);
    }
    SECTION("the cross: the daisy method brings the edge back up") {
        const NCube cube = turned(solved(3), algorithm("F"));
        const Report report = report_on(cube, LessonId::MiddleLayer);
        CHECK(report.verdict == Verdict::EarlierBroken);
        CHECK(report.first_undone == LessonId::WhiteCross);
        CHECK(step_for(cube, LessonId::MiddleLayer).lesson == LessonId::Daisy);
        // To the cross lesson itself it is the daisy that has come undone.
        CHECK(report_on(cube, LessonId::WhiteCross).first_undone == LessonId::Daisy);
    }
    SECTION("the 2x2's white side") {
        const NCube cube = turned(solved(2), algorithm(written(Pattern::Lift)));
        const Report report = report_on(cube, LessonId::PlaceCorners2);
        CHECK(report.verdict == Verdict::EarlierBroken);
        CHECK(report.first_undone == LessonId::WhiteSide2);
    }
}

TEST_CASE("a petal dropped under the wrong centre has to come back up", "[teach]") {
    // Two petals made, spun round one place, and the one now at the front
    // dropped: it is under the green centre and its other colour is orange.
    const NCube cube = turned(solved(3), algorithm("F2 R2 U F2"));
    const Report report = report_on(cube, LessonId::WhiteCross);
    CHECK(report.verdict == Verdict::Nearly);
    CHECK(report.misplaced);
    CHECK(report.pieces_left == 2);
    const Step step = step_for(cube, LessonId::WhiteCross);
    CHECK(step.takes_out);
    CHECK(step.front == Face::F);
    CHECK(step.turns == algorithm("F2"));
    // It is not a petal, so the daisy is a petal short.
    CHECK(report_on(cube, LessonId::Daisy).pieces_left == 1);
}

TEST_CASE("a cube anywhere is taken to the lesson asked for", "[teach][slow]") {
    for (const CourseId course : {CourseId::Cube3, CourseId::Cube2}) {
        for (std::uint32_t seed = 0; seed < 150; ++seed) {
            for (const LessonId lesson : lessons_of(course)) {
                NCube cube = course == CourseId::Cube3 ? scrambled_3x3(seed) : scrambled_2x2(seed);
                INFO("lesson " << static_cast<int>(lesson) << ", scramble " << seed);
                require_follows(cube, lesson);
                REQUIRE(has_made(cube, lesson));
                for (const LessonId earlier : lessons_of(course)) {
                    if (earlier < lesson) {
                        REQUIRE(report_on(cube, earlier).verdict == Verdict::Done);
                    }
                }
            }
        }
    }
}

TEST_CASE("steps taken while something earlier is broken reach the lesson's start",
          "[teach][slow]") {
    for (const CourseId course : {CourseId::Cube3, CourseId::Cube2}) {
        for (std::uint32_t seed = 0; seed < 100; ++seed) {
            for (const LessonId lesson : lessons_of(course)) {
                NCube cube = course == CourseId::Cube3 ? scrambled_3x3(seed) : scrambled_2x2(seed);
                for (int i = 0;
                     i < kMostSteps && report_on(cube, lesson).verdict == Verdict::EarlierBroken;
                     ++i) {
                    cube.apply(step_for(cube, lesson).turns);
                }
                INFO("lesson " << static_cast<int>(lesson) << ", scramble " << seed);
                REQUIRE(report_on(cube, lesson).verdict != Verdict::EarlierBroken);
            }
        }
    }
}

TEST_CASE("a turn the learner was not asked for is put right", "[teach][slow]") {
    std::mt19937 rng = cube::test::deterministic_rng(7);
    for (const CourseId course : {CourseId::Cube3, CourseId::Cube2}) {
        const LessonId last = lessons_of(course).back();
        for (std::uint32_t seed = 0; seed < 300; ++seed) {
            NCube cube = course == CourseId::Cube3 ? scrambled_3x3(seed) : scrambled_2x2(seed);
            // Some way through the course, a slip.
            const auto slip_after = static_cast<int>(rng() % 30U);
            for (int i = 0; i < slip_after; ++i) {
                const Step step = step_for(cube, last);
                cube.apply(step.turns);
            }
            cube.apply(Move{.face = static_cast<Face>(rng() % 6U),
                            .turns = 1 + static_cast<int>(rng() % 3U)});
            INFO("scramble " << seed << ", slip after " << slip_after);
            require_follows(cube, last);
            REQUIRE(cube.is_solved());
        }
    }
}

TEST_CASE("a cube part way through the Twist is not taken to be broken", "[teach][slow]") {
    for (const int size : {3, 2}) {
        const LessonId lesson = size == 3 ? LessonId::TwistCorners3 : LessonId::TwistCorners2;
        for (const Face front : {Face::F, Face::R, Face::B, Face::L}) {
            const std::vector<NCube> cubes = during_the_twist(size, front);
            // Six numbers of Twists, four spins, many ways for corners to be.
            REQUIRE(cubes.size() > 300);
            int broken = 0;
            for (const NCube& cube : cubes) {
                const Report report = report_on(cube, lesson);
                REQUIRE(report.verdict == (cube.is_solved() ? Verdict::Done : Verdict::Nearly));
                if (!lower_layers_whole(cube)) {
                    ++broken;
                    // Only the top is spun to reach the next corner: the same
                    // side stays in front until it all comes back.
                    const Step step = step_for(cube, lesson);
                    REQUIRE(step.up == Face::U);
                    REQUIRE(step.front == front);
                }
                NCube finishing = cube;
                require_follows(finishing, lesson);
                REQUIRE(finishing.is_solved());
            }
            CHECK(broken > 0);
        }
    }
}

TEST_CASE("a 2x2 gets the same turns however the scan holds it", "[teach][slow]") {
    // The same turns of the same physical cube: whichever way round it is handed
    // over, doing them leaves the same cube.
    const auto same_however_held = [](const NCube& cube, LessonId lesson) {
        const NCube after = turned(cube, step_for(cube, lesson).turns);
        for (std::size_t rotation = 1; rotation < 24; ++rotation) {
            const NCube held = rotated(cube, rotation);
            REQUIRE(turned(held, step_for(held, lesson).turns) == rotated(after, rotation));
        }
    };
    SECTION("through the course") {
        for (std::uint32_t seed = 0; seed < 40; ++seed) {
            NCube cube = scrambled_2x2(seed);
            for (const LessonId lesson : lessons_of(CourseId::Cube2)) {
                for (int i = 0; i < kMostSteps && !step_for(cube, lesson).turns.empty(); ++i) {
                    INFO("scramble " << seed << ", lesson " << static_cast<int>(lesson));
                    same_however_held(cube, lesson);
                    cube.apply(step_for(cube, lesson).turns);
                }
            }
        }
    }
    SECTION("part way through the Twist") {
        for (const Face front : {Face::F, Face::R, Face::B, Face::L}) {
            for (const NCube& cube : during_the_twist(2, front)) {
                same_however_held(cube, LessonId::TwistCorners2);
            }
        }
    }
}

TEST_CASE("an earlier lesson takes a half-twisted cube as it looks", "[teach]") {
    const NCube cube = turned(solved(3), as_held(Pattern::Twist, {}, 2));
    // Two Twists alone leave a corner twisted and the lower layers out.
    CHECK(report_on(cube, LessonId::TwistCorners3).verdict == Verdict::Nearly);
    CHECK(report_on(cube, LessonId::MiddleLayer).verdict == Verdict::EarlierBroken);
}

TEST_CASE("a 3x3 is read by its centres however it is held", "[teach]") {
    for (std::size_t rotation = 0; rotation < 24; ++rotation) {
        NCube cube = rotated(scrambled_3x3(3), rotation);
        INFO("held way " << rotation);
        const Step step = step_for(cube, LessonId::TwistCorners3);
        // Yellow stays up, whichever side of the cube as given that is.
        CHECK(cube.at(step.up, 1, 1) == Color::Yellow);
        require_follows(cube, LessonId::TwistCorners3);
        REQUIRE(cube.is_solved());
    }
}

TEST_CASE("a 2x2 is held with white underneath, however the scan hands it over", "[teach]") {
    // The white side made, then the cube handed over each way.
    NCube made = scrambled_2x2(5);
    require_follows(made, LessonId::WhiteSide2);
    for (std::size_t rotation = 0; rotation < 24; ++rotation) {
        NCube cube = rotated(made, rotation);
        INFO("held way " << rotation);
        CHECK(report_on(cube, LessonId::WhiteSide2).verdict == Verdict::Done);
        const Step step = step_for(cube, LessonId::PlaceCorners2);
        const Face down = cube::solver::opposite(step.up);
        for (int i = 0; i < 4; ++i) {
            CHECK(cube.at(down, i / 2, i % 2) == Color::White);
        }
        require_follows(cube, LessonId::TwistCorners2);
        REQUIRE(cube.is_solved());
    }
}

TEST_CASE("what is not a cube of the lesson's course is refused", "[teach]") {
    const auto refused = [](const NCube& cube, LessonId lesson, CubeError why) {
        const auto report = cube::teach::check(cube, lesson);
        const auto step = cube::teach::next_step(cube, lesson);
        REQUIRE_FALSE(report.has_value());
        REQUIRE_FALSE(step.has_value());
        CHECK(report.error() == why);
        CHECK(step.error() == why);
    };

    SECTION("the other size") {
        refused(solved(2), LessonId::Daisy, CubeError::invalid_cube_state);
        refused(solved(3), LessonId::WhiteSide2, CubeError::invalid_cube_state);
    }
    SECTION("a corner twisted where it sits") {
        for (const int size : {2, 3}) {
            const NCube whole = solved(size);
            std::vector<Color> stickers(whole.facelets().begin(), whole.facelets().end());
            const auto& corner = whole.geometry().corners().front();
            const Color first = stickers.at(corner.at(0));
            stickers.at(corner.at(0)) = stickers.at(corner.at(1));
            stickers.at(corner.at(1)) = stickers.at(corner.at(2));
            stickers.at(corner.at(2)) = first;
            const auto twisted = NCube::from_facelets(size, stickers);
            REQUIRE(twisted.has_value());
            refused(*twisted, size == 3 ? LessonId::Daisy : LessonId::WhiteSide2,
                    CubeError::unsolvable_state);
        }
    }
    SECTION("red and orange the wrong way round") {
        for (const int size : {2, 3}) {
            const NCube scrambled = size == 3 ? scrambled_3x3(9) : scrambled_2x2(9);
            std::vector<Color> stickers(scrambled.facelets().begin(), scrambled.facelets().end());
            for (Color& sticker : stickers) {
                if (sticker == Color::Red) {
                    sticker = Color::Orange;
                } else if (sticker == Color::Orange) {
                    sticker = Color::Red;
                }
            }
            const auto mirrored = NCube::from_facelets(size, stickers);
            REQUIRE(mirrored.has_value());
            refused(*mirrored, size == 3 ? LessonId::Daisy : LessonId::WhiteSide2,
                    CubeError::invalid_cube_state);
        }
    }
}
