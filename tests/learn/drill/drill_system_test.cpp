// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// Practise this, and coming back, in the real app, with every control pressed in
// both layouts (drill_reach.cpp is what the reach gate wants seen). Pictures of
// each state are written to the run's screenshot folder.

#include "app.hpp"
#include "diagnostics.hpp"
#include "fake_camera.hpp"
#include "scan_script.hpp"

#include "app_runtime.hpp"
#include "learn/common/lesson_camera.hpp"
#include "learn/drill/lesson_drill.hpp"
#include "learn/help/lesson_help.hpp"
#include "learn/path/learn_controller.hpp"

#include <cube/error.hpp>
#include <cube/teach/teach.hpp>

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include <QMetaObject>
#include <QQuickItem>
#include <QString>
#include <QVariant>

namespace {

using cube::app::LearnController;
using cube::app::LessonDrill;
using cube::systest::App;
using cube::systest::Layout;

[[nodiscard]] LessonDrill& drill(App& app) {
    return app.runtime().controllers().lessonDrill;
}

[[nodiscard]] QString panel(App& app) {
    return app.app_state().property("lessonPanel").toString();
}

// A lesson on show, with turns that happen at once.
App& at_lesson(Layout layout, LearnController::Lesson lesson) {
    App& app = App::fresh(App::Start::elsewhere);
    app.resize(layout == Layout::wide ? cube::systest::kDesktop : cube::systest::kPhone);
    app.settings_state().setProperty("motion", "reduced");
    // The app is one for the whole run: no cube read by the case before.
    app.runtime().controllers().lessonCamera.forget();
    app.go("learn");
    app.pump(120);
    REQUIRE(QMetaObject::invokeMethod(&app.app_state(), "openLesson",
                                      Q_ARG(QVariant, QVariant(static_cast<int>(lesson)))));
    REQUIRE(app.wait_for([&]() { return app.screen() == "lesson"; }));
    app.pump(150);
    static_cast<void>(cube::systest::take_qml_warnings());
    drill(app).setDrillSeed(5);
    return app;
}

// What Check my cube and Help do when a cube is not far enough along.
void open_come_back(App& app) {
    REQUIRE(QMetaObject::invokeMethod(&app.app_state(), "openLessonPanel",
                                      Q_ARG(QVariant, QVariant(QStringLiteral("comeBack")))));
}

void wait_for_stage(App& app, LessonDrill::Stage stage, int timeout_ms = 20'000) {
    INFO("waiting for the drill's stage " << static_cast<int>(stage) << ", it is at "
                                          << static_cast<int>(drill(app).stage()));
    REQUIRE(app.wait_for([&]() { return drill(app).stage() == stage; }, timeout_ms));
    // Long enough for the view to be made and for the reach gate to see it.
    app.pump(200);
}

[[nodiscard]] QString text_of(App& app, const char* name) {
    QQuickItem* item = app.find(name);
    INFO("no visible item named " << name);
    REQUIRE(item != nullptr);
    return item->property("text").toString();
}

void picture(App& app, Layout layout, const char* name) {
    app.park_pointer();
    app.settle();
    app.pump(300);
    app.shot(
        QStringLiteral("p10-%1-%2")
            .arg(QString::fromLatin1(cube::systest::to_string(layout)), QString::fromLatin1(name)));
}

// A press of Next (or Do it for me), and the turn landed.
void press_next(App& app) {
    app.click("drill.next");
    app.pump(60);
}

// Next until the turns are all made.
void press_next_to_the_end(App& app) {
    for (int i = 0; i < 300 && drill(app).stage() == LessonDrill::Turns; ++i) {
        press_next(app);
    }
    REQUIRE(drill(app).stage() != LessonDrill::Turns);
    app.pump(200);
}

// The same without the presses, for the long walks, one turn pressed first.
void finish_turns(App& app) {
    press_next(app);
    for (int i = 0; i < 2000 && drill(app).stage() == LessonDrill::Turns; ++i) {
        drill(app).next();
    }
    REQUIRE(drill(app).stage() != LessonDrill::Turns);
    app.pump(200);
}

void expect_no_qml_warnings() {
    const auto warnings = cube::systest::take_qml_warnings();
    for (const auto& warning : warnings) {
        UNSCOPED_INFO(warning.where.toStdString() << ": " << warning.message.toStdString());
    }
    CHECK(warnings.empty());
}

}  // namespace

TEST_CASE("Practise this on the cube on screen: try it, be shown, and again",
          "[system][learn][drill]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_lesson(layout, LearnController::WhiteCorners);
        app.click("lesson.drill");
        wait_for_stage(app, LessonDrill::Choose);
        CHECK(text_of(app, "drill.which") == qtTrId("learn.drill.title"));
        picture(app, layout, "drill-1-choose");

        app.click("drill.screen");
        wait_for_stage(app, LessonDrill::Try);
        CHECK(text_of(app, "drill.which") == qtTrId("learn.drill.cube.screen"));
        CHECK(text_of(app, "drill.goal") == qtTrId("learn.drill.goal.corner"));
        picture(app, layout, "drill-2-try-on-screen");

        // The cube's own turn buttons turn it, and Undo takes the turn back.
        app.click("learn.cube.buttons");
        REQUIRE(app.wait_for([&]() { return app.find("learn.cube.turn.R1") != nullptr; }));
        app.pump(100);
        app.click("learn.cube.turn.R1");
        REQUIRE(app.wait_for([&]() { return drill(app).canGoBack(); }));
        if (app.find("learn.cube.buttons.close") != nullptr) {
            app.click("learn.cube.buttons.close");
        } else {
            app.click("learn.cube.buttons");
        }
        app.pump(150);
        app.click("drill.undo");
        REQUIRE(app.wait_for([&]() { return !drill(app).canGoBack(); }));
        // And so do the keys.
        app.key(Qt::Key_U);
        REQUIRE(app.wait_for([&]() { return drill(app).canGoBack(); }));
        app.key(Qt::Key_Left);
        REQUIRE(app.wait_for([&]() { return !drill(app).canGoBack(); }));

        const auto first = drill(app).shownCube();
        app.click("drill.another");
        app.pump(150);
        CHECK(drill(app).shownCube() != first);

        app.click("drill.showHow");
        wait_for_stage(app, LessonDrill::Turns);
        CHECK(text_of(app, "drill.where") == qtTrId("learn.drill.onScreen"));
        CHECK(app.find("drill.problem") == nullptr);
        picture(app, layout, "drill-3-show-me");
        // The cube is asked for the turn the words name, arrow and all.
        CHECK(app.find("drill.cube")->property("asked").toString() == drill(app).turn());
        CHECK(app.find("learn.cube.arrow") != nullptr);

        // A turn that was not asked for is said, and Do it for me turns it back.
        const QString asked = drill(app).turn();
        app.key(asked.startsWith(QStringLiteral("L")) ? Qt::Key_R : Qt::Key_L);
        REQUIRE(app.wait_for([&]() { return drill(app).offTrack(); }));
        app.pump(150);
        CHECK(app.find("drill.problem") != nullptr);
        picture(app, layout, "drill-4-different-turn");
        press_next(app);
        REQUIRE(app.wait_for([&]() { return !drill(app).offTrack(); }));
        CHECK(drill(app).turn() == asked);
        CHECK(app.find("drill.problem") == nullptr);

        // One turn on, and back.
        if (drill(app).turnCount() > 1) {
            press_next(app);
            REQUIRE(app.wait_for([&]() { return drill(app).turnNumber() == 2; }));
            app.click("drill.back");
            REQUIRE(app.wait_for([&]() { return drill(app).turnNumber() == 1; }));
        }
        press_next_to_the_end(app);

        wait_for_stage(app, LessonDrill::Solved);
        CHECK(text_of(app, "drill.heading") == qtTrId("learn.drill.solved.title"));
        picture(app, layout, "drill-5-you-did-it");
        app.click("drill.another");
        wait_for_stage(app, LessonDrill::Try);

        // Over to their own cube, and back again.
        app.click("drill.useOwn");
        wait_for_stage(app, LessonDrill::GetReady);
        app.click("drill.useScreen");
        wait_for_stage(app, LessonDrill::Try);
        CHECK(drill(app).onScreen());

        // Finishing from "You did it".
        app.click("drill.showHow");
        wait_for_stage(app, LessonDrill::Turns);
        finish_turns(app);
        wait_for_stage(app, LessonDrill::Solved);
        app.click("drill.finish");
        REQUIRE(app.wait_for([&]() { return panel(app).isEmpty(); }));
        app.pump(150);
        expect_no_qml_warnings();
    }
}

TEST_CASE("Practise this on their own cube: set it up, have a go, and again",
          "[system][learn][drill]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_lesson(layout, LearnController::MiddleLayer);
        app.click("lesson.drill");
        wait_for_stage(app, LessonDrill::Choose);
        app.click("drill.own");
        wait_for_stage(app, LessonDrill::GetReady);
        CHECK(text_of(app, "drill.which") == qtTrId("learn.drill.cube.yours"));
        picture(app, layout, "own-1-solved-first");

        app.click("drill.isSolved");
        wait_for_stage(app, LessonDrill::Turns);
        CHECK(drill(app).purpose() == LessonDrill::SetUp);
        CHECK(text_of(app, "drill.where") == qtTrId("learn.drill.onYours"));
        picture(app, layout, "own-2-set-up");
        press_next(app);
        app.click("drill.back");
        REQUIRE(app.wait_for([&]() { return drill(app).turnNumber() == 1; }));
        press_next_to_the_end(app);

        wait_for_stage(app, LessonDrill::Try);
        picture(app, layout, "own-3-your-turn");
        app.click("drill.showHow");
        wait_for_stage(app, LessonDrill::Turns);
        picture(app, layout, "own-4-show-me");
        press_next_to_the_end(app);
        wait_for_stage(app, LessonDrill::Solved);
        picture(app, layout, "own-5-you-did-it");

        // The app knows it is solved, so it just offers another.
        app.click("drill.another");
        wait_for_stage(app, LessonDrill::Turns);
        finish_turns(app);
        wait_for_stage(app, LessonDrill::Try);
        app.click("drill.didIt");
        wait_for_stage(app, LessonDrill::Solved);
        picture(app, layout, "own-6-is-it-solved");
        app.click("drill.isSolved");
        wait_for_stage(app, LessonDrill::Turns);
        finish_turns(app);
        wait_for_stage(app, LessonDrill::Try);
        app.click("drill.useScreen");
        wait_for_stage(app, LessonDrill::Try);
        CHECK(drill(app).onScreen());

        // A cube that is not solved: the camera reads it, and the turns follow.
        app.click("drill.useOwn");
        wait_for_stage(app, LessonDrill::GetReady);
        app.click("drill.helpSolve");
        wait_for_stage(app, LessonDrill::Scanning);
        auto& scan = app.runtime().directScan();
        REQUIRE(app.wait_for([&]() { return scan.running(); }, 60'000));
        picture(app, layout, "own-7-show-me-your-cube");
        cube::systest::show_cube(cube::systest::scramble(62));
        wait_for_stage(app, LessonDrill::Turns, 60'000);
        CHECK(drill(app).following());
        REQUIRE(app.wait_for([&]() { return scan.watching(); }));
        app.pump(300);
        CHECK(app.find("drill.camera") != nullptr);
        picture(app, layout, "own-8-camera-follows");
        press_next(app);
        app.click("drill.lookAgain");
        wait_for_stage(app, LessonDrill::Scanning);
        app.click("drill.useScreen");
        wait_for_stage(app, LessonDrill::Try);
        // The camera is not wanted for the cube on screen.
        REQUIRE(app.wait_for([&]() { return !scan.running() && !scan.starting(); }));

        // The same from "Is your cube solved again?".
        app.click("drill.useOwn");
        wait_for_stage(app, LessonDrill::GetReady);
        app.click("drill.isSolved");
        wait_for_stage(app, LessonDrill::Turns);
        finish_turns(app);
        wait_for_stage(app, LessonDrill::Try);
        app.click("drill.didIt");
        wait_for_stage(app, LessonDrill::Solved);
        app.click("drill.helpSolve");
        wait_for_stage(app, LessonDrill::Scanning);
        // Leaving lets go of the camera.
        app.click("drill.close");
        REQUIRE(app.wait_for([&]() { return panel(app).isEmpty(); }));
        REQUIRE(app.wait_for([&]() { return !scan.running() && !scan.starting(); }, 60'000));
        CHECK(drill(app).stage() == LessonDrill::Closed);
        expect_no_qml_warnings();
    }
}

TEST_CASE("a 2x2 on their own cube is held to look like the picture", "[system][learn][drill]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_lesson(layout, LearnController::PlaceCorners2);
        app.click("lesson.drill");
        wait_for_stage(app, LessonDrill::Choose);
        app.click("drill.own");
        wait_for_stage(app, LessonDrill::GetReady);
        // No centres to name the sides by.
        CHECK(text_of(app, "drill.hold") == qtTrId("learn.drill.holdPicture"));
        app.click("drill.isSolved");
        wait_for_stage(app, LessonDrill::Turns);
        picture(app, layout, "two-1-set-up");
        finish_turns(app);
        wait_for_stage(app, LessonDrill::Try);
        picture(app, layout, "two-2-your-turn");
        app.click("drill.close");
        REQUIRE(app.wait_for([&]() { return panel(app).isEmpty(); }));
        expect_no_qml_warnings();
    }
}

TEST_CASE("the Twist is practised on screen only, and Esc leaves it", "[system][learn][drill]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_lesson(layout, LearnController::TwistCorners2);
        app.click("lesson.drill");
        wait_for_stage(app, LessonDrill::Try);
        CHECK(drill(app).onScreen());
        CHECK(app.find("drill.useOwn") == nullptr);
        CHECK(app.find("drill.screenOnly") != nullptr);
        picture(app, layout, "twist-try");
        app.click("drill.showHow");
        wait_for_stage(app, LessonDrill::Turns);
        picture(app, layout, "twist-show-me");

        app.key(Qt::Key_Escape);
        REQUIRE(app.wait_for([&]() { return panel(app).isEmpty(); }));
        CHECK(app.screen() == "lesson");
        // The lesson is as it was: nothing ticked, nothing asked.
        CHECK(app.find("lesson.drill") != nullptr);
        expect_no_qml_warnings();
    }
}

TEST_CASE("coming back: Take me there reads the cube and walks it to the lesson",
          "[system][learn][drill]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_lesson(layout, LearnController::YellowCross);
        open_come_back(app);
        wait_for_stage(app, LessonDrill::Offer);
        picture(app, layout, "back-1-three-ways");

        app.click("comeBack.takeMeThere");
        wait_for_stage(app, LessonDrill::Scanning);
        auto& scan = app.runtime().directScan();
        REQUIRE(app.wait_for([&]() { return scan.running(); }, 60'000));
        picture(app, layout, "back-2-show-your-cube");
        cube::systest::show_cube(cube::systest::scramble(63));
        wait_for_stage(app, LessonDrill::Turns, 60'000);
        CHECK(drill(app).following());
        CHECK(text_of(app, "drill.which") == qtTrId("learn.drill.cube.yours"));
        picture(app, layout, "back-3-turns");
        finish_turns(app);

        wait_for_stage(app, LessonDrill::Ready);
        REQUIRE(app.wait_for([&]() { return !scan.running() && !scan.starting(); }, 60'000));
        picture(app, layout, "back-4-ready");
        app.click("comeBack.start");
        REQUIRE(app.wait_for([&]() { return panel(app).isEmpty(); }));
        app.pump(150);
        CHECK(app.find("lesson.check") != nullptr);
        expect_no_qml_warnings();
    }
}

TEST_CASE("coming back from Check my cube: the cube it read is walked from at once",
          "[system][learn][drill]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_lesson(layout, LearnController::MiddleLayer);
        app.click("lesson.check");
        auto& scan = app.runtime().directScan();
        REQUIRE(app.wait_for([&]() { return scan.running(); }, 60'000));
        cube::systest::show_cube(cube::systest::scramble(62));
        REQUIRE(app.wait_for([&]() { return app.find("check.getReady") != nullptr; }, 90'000));
        app.pump(200);

        app.click("check.getReady");
        wait_for_stage(app, LessonDrill::Offer);
        CHECK(panel(app) == "comeBack");
        // It says what the cube needs first, as Check did.
        REQUIRE(drill(app).needed() >= 0);
        picture(app, layout, "back-0-from-check");

        app.click("comeBack.takeMeThere");
        // No second scan. Check closed the camera, so Next does the counting.
        wait_for_stage(app, LessonDrill::Turns);
        CHECK_FALSE(drill(app).following());
        CHECK_FALSE(scan.running());
        press_next(app);
        CHECK(drill(app).turnNumber() == 2);
        app.click("drill.close");
        REQUIRE(app.wait_for([&]() { return panel(app).isEmpty(); }));
        expect_no_qml_warnings();
    }
}

TEST_CASE("coming back from Help: the camera stays on and follows", "[system][learn][drill]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_lesson(layout, LearnController::MiddleLayer);
        // Help as new, whatever a case before this one left it doing.
        auto& help = app.runtime().controllers().lessonHelp;
        help.panelGone(help.panelUp());
        app.click("lesson.help");
        REQUIRE(app.wait_for([&]() { return app.find("help.scan") != nullptr; }));
        app.pump(150);
        app.click("help.scan");
        auto& scan = app.runtime().directScan();
        REQUIRE(app.wait_for([&]() { return scan.running(); }, 60'000));
        cube::systest::show_cube(cube::systest::scramble(62));
        REQUIRE(app.wait_for([&]() { return app.find("help.getReady") != nullptr; }, 90'000));
        app.pump(200);
        picture(app, layout, "back-0-help-not-ready");

        app.click("help.getReady");
        wait_for_stage(app, LessonDrill::Offer);
        CHECK(panel(app) == "comeBack");
        REQUIRE(drill(app).needed() >= 0);

        app.click("comeBack.takeMeThere");
        wait_for_stage(app, LessonDrill::Turns);
        CHECK(drill(app).following());
        REQUIRE(app.wait_for([&]() { return scan.watching(); }));
        CHECK(app.find("drill.camera") != nullptr);
        app.click("drill.close");
        REQUIRE(app.wait_for([&]() { return panel(app).isEmpty(); }));
        REQUIRE(app.wait_for([&]() { return !scan.running() && !scan.starting(); }, 60'000));
        expect_no_qml_warnings();
    }
}

TEST_CASE("coming back: Warm up, and the cube on screen", "[system][learn][drill]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_lesson(layout, LearnController::WhiteCorners);
        open_come_back(app);
        wait_for_stage(app, LessonDrill::Offer);
        app.click("comeBack.warmUp");
        wait_for_stage(app, LessonDrill::WarmUp);
        picture(app, layout, "back-5-warm-up");

        // Shown how, the camera has to see the cube first; the cube on screen
        // is there instead.
        app.click("comeBack.showMe");
        wait_for_stage(app, LessonDrill::Scanning);
        app.click("comeBack.screen");
        REQUIRE(app.wait_for([&]() { return panel(app) == "drill"; }));
        wait_for_stage(app, LessonDrill::Try);
        CHECK(drill(app).onScreen());
        app.click("drill.close");
        REQUIRE(app.wait_for([&]() { return panel(app).isEmpty(); }));
        app.pump(150);

        open_come_back(app);
        wait_for_stage(app, LessonDrill::Offer);
        app.click("comeBack.warmUp");
        wait_for_stage(app, LessonDrill::WarmUp);
        for (int i = 0; i < 4 && drill(app).stage() == LessonDrill::WarmUp; ++i) {
            app.click("comeBack.didIt");
            app.pump(250);
        }
        wait_for_stage(app, LessonDrill::Ready);
        app.click("comeBack.start");
        REQUIRE(app.wait_for([&]() { return panel(app).isEmpty(); }));
        app.pump(150);

        // The cube on screen, straight from the three ways.
        open_come_back(app);
        wait_for_stage(app, LessonDrill::Offer);
        app.click("comeBack.screen");
        REQUIRE(app.wait_for([&]() { return panel(app) == "drill"; }));
        wait_for_stage(app, LessonDrill::Try);
        // Back in the lesson's own top bar leaves it too.
        app.click("lesson.back");
        REQUIRE(app.wait_for([&]() { return panel(app).isEmpty(); }));
        expect_no_qml_warnings();
    }
}

TEST_CASE("with no camera, coming back says so and can try again", "[system][learn][drill]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_lesson(layout, LearnController::MiddleLayer);
        cube::systest::FakeCamera::instance().fail_next_start(cube::CubeError::camera_start_failed);
        open_come_back(app);
        wait_for_stage(app, LessonDrill::Offer);
        app.click("comeBack.takeMeThere");
        wait_for_stage(app, LessonDrill::Scanning);
        REQUIRE(app.wait_for([&]() { return app.find("drill.problem") != nullptr; }, 60'000));
        CHECK(app.find("comeBack.screen") != nullptr);
        picture(app, layout, "back-6-no-camera");

        app.click("drill.lookAgain");
        REQUIRE(app.wait_for([&]() { return app.runtime().directScan().running(); }, 60'000));
        app.pump(200);
        CHECK(app.find("drill.problem") == nullptr);
        app.click("drill.close");
        REQUIRE(app.wait_for([&]() { return panel(app).isEmpty(); }));
        expect_no_qml_warnings();
    }
}
