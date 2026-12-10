// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// Practise this, and coming back (LessonDrill): that every practice can be done
// on the screen and on a real cube, that coming back gets any cube to where a
// lesson starts, and that leaving loses nothing.
#include "learn/drill/lesson_drill.hpp"

#include "controllers/direct_scan.hpp"
#include "controllers/held_cube.hpp"
#include "learn/cards/learner_store.hpp"
#include "learn/common/lesson_camera.hpp"
#include "learn/common/lesson_parts.hpp"
#include "learn/drill/drill_turns.hpp"
#include "learn/path/learn_controller.hpp"
#include "solve_controller.hpp"
#include "unit/drawn_cube.hpp"

#include <cube/nxn/cube.hpp>
#include <cube/nxn/outside_view.hpp>
#include <cube/solver/cube.hpp>
#include <cube/solver/hold.hpp>
#include <cube/solver/solver.hpp>
#include <cube/teach/teach.hpp>
#include <cube/vision/direct_scan.hpp>

#include <catch2/catch_test_macros.hpp>

#include <QDir>
#include <QString>
#include <QTemporaryDir>
#include <QVariantList>
#include <QVariantMap>

#include <algorithm>
#include <array>
#include <vector>

using cube::app::DirectScan;
using cube::app::DrillTurns;
using cube::app::HeldCube;
using cube::app::LearnController;
using cube::app::LearnerStore;
using cube::app::LessonCamera;
using cube::app::LessonDrill;
using cube::app::LessonParts;
using cube::nxn::NCube;
using cube::solver::Face;
using cube::solver::Hold;
using cube::solver::Move;
using cube::solver::Place;
using cube::teach::CourseId;
using cube::teach::LessonId;
using cube::teach::Report;

namespace {

// The drill and what it is made with, wired as the app wires them as far as it
// needs: a scan a lesson asked for goes to the lessons' camera.
class Fixture {
public:
    Fixture() {
        learners_.forgetEveryone();
        QObject::connect(&scan, &DirectScan::scanCompleted, &camera, [this]() {
            if (camera.use() != LessonCamera::Off) {
                camera.takeScan();
            }
        });
        drill.setDrillSeed(7);
    }

    // A panel coming up on a lesson, and going.
    void practise(LessonId lesson) {
        visit_ = drill.panelUp();
        drill.open(static_cast<int>(lesson), false);
    }
    void comeBack(LessonId lesson) {
        visit_ = drill.panelUp();
        drill.open(static_cast<int>(lesson), true);
    }
    void close() { drill.panelGone(visit_); }

    // The scanner shown the six sides of `cube`, drawn, each held long enough to
    // count, as a person turns a cube in front of the lesson's camera.
    void show_to_camera(const cube::solver::Cube& cube) {
        constexpr int kFrames = static_cast<int>(cube::vision::SideScan::kMinReads) + 4;
        scan.setSize(3);
        scan.restart();
        camera.setUse(LessonCamera::Scan);
        for (const Face face : cube::solver::kAllFaces) {
            const cv::Mat side =
                cube::test::draw_side(cube::test::outside_view(cube, face), cube::test::Pose{});
            for (int i = 0; i < kFrames; ++i) {
                scan.processFrame(side);
            }
            scan.processFrame(cube::test::room({640, 360}));
        }
    }

private:
    QTemporaryDir dir_;
    LearnerStore learners_{
        LearnerStore::Place{.kind = cube::platform::platform_info::DeviceKind::family,
                            .file = QDir(dir_.path()).filePath("learners.txt")}};
    int visit_ = 0;

public:
    LearnController learn{learners_};
    DirectScan scan;
    LessonCamera camera{scan};
    SolveController solve;
    HeldCube held{scan, solve};
    LessonDrill drill{LessonParts{learn, camera, scan, solve, held}};

    [[nodiscard]] std::uint32_t ticked() const { return learners_.currentLearner().ticked; }
};

// Every lesson that can be practised.
[[nodiscard]] std::vector<LessonId> practised() {
    std::vector<LessonId> all;
    for (const CourseId course : {CourseId::Cube3, CourseId::Cube2}) {
        for (const LessonId lesson : cube::teach::lessons_of(course)) {
            if (lesson != LessonId::Meet3 && lesson != LessonId::Meet2) {
                all.push_back(lesson);
            }
        }
    }
    return all;
}

[[nodiscard]] bool is_twist(LessonId lesson) {
    return lesson == LessonId::TwistCorners3 || lesson == LessonId::TwistCorners2;
}

[[nodiscard]] NCube scrambled(CourseId course, unsigned seed) {
    return course == CourseId::Cube3
               ? NCube::from_cube3(cube::solver::random_scramble(seed))
               : cube::nxn::random_scramble({.size = 2, .seed = seed, .moves = 20});
}

[[nodiscard]] Report::Verdict verdict(const NCube& cube, LessonId lesson) {
    const auto report = cube::teach::check(cube, lesson);
    REQUIRE(report.has_value());
    return report->verdict;
}

[[nodiscard]] NCube shown(const LessonDrill& drill) {
    const auto cube = drill.shownCube();
    REQUIRE(cube.has_value());
    return *cube;
}

// A side of the cube as the person holding it that way calls it.
[[nodiscard]] QString called(const Hold& hold, Face side) {
    switch (cube::solver::place_of(hold, side)) {
        case Place::Top:
            return QStringLiteral("U");
        case Place::Bottom:
            return QStringLiteral("D");
        case Place::Left:
            return QStringLiteral("L");
        case Place::Right:
            return QStringLiteral("R");
        case Place::Front:
            return QStringLiteral("F");
        case Place::Back:
            return QStringLiteral("B");
    }
    return {};
}

// Presses Next until there are no more turns to make.
void follow_to_the_end(LessonDrill& drill) {
    for (int i = 0; i < 2000 && drill.stage() == LessonDrill::Turns; ++i) {
        const int before = drill.turnNumber();
        const auto cube = shown(drill);
        drill.next();
        // Each press makes one turn.
        if (drill.stage() == LessonDrill::Turns && drill.turnNumber() == before + 1) {
            CHECK(shown(drill) != cube);
        }
    }
    REQUIRE(drill.stage() != LessonDrill::Turns);
}

// Makes the turn asked for on the cube on screen, as a swipe would.
void swipe_what_is_asked(LessonDrill& drill) {
    const QString turn = drill.turn();
    REQUIRE(turn.size() == 2);
    drill.turned(turn.left(1), turn.right(1).toInt());
}

}  // namespace

TEST_CASE("practice asks which cube, and the Twist is practised on screen only", "[learn][drill]") {
    Fixture f;
    for (const LessonId lesson : practised()) {
        INFO("lesson " << static_cast<int>(lesson));
        f.practise(lesson);
        if (is_twist(lesson)) {
            CHECK(f.drill.stage() == LessonDrill::Try);
            CHECK(f.drill.onScreen());
            CHECK_FALSE(f.drill.canUseOwnCube());
            f.drill.useOwnCube();
            CHECK(f.drill.stage() == LessonDrill::Try);
            CHECK(f.drill.onScreen());
        } else {
            CHECK(f.drill.stage() == LessonDrill::Choose);
            CHECK(f.drill.canUseOwnCube());
        }
        f.close();
        CHECK(f.drill.stage() == LessonDrill::Closed);
    }
}

TEST_CASE("a lesson that only shows the cube has nothing to practise", "[learn][drill]") {
    Fixture f;
    f.practise(LessonId::Meet3);
    CHECK(f.drill.stage() == LessonDrill::Closed);
    f.practise(LessonId::Meet2);
    CHECK(f.drill.stage() == LessonDrill::Closed);
}

TEST_CASE("every practice on screen can be done by Show me, one after another", "[learn][drill]") {
    Fixture f;
    for (const LessonId lesson : practised()) {
        INFO("lesson " << static_cast<int>(lesson));
        f.practise(lesson);
        f.drill.useScreenCube();
        for (int round = 0; round < 4; ++round) {
            REQUIRE(f.drill.stage() == LessonDrill::Try);
            const NCube start = shown(f.drill);
            CHECK(verdict(start, lesson) == Report::Verdict::Nearly);

            f.drill.showMe();
            REQUIRE(f.drill.stage() == LessonDrill::Turns);
            CHECK(f.drill.purpose() == LessonDrill::ShowMe);
            CHECK(shown(f.drill) == start);
            follow_to_the_end(f.drill);

            REQUIRE(f.drill.stage() == LessonDrill::Solved);
            CHECK(verdict(shown(f.drill), lesson) == Report::Verdict::Done);
            CHECK(f.drill.sure());
            f.drill.another();
        }
        f.close();
    }
}

TEST_CASE("the practice done by swiping the turns asked for", "[learn][drill]") {
    Fixture f;
    for (const LessonId lesson : practised()) {
        INFO("lesson " << static_cast<int>(lesson));
        f.practise(lesson);
        f.drill.useScreenCube();
        f.drill.showMe();
        for (int i = 0; i < 400 && f.drill.stage() == LessonDrill::Turns; ++i) {
            swipe_what_is_asked(f.drill);
            CHECK_FALSE(f.drill.offTrack());
        }
        CHECK(f.drill.stage() == LessonDrill::Solved);
        f.close();
    }
}

TEST_CASE("a different turn on screen is said, and turning it back takes it away",
          "[learn][drill]") {
    Fixture f;
    f.practise(LessonId::WhiteCorners);
    f.drill.useScreenCube();
    f.drill.showMe();
    REQUIRE(f.drill.stage() == LessonDrill::Turns);
    const QString asked = f.drill.turn();
    const NCube before = shown(f.drill);
    // A side other than the one asked for.
    const QString other =
        asked.startsWith(QStringLiteral("L")) ? QStringLiteral("R") : QStringLiteral("L");

    f.drill.turned(other, 1);
    CHECK(f.drill.offTrack());
    CHECK(f.drill.turn() == other + QStringLiteral("3"));
    CHECK(f.drill.canGoBack());
    // Nothing to animate: going back just takes it off.
    CHECK(f.drill.backTurn().isEmpty());

    swipe_what_is_asked(f.drill);
    CHECK_FALSE(f.drill.offTrack());
    CHECK(f.drill.turn() == asked);
    CHECK(shown(f.drill) == before);

    // The same again, taken away with Back.
    f.drill.turned(other, 1);
    f.drill.back();
    CHECK_FALSE(f.drill.offTrack());
    CHECK(shown(f.drill) == before);
}

TEST_CASE("the turn asked for, made the wrong way, is a different turn", "[learn][drill]") {
    DrillTurns turns;
    turns.begin(NCube::solved(3).value(), {{.face = Face::R, .turns = 1}});
    turns.turned({.face = Face::R, .turns = 3});
    CHECK(turns.offTrack());
    REQUIRE(turns.asked().has_value());
    CHECK(*turns.asked() == Move{.face = Face::R, .turns = 1});
    turns.next();
    CHECK_FALSE(turns.offTrack());
    CHECK(turns.made() == 0);
    turns.next();
    CHECK(turns.finished());
    CHECK_FALSE(turns.asked().has_value());
}

TEST_CASE("a turn made twice may be made either way round, one quarter at a time",
          "[learn][drill]") {
    for (const int quarter : {1, 3}) {
        DrillTurns turns;
        turns.begin(NCube::solved(3).value(), {{.face = Face::F, .turns = 2}});
        turns.turned({.face = Face::F, .turns = quarter});
        CHECK(turns.halfDone());
        CHECK_FALSE(turns.offTrack());
        turns.turned({.face = Face::F, .turns = quarter});
        CHECK(turns.finished());
    }
    // Back takes the half away.
    DrillTurns turns;
    turns.begin(NCube::solved(3).value(), {{.face = Face::F, .turns = 2}});
    turns.turned({.face = Face::F, .turns = 1});
    CHECK(turns.back());
    CHECK_FALSE(turns.halfDone());
    CHECK(turns.cube() == NCube::solved(3).value());
    CHECK_FALSE(turns.back());
}

TEST_CASE("the learner's own tries on screen can be undone, and solving it is noticed",
          "[learn][drill]") {
    Fixture f;
    f.practise(LessonId::WhiteCross);
    f.drill.useScreenCube();
    const NCube start = shown(f.drill);
    CHECK_FALSE(f.drill.canGoBack());

    f.drill.turned(QStringLiteral("R"), 1);
    f.drill.turned(QStringLiteral("U"), 1);
    CHECK(f.drill.canGoBack());
    CHECK(f.drill.backTurn() == QStringLiteral("U3"));
    f.drill.back();
    CHECK(f.drill.backTurn() == QStringLiteral("R3"));
    f.drill.back();
    CHECK(shown(f.drill) == start);
    CHECK_FALSE(f.drill.canGoBack());

    // A turn and its opposite leave nothing to undo.
    f.drill.turned(QStringLiteral("L"), 1);
    f.drill.turned(QStringLiteral("L"), 3);
    CHECK_FALSE(f.drill.canGoBack());
    CHECK(shown(f.drill) == start);

    // The turns the engine would give, swiped by the learner on their own.
    NCube cube = start;
    for (int steps = 0; steps < 40 && f.drill.stage() == LessonDrill::Try; ++steps) {
        const auto step = cube::teach::next_step(cube, LessonId::WhiteCross);
        REQUIRE(step.has_value());
        for (const Move& move : step->turns) {
            if (f.drill.stage() != LessonDrill::Try) {
                break;
            }
            f.drill.turned(called(f.drill.hold(), move.face), move.turns);
        }
        cube.apply(step->turns);
    }
    REQUIRE(f.drill.stage() == LessonDrill::Solved);
    CHECK(verdict(shown(f.drill), LessonId::WhiteCross) == Report::Verdict::Done);
}

TEST_CASE("on their own cube, a practice is set up from solved and ends solved", "[learn][drill]") {
    Fixture f;
    for (const LessonId lesson : practised()) {
        if (is_twist(lesson)) {
            continue;
        }
        INFO("lesson " << static_cast<int>(lesson));
        const NCube solved =
            NCube::solved(cube::teach::cube_size(cube::teach::course_of(lesson))).value();
        f.practise(lesson);
        f.drill.useOwnCube();
        REQUIRE(f.drill.stage() == LessonDrill::GetReady);
        CHECK(shown(f.drill) == solved);

        f.drill.cubeIsSolved();
        for (int round = 0; round < 3; ++round) {
            REQUIRE(f.drill.stage() == LessonDrill::Turns);
            CHECK(f.drill.purpose() == LessonDrill::SetUp);
            CHECK(shown(f.drill) == solved);
            CHECK(f.drill.turnCount() > 0);
            // No scan has said what the colours look like.
            CHECK_FALSE(f.drill.following());
            follow_to_the_end(f.drill);

            REQUIRE(f.drill.stage() == LessonDrill::Try);
            CHECK(verdict(shown(f.drill), lesson) == Report::Verdict::Nearly);

            f.drill.showMe();
            follow_to_the_end(f.drill);
            REQUIRE(f.drill.stage() == LessonDrill::Solved);
            CHECK(f.drill.sure());
            // Solved again, the daisy's petal put back too.
            CHECK(shown(f.drill) == solved);
            f.drill.another();
        }
        f.close();
    }
}

TEST_CASE("done their own way, the app asks whether their cube is solved", "[learn][drill]") {
    Fixture f;
    f.practise(LessonId::MiddleLayer);
    f.drill.useOwnCube();
    f.drill.cubeIsSolved();
    follow_to_the_end(f.drill);
    REQUIRE(f.drill.stage() == LessonDrill::Try);

    f.drill.didIt();
    REQUIRE(f.drill.stage() == LessonDrill::Solved);
    CHECK_FALSE(f.drill.sure());

    // Yes: on to setting up another.
    f.drill.cubeIsSolved();
    CHECK(f.drill.stage() == LessonDrill::Turns);
    CHECK(f.drill.purpose() == LessonDrill::SetUp);
}

TEST_CASE("a cube that is not solved is read and walked until it is", "[learn][drill]") {
    Fixture f;
    for (const LessonId lesson : {LessonId::WhiteCorners, LessonId::PlaceCorners2}) {
        const CourseId course = cube::teach::course_of(lesson);
        INFO("course " << static_cast<int>(course));
        f.practise(lesson);
        f.drill.useOwnCube();
        f.drill.helpMeSolve();
        REQUIRE(f.drill.stage() == LessonDrill::Scanning);
        CHECK(f.drill.purpose() == LessonDrill::SolveIt);

        f.drill.useCube(scrambled(course, 3));
        REQUIRE(f.drill.stage() == LessonDrill::Turns);
        follow_to_the_end(f.drill);
        REQUIRE(f.drill.stage() == LessonDrill::Solved);
        CHECK(verdict(shown(f.drill), cube::teach::lessons_of(course).back()) ==
              Report::Verdict::Done);
        f.close();
    }
}

TEST_CASE("a cube that could not be one is said, and can be read again", "[learn][drill]") {
    Fixture f;
    f.practise(LessonId::WhiteCorners);
    f.drill.useOwnCube();
    f.drill.helpMeSolve();
    // Two stickers of a solved cube swapped: no cube anyone could hold.
    const NCube solved = NCube::solved(3).value();
    std::vector<cube::solver::Color> stickers(solved.facelets().begin(), solved.facelets().end());
    std::swap(stickers.at(0), stickers.at(10));
    const auto broken = NCube::from_facelets(3, stickers);
    REQUIRE(broken.has_value());

    f.drill.useCube(*broken);
    CHECK(f.drill.stage() == LessonDrill::Scanning);
    CHECK(f.drill.unreadable());
    f.drill.lookAgain();
    CHECK_FALSE(f.drill.unreadable());
}

TEST_CASE("Take me there walks any cube to where the lesson starts", "[learn][drill]") {
    Fixture f;
    unsigned seed = 11;
    for (const LessonId lesson : practised()) {
        const CourseId course = cube::teach::course_of(lesson);
        INFO("lesson " << static_cast<int>(lesson));
        f.comeBack(lesson);
        REQUIRE(f.drill.stage() == LessonDrill::Offer);
        // The app has not seen their cube.
        CHECK(f.drill.needed() == -1);
        f.drill.takeMeThere();
        REQUIRE(f.drill.stage() == LessonDrill::Scanning);

        const NCube theirs = scrambled(course, ++seed);
        f.drill.useCube(theirs);
        // The first two lessons start from any cube at all.
        if (f.drill.stage() == LessonDrill::Turns) {
            CHECK(f.drill.purpose() == LessonDrill::TakeMeThere);
            follow_to_the_end(f.drill);
        }
        REQUIRE(f.drill.stage() == LessonDrill::Ready);
        CHECK(verdict(shown(f.drill), lesson) != Report::Verdict::EarlierBroken);
        f.close();
    }
}

TEST_CASE("a walk counts all its turns, and Back one goes back over every one of them",
          "[learn][drill]") {
    Fixture f;
    f.show_to_camera(cube::solver::random_scramble(45));
    f.comeBack(LessonId::YellowCross);
    f.drill.takeMeThere();
    REQUIRE(f.drill.stage() == LessonDrill::Turns);
    const int turns = f.drill.turnCount();
    // Several pieces' worth, a few turns each.
    REQUIRE(turns > 12);
    CHECK_FALSE(f.drill.canGoBack());

    std::vector<NCube> seen;
    for (int number = 1; number < turns; ++number) {
        REQUIRE(f.drill.turnNumber() == number);
        REQUIRE(f.drill.turnCount() == turns);
        seen.push_back(shown(f.drill));
        f.drill.next();
        REQUIRE(f.drill.stage() == LessonDrill::Turns);
    }
    for (int number = turns - 1; number >= 1; --number) {
        REQUIRE(f.drill.canGoBack());
        f.drill.back();
        REQUIRE(f.drill.turnNumber() == number);
        CHECK(shown(f.drill) == seen.back());
        // The camera is looking for the same turn.
        CHECK(f.solve.plan().current_cube() == seen.back());
        seen.pop_back();
    }
    CHECK_FALSE(f.drill.canGoBack());

    // And forward again, the same way to the end.
    for (int number = 1; number <= turns; ++number) {
        REQUIRE(f.drill.stage() == LessonDrill::Turns);
        f.drill.next();
    }
    CHECK(f.drill.stage() == LessonDrill::Ready);
}

TEST_CASE("Warm up goes through the earlier skills, one at a time", "[learn][drill]") {
    Fixture f;
    f.comeBack(LessonId::MiddleLayer);
    f.drill.warmUp();
    REQUIRE(f.drill.stage() == LessonDrill::WarmUp);
    REQUIRE(f.drill.skillCount() == 3);
    for (const LessonId skill : {LessonId::Daisy, LessonId::WhiteCross, LessonId::WhiteCorners}) {
        REQUIRE(f.drill.stage() == LessonDrill::WarmUp);
        CHECK(f.drill.skill() == static_cast<int>(skill));
        f.drill.didIt();
    }
    CHECK(f.drill.stage() == LessonDrill::Ready);
}

TEST_CASE("a warm-up skill can be shown, from the cube as the camera reads it", "[learn][drill]") {
    Fixture f;
    f.comeBack(LessonId::WhiteCorners);
    f.drill.warmUp();
    REQUIRE(f.drill.skill() == static_cast<int>(LessonId::Daisy));
    f.drill.showSkill();
    REQUIRE(f.drill.stage() == LessonDrill::Scanning);
    f.drill.useCube(scrambled(CourseId::Cube3, 21));
    follow_to_the_end(f.drill);
    // On to the next, which starts where that one left their cube.
    REQUIRE(f.drill.stage() == LessonDrill::WarmUp);
    CHECK(f.drill.skill() == static_cast<int>(LessonId::WhiteCross));
    f.drill.showSkill();
    REQUIRE(f.drill.stage() == LessonDrill::Turns);
    follow_to_the_end(f.drill);
    CHECK(f.drill.stage() == LessonDrill::Ready);
}

TEST_CASE("a cube a lesson has just read is used, and followed by the camera", "[learn][drill]") {
    Fixture f;
    // A cube with only the last lessons' work left to do.
    cube::solver::Cube theirs = cube::solver::random_scramble(42);
    f.show_to_camera(theirs);
    REQUIRE(f.camera.hasCube());

    f.comeBack(LessonId::YellowCross);
    REQUIRE(f.drill.stage() == LessonDrill::Offer);
    CHECK(f.drill.needed() >= 0);

    // Warming up starts from what the cube needs.
    f.drill.takeMeThere();
    REQUIRE(f.drill.stage() == LessonDrill::Turns);
    CHECK(f.drill.following());
    CHECK(f.solve.plan().current_cube() == shown(f.drill));

    // The camera saw the turn: the same as Next.
    const int number = f.drill.turnNumber();
    const NCube before = shown(f.drill);
    Q_EMIT f.held.moveSeen();
    CHECK(f.drill.turnNumber() == number + 1);
    CHECK(shown(f.drill) != before);
    CHECK(f.solve.plan().current_cube() == shown(f.drill));
    f.drill.back();
    CHECK(f.drill.turnNumber() == number);
    CHECK(shown(f.drill) == before);
    CHECK(f.solve.plan().current_cube() == before);
    follow_to_the_end(f.drill);
    CHECK(f.drill.stage() == LessonDrill::Ready);

    // The lessons are left with their cube as it now is, not as it was read.
    const NCube now = shown(f.drill);
    f.close();
    REQUIRE(f.camera.hasCube());
    CHECK(*f.camera.cube() == now);
}

TEST_CASE("a walk left part way hands the lessons the cube as it then is", "[learn][drill]") {
    Fixture f;
    f.show_to_camera(cube::solver::random_scramble(47));
    f.comeBack(LessonId::MiddleLayer);
    f.drill.takeMeThere();
    for (int i = 0; i < 5; ++i) {
        f.drill.next();
    }
    const NCube now = shown(f.drill);

    // Over to the cube on screen, which is the other panel.
    f.drill.wantScreenCube();
    f.practise(LessonId::MiddleLayer);
    REQUIRE(f.camera.hasCube());
    CHECK(*f.camera.cube() == now);
}

TEST_CASE("practice on their own cube leaves the lessons to look at it again", "[learn][drill]") {
    Fixture f;
    f.show_to_camera(cube::solver::Cube::solved());
    f.practise(LessonId::WhiteCorners);
    f.drill.useOwnCube();
    f.drill.cubeIsSolved();
    f.drill.next();
    // However far they get, it is no longer the cube that was read.
    f.close();
    CHECK_FALSE(f.camera.hasCube());
}

TEST_CASE("practice on screen leaves their cube as the lessons had it", "[learn][drill]") {
    Fixture f;
    f.show_to_camera(cube::solver::random_scramble(48));
    const NCube read = f.camera.cube().value();
    f.practise(LessonId::WhiteCorners);
    f.drill.useScreenCube();
    f.drill.showMe();
    follow_to_the_end(f.drill);
    f.close();
    REQUIRE(f.camera.hasCube());
    CHECK(*f.camera.cube() == read);
}

TEST_CASE("the camera sees the turns made on a real cube and moves on by itself",
          "[learn][drill]") {
    Fixture f;
    f.show_to_camera(cube::solver::random_scramble(46));
    f.comeBack(LessonId::YellowCross);
    f.drill.takeMeThere();
    REQUIRE(f.drill.following());
    f.scan.setWatching(true);

    // The cube held up as the words say, drawn as the camera would see it.
    const auto hold_up = [&f](const NCube& cube) {
        const std::vector<cube::solver::Color> seen = cube::nxn::camera_view(cube, f.drill.hold());
        std::array<cube::solver::Color, 9> side{};
        std::copy(seen.begin(), seen.end(), side.begin());
        const cv::Mat frame = cube::test::draw_side(side, cube::test::Pose{});
        for (int i = 0; i < HeldCube::kFramesToTrust + 4; ++i) {
            f.scan.processFrame(frame);
        }
    };

    int followed = 0;
    constexpr int kTurns = 20;
    for (int i = 0; i < kTurns && f.drill.stage() == LessonDrill::Turns; ++i) {
        const NCube before = shown(f.drill);
        const int number = f.drill.turnNumber();
        hold_up(before);
        // Seeing the cube as it stands moves nothing on.
        REQUIRE(f.drill.turnNumber() == number);
        NCube after = before;
        after.apply(f.drill.asked().value());
        hold_up(after);
        if (f.drill.turnNumber() == number + 1) {
            ++followed;
            CHECK(shown(f.drill) == after);
        } else {
            // Not a turn the camera can see: Next.
            REQUIRE(f.drill.turnNumber() == number);
            f.drill.next();
        }
    }
    // About one turn in five is out of the camera's sight.
    CHECK(followed >= kTurns / 2);
}

TEST_CASE("looking again reads the cube afresh", "[learn][drill]") {
    Fixture f;
    f.show_to_camera(cube::solver::random_scramble(43));
    f.comeBack(LessonId::MiddleLayer);
    f.drill.takeMeThere();
    REQUIRE(f.drill.stage() == LessonDrill::Turns);
    f.drill.lookAgain();
    CHECK(f.drill.stage() == LessonDrill::Scanning);
    CHECK(f.drill.purpose() == LessonDrill::TakeMeThere);
}

TEST_CASE("once the camera has been closed, turns are counted by Next", "[learn][drill]") {
    Fixture f;
    f.show_to_camera(cube::solver::random_scramble(49));
    // What a sticker measures drifts from one opening of the camera to the next.
    f.scan.setWatching(true);
    f.scan.setWatching(false);

    f.comeBack(LessonId::MiddleLayer);
    CHECK_FALSE(f.drill.watchWanted());
    // The cube that was read is still theirs: no second scan.
    f.drill.takeMeThere();
    REQUIRE(f.drill.stage() == LessonDrill::Turns);
    CHECK_FALSE(f.drill.following());
    CHECK_FALSE(f.drill.watchWanted());
    follow_to_the_end(f.drill);
    CHECK(f.drill.stage() == LessonDrill::Ready);
}

TEST_CASE("a scan whose camera is closed before the drill hears of it is not followed",
          "[learn][drill]") {
    Fixture f;
    f.show_to_camera(cube::solver::random_scramble(52));
    // Check my cube lets go of the camera while the scan is still being passed
    // round.
    f.camera.setUse(LessonCamera::Off);
    f.camera.takeScan();

    f.comeBack(LessonId::MiddleLayer);
    CHECK_FALSE(f.drill.watchWanted());
    f.drill.takeMeThere();
    REQUIRE(f.drill.stage() == LessonDrill::Turns);
    CHECK_FALSE(f.drill.following());
}

TEST_CASE("a camera still on is kept for the turns to come", "[learn][drill]") {
    Fixture f;
    f.show_to_camera(cube::solver::random_scramble(50));
    f.comeBack(LessonId::MiddleLayer);
    CHECK(f.drill.watchWanted());
    f.drill.takeMeThere();
    CHECK(f.drill.watchWanted());
    follow_to_the_end(f.drill);
    // There: nothing more to follow.
    CHECK_FALSE(f.drill.watchWanted());
    f.close();

    // Nor ever for the cube on screen.
    f.show_to_camera(cube::solver::random_scramble(51));
    f.practise(LessonId::MiddleLayer);
    f.drill.useScreenCube();
    CHECK_FALSE(f.drill.watchWanted());
}

TEST_CASE("a camera that is not allowed leaves Next", "[learn][drill]") {
    Fixture f;
    f.show_to_camera(cube::solver::random_scramble(44));
    f.comeBack(LessonId::MiddleLayer);
    f.drill.takeMeThere();
    REQUIRE(f.drill.following());
    f.drill.refuseCamera();
    CHECK_FALSE(f.drill.following());
    CHECK(f.drill.cameraRefused());
    follow_to_the_end(f.drill);
    CHECK(f.drill.stage() == LessonDrill::Ready);
}

TEST_CASE("leaving practice loses nothing, and a panel replaced puts nothing away",
          "[learn][drill]") {
    Fixture f;
    f.practise(LessonId::WhiteCorners);
    const std::uint32_t ticked = f.ticked();
    f.drill.useScreenCube();
    f.drill.showMe();
    follow_to_the_end(f.drill);
    CHECK(f.ticked() == ticked);

    // A visit to Settings: the panel comes back to where it was.
    const int old = f.drill.panelUp();
    const int fresh = f.drill.panelUp();
    f.drill.open(static_cast<int>(LessonId::WhiteCorners), false);
    CHECK(f.drill.stage() == LessonDrill::Solved);
    f.drill.panelGone(old);
    CHECK(f.drill.stage() == LessonDrill::Solved);
    f.drill.panelGone(fresh);
    CHECK(f.drill.stage() == LessonDrill::Closed);
    CHECK(f.ticked() == ticked);
}

TEST_CASE("Use the screen cube, from coming back, starts practice on the screen",
          "[learn][drill]") {
    Fixture f;
    f.comeBack(LessonId::MiddleLayer);
    f.drill.wantScreenCube();
    f.practise(LessonId::MiddleLayer);
    CHECK(f.drill.stage() == LessonDrill::Try);
    CHECK(f.drill.onScreen());
}

TEST_CASE("the cube is drawn as it is held, with the turn asked for in view", "[learn][drill]") {
    Fixture f;
    f.practise(LessonId::PlaceCorners2);
    f.drill.useScreenCube();
    const QVariantMap picture = f.drill.cube();
    CHECK(picture.value(QStringLiteral("size")).toInt() == 2);
    const QVariantMap colours = picture.value(QStringLiteral("colours")).toMap();
    CHECK(colours.size() == 6);
    // A 2x2 is held with white underneath, which a 2x2 can be held as in more
    // than one way: whichever the engine chooses, the picture is turned to it.
    CHECK(colours.value(QStringLiteral("U")).toList().size() == 4);
    // A 2x2 has no centres to name its sides by.
    CHECK(f.drill.topColour().isEmpty());
}
