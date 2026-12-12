// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// How the app is wired for teaching mode, with the app's own controllers: the
// singletons the Learn screens know, the ways between those screens, and above
// all that nothing a lesson does reaches the person's own solve or its history.
#include <catch2/catch_test_macros.hpp>

#include "drawn_cube.hpp"
#include "qml_test_app.hpp"

#include "learn/common/lesson_camera.hpp"
#include "learn/path/learn_controller.hpp"
#include "solve_controller.hpp"

#include <cube/nxn/cube.hpp>
#include <cube/solver/cube.hpp>
#include <cube/solver/solver.hpp>
#include <cube/vision/direct_scan.hpp>

#include <QCoreApplication>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QMetaObject>
#include <QObject>
#include <QQmlComponent>
#include <QString>
#include <QVariant>
#include <QVariantList>

#include <memory>

using cube::app::LearnController;
using cube::app::LessonCamera;
using cube::solver::Cube;

namespace {

[[nodiscard]] QObject* singleton(const char* name) {
    return cube::test::qml_engine().singletonInstance<QObject*>("Cubeulator", name);
}

[[nodiscard]] QObject& app_state() {
    QObject* state = singleton("AppState");
    REQUIRE(state != nullptr);
    return *state;
}

[[nodiscard]] QString screen() {
    return app_state().property("screen").toString();
}

[[nodiscard]] QString panel() {
    return app_state().property("lessonPanel").toString();
}

void call(const char* function) {
    INFO(function);
    REQUIRE(QMetaObject::invokeMethod(&app_state(), function));
}

void call(const char* function, const QVariant& argument) {
    INFO(function);
    REQUIRE(QMetaObject::invokeMethod(&app_state(), function, Q_ARG(QVariant, argument)));
}

[[nodiscard]] Cube scramble(unsigned seed) {
    return cube::solver::random_scramble(seed, cube::solver::MoveCount{10});
}

void solve_and_wait(SolveController& solve, const Cube& cube) {
    solve.solveCube(cube);
    QElapsedTimer waited;
    waited.start();
    while (solve.isSolving() && waited.elapsed() < 60'000) {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
    }
    REQUIRE_FALSE(solve.isSolving());
}

// The scanner shown the six sides of `cube`, drawn, each held long enough to
// count, as a person turns a cube in front of the camera.
void show_to_scanner(cube::app::DirectScan& scanner, const Cube& cube) {
    constexpr int kFrames = static_cast<int>(cube::vision::SideScan::kMinReads) + 4;
    for (const cube::solver::Face face : cube::solver::kAllFaces) {
        const cv::Mat side =
            cube::test::draw_side(cube::test::outside_view(cube, face), cube::test::Pose{});
        for (int i = 0; i < kFrames; ++i) {
            scanner.processFrame(side);
        }
        scanner.processFrame(cube::test::room({640, 360}));
    }
}

}  // namespace

TEST_CASE("QML knows teaching mode's controllers, and the lessons' solve and hold are their own",
          "[learn][wiring]") {
    auto& app = cube::test::app_controllers();
    CHECK(singleton("Learn") == &app.learn);
    CHECK(singleton("LearnerStore") == &app.learners);
    CHECK(singleton("ReadAloud") == &app.readAloud);
    CHECK(singleton("LessonCamera") == &app.lessonCamera);
    CHECK(singleton("LessonSolve") == &app.lessonSolve);
    CHECK(singleton("LessonHeld") == &app.lessonHeld);
    CHECK(singleton("LessonCheck") == &app.lessonCheck);
    CHECK(singleton("LessonHelp") == &app.lessonHelp);
    CHECK(singleton("LessonDrill") == &app.lessonDrill);
    // The solve screen's are still its own.
    CHECK(singleton("SolveController") == &app.solve);
    CHECK(singleton("HeldCube") == &app.held);
}

TEST_CASE("every part of teaching mode loads", "[learn][wiring]") {
    for (const char* type :
         {"LearnersScreen", "LearnScreen", "LessonScreen", "CheckPanel", "HelpPanel", "DrillPanel",
          "ComeBackPanel", "TurnableCube", "LessonArt", "LearnerPicture", "SpeakButton",
          "LearnMenu", "LessonCameraView"}) {
        INFO(type);
        QQmlComponent component(&cube::test::qml_engine());
        component.loadFromModule("Cubeulator", type);
        const std::unique_ptr<QObject> made(component.create());
        INFO(component.errorString().toStdString());
        CHECK(made != nullptr);
    }
}

TEST_CASE("a solve in a lesson changes neither the person's solve nor their history",
          "[learn][wiring]") {
    auto& app = cube::test::app_controllers();
    app.history.setKeep(true);
    app.history.clear();

    // The person's own cube: solved, one turn made, and so in the history.
    solve_and_wait(app.solve, scramble(11));
    app.solve.nextMove();
    const Cube own = app.solve.currentCube();
    const int turn = app.solve.moveIndex();
    const QVariantList kept = app.history.entries();
    REQUIRE(kept.size() == 1);

    solve_and_wait(app.lessonSolve, scramble(12));
    app.lessonSolve.nextMove();
    app.lessonSolve.nextMove();

    CHECK(app.solve.currentCube() == own);
    CHECK(app.solve.moveIndex() == turn);
    CHECK(app.history.entries() == kept);
    app.history.clear();
}

TEST_CASE("a scan a lesson asked for stays with the lesson; any other goes to the solver",
          "[learn][wiring]") {
    auto& app = cube::test::app_controllers();
    solve_and_wait(app.solve, scramble(21));
    const Cube lessons_cube = scramble(22);

    // No camera is opened: whose it is, and the frames, are all it takes.
    app.directScan.setSize(3);
    app.directScan.restart();
    app.lessonCamera.setUse(LessonCamera::Scan);
    show_to_scanner(app.directScan, lessons_cube);

    REQUIRE(app.directScan.complete());
    REQUIRE(app.lessonCamera.hasCube());
    CHECK(*app.lessonCamera.cube() == cube::nxn::NCube::from_cube3(lessons_cube));
    CHECK_FALSE(app.solve.isSolving());
    CHECK(app.solve.scannedCube() == scramble(21));

    // Leaving Learn forgets it, in the lesson and in the scanner.
    app.lessonCamera.forget();
    CHECK(app.lessonCamera.use() == LessonCamera::Off);
    CHECK_FALSE(app.lessonCamera.hasCube());
    CHECK_FALSE(app.directScan.complete());

    // With no lesson holding the camera, the same scan is the solve screen's.
    show_to_scanner(app.directScan, lessons_cube);
    REQUIRE(app.directScan.complete());
    CHECK(app.solve.scannedCube() == lessons_cube);
    CHECK_FALSE(app.lessonCamera.hasCube());

    solve_and_wait(app.solve, lessons_cube);
    app.directScan.restart();
    app.directScan.useAutoSize();
}

TEST_CASE("only the hold whose screen has the camera follows what it sees", "[learn][wiring]") {
    auto& app = cube::test::app_controllers();
    CHECK(app.held.active());
    CHECK_FALSE(app.lessonHeld.active());

    app.lessonCamera.setUse(LessonCamera::Scan);
    CHECK_FALSE(app.held.active());
    CHECK_FALSE(app.lessonHeld.active());

    app.lessonCamera.setUse(LessonCamera::Watch);
    CHECK_FALSE(app.held.active());
    CHECK(app.lessonHeld.active());

    app.lessonCamera.forget();
    CHECK(app.held.active());
    CHECK_FALSE(app.lessonHeld.active());
}

TEST_CASE("Learn opens on the path, a lesson on its own screen, and back leads out",
          "[learn][wiring]") {
    REQUIRE(app_state().setProperty("screen", QStringLiteral("launch")));

    call("openLearn");
    CHECK(screen() == QStringLiteral("learn"));

    call("openLesson", LearnController::Daisy);
    CHECK(screen() == QStringLiteral("lesson"));
    CHECK(cube::test::app_controllers().learn.lesson() == LearnController::Daisy);

    // A panel stays up over a visit to Settings.
    call("openLessonPanel", QStringLiteral("check"));
    call("openSettings");
    call("closeSettings");
    CHECK(screen() == QStringLiteral("lesson"));
    CHECK(panel() == QStringLiteral("check"));

    call("closeLesson");
    CHECK(screen() == QStringLiteral("learn"));
    CHECK(panel().isEmpty());

    // A number that is no lesson opens nothing.
    call("openLesson", 99);
    CHECK(screen() == QStringLiteral("learn"));

    call("closeLearn");
    CHECK(screen() == QStringLiteral("launch"));
}
