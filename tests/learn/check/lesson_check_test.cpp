// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// Check my cube without its screen: what a finding says of a cube, or of every
// cube a scan's six sides could be (check_finding.hpp), and the controller that
// watches the lessons' camera (LessonCheck). The frames are drawn and handed to
// the scanner; no camera is opened.
#include "learn/check/lesson_check.hpp"
#include "learn/check/check_finding.hpp"

#include "controllers/direct_scan.hpp"
#include "controllers/held_cube.hpp"
#include "learn/cards/learner_store.hpp"
#include "learn/common/lesson_camera.hpp"
#include "learn/path/learn_controller.hpp"
#include "solve_controller.hpp"
#include "unit/drawn_cube.hpp"
#include "unit/two_by_two_done_two_ways.hpp"

#include <catch2/catch_test_macros.hpp>

#include <cube/nxn/cube.hpp>
#include <cube/nxn/geometry.hpp>
#include <cube/nxn/outside_view.hpp>
#include <cube/solver/cube.hpp>
#include <cube/teach/teach.hpp>
#include <cube/vision/direct_scan.hpp>

#include <QCoreApplication>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QString>
#include <QStringList>
#include <QTemporaryDir>
#include <QVariantList>
#include <QVariantMap>

#include <algorithm>
#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <vector>

using cube::app::CheckFinding;
using cube::app::DirectScan;
using cube::app::examine;
using cube::app::LearnController;
using cube::app::LearnerStore;
using cube::app::LessonCamera;
using cube::app::LessonCheck;
using cube::nxn::NCube;
using cube::solver::Face;
using cube::solver::kAllFaces;
using cube::solver::Move;
using cube::teach::LessonId;
using cube::teach::Report;
using namespace std::chrono_literals;

namespace {

[[nodiscard]] NCube solved(int size) {
    const auto cube = NCube::solved(size);
    REQUIRE(cube.has_value());
    return *cube;
}

[[nodiscard]] NCube turned(NCube cube, Face face, std::uint8_t turns = 1) {
    cube.apply(Move{.face = face, .turns = turns});
    return cube;
}

// The last lesson's common slip: two Twists (right down, bottom left, right up,
// bottom right), then the whole cube turned round, so that another side is on
// the right, and two more.
[[nodiscard]] NCube turned_round_in_the_twist() {
    NCube cube = solved(3);
    for (const Face right : {Face::R, Face::B}) {
        for (int twist = 0; twist < 2; ++twist) {
            cube = turned(turned(turned(turned(cube, right, 3), Face::D, 3), right), Face::D);
        }
    }
    return cube;
}

// The same cube held another way: the whole of it turned.
[[nodiscard]] NCube held_otherwise(NCube cube, std::size_t rotation) {
    cube.apply(cube.geometry().rotation_permutation(rotation));
    return cube;
}

// Whether the six sides of a 3x3, held up flat, make only the one cube, so that
// its scan finishes without being shown more.
[[nodiscard]] bool scans_by_itself(const NCube& cube) {
    const auto three = cube.to_cube3_as_held();
    return three.has_value() && cube::test::sides_make_one_cube(*three);
}

// A cube that `lesson` is nearly done on, which a scan can read from its six
// sides alone.
[[nodiscard]] NCube nearly(LessonId lesson) {
    for (std::uint32_t seed = 1; seed < 200; ++seed) {
        const auto drill = cube::teach::make_drill(lesson, seed);
        REQUIRE(drill.has_value());
        if (scans_by_itself(drill->start)) {
            return drill->start;
        }
    }
    FAIL("no drill that six sides settle");
    return solved(3);
}

// A cube nowhere near any lesson.
[[nodiscard]] NCube mixed_up() {
    return NCube::from_cube3(cube::test::scramble(77));
}

// LessonCheck with what it watches, wired as AppControllers wires it: a
// finished scan is the lesson's while a lesson has the camera.
struct Bench {
    QTemporaryDir dir;
    LearnerStore learners{{.kind = cube::platform::platform_info::DeviceKind::family,
                           .file = dir.filePath(QStringLiteral("learners.txt"))}};
    LearnController learn{learners};
    DirectScan scan;
    LessonCamera camera{scan};
    SolveController solve;
    cube::app::HeldCube held{scan, solve};
    LessonCheck check{{learn, camera, scan, solve, held}};

    Bench() {
        QObject::connect(&scan, &DirectScan::scanCompleted, &camera, [this]() {
            if (camera.use() != LessonCamera::Off) {
                camera.takeScan();
            }
        });
    }

    // As the panel does: look, then the camera - which here is only whose it is.
    void look(LessonId lesson) {
        check.look(static_cast<int>(lesson));
        camera.setUse(LessonCamera::Scan);
        scan.setSize(cube::teach::cube_size(cube::teach::course_of(lesson)));
        scan.restart();
    }

    // The first `sides` sides of `cube`, each held long enough to count.
    void show(const NCube& cube, int sides = 6, const cube::test::Drawing& drawing = {}) {
        constexpr int kFrames = static_cast<int>(cube::vision::SideScan::kMinReads) + 4;
        const cube::test::Pose pose{.pitch = 180.0F / static_cast<float>(cube.size())};
        for (int i = 0; i < sides; ++i) {
            const auto stickers =
                cube::nxn::outside_view(cube, kAllFaces.at(static_cast<std::size_t>(i)));
            const cv::Mat frame = cube::test::draw_side(stickers, pose, drawing);
            for (int f = 0; f < kFrames; ++f) {
                scan.processFrame(frame);
            }
            scan.processFrame(cube::test::room({640, 360}));
        }
    }

    // Runs the event loop until the check has an answer.
    [[nodiscard]] bool answered(int timeout_ms = 20'000) {
        QElapsedTimer waited;
        waited.start();
        while (check.answer() == LessonCheck::Looking && waited.elapsed() < timeout_ms) {
            QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
        }
        return check.answer() != LessonCheck::Looking;
    }

    void pump(int ms) {
        QElapsedTimer waited;
        waited.start();
        while (waited.elapsed() < ms) {
            QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
        }
    }

    [[nodiscard]] bool ticked(LessonId lesson) {
        return (learners.currentLearner().ticked & (1U << static_cast<unsigned>(lesson))) != 0U;
    }
};

// How many stickers of a picture are lit.
[[nodiscard]] int lit_in(const QVariantMap& picture) {
    int lit = 0;
    for (const QVariant& side : picture.value(QStringLiteral("light")).toMap()) {
        for (const QVariant& level : side.toList()) {
            lit += level.toInt() == 2 ? 1 : 0;
        }
    }
    return lit;
}

}  // namespace

TEST_CASE("a finding says whether a lesson is done, nearly, or undone further back",
          "[learn][check]") {
    const std::array<NCube, 1> done = {solved(3)};
    const auto at_the_end = examine(done, LessonId::TwistCorners3);
    REQUIRE(at_the_end.has_value());
    CHECK(at_the_end->verdict == Report::Verdict::Done);
    CHECK(at_the_end->pieces_left == 0);
    REQUIRE(at_the_end->held.has_value());
    CHECK(*at_the_end->held == solved(3));
    CHECK(at_the_end->lit == cube::teach::goal(LessonId::TwistCorners3).facelets);

    const std::array<NCube, 1> short_of_corners = {nearly(LessonId::WhiteCorners)};
    const auto part_way = examine(short_of_corners, LessonId::WhiteCorners);
    REQUIRE(part_way.has_value());
    CHECK(part_way->verdict == Report::Verdict::Nearly);
    CHECK(part_way->short_of == LessonId::WhiteCorners);
    CHECK(part_way->pieces_left >= 1);
    CHECK(part_way->lit.size() == 3);  // a corner

    // One turn of the right side of a solved cube takes a white edge out.
    const std::array<NCube, 1> knocked = {turned(solved(3), Face::R)};
    const auto broke = examine(knocked, LessonId::TwistCorners3);
    REQUIRE(broke.has_value());
    CHECK(broke->verdict == Report::Verdict::EarlierBroken);
    CHECK(broke->short_of == LessonId::WhiteCross);
    CHECK(broke->pieces_left == 1);
}

TEST_CASE("turning the whole cube in the last lesson is found, with no count of corners",
          "[learn][check]") {
    const std::array<NCube, 1> slipped = {turned_round_in_the_twist()};
    const auto found = examine(slipped, LessonId::TwistCorners3);
    REQUIRE(found.has_value());
    CHECK(found->verdict == Report::Verdict::Nearly);
    CHECK(found->turned_whole_cube);
    CHECK(found->pieces_left == 0);
    CHECK_FALSE(found->spin_only);

    // A cube the learner twisted without turning it round is not taken for it.
    const std::array<NCube, 1> part_way = {nearly(LessonId::TwistCorners3)};
    const auto usual = examine(part_way, LessonId::TwistCorners3);
    REQUIRE(usual.has_value());
    CHECK_FALSE(usual->turned_whole_cube);
}

TEST_CASE("the stickers a finding lights are the engine's piece, on the cube as it is held",
          "[learn][check]") {
    const auto drill = cube::teach::make_drill(LessonId::MiddleLayer, 5);
    REQUIRE(drill.has_value());
    // Held every way up, it is the same piece of the same cube.
    for (std::size_t rotation = 0; rotation < 24; ++rotation) {
        CAPTURE(rotation);
        const NCube two = held_otherwise(
            cube::teach::make_drill(LessonId::WhiteSide2, 5).value().start, rotation);
        const auto report = cube::teach::check(two, LessonId::WhiteSide2);
        REQUIRE(report.has_value());
        const std::array<NCube, 1> one = {two};
        const auto found = examine(one, LessonId::WhiteSide2);
        REQUIRE(found.has_value());
        REQUIRE(found->held.has_value());
        std::vector<cube::solver::Color> expected;
        std::vector<cube::solver::Color> lit;
        for (const std::size_t facelet : report->facelets) {
            expected.push_back(two.facelet(facelet));
        }
        for (const std::size_t facelet : found->lit) {
            lit.push_back(found->held->facelet(facelet));
        }
        std::ranges::sort(expected);
        std::ranges::sort(lit);
        CHECK(lit == expected);
    }
}

TEST_CASE("several cubes make a finding only when they get the same verdict", "[learn][check]") {
    CHECK_FALSE(examine({}, LessonId::WhiteSide2).has_value());

    // A cube turned round is the same cube: everything about it is still known.
    const NCube drill = cube::teach::make_drill(LessonId::PlaceCorners2, 3).value().start;
    const std::vector<NCube> same = {drill, held_otherwise(drill, 1), held_otherwise(drill, 9)};
    const auto one_cube = examine(same, LessonId::PlaceCorners2);
    REQUIRE(one_cube.has_value());
    CHECK(one_cube->verdict == Report::Verdict::Nearly);
    CHECK(one_cube->held.has_value());
    CHECK(one_cube->seen == drill);

    // Different cubes with one verdict: the verdict stands, with no cube to show.
    const std::vector<NCube> two_cubes = {
        drill, cube::teach::make_drill(LessonId::PlaceCorners2, 4).value().start};
    REQUIRE(two_cubes.at(0) != two_cubes.at(1));
    const auto either = examine(two_cubes, LessonId::PlaceCorners2);
    REQUIRE(either.has_value());
    CHECK(either->verdict == Report::Verdict::Nearly);

    // A solved cube and one that is not: no saying.
    const std::vector<NCube> mixed = {solved(2), drill};
    CHECK_FALSE(examine(mixed, LessonId::TwistCorners2).has_value());

    // A cube of the wrong size cannot be checked at all.
    const std::array<NCube, 1> wrong = {solved(3)};
    CHECK_FALSE(examine(wrong, LessonId::WhiteSide2).has_value());
}

TEST_CASE("a finished lesson is Done: ticked, and the cube is the lessons'", "[learn][check]") {
    Bench bench;
    bench.look(LessonId::TwistCorners3);
    CHECK(bench.check.answer() == LessonCheck::Looking);
    bench.show(solved(3));
    REQUIRE(bench.answered());
    CHECK(bench.check.answer() == LessonCheck::Done);
    CHECK(bench.ticked(LessonId::TwistCorners3));
    CHECK(bench.camera.cube() == solved(3));
    const QVariantMap picture = bench.check.picture();
    CHECK_FALSE(picture.value(QStringLiteral("goal")).toBool());
    CHECK(lit_in(picture) == 54);
}

TEST_CASE("a lesson nearly done says what is left and lights that piece", "[learn][check]") {
    Bench bench;
    bench.look(LessonId::WhiteCorners);
    bench.show(nearly(LessonId::WhiteCorners));
    REQUIRE(bench.answered());
    CHECK(bench.check.answer() == LessonCheck::Nearly);
    CHECK(bench.check.shortOf() == LearnController::WhiteCorners);
    CHECK(bench.check.piecesLeft() >= 1);
    CHECK_FALSE(bench.ticked(LessonId::WhiteCorners));
    const QVariantMap picture = bench.check.picture();
    CHECK(lit_in(picture) == 3);
    CHECK(picture.value(QStringLiteral("marked")).toBool());
    const QStringList piece = picture.value(QStringLiteral("piece")).toStringList();
    REQUIRE(piece.size() == 3);
    CHECK(piece.first() == QStringLiteral("White"));
    CHECK(picture.value(QStringLiteral("front")).toString().size() > 0);
}

TEST_CASE("something that came loose is named, and a cube not far enough along is told so",
          "[learn][check]") {
    Bench bench;
    bench.look(LessonId::TwistCorners3);
    bench.show(turned(solved(3), Face::R));
    // Six sides of a cube one turn from solved can fit two ways; shown or not, they agree.
    REQUIRE(bench.answered());
    CHECK(bench.check.answer() == LessonCheck::EarlierBroke);
    CHECK(bench.check.shortOf() == LearnController::WhiteCross);
    CHECK(bench.check.cameLoose());

    bench.look(LessonId::MiddleLayer);
    CHECK(bench.check.answer() == LessonCheck::Looking);
    bench.show(mixed_up());
    REQUIRE(bench.answered());
    CHECK(bench.check.answer() == LessonCheck::EarlierBroke);
    CHECK_FALSE(bench.check.cameLoose());
    CHECK(bench.check.piecesLeft() > 2);
}

TEST_CASE("a solved 2x2 is Done", "[learn][check]") {
    Bench bench;
    bench.look(LessonId::TwistCorners2);
    bench.show(solved(2));
    // Its sides fit mirror images too, which the scan leaves out.
    CHECK(bench.scan.complete());
    REQUIRE(bench.answered());
    CHECK(bench.check.answer() == LessonCheck::Done);
    CHECK(bench.ticked(LessonId::TwistCorners2));
    REQUIRE(bench.camera.hasCube());
}

TEST_CASE("a 2x2 whose sides fit two cubes that are both done is Done", "[learn][check]") {
    const NCube either = cube::test::two_by_two_done_two_ways();
    Bench bench;
    // A cube from an earlier check, which this one replaces.
    bench.camera.keepCube(cube::teach::make_drill(LessonId::WhiteSide2, 1).value().start);

    bench.look(LessonId::WhiteSide2);
    bench.show(either);
    CHECK_FALSE(bench.scan.complete());
    CHECK(bench.scan.ambiguous());
    REQUIRE(bench.answered());
    CHECK(bench.check.answer() == LessonCheck::Done);
    CHECK(bench.ticked(LessonId::WhiteSide2));
    // Which of the two it is stays unknown, so the lessons are given neither.
    CHECK_FALSE(bench.camera.hasCube());
}

TEST_CASE("a 2x2 whose colours look alike is not judged, and is asked for again",
          "[learn][check]") {
    Bench bench;
    bench.check.setPatience({.for_first_side = 20s, .for_next_side = 600ms});
    bench.look(LessonId::TwistCorners2);
    // Solved, but its orange as dark as its red: it could be a cube with the two the
    // other way round.
    bench.show(solved(2), 6, cube::test::dark_orange_drawing());
    CHECK(bench.scan.ambiguous());
    REQUIRE(bench.answered());
    CHECK(bench.check.answer() == LessonCheck::Unseen);
    CHECK(bench.check.why() == LessonCheck::ColoursAlike);
    CHECK_FALSE(bench.ticked(LessonId::TwistCorners2));
    CHECK_FALSE(bench.camera.hasCube());

    // Shown again in a better light, it is read.
    bench.look(LessonId::TwistCorners2);
    bench.show(solved(2));
    REQUIRE(bench.answered());
    CHECK(bench.check.answer() == LessonCheck::Done);
    CHECK(bench.ticked(LessonId::TwistCorners2));
}

TEST_CASE("a check that gets nowhere says it could not see, and why", "[learn][check]") {
    Bench bench;
    bench.check.setPatience({.for_first_side = 60ms, .for_next_side = 60ms});

    bench.look(LessonId::Daisy);
    REQUIRE(bench.answered());
    CHECK(bench.check.answer() == LessonCheck::Unseen);
    CHECK(bench.check.why() == LessonCheck::NothingSeen);

    bench.look(LessonId::Daisy);
    bench.show(mixed_up(), 3);
    REQUIRE(bench.answered());
    CHECK(bench.check.answer() == LessonCheck::Unseen);
    CHECK(bench.check.why() == LessonCheck::NotAllSides);
    // There is no cube of the learner's to show.
    CHECK(bench.check.picture().value(QStringLiteral("goal")).toBool());
    CHECK_FALSE(bench.ticked(LessonId::Daisy));
}

TEST_CASE("a check away from its camera waits for it", "[learn][check]") {
    Bench bench;
    bench.check.setPatience({.for_first_side = 60ms, .for_next_side = 60ms});
    bench.look(LessonId::Daisy);
    // Gone to Settings: the camera is off.
    bench.camera.setUse(LessonCamera::Off);
    bench.pump(200);
    CHECK(bench.check.answer() == LessonCheck::Looking);

    bench.check.notAllowed();
    CHECK(bench.check.answer() == LessonCheck::Unseen);
    CHECK(bench.check.why() == LessonCheck::NotAllowed);
}

TEST_CASE("a scan that is not the check's changes nothing", "[learn][check]") {
    Bench bench;
    // No check is on: another part of the lesson reads the cube.
    bench.camera.setUse(LessonCamera::Scan);
    bench.show(solved(3));
    bench.pump(400);
    CHECK(bench.check.answer() == LessonCheck::None);
    CHECK_FALSE(bench.ticked(LessonId::TwistCorners3));
}

TEST_CASE("a check that is over has no answer, and gives none later", "[learn][check]") {
    Bench bench;
    bench.check.setPatience({.for_first_side = 60ms, .for_next_side = 60ms});
    bench.look(LessonId::Daisy);
    bench.check.forget();
    CHECK(bench.check.answer() == LessonCheck::None);
    // Neither what the camera sees afterwards nor the time it waited counts.
    bench.show(solved(3));
    bench.pump(300);
    CHECK(bench.check.answer() == LessonCheck::None);
    CHECK_FALSE(bench.ticked(LessonId::Daisy));
    // A number that is no lesson starts nothing.
    bench.check.look(99);
    CHECK(bench.check.answer() == LessonCheck::None);
}
