// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The camera on a lesson, in the real app with the scripted camera: it reads the
// learner's cube, the solve the person was in the middle of is as they left it,
// and leaving lets go of the camera.

#include "app.hpp"
#include "fake_camera.hpp"
#include "scan_script.hpp"

#include "app_runtime.hpp"
#include "learn/common/lesson_camera.hpp"
#include "learn/path/learn_controller.hpp"

#include <catch2/catch_test_macros.hpp>

#include <cube/nxn/cube.hpp>

#include <QMetaObject>
#include <QString>
#include <QVariant>

using cube::app::LearnController;
using cube::app::LessonCamera;
using cube::systest::App;

TEST_CASE("a lesson's camera reads the learner's cube and leaves the person's solve alone",
          "[system][learn]") {
    App& app = App::fresh();
    auto& controllers = app.runtime().controllers();
    auto& scan = app.runtime().directScan();
    auto& solve = app.runtime().solve();
    const auto call = [&app](const char* function, const QVariant& argument) {
        INFO(function);
        REQUIRE(QMetaObject::invokeMethod(&app.app_state(), function, Q_ARG(QVariant, argument)));
    };

    // A solve of the person's own, one turn in.
    solve.solveCube(cube::systest::scramble(61));
    REQUIRE(app.wait_for([&]() { return !solve.isSolving(); }, 180'000));
    solve.nextMove();
    const cube::solver::Cube own = solve.currentCube();
    const int kept = app.runtime().history().count();

    app.click("launch.learn");
    REQUIRE(app.wait_for([&]() { return app.screen() == "learn"; }));
    call("openLesson", static_cast<int>(LearnController::Daisy));
    REQUIRE(app.wait_for([&]() { return app.screen() == "lesson"; }));

    call("useLessonCamera", QStringLiteral("scan"));
    REQUIRE(app.wait_for([&]() { return scan.running(); }, 60'000));
    const cube::solver::Cube theirs = cube::systest::scramble(62);
    cube::systest::show_cube(theirs);
    REQUIRE(app.wait_for([&]() { return controllers.lessonCamera.hasCube(); }, 60'000));
    CHECK(*controllers.lessonCamera.cube() == cube::nxn::NCube::from_cube3(theirs));

    // Past the beat after which a scan to be solved moves to the solve screen.
    app.pump(1800);
    CHECK(app.screen() == "lesson");
    CHECK_FALSE(solve.isSolving());
    CHECK(solve.currentCube() == own);
    CHECK(app.runtime().history().count() == kept);

    call("useLessonCamera", QStringLiteral("watch"));
    REQUIRE(app.wait_for([&]() { return scan.watching(); }));
    CHECK(controllers.lessonCamera.use() == LessonCamera::Watch);
    CHECK(controllers.lessonHeld.active());
    CHECK_FALSE(app.runtime().held().active());

    // Leaving the lesson lets go of the camera and keeps the cube...
    app.click("lesson.back");
    REQUIRE(app.wait_for([&]() { return !scan.running() && !scan.starting(); }));
    CHECK(app.screen() == "learn");
    CHECK(controllers.lessonCamera.hasCube());
    REQUIRE(app.wait_for([&]() { return !cube::systest::FakeCamera::instance().capturing(); }));

    // ...and leaving Learn forgets it.
    app.click("learn.back");
    REQUIRE(app.wait_for([&]() { return app.screen() == "launch"; }));
    CHECK_FALSE(controllers.lessonCamera.hasCube());
    CHECK_FALSE(scan.complete());
    CHECK(app.runtime().held().active());
}
