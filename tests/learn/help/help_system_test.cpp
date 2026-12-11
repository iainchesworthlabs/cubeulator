// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// Help in layers, in the real app with the scripted camera: the learner's cube
// read, the piece, the idea, and the turns with the camera following; the cube
// on screen; a way back from every state; and every control pressed in both
// layouts (help_reach.cpp is what the reach gate wants seen).

#include "app.hpp"
#include "diagnostics.hpp"
#include "fake_camera.hpp"
#include "learn/speech/silent_voice.hpp"
#include "scan_script.hpp"
#include "unit/drawn_cube.hpp"

#include "app_runtime.hpp"
#include "controllers/held_cube.hpp"
#include "learn/cards/learner_store.hpp"
#include "learn/common/lesson_camera.hpp"
#include "learn/help/lesson_help.hpp"
#include "learn/path/learn_controller.hpp"
#include "solve_controller.hpp"

#include <cube/error.hpp>
#include <cube/learner/learner.hpp>
#include <cube/nxn/cube.hpp>
#include <cube/nxn/outside_view.hpp>
#include <cube/solver/cube.hpp>
#include <cube/solver/hold.hpp>
#include <cube/teach/teach.hpp>

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include <QMetaObject>
#include <QQuickItem>
#include <QString>
#include <QVariant>

#include <chrono>
#include <cstdint>
#include <functional>
#include <optional>
#include <vector>

namespace {

using cube::app::LearnController;
using cube::app::LessonHelp;
using cube::solver::Hold;
using cube::systest::App;
using cube::systest::Layout;

[[nodiscard]] QSize size_for(Layout layout) {
    return layout == Layout::wide ? cube::systest::kDesktop : cube::systest::kPhone;
}

[[nodiscard]] LessonHelp& help(App& app) {
    return app.runtime().controllers().lessonHelp;
}

[[nodiscard]] QString panel(App& app) {
    return app.app_state().property("lessonPanel").toString();
}

void call(App& app, const char* function) {
    INFO(function);
    REQUIRE(QMetaObject::invokeMethod(&app.app_state(), function));
}

// The app is one for the whole run. What a case of help leaves behind - a panel,
// a cube it remembers, a learner who has asked to be read to - is put away, so
// that no case after it starts with them.
void put_help_away(App& app) {
    auto& controllers = app.runtime().controllers();
    help(app).panelGone(help(app).panelUp());
    help(app).forgetCube();
    controllers.lessonCamera.forget();
    controllers.readAloud.setWanted(false);
}
class PutsHelpAway {
public:
    explicit PutsHelpAway(App& app) : app_(app) {}
    PutsHelpAway(const PutsHelpAway&) = delete;
    PutsHelpAway& operator=(const PutsHelpAway&) = delete;
    ~PutsHelpAway() { put_help_away(app_); }

private:
    App& app_;
};

// A lesson open, with help not yet asked for and the app knowing no cube.
App& at_lesson(Layout layout, LearnController::Lesson lesson) {
    App& app = App::fresh(App::Start::elsewhere);
    auto& controllers = app.runtime().controllers();
    put_help_away(app);
    cube::teach::Learner learner = controllers.learners.currentLearner();
    learner.ticked = 0;
    controllers.learners.update(learner);
    controllers.learn.endCelebration();
    app.resize(size_for(layout));
    app.go("learn");
    app.pump(120);
    REQUIRE(QMetaObject::invokeMethod(&app.app_state(), "openLesson",
                                      Q_ARG(QVariant, QVariant(static_cast<int>(lesson)))));
    REQUIRE(app.wait_for([&]() { return app.screen() == "lesson"; }));
    app.pump(150);
    return app;
}

void wait_for_stage(App& app, LessonHelp::Stage stage) {
    INFO("waiting for help's stage " << static_cast<int>(stage));
    const bool there = app.wait_for([&]() { return help(app).stage() == stage; }, 90'000);
    INFO("help is at stage " << static_cast<int>(help(app).stage()));
    REQUIRE(there);
    // Long enough for the reach gate to see what is on screen with it.
    app.pump(150);
}

void press(App& app, const char* name) {
    INFO("pressing " << name);
    REQUIRE(app.wait_for([&]() { return app.find(name) != nullptr; }));
    app.click(name);
    app.pump(60);
}

[[nodiscard]] QString text_of(App& app, const char* name) {
    QQuickItem* item = app.find(name);
    INFO("no visible item named " << name);
    REQUIRE(item != nullptr);
    return item->property("text").toString();
}

// The turn on show, to tell when it has moved on.
struct Place {
    int turn = 0;
    int steps = 0;
    bool strayed = false;
    friend bool operator==(const Place&, const Place&) = default;
};
[[nodiscard]] Place place(App& app) {
    return {help(app).turnIndex(), help(app).stepsDone(), help(app).offTrack()};
}
void wait_to_move_on(App& app, const Place& from) {
    REQUIRE(app.wait_for(
        [&]() { return help(app).stage() != LessonHelp::ShowMe || !(place(app) == from); }));
    app.pump(40);
}

// Next turn, until the lesson is done.
void press_next_until_done(App& app) {
    for (int i = 0; help(app).stage() == LessonHelp::ShowMe; ++i) {
        REQUIRE(i < 200);
        const Place from = place(app);
        press(app, "help.next");
        wait_to_move_on(app, from);
    }
    wait_for_stage(app, LessonHelp::Done);
}

// The camera reading `cube`, once help has asked for it.
void show_for_scan(App& app, const cube::solver::Cube& cube) {
    auto& scan = app.runtime().directScan();
    REQUIRE(app.wait_for([&]() { return scan.running() && !scan.watching(); }, 60'000));
    app.pump(150);
    cube::systest::show_cube(cube);
}

// The turn asked for, made in front of the camera.
void make_the_turn_before_the_camera(App& app) {
    auto& controllers = app.runtime().controllers();
    const cube::solver::Cube now = controllers.lessonSolve.currentCube();
    const auto move = controllers.lessonSolve.currentMove();
    REQUIRE(move.has_value());
    const cube::solver::Cube then = now.apply(*move);
    // Held as asked, where the camera can see the turn from there.
    std::vector<Hold> holds{controllers.lessonHeld.hold()};
    for (const Hold& hold : cube::solver::all_holds()) {
        holds.push_back(hold);
    }
    std::optional<Hold> from;
    for (const Hold& hold : holds) {
        if (cube::solver::side_at(hold, cube::solver::Place::Back) != move->face &&
            cube::solver::camera_view(then, hold) != cube::solver::camera_view(now, hold)) {
            from = hold;
            break;
        }
    }
    REQUIRE(from.has_value());
    const Place before = place(app);
    constexpr int kFrames = cube::app::HeldCube::kFramesToTrust + 12;
    cube::systest::show_side(cube::solver::camera_view(now, *from), kFrames);
    cube::systest::show_side(cube::solver::camera_view(then, *from), 4 * kFrames);
    wait_to_move_on(app, before);
    cube::systest::FakeCamera::instance().clear_script();
    cube::systest::show_empty_room(2);
}

// A drill of the white corners whose first step is a few turns, none of the
// first one a half turn: room to press keys and go back and forth in.
[[nodiscard]] std::uint32_t a_drill_with_a_few_turns() {
    constexpr auto kLesson = cube::teach::LessonId::WhiteCorners;
    std::optional<std::uint32_t> found;
    for (std::uint32_t seed = 0; !found && seed < 100; ++seed) {
        const auto drill = cube::teach::make_drill(kLesson, seed);
        const auto step = cube::teach::next_step(drill->start, kLesson);
        if (step->turns.size() >= 4 && step->turns.front().turns != 2) {
            found = seed;
        }
    }
    REQUIRE(found.has_value());
    return *found;
}

void expect_no_qml_warnings() {
    const auto warnings = cube::systest::take_qml_warnings();
    for (const auto& warning : warnings) {
        UNSCOPED_INFO(warning.where.toStdString() << ": " << warning.message.toStdString());
    }
    CHECK(warnings.empty());
}

}  // namespace

TEST_CASE("help reads the learner's cube, goes a layer at a time and follows the turns",
          "[system][learn][help]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_lesson(layout, LearnController::Daisy);
        const PutsHelpAway tidy(app);
        static_cast<void>(cube::systest::take_qml_warnings());
        auto& scan = app.runtime().directScan();
        const cube::solver::Cube mixed = cube::systest::scramble(62);

        press(app, "lesson.help");
        wait_for_stage(app, LessonHelp::NeedCube);
        CHECK(text_of(app, "help.which") == qtTrId("common.help"));
        press(app, "help.scan");
        wait_for_stage(app, LessonHelp::Scanning);
        CHECK(app.find("help.camera") != nullptr);
        show_for_scan(app, mixed);

        // Which piece, on the cube in their hand: it says so.
        wait_for_stage(app, LessonHelp::WhichPiece);
        CHECK(text_of(app, "help.which") == qtTrId("learn.help.cube.yours"));
        CHECK(text_of(app, "help.hint") == qtTrId("learn.lesson.daisy.hintPiece"));
        CHECK(app.find("help.hold") != nullptr);
        CHECK(app.find("help.pictureTag") != nullptr);
        // The camera stays on, and says why: it is to watch the turns.
        REQUIRE(app.wait_for([&]() { return scan.watching(); }));
        CHECK(app.find("help.cameraOn") != nullptr);
        app.settle();
        CHECK(app.drag_cube() > 0);

        // The speaker reads the hint, and to a learner who has asked to be read
        // to, the next layer's words as they come up.
        auto& voice = cube::test::silent_voice_of(app.runtime().controllers().readAloud);
        press(app, "help.speak");
        REQUIRE(app.wait_for([&]() { return voice.speaking(); }));
        CHECK(voice.said.last().contains(qtTrId("learn.lesson.daisy.hintPiece")));
        press(app, "help.idea");
        wait_for_stage(app, LessonHelp::Idea);
        REQUIRE(app.wait_for(
            [&]() { return voice.said.last().contains(qtTrId("learn.lesson.daisy.hintIdea")); }));
        // Pressed again while it reads, it stops, and nothing more is read.
        press(app, "help.speak");
        CHECK_FALSE(voice.speaking());

        // A cube that has changed since can be read again.
        press(app, "help.rescan");
        wait_for_stage(app, LessonHelp::Scanning);
        show_for_scan(app, mixed);
        wait_for_stage(app, LessonHelp::WhichPiece);

        press(app, "help.idea");
        wait_for_stage(app, LessonHelp::Idea);
        CHECK(text_of(app, "help.hint") == qtTrId("learn.lesson.daisy.hintIdea"));
        CHECK(app.find("help.art") != nullptr);

        // Show me: the camera comes on beside the picture, and both say what
        // they are.
        press(app, "help.showMe");
        wait_for_stage(app, LessonHelp::ShowMe);
        REQUIRE(app.wait_for([&]() { return scan.running() && scan.watching(); }, 60'000));
        CHECK(app.find("help.camera") != nullptr);
        CHECK(app.find("help.yourCube") != nullptr);
        CHECK(text_of(app, "help.where") == qtTrId("learn.help.onYourCube"));
        CHECK_FALSE(text_of(app, "help.turn").isEmpty());

        // The camera sees the turn made, and moves on by itself.
        make_the_turn_before_the_camera(app);
        CHECK((help(app).turnIndex() == 1 || help(app).stepsDone() == 1));

        // Back one, and then Next turn all the way, which the camera need not
        // see.
        if (help(app).turnIndex() > 0) {
            const Place from = place(app);
            press(app, "help.back");
            wait_to_move_on(app, from);
            CHECK(help(app).turnIndex() == from.turn - 1);
        } else {
            const Place from = place(app);
            press(app, "help.next");
            wait_to_move_on(app, from);
            press(app, "help.back");
            REQUIRE(app.wait_for([&]() { return help(app).turnIndex() == 0; }));
        }
        press_next_until_done(app);
        REQUIRE(app.wait_for([&]() { return !scan.running() && !scan.starting(); }));

        press(app, "help.done");
        REQUIRE(app.wait_for([&]() { return panel(app).isEmpty(); }));
        CHECK((app.runtime().controllers().learners.currentLearner().ticked &
               (1U << static_cast<unsigned>(LearnController::Daisy))) != 0U);
        REQUIRE(app.wait_for([&]() { return app.find("lesson.celebrate.next") != nullptr; }));

        // The next lesson's help has the cube already: no second scan.
        press(app, "lesson.celebrate.next");
        press(app, "lesson.help");
        wait_for_stage(app, LessonHelp::WhichPiece);
        CHECK(help(app).lesson() == static_cast<int>(LearnController::WhiteCross));
        expect_no_qml_warnings();
    }
}

TEST_CASE("help can be had on the cube on screen, and says when a turn is not the one",
          "[system][learn][help]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_lesson(layout, LearnController::WhiteCorners);
        const PutsHelpAway tidy(app);
        static_cast<void>(cube::systest::take_qml_warnings());
        help(app).setDrillSeed(a_drill_with_a_few_turns());

        press(app, "lesson.help");
        wait_for_stage(app, LessonHelp::NeedCube);
        press(app, "help.screen");
        wait_for_stage(app, LessonHelp::WhichPiece);
        CHECK(text_of(app, "help.which") == qtTrId("learn.help.cube.screen"));
        CHECK(app.find("help.rescan") == nullptr);
        CHECK(app.find("help.hold") == nullptr);
        press(app, "help.idea");
        wait_for_stage(app, LessonHelp::Idea);
        press(app, "help.showMe");
        wait_for_stage(app, LessonHelp::ShowMe);
        CHECK(text_of(app, "help.where") == qtTrId("learn.help.onTheScreen"));
        QQuickItem* turnable = app.find("help.turnable");
        REQUIRE(turnable != nullptr);
        // No camera for a cube on screen.
        CHECK_FALSE(app.runtime().directScan().running());
        const auto turned = [&]() {
            REQUIRE(app.wait_for([&]() { return !turnable->property("turning").toBool(); }));
            app.pump(60);
        };
        const auto key_for = [](QChar side) {
            return side == u'U'   ? Qt::Key_U
                   : side == u'D' ? Qt::Key_D
                   : side == u'L' ? Qt::Key_L
                   : side == u'R' ? Qt::Key_R
                   : side == u'F' ? Qt::Key_F
                                  : Qt::Key_B;
        };

        // A turn of another side, by its button: said, and undone by turning it
        // back.
        const QString asked = help(app).turn();
        const QString other = asked.startsWith(u'U') ? QStringLiteral("R") : QStringLiteral("U");
        press(app, "learn.cube.buttons");
        press(app, qPrintable("learn.cube.turn." + other + "1"));
        turned();
        REQUIRE(app.wait_for([&]() { return help(app).offTrack(); }));
        CHECK(text_of(app, "help.problem") == qtTrId("learn.help.strayed"));
        CHECK(help(app).turn() == other + "3");
        press(app, qPrintable("learn.cube.turn." + other + "3"));
        turned();
        REQUIRE(app.wait_for([&]() { return !help(app).offTrack(); }));
        CHECK(help(app).turn() == asked);
        if (app.find("learn.cube.buttons.close") != nullptr) {
            press(app, "learn.cube.buttons.close");
        } else {
            press(app, "learn.cube.buttons");
        }

        // The turn asked for, by its key.
        app.key(key_for(asked.at(0)), asked.at(1) == u'3' ? Qt::ShiftModifier : Qt::NoModifier);
        turned();
        REQUIRE(app.wait_for([&]() { return help(app).turnIndex() == 1; }));

        // Right and Left are Next turn and Go back one.
        app.key(Qt::Key_Right);
        REQUIRE(app.wait_for([&]() { return help(app).turnIndex() == 2; }));
        turned();
        app.key(Qt::Key_Left);
        REQUIRE(app.wait_for([&]() { return help(app).turnIndex() == 1; }));
        turned();
        press(app, "help.back");
        REQUIRE(app.wait_for([&]() { return help(app).turnIndex() == 0; }));
        turned();

        app.settings_state().setProperty("motion", "reduced");
        press_next_until_done(app);
        CHECK(app.find("help.turnable") == nullptr);

        // Another one, and through it again.
        press(app, "help.another");
        wait_for_stage(app, LessonHelp::WhichPiece);
        press(app, "help.idea");
        press(app, "help.showMe");
        wait_for_stage(app, LessonHelp::ShowMe);
        press_next_until_done(app);
        press(app, "help.done");
        REQUIRE(app.wait_for([&]() { return panel(app).isEmpty(); }));
        expect_no_qml_warnings();
    }
}

TEST_CASE("a camera that will not start can be tried again, or done without",
          "[system][learn][help]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_lesson(layout, LearnController::Daisy);
        const PutsHelpAway tidy(app);
        static_cast<void>(cube::systest::take_qml_warnings());
        auto& scan = app.runtime().directScan();

        press(app, "lesson.help");
        wait_for_stage(app, LessonHelp::NeedCube);
        cube::systest::FakeCamera::instance().fail_next_start(cube::CubeError::camera_start_failed);
        press(app, "help.scan");
        REQUIRE(app.wait_for([&]() { return !scan.cameraError().isEmpty(); }, 60'000));
        app.pump(150);
        CHECK(text_of(app, "help.guidance") == qtTrId("learn.help.scan.failed"));
        press(app, "help.tryAgain");
        REQUIRE(app.wait_for([&]() { return scan.running(); }, 60'000));
        app.pump(150);
        CHECK(app.find("help.tryAgain") == nullptr);

        // Or the cube on screen instead, and the camera is let go.
        press(app, "help.screen");
        wait_for_stage(app, LessonHelp::WhichPiece);
        CHECK(help(app).onScreen());
        REQUIRE(app.wait_for([&]() { return !scan.running() && !scan.starting(); }));
        expect_no_qml_warnings();
    }
}

TEST_CASE("help asks to see a 2x2 again when it cannot tell its colours apart",
          "[system][learn][help]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_lesson(layout, LearnController::TwistCorners2);
        const PutsHelpAway tidy(app);
        static_cast<void>(cube::systest::take_qml_warnings());
        auto& scan = app.runtime().directScan();
        const auto solved = cube::nxn::NCube::solved(2);
        REQUIRE(solved.has_value());
        const auto show = [&](const cube::test::Drawing& drawing) {
            REQUIRE(app.wait_for([&]() { return scan.running() && !scan.watching(); }, 60'000));
            app.pump(150);
            for (const cube::solver::Face face : cube::solver::kAllFaces) {
                cube::systest::FakeCamera::instance().play(
                    cube::test::draw_side(cube::nxn::outside_view(*solved, face),
                                          cube::test::Pose{.pitch = 90.0F}, drawing),
                    cube::systest::kHoldFrames);
                cube::systest::show_empty_room();
            }
        };

        press(app, "lesson.help");
        wait_for_stage(app, LessonHelp::NeedCube);
        // Not so long as a learner is given to find a corner to show.
        help(app).setPatience(std::chrono::seconds(5));
        press(app, "help.scan");
        // A light in which its orange is as dark as its red.
        show(cube::test::dark_orange_drawing());
        wait_for_stage(app, LessonHelp::ColoursAlike);
        help(app).setPatience(std::chrono::seconds(45));
        CHECK(text_of(app, "help.body") == qtTrId("learn.check.unseen.colours"));
        CHECK(text_of(app, "help.scan") == qtTrId("common.tryAgain"));
        CHECK(app.find("help.screen") != nullptr);
        REQUIRE(app.wait_for([&]() { return !scan.running() && !scan.starting(); }));

        // In a better light the same cube is read.
        press(app, "help.scan");
        show({});
        wait_for_stage(app, LessonHelp::Done);
        expect_no_qml_warnings();
    }
}

TEST_CASE("a cube that is not ready for the lesson gets a way there", "[system][learn][help]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_lesson(layout, LearnController::MiddleLayer);
        const PutsHelpAway tidy(app);
        static_cast<void>(cube::systest::take_qml_warnings());
        const cube::solver::Cube mixed = cube::systest::scramble(62);

        press(app, "lesson.help");
        press(app, "help.scan");
        show_for_scan(app, mixed);
        wait_for_stage(app, LessonHelp::NotReady);
        press(app, "help.rescan");
        show_for_scan(app, mixed);
        wait_for_stage(app, LessonHelp::NotReady);
        press(app, "help.fromHere");
        wait_for_stage(app, LessonHelp::WhichPiece);
        CHECK(app.find("help.earlier") != nullptr);

        // Asked again, it says the same, and the cube on screen is offered too.
        press(app, "help.close");
        press(app, "lesson.help");
        wait_for_stage(app, LessonHelp::NotReady);
        press(app, "help.screen");
        wait_for_stage(app, LessonHelp::WhichPiece);
        CHECK(help(app).onScreen());
        expect_no_qml_warnings();
    }
}

TEST_CASE("every part of help has a way back to the lesson", "[system][learn][help]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_lesson(layout, LearnController::WhiteCorners);
        const PutsHelpAway tidy(app);
        static_cast<void>(cube::systest::take_qml_warnings());
        help(app).setDrillSeed(2);
        const auto finish_drill = [&]() {
            while (help(app).stage() == LessonHelp::ShowMe) {
                help(app).advance();
            }
        };
        // Each state, however it is got to.
        const struct {
            const char* name;
            std::function<void()> go;
            LessonHelp::Stage stage;
        } states[] = {
            {"asking for a cube", [] {}, LessonHelp::NeedCube},
            {"scanning", [&] { help(app).scan(); }, LessonHelp::Scanning},
            {"which piece", [&] { help(app).useScreenCube(); }, LessonHelp::WhichPiece},
            {"the idea",
             [&] {
                 help(app).useScreenCube();
                 help(app).deeper();
             },
             LessonHelp::Idea},
            {"show me",
             [&] {
                 help(app).useScreenCube();
                 help(app).deeper();
                 help(app).deeper();
             },
             LessonHelp::ShowMe},
            {"done",
             [&] {
                 help(app).useScreenCube();
                 help(app).deeper();
                 help(app).deeper();
                 finish_drill();
             },
             LessonHelp::Done},
            // White corners, of a cube just mixed up.
            {"not ready",
             [&] {
                 help(app).scan();
                 help(app).useCube(cube::nxn::NCube::from_cube3(cube::systest::scramble(62)));
             },
             LessonHelp::NotReady},
        };
        enum class Way { button, escape, back };
        for (const auto& state : states) {
            for (const Way way : {Way::button, Way::escape, Way::back}) {
                INFO(state.name << ", by way " << static_cast<int>(way));
                help(app).forgetCube();
                press(app, "lesson.help");
                wait_for_stage(app, LessonHelp::NeedCube);
                state.go();
                wait_for_stage(app, state.stage);
                // The button is there to be seen, in every one.
                CHECK(text_of(app, "help.close") == qtTrId("learn.help.close"));
                if (way == Way::button) {
                    app.click("help.close");
                } else {
                    app.key(way == Way::escape ? Qt::Key_Escape : Qt::Key_Back);
                }
                REQUIRE(app.wait_for([&]() { return panel(app).isEmpty(); }));
                CHECK(app.screen() == "lesson");
                CHECK(help(app).stage() == LessonHelp::Closed);
                REQUIRE(app.wait_for([&]() {
                    return !app.runtime().directScan().running() &&
                           !app.runtime().directScan().starting();
                }));
                app.pump(80);
            }
        }
        expect_no_qml_warnings();
    }
}

TEST_CASE("help keeps its place over a visit to Settings", "[system][learn][help]") {
    App& app = at_lesson(Layout::narrow, LearnController::Daisy);
    const PutsHelpAway tidy(app);
    static_cast<void>(cube::systest::take_qml_warnings());
    auto& scan = app.runtime().directScan();

    press(app, "lesson.help");
    press(app, "help.scan");
    show_for_scan(app, cube::systest::scramble(62));
    wait_for_stage(app, LessonHelp::WhichPiece);
    press(app, "help.idea");
    press(app, "help.showMe");
    wait_for_stage(app, LessonHelp::ShowMe);
    REQUIRE(app.wait_for([&]() { return scan.watching(); }, 60'000));
    const Place from = place(app);
    press(app, "help.next");
    wait_to_move_on(app, from);
    const Place at = place(app);

    call(app, "openSettings");
    REQUIRE(app.wait_for([&]() { return app.screen() == "settings"; }));
    REQUIRE(app.wait_for([&]() { return !scan.running() && !scan.starting(); }));
    call(app, "closeSettings");
    REQUIRE(app.wait_for([&]() { return app.screen() == "lesson"; }));
    wait_for_stage(app, LessonHelp::ShowMe);
    CHECK(place(app) == at);
    CHECK(panel(app) == "help");
    // The camera was closed, so what it learnt of the colours is not trusted:
    // Next counts the turns, and it offers to look at the cube again.
    REQUIRE(app.wait_for([&]() { return !scan.running() && !scan.starting(); }, 60'000));
    CHECK(app.find("help.camera") == nullptr);
    CHECK(text_of(app, "help.status") == qtTrId("learn.help.camera.off"));
    CHECK(app.find("help.offerCamera") != nullptr);
    press(app, "help.rescan");
    wait_for_stage(app, LessonHelp::Scanning);

    // Leaving the lesson ends it.
    press(app, "lesson.back");
    press(app, "lesson.back");
    REQUIRE(app.wait_for([&]() { return app.screen() == "learn"; }));
    CHECK(help(app).stage() == LessonHelp::Closed);
    REQUIRE(app.wait_for([&]() { return !scan.running() && !scan.starting(); }));
    expect_no_qml_warnings();
}
