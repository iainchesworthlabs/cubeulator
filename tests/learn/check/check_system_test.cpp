// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// Cube check, in the real app with the scripted camera: in through the
// lesson's own button, all four answers in both layouts, with every control
// pressed, and every way out.

#include "app.hpp"
#include "diagnostics.hpp"
#include "fake_camera.hpp"
#include "scan_script.hpp"

#include "../speech/silent_voice.hpp"

#include "app_runtime.hpp"
#include "learn/check/lesson_check.hpp"
#include "learn/common/lesson_camera.hpp"
#include "learn/path/learn_controller.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include <cube/error.hpp>
#include <cube/nxn/cube.hpp>
#include <cube/nxn/outside_view.hpp>
#include <cube/solver/cube.hpp>
#include <cube/teach/teach.hpp>

#include <QMetaObject>
#include <QQuickItem>
#include <QString>
#include <QVariant>

#include <chrono>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

using cube::app::LearnController;
using cube::app::LessonCamera;
using cube::app::LessonCheck;
using cube::nxn::NCube;
using cube::solver::Cube;
using cube::systest::App;
using cube::systest::FakeCamera;
using cube::systest::Layout;
using cube::teach::LessonId;
using namespace std::chrono_literals;

namespace {

// The app on a lesson, and what a case needs to drive its check.
class Lesson {
public:
    Lesson(App& app, QSize window, LearnController::Lesson number) : app_(app) {
        static_cast<void>(cube::systest::take_qml_warnings());
        app_.resize(window);
        app_.runtime().controllers().learn.endCelebration();
        // The voice keeps all it has ever been asked to say.
        said().clear();
        call("openLesson", static_cast<int>(number));
        REQUIRE(app_.wait_for([this]() { return app_.screen() == "lesson"; }));
        app_.settle();
    }
    ~Lesson() { check().setPatience({}); }
    Lesson(const Lesson&) = delete;
    Lesson& operator=(const Lesson&) = delete;
    Lesson(Lesson&&) = delete;
    Lesson& operator=(Lesson&&) = delete;

    [[nodiscard]] LessonCheck& check() { return app_.runtime().controllers().lessonCheck; }
    [[nodiscard]] LessonCamera& camera() { return app_.runtime().controllers().lessonCamera; }

    void call(const char* function, const QVariant& argument) {
        INFO(function);
        REQUIRE(QMetaObject::invokeMethod(&app_.app_state(), function, Q_ARG(QVariant, argument)));
    }
    void call(const char* function) {
        INFO(function);
        REQUIRE(QMetaObject::invokeMethod(&app_.app_state(), function));
    }

    [[nodiscard]] QString panel() { return app_.app_state().property("lessonPanel").toString(); }

    // Presses Cube check on the lesson and waits for the camera.
    void open_check() {
        press("lesson.check");
        await_camera();
    }

    // The lesson screen's own celebration of a lesson just ticked.
    [[nodiscard]] bool celebrating() {
        return app_.wait_for([this]() { return shown("lesson.celebrate.path"); });
    }

    void await_camera() {
        REQUIRE(app_.wait_for(
            [this]() {
                return check().answer() == LessonCheck::Looking &&
                       app_.runtime().directScan().running();
            },
            60'000));
        app_.settle();
    }

    // Waits for the answer, and for the camera to have been let go.
    void expect(LessonCheck::Answer answer) {
        INFO("waiting for answer " << static_cast<int>(answer) << ", have "
                                   << static_cast<int>(check().answer()));
        REQUIRE(app_.wait_for([&]() { return check().answer() == answer; }, 90'000));
        REQUIRE(app_.wait_for(
            [this]() {
                return !app_.runtime().directScan().running() &&
                       !app_.runtime().directScan().starting();
            },
            60'000));
        CHECK(camera().use() == LessonCamera::Off);
        app_.settle();
    }

    [[nodiscard]] QString text(const char* name) {
        QQuickItem* item = app_.find(name);
        INFO("no visible text named " << name);
        REQUIRE(item != nullptr);
        return item->property("text").toString();
    }

    [[nodiscard]] bool shown(const char* name) { return app_.find(name) != nullptr; }

    void press(const char* name) {
        app_.click(name);
        app_.pump(120);
    }

    // The cube on screen can be looked round, where it is a 3x3.
    void look_round() { app_.drag_cube(); }

    // What has been read aloud (the voice here is the silent one).
    [[nodiscard]] QStringList& said() {
        return cube::test::silent_voice_of(app_.runtime().controllers().readAloud).said;
    }

    [[nodiscard]] bool ticked(LearnController::Lesson lesson) {
        return (app_.runtime().controllers().learners.currentLearner().ticked &
                (1U << static_cast<unsigned>(lesson))) != 0U;
    }

    void expect_quiet() {
        for (const auto& warning : cube::systest::take_qml_warnings()) {
            FAIL_CHECK(warning.where.toStdString() << ": " << warning.message.toStdString());
        }
    }

private:
    App& app_;
};

[[nodiscard]] QSize window_for(Layout layout) {
    return layout == Layout::wide ? cube::systest::kDesktop : cube::systest::kPhone;
}

// A 3x3 that is nearly through `lesson`, and that its six sides settle: with a
// piece stuck in the wrong place, or with the next one still to go in.
[[nodiscard]] Cube nearly(LessonId lesson, bool misplaced = false) {
    for (std::uint32_t seed = 1; seed < 500; ++seed) {
        const auto drill = cube::teach::make_drill(lesson, seed);
        REQUIRE(drill.has_value());
        const auto report = cube::teach::check(drill->start, lesson);
        REQUIRE(report.has_value());
        const auto three = drill->start.to_cube3_as_held();
        REQUIRE(three.has_value());
        if (report->misplaced == misplaced && cube::test::sides_make_one_cube(*three)) {
            return *three;
        }
    }
    FAIL("no drill of that kind that six sides settle");
    return Cube::solved();
}

// A solved cube with the right side turned once: one white edge came out.
[[nodiscard]] Cube knocked() {
    return Cube::solved().apply({.face = cube::solver::Face::R, .turns = 1});
}

// The last lesson's common slip: two Twists (right down, bottom left, right up,
// bottom right), then the whole cube turned round, so that another side is on
// the right, and two more.
[[nodiscard]] Cube turned_round_in_the_twist() {
    using cube::solver::Face;
    Cube cube = Cube::solved();
    for (const Face right : {Face::R, Face::B}) {
        for (int twist = 0; twist < 2; ++twist) {
            cube = cube.apply({.face = right, .turns = 3})
                       .apply({.face = Face::D, .turns = 3})
                       .apply({.face = right, .turns = 1})
                       .apply({.face = Face::D, .turns = 1});
        }
    }
    return cube;
}

void show_two_by_two(const NCube& cube, const cube::test::Drawing& drawing = {}) {
    for (const cube::solver::Face face : cube::solver::kAllFaces) {
        FakeCamera::instance().play(
            cube::test::draw_side(cube::nxn::outside_view(cube, face),
                                  cube::test::Pose{.pitch = 90.0F}, drawing),
            cube::systest::kHoldFrames);
        cube::systest::show_empty_room();
    }
}

}  // namespace

TEST_CASE("check my cube: Done ticks the lesson and goes back to it", "[system][learn][check]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = App::fresh(App::Start::elsewhere);
        Lesson lesson(app, window_for(layout), LearnController::TwistCorners3);
        lesson.open_check();
        CHECK(app.layout() == layout);
        CHECK(lesson.shown("check.camera"));
        CHECK(lesson.shown("check.iveDoneIt"));
        CHECK(lesson.shown("check.back"));
        CHECK(lesson.text("check.sides") == QStringLiteral("Sides seen: 0 of 6"));
        CHECK(lesson.text("check.guidance") ==
              QStringLiteral("Hold your cube near the camera. Show it one flat side."));

        cube::systest::show_cube(Cube::solved());
        lesson.expect(LessonCheck::Done);
        CHECK(lesson.text("check.heading") == QStringLiteral("You did it!"));
        CHECK(lesson.text("check.message") ==
              QStringLiteral("You solved the full cube. Good work!"));
        CHECK_FALSE(lesson.shown("check.more"));
        CHECK(lesson.ticked(LearnController::TwistCorners3));

        // The answer can be listened to, and nothing talks until asked.
        CHECK(lesson.said().isEmpty());
        lesson.press("check.speak");
        CHECK(lesson.said() ==
              QStringList{QStringLiteral("You did it! You solved the full cube. Good work!")});

        lesson.look_round();
        lesson.press("check.carryOn");
        CHECK(lesson.panel().isEmpty());
        CHECK(app.screen() == "lesson");
        CHECK(lesson.check().answer() == LessonCheck::None);
        CHECK(lesson.celebrating());
        lesson.expect_quiet();
    }
}

TEST_CASE("check my cube: Nearly says what is left and lights that piece",
          "[system][learn][check]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = App::fresh(App::Start::elsewhere);
        Lesson lesson(app, window_for(layout), LearnController::WhiteCorners);
        const Cube theirs = nearly(LessonId::WhiteCorners);
        lesson.open_check();
        cube::systest::show_cube(theirs);
        lesson.expect(LessonCheck::Nearly);
        CHECK(lesson.text("check.heading") == QStringLiteral("Almost done!"));
        INFO(lesson.text("check.message").toStdString());
        CHECK(lesson.text("check.message")
                  .contains(QStringLiteral("white corner"), Qt::CaseInsensitive));
        CHECK(lesson.text("check.more") ==
              QStringLiteral("Look at the picture. Do the bright piece next."));
        CHECK(lesson.text("check.piece").startsWith(QStringLiteral("The bright corner is white")));
        CHECK_FALSE(lesson.ticked(LearnController::WhiteCorners));
        // The lessons have the cube, for help to work from.
        CHECK(lesson.camera().cube() == NCube::from_cube3(theirs));
        lesson.look_round();
        lesson.press("check.speak");
        REQUIRE(lesson.said().size() == 1);
        CHECK(lesson.said().last().startsWith(QStringLiteral("Almost done! ")));

        // Once more, from the camera. A learner who asked to be read to hears
        // the next answer without asking again.
        lesson.press("check.again");
        lesson.await_camera();
        cube::systest::show_cube(theirs);
        lesson.expect(LessonCheck::Nearly);
        REQUIRE(app.wait_for([&]() { return lesson.said().size() == 2; }));
        CHECK(lesson.said().last().startsWith(QStringLiteral("Almost done! ")));

        // Help is another panel's.
        lesson.press("check.help");
        CHECK(lesson.panel() == QStringLiteral("help"));
        CHECK(lesson.check().answer() == LessonCheck::None);

        lesson.call("closeLessonPanel");
        app.pump(120);
        lesson.open_check();
        cube::systest::show_cube(theirs);
        lesson.expect(LessonCheck::Nearly);
        lesson.press("check.back");
        CHECK(lesson.panel().isEmpty());
        lesson.expect_quiet();
    }
}

TEST_CASE("check my cube says when a piece is in the wrong place", "[system][learn][check]") {
    App& app = App::fresh(App::Start::elsewhere);
    Lesson lesson(app, cube::systest::kPhone, LearnController::WhiteCorners);
    lesson.open_check();
    cube::systest::show_cube(nearly(LessonId::WhiteCorners, true));
    lesson.expect(LessonCheck::Nearly);
    CHECK(lesson.text("check.message") ==
          QStringLiteral(
              "One corner is in an incorrect position. Move it out. Then put it in again."));
    CHECK_FALSE(lesson.shown("check.more"));
    lesson.press("check.back");
    lesson.expect_quiet();
}

TEST_CASE("check my cube says the whole cube was turned round, and offers to fix it",
          "[system][learn][check]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = App::fresh(App::Start::elsewhere);
        Lesson lesson(app, window_for(layout), LearnController::TwistCorners3);
        lesson.open_check();
        cube::systest::show_cube(turned_round_in_the_twist());
        lesson.expect(LessonCheck::Nearly);
        CHECK(lesson.text("check.heading") == QStringLiteral("Almost done!"));
        CHECK(lesson.text("check.message") ==
              QStringLiteral("You turned your full cube. Turn only the top layer."));
        CHECK(lesson.text("check.more") ==
              QStringLiteral("This is not a problem. Do you want to see how to correct it?"));
        CHECK(lesson.shown("check.back"));
        CHECK(lesson.shown("check.again"));
        CHECK_FALSE(lesson.shown("check.help"));
        lesson.press("check.putItBack");
        CHECK(lesson.panel() == QStringLiteral("help"));
        lesson.expect_quiet();
    }
}

TEST_CASE("check my cube: something earlier came loose, and help is offered",
          "[system][learn][check]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = App::fresh(App::Start::elsewhere);
        Lesson lesson(app, window_for(layout), LearnController::TwistCorners3);
        lesson.open_check();
        cube::systest::show_cube(knocked());
        lesson.expect(LessonCheck::EarlierBroke);
        CHECK(lesson.text("check.heading") == QStringLiteral("A part came apart"));
        CHECK(lesson.text("check.message") == QStringLiteral("Your white cross came apart."));
        CHECK(lesson.text("check.more") ==
              QStringLiteral("This is not a problem. Do you want to see how to correct it?"));
        CHECK_FALSE(lesson.shown("check.getReady"));
        lesson.look_round();

        lesson.press("check.again");
        lesson.await_camera();
        cube::systest::show_cube(knocked());
        lesson.expect(LessonCheck::EarlierBroke);
        lesson.press("check.back");
        CHECK(lesson.panel().isEmpty());

        lesson.open_check();
        cube::systest::show_cube(knocked());
        lesson.expect(LessonCheck::EarlierBroke);
        lesson.press("check.putItBack");
        CHECK(lesson.panel() == QStringLiteral("help"));
        lesson.expect_quiet();
    }
}

TEST_CASE("check my cube: a cube not far enough along is offered a way there",
          "[system][learn][check]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = App::fresh(App::Start::elsewhere);
        Lesson lesson(app, window_for(layout), LearnController::MiddleLayer);
        lesson.open_check();
        cube::systest::show_cube(cube::systest::scramble(62));
        lesson.expect(LessonCheck::EarlierBroke);
        CHECK(lesson.text("check.heading") == QStringLiteral("Do a different step first"));
        CHECK(lesson.text("check.message") ==
              QStringLiteral("Some other steps are necessary first. This is not a problem."));
        CHECK(lesson.text("check.more").startsWith(QStringLiteral("Start with the lesson ")));
        CHECK_FALSE(lesson.shown("check.putItBack"));
        lesson.press("check.getReady");
        CHECK(lesson.panel() == QStringLiteral("comeBack"));
        lesson.expect_quiet();
    }
}

TEST_CASE("check my cube: Couldn't see says what to change, and takes the learner's word",
          "[system][learn][check]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = App::fresh(App::Start::elsewhere);
        Lesson lesson(app, window_for(layout), LearnController::Daisy);

        // A camera that will not start.
        FakeCamera::instance().fail_next_start(cube::CubeError::camera_start_failed);
        lesson.press("lesson.check");
        lesson.expect(LessonCheck::Unseen);
        CHECK(lesson.text("check.heading") == QStringLiteral("The camera did not see your cube"));
        CHECK(lesson.text("check.message").startsWith(QStringLiteral("The camera did not start.")));
        CHECK(lesson.text("check.more") == QStringLiteral(u"Did you do it? Press “It is done”."));
        CHECK_FALSE(lesson.shown("check.stage"));

        // One that starts, and sees no cube.
        lesson.check().setPatience({.for_first_side = 2s, .for_next_side = 2s});
        lesson.press("check.tryAgain");
        lesson.expect(LessonCheck::Unseen);
        CHECK(lesson.check().why() == LessonCheck::NothingSeen);
        CHECK(
            lesson.text("check.message") ==
            QStringLiteral("Go to a bright area. Hold your cube near the camera. Then try again."));
        CHECK_FALSE(lesson.ticked(LearnController::Daisy));

        lesson.press("check.iveDoneIt");
        CHECK(lesson.panel().isEmpty());
        CHECK(lesson.ticked(LearnController::Daisy));
        CHECK(lesson.celebrating());
        lesson.expect_quiet();
    }
}

TEST_CASE("check my cube: It is done is there while the camera looks", "[system][learn][check]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = App::fresh(App::Start::elsewhere);
        Lesson lesson(app, window_for(layout), LearnController::WhiteCross);
        lesson.open_check();
        cube::systest::show_sides(Cube::solved(), 2);
        REQUIRE(
            app.wait_for([&]() { return app.runtime().directScan().sidesRead() == 2; }, 60'000));
        lesson.press("check.iveDoneIt");
        CHECK(lesson.panel().isEmpty());
        CHECK(lesson.ticked(LearnController::WhiteCross));
        CHECK(lesson.celebrating());
        REQUIRE(app.wait_for([&]() {
            return !app.runtime().directScan().running() && !app.runtime().directScan().starting();
        }));
        lesson.expect_quiet();
    }
}

TEST_CASE("check my cube asks again when it cannot tell a 2x2's colours apart",
          "[system][learn][check]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = App::fresh(App::Start::elsewhere);
        Lesson lesson(app, window_for(layout), LearnController::TwistCorners2);
        // Not so long as a learner is given to find a corner to show.
        lesson.check().setPatience({.for_first_side = 30s, .for_next_side = 5s});
        lesson.open_check();
        const auto solved = NCube::solved(2);
        REQUIRE(solved.has_value());
        // A light in which its orange is as dark as its red.
        show_two_by_two(*solved, cube::test::dark_orange_drawing());
        lesson.expect(LessonCheck::Unseen);
        CHECK(lesson.check().why() == LessonCheck::ColoursAlike);
        CHECK(lesson.text("check.message") ==
              QStringLiteral("The camera saw some different colours as the same. Go to a bright "
                             "area. Then try again."));
        CHECK_FALSE(lesson.ticked(LearnController::TwistCorners2));
        CHECK(lesson.shown("check.iveDoneIt"));

        // In a better light the same cube is read.
        lesson.check().setPatience({});
        lesson.press("check.tryAgain");
        lesson.await_camera();
        show_two_by_two(*solved);
        lesson.expect(LessonCheck::Done);
        CHECK(lesson.text("check.message") ==
              QStringLiteral("You solved the full cube. Good work!"));
        CHECK(lesson.ticked(LearnController::TwistCorners2));
        lesson.press("check.carryOn");
        lesson.expect_quiet();
    }
}

TEST_CASE("check my cube always has a way back: its button, Esc and the system's back",
          "[system][learn][check]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = App::fresh(App::Start::elsewhere);
        Lesson lesson(app, window_for(layout), LearnController::TwistCorners3);

        // Back on the lesson, the check forgotten and the camera let go.
        const auto expect_lesson = [&]() {
            CHECK(lesson.panel().isEmpty());
            CHECK(app.screen() == "lesson");
            CHECK(lesson.check().answer() == LessonCheck::None);
            REQUIRE(app.wait_for([]() { return !FakeCamera::instance().capturing(); }));
            REQUIRE(app.wait_for([&]() { return lesson.shown("lesson.check"); }));
        };
        const auto leave_each_way = [&](const char* state, const std::function<void()>& get_there) {
            INFO(state);
            get_there();
            lesson.press("check.back");
            expect_lesson();
            get_there();
            app.key(Qt::Key_Escape);
            app.pump(120);
            expect_lesson();
            get_there();
            app.key(Qt::Key_Back);
            app.pump(120);
            expect_lesson();
        };

        leave_each_way("while the camera looks", [&]() { lesson.open_check(); });
        leave_each_way("a camera that will not start", [&]() {
            FakeCamera::instance().fail_next_start(cube::CubeError::camera_start_failed);
            lesson.press("lesson.check");
            lesson.expect(LessonCheck::Unseen);
        });
        lesson.check().setPatience({.for_first_side = 1s, .for_next_side = 1s});
        leave_each_way("nothing recognised", [&]() {
            lesson.press("lesson.check");
            lesson.expect(LessonCheck::Unseen);
        });
        lesson.check().setPatience({});
        leave_each_way("an answer", [&]() {
            lesson.open_check();
            cube::systest::show_cube(knocked());
            lesson.expect(LessonCheck::EarlierBroke);
        });

        // A button pressed from the keyboard goes with the view it was on, and
        // Esc still works after it.
        lesson.open_check();
        cube::systest::show_cube(knocked());
        lesson.expect(LessonCheck::EarlierBroke);
        for (int i = 0; i < 20 && app.focus_name() != "check.again"; ++i) {
            app.key(Qt::Key_Tab);
        }
        REQUIRE(app.focus_name() == "check.again");
        app.press_focused();
        lesson.await_camera();
        app.key(Qt::Key_Escape);
        app.pump(120);
        expect_lesson();

        // Done has one button, which is the way back, and Esc is another.
        lesson.open_check();
        cube::systest::show_cube(Cube::solved());
        lesson.expect(LessonCheck::Done);
        app.key(Qt::Key_Escape);
        app.pump(120);
        CHECK(lesson.panel().isEmpty());
        CHECK(lesson.celebrating());
        lesson.expect_quiet();
    }
}

TEST_CASE("check my cube leaves the person's own solve alone, and lets go of the camera",
          "[system][learn][check]") {
    App& app = App::fresh(App::Start::elsewhere);
    auto& solve = app.runtime().solve();
    solve.solveCube(cube::systest::scramble(61));
    REQUIRE(app.wait_for([&]() { return !solve.isSolving(); }, 180'000));
    const Cube own = solve.currentCube();

    Lesson lesson(app, cube::systest::kPhone, LearnController::Daisy);
    lesson.open_check();
    app.key(Qt::Key_Escape);
    app.pump(120);
    CHECK(lesson.panel().isEmpty());
    CHECK(lesson.check().answer() == LessonCheck::None);
    REQUIRE(app.wait_for([&]() { return !FakeCamera::instance().capturing(); }));

    lesson.open_check();
    cube::systest::show_cube(Cube::solved());
    lesson.expect(LessonCheck::Done);
    CHECK_FALSE(solve.isSolving());
    CHECK(solve.currentCube() == own);
    lesson.expect_quiet();
}

// Not a test: pictures of each answer, to look at, in the folder the system
// tests write theirs to. cube_system_tests "[check-shot]"
TEST_CASE("pictures of check my cube", "[.check-shot]") {
    struct Window {
        const char* name;
        QSize size;
    };
    struct Scene {
        const char* name;
        LearnController::Lesson lesson;
        LessonCheck::Answer answer;
        Cube cube;
    };
    // The white cross made and no corner yet; and the same lesson's cube from
    // before it was done.
    const Cube crossed = nearly(LessonId::WhiteCorners);
    const std::vector<Scene> scenes = {
        {"done", LearnController::WhiteCross, LessonCheck::Done, crossed},
        {"nearly", LearnController::WhiteCorners, LessonCheck::Nearly, crossed},
        {"nearly-yellow-cross", LearnController::YellowCross, LessonCheck::Nearly,
         nearly(LessonId::YellowCross)},
        {"nearly-middle", LearnController::MiddleLayer, LessonCheck::Nearly,
         nearly(LessonId::MiddleLayer)},
        {"wrong-place", LearnController::WhiteCorners, LessonCheck::Nearly,
         nearly(LessonId::WhiteCorners, true)},
        {"turned-whole-cube", LearnController::TwistCorners3, LessonCheck::Nearly,
         turned_round_in_the_twist()},
        // One corner short of the layer before, which its six sides settle: the
        // learner's cube is shown. A cube one turn from solved they do not, and
        // then the picture is of what the lesson makes.
        {"came-loose", LearnController::MiddleLayer, LessonCheck::EarlierBroke, crossed},
        {"came-loose-unsure", LearnController::TwistCorners3, LessonCheck::EarlierBroke, knocked()},
        {"not-ready", LearnController::MiddleLayer, LessonCheck::EarlierBroke,
         cube::systest::scramble(62)},
        {"solved", LearnController::TwistCorners3, LessonCheck::Done, Cube::solved()},
    };

    App& app = App::fresh(App::Start::elsewhere, App::Scene3D::full);
    for (const Window& window :
         {Window{"phone", cube::systest::kPhone}, Window{"wide", QSize(1180, 820)},
          Window{"upright", QSize(820, 1180)}}) {
        const QString on = QString::fromLatin1(window.name);
        {
            Lesson lesson(app, window.size, LearnController::WhiteCross);
            lesson.open_check();
            cube::systest::show_sides(crossed, 3);
            cube::systest::show_side(cube::test::outside_view(crossed, cube::solver::Face::R),
                                     100'000);
            REQUIRE(app.wait_for([&]() { return app.runtime().directScan().sidesRead() == 4; },
                                 60'000));
            app.pump(600);
            app.shot("check-" + on + "-looking");
            lesson.call("closeLessonPanel");
            FakeCamera::instance().clear_script();
            FakeCamera::instance().play(cube::test::room({640, 360}));
            app.pump(300);
        }
        for (const Scene& scene : scenes) {
            Lesson lesson(app, window.size, scene.lesson);
            lesson.open_check();
            cube::systest::show_cube(scene.cube);
            lesson.expect(scene.answer);
            app.park_pointer();
            app.pump(900);
            app.shot("check-" + on + "-" + scene.name);
            lesson.call("closeLessonPanel");
        }
        {
            Lesson lesson(app, window.size, LearnController::WhiteSide2);
            lesson.open_check();
            const auto drill = cube::teach::make_drill(LessonId::WhiteSide2, 2);
            REQUIRE(drill.has_value());
            show_two_by_two(drill->start);
            lesson.expect(LessonCheck::Nearly);
            app.pump(900);
            app.shot("check-" + on + "-nearly-2x2");
            lesson.call("closeLessonPanel");
        }
        {
            Lesson lesson(app, window.size, LearnController::Daisy);
            lesson.check().setPatience({.for_first_side = 2s, .for_next_side = 2s});
            lesson.open_check();
            lesson.expect(LessonCheck::Unseen);
            app.park_pointer();
            app.pump(300);
            app.shot("check-" + on + "-couldnt-see");
            lesson.call("closeLessonPanel");
        }
    }
    app.set_theme("dark");
    {
        Lesson lesson(app, cube::systest::kPhone, LearnController::WhiteCorners);
        lesson.open_check();
        cube::systest::show_cube(crossed);
        lesson.expect(LessonCheck::Nearly);
        app.pump(900);
        app.shot("check-phone-nearly-dark");
        lesson.call("closeLessonPanel");
    }
    app.set_theme("light");
}

TEST_CASE("choosing another lesson from the path beside it ends the check",
          "[system][learn][check]") {
    App& app = App::fresh(App::Start::elsewhere);
    Lesson lesson(app, cube::systest::kDesktop, LearnController::Daisy);
    lesson.open_check();
    lesson.press("lesson.row3");
    CHECK(app.runtime().controllers().learn.lesson() == LearnController::WhiteCross);
    CHECK(lesson.panel().isEmpty());
    CHECK(lesson.check().answer() == LessonCheck::None);
    REQUIRE(app.wait_for([&]() { return !FakeCamera::instance().capturing(); }));
    lesson.expect_quiet();
}

TEST_CASE("the permission screen comes back to the check, allowed or not",
          "[system][learn][check]") {
    App& app = App::fresh(App::Start::elsewhere);
    Lesson lesson(app, cube::systest::kPhone, LearnController::WhiteCross);
    lesson.open_check();

    // As on a phone, which has to ask first. AppState does this itself where the
    // platform asks (useLessonCamera); a computer does not, so it is staged.
    const auto ask = [&]() {
        REQUIRE(app.app_state().setProperty("lessonCamera", QString()));
        REQUIRE(app.app_state().setProperty("lessonCameraWanted", QStringLiteral("scan")));
        REQUIRE(app.app_state().setProperty("permissionFor", QStringLiteral("lesson")));
        REQUIRE(app.app_state().setProperty("screen", QStringLiteral("permission")));
        app.pump(200);
    };
    ask();
    lesson.call("declinePermission");
    lesson.expect(LessonCheck::Unseen);
    CHECK(lesson.check().why() == LessonCheck::NotAllowed);
    CHECK(lesson.text("check.message") ==
          QStringLiteral(u"The camera is necessary to see your cube. Press “Try again”. Then let "
                         u"the app use the camera."));

    lesson.press("check.tryAgain");
    lesson.await_camera();
    ask();
    lesson.call("proceedToScan");
    lesson.await_camera();
    CHECK(lesson.shown("check.camera"));
    lesson.expect_quiet();
}

TEST_CASE("a visit to Settings comes back to the check as it was", "[system][learn][check]") {
    App& app = App::fresh(App::Start::elsewhere);
    Lesson lesson(app, cube::systest::kPhone, LearnController::TwistCorners3);
    lesson.open_check();

    // While looking: the camera stops, and starts again on the way back.
    lesson.call("openSettings");
    REQUIRE(app.wait_for([&]() { return !app.runtime().directScan().running(); }));
    lesson.call("closeSettings");
    lesson.await_camera();
    cube::systest::show_cube(Cube::solved());
    lesson.expect(LessonCheck::Done);

    // With the answer up: it is still up, and the camera stays off.
    lesson.call("openSettings");
    app.pump(120);
    lesson.call("closeSettings");
    app.pump(300);
    CHECK(lesson.check().answer() == LessonCheck::Done);
    CHECK(lesson.shown("check.carryOn"));
    CHECK_FALSE(app.runtime().directScan().running());
    CHECK_FALSE(app.runtime().directScan().starting());
    lesson.press("check.carryOn");
    lesson.expect_quiet();
}
