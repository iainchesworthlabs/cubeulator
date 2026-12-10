// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// Learn, in the real app: the path and the lesson, with every control on them
// pressed in both layouts (path_reach.cpp is what the reach gate wants seen).

#include "app.hpp"
#include "diagnostics.hpp"

#include "app_runtime.hpp"
#include "learn/cards/learner_store.hpp"
#include "learn/path/learn_controller.hpp"

#include <cube/learner/learner.hpp>
#include <cube/teach/teach.hpp>

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include <QByteArray>
#include <QCoreApplication>
#include <QMetaObject>
#include <QQuickItem>
#include <QQuickWindow>
#include <QRectF>
#include <QString>
#include <QVariant>

#include <cstdint>
#include <functional>

namespace {

using cube::app::LearnController;
using cube::systest::App;
using cube::systest::Layout;

[[nodiscard]] QSize size_for(Layout layout) {
    return layout == Layout::wide ? cube::systest::kDesktop : cube::systest::kPhone;
}

[[nodiscard]] constexpr std::uint32_t bit(LearnController::Lesson lesson) {
    return 1U << static_cast<unsigned>(lesson);
}

constexpr std::uint32_t kEveryLesson = (1U << cube::teach::kLessonCount) - 1U;

[[nodiscard]] LearnController& learn(App& app) {
    return app.runtime().controllers().learn;
}

// The learner with these lessons ticked and this one last open. The app is one
// for the whole run, so every case says where it starts from.
void set_learner(App& app, std::uint32_t ticked, LearnController::Lesson last) {
    auto& store = app.runtime().controllers().learners;
    cube::teach::Learner learner = store.currentLearner();
    learner.ticked = ticked;
    learner.last = static_cast<cube::teach::LessonId>(last);
    store.update(learner);
    learn(app).endCelebration();
    learn(app).setCourse(last >= LearnController::Meet2 ? LearnController::Cube2
                                                        : LearnController::Cube3);
}

[[nodiscard]] bool is_ticked(App& app, LearnController::Lesson lesson) {
    return (app.runtime().controllers().learners.currentLearner().ticked & bit(lesson)) != 0U;
}

void wait_for_screen(App& app, const char* name) {
    INFO("waiting for the " << name << " screen");
    REQUIRE(app.wait_for([&]() { return app.screen() == name; }));
    app.pump(120);
}

void wait_for_lesson(App& app, LearnController::Lesson lesson) {
    INFO("waiting for lesson " << static_cast<int>(lesson));
    REQUIRE(
        app.wait_for([&]() { return app.screen() == "lesson" && learn(app).lesson() == lesson; }));
    app.pump(120);
}

void wait_for_control(App& app, const char* name) {
    INFO("waiting for " << name);
    REQUIRE(app.wait_for([&]() { return app.find(name) != nullptr; }));
    // Long enough for the reach gate to see what is on screen with it.
    app.pump(150);
}

[[nodiscard]] QString text_of(App& app, const char* name) {
    QQuickItem* item = app.find(name);
    INFO("no visible item named " << name);
    REQUIRE(item != nullptr);
    return item->property("text").toString();
}

[[nodiscard]] QString panel(App& app) {
    return app.app_state().property("lessonPanel").toString();
}

[[nodiscard]] QRectF box_of(App& app, const char* name) {
    QQuickItem* item = app.find(name);
    INFO("no visible item named " << name);
    REQUIRE(item != nullptr);
    return item->mapRectToScene(item->boundingRect());
}

// The first item under `from` that is of a QML type, `from` included.
[[nodiscard]] QQuickItem* first_of(QQuickItem* from, const char* type) {
    if (QByteArray(from->metaObject()->className()).startsWith(type)) {
        return from;
    }
    for (QQuickItem* child : from->childItems()) {
        if (QQuickItem* found = first_of(child, type)) {
            return found;
        }
    }
    return nullptr;
}

// Every drawing on show is of the cube the course is about, and has room.
// Returns how many there are.
int expect_drawings_of(App& app, int size) {
    int count = 0;
    const std::function<void(QQuickItem*)> look = [&](QQuickItem* item) {
        if (QByteArray(item->metaObject()->className()).startsWith("LessonArt") &&
            item->isVisible()) {
            INFO("the drawing " << item->property("drawing").toString().toStdString());
            CHECK(item->property("cubeSize").toInt() == size);
            CHECK(item->width() >= 90);
            CHECK(item->height() >= 60);
            ++count;
        }
        for (QQuickItem* child : item->childItems()) {
            look(child);
        }
    };
    look(app.screen_item());
    return count;
}

// The path on show, with the learner as given.
App& at_path(Layout layout, std::uint32_t ticked = 0U,
             LearnController::Lesson last = LearnController::Meet3) {
    App& app = App::fresh(App::Start::elsewhere);
    set_learner(app, ticked, last);
    app.resize(size_for(layout));
    app.go("learn");
    app.pump(120);
    return app;
}

void expect_no_qml_warnings() {
    const auto warnings = cube::systest::take_qml_warnings();
    for (const auto& warning : warnings) {
        UNSCOPED_INFO(warning.where.toStdString() << ": " << warning.message.toStdString());
    }
    CHECK(warnings.empty());
}

}  // namespace

TEST_CASE("Learn opens the path from Home, and back leads home", "[system][learn]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = App::fresh();
        set_learner(app, 0U, LearnController::Meet3);
        app.resize(size_for(layout));

        app.click("launch.learn");
        wait_for_screen(app, "learn");
        CHECK(app.find("learn.path") != nullptr);
        app.click("learn.back");
        wait_for_screen(app, "launch");
    }
}

TEST_CASE("the switch chooses the course, and the path lists its lessons", "[system][learn]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_path(layout);
        static_cast<void>(cube::systest::take_qml_warnings());
        wait_for_control(app, "learn.row9");
        CHECK(app.find("learn.row10") == nullptr);
        CHECK(app.find("learn.course3")->property("checked").toBool());

        app.click("learn.course2");
        REQUIRE(app.wait_for([&]() { return app.find("learn.row5") == nullptr; }));
        CHECK(learn(app).course() == LearnController::Cube2);
        wait_for_control(app, "learn.row4");
        CHECK(app.find("learn.course2")->property("checked").toBool());
        CHECK_FALSE(app.find("learn.course3")->property("checked").toBool());

        app.click("learn.course3");
        wait_for_control(app, "learn.row9");
        CHECK(learn(app).course() == LearnController::Cube3);
        expect_no_qml_warnings();
    }
}

TEST_CASE("a step of the path opens its lesson, and back leads to the path", "[system][learn]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_path(layout);
        wait_for_control(app, "learn.row2");

        app.click("learn.row2");
        wait_for_lesson(app, LearnController::Daisy);
        CHECK(text_of(app, "lesson.title") == qtTrId("learn.lesson.daisy.title"));
        app.click("lesson.back");
        wait_for_screen(app, "learn");

        // By the keys: Tab to a step, Down to the one after, Return to open it,
        // and Esc to come back.
        for (int i = 0; i < 20 && app.focus_name() != "learn.row3"; ++i) {
            app.key(Qt::Key_Tab);
        }
        REQUIRE(app.focus_name() == "learn.row3");
        app.key(Qt::Key_Down);
        CHECK(app.focus_name() == "learn.row4");
        app.key(Qt::Key_Up);
        CHECK(app.focus_name() == "learn.row3");
        app.press_focused();
        wait_for_lesson(app, LearnController::WhiteCross);
        app.key(Qt::Key_Escape);
        wait_for_screen(app, "learn");
    }
}

TEST_CASE("every step of both paths opens its lesson", "[system][learn]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_path(layout);
        static_cast<void>(cube::systest::take_qml_warnings());
        const struct {
            LearnController::Lesson first;
            int steps;
        } courses[] = {{LearnController::Meet3, 9}, {LearnController::Meet2, 4}};
        for (const auto& course : courses) {
            set_learner(app, 0U, course.first);
            for (int place = 1; place <= course.steps; ++place) {
                const QString row = QStringLiteral("learn.row%1").arg(place);
                INFO(row.toStdString());
                app.go("learn");
                app.pump(120);
                app.click(row);
                wait_for_lesson(app,
                                static_cast<LearnController::Lesson>(course.first + place - 1));
            }
        }

        // And of the path beside a lesson, where there is one.
        if (layout == Layout::wide) {
            REQUIRE(QMetaObject::invokeMethod(
                &app.app_state(), "openLesson",
                Q_ARG(QVariant, QVariant(static_cast<int>(LearnController::TwistCorners3)))));
            wait_for_lesson(app, LearnController::TwistCorners3);
            for (int place = 1; place <= 9; ++place) {
                const QString row = QStringLiteral("lesson.row%1").arg(place);
                INFO(row.toStdString());
                app.click(row);
                wait_for_lesson(app, static_cast<LearnController::Lesson>(place - 1));
            }
        }
        expect_no_qml_warnings();
    }
}

TEST_CASE("when wide, the lesson the learner is up to is beside the path", "[system][learn]") {
    App& app = at_path(Layout::wide);
    wait_for_control(app, "learn.start");
    CHECK(text_of(app, "learn.upNext") == qtTrId("learn.lesson.meet3.title"));
    CHECK(text_of(app, "learn.start") == qtTrId("learn.path.start"));

    set_learner(app, bit(LearnController::Meet3) | bit(LearnController::Daisy),
                LearnController::WhiteCross);
    app.pump(150);
    CHECK(text_of(app, "learn.upNext") == qtTrId("learn.lesson.whiteCross.title"));
    CHECK(text_of(app, "learn.start") == qtTrId("common.carryOn"));
    app.click("learn.start");
    wait_for_lesson(app, LearnController::WhiteCross);

    // A narrow window has the path alone.
    app.app_state().setProperty("screen", "learn");
    app.resize(cube::systest::kPhone);
    app.pump(150);
    CHECK(app.find("learn.start") == nullptr);
    CHECK(app.find("learn.path") != nullptr);
}

TEST_CASE("Check, Help and Practise open over a lesson, and back closes them", "[system][learn]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_path(layout);
        wait_for_control(app, "learn.row2");
        app.click("learn.row2");
        wait_for_lesson(app, LearnController::Daisy);

        const struct {
            const char* button;
            const char* panel;
        } ways[] = {{"lesson.check", "check"}, {"lesson.help", "help"}, {"lesson.drill", "drill"}};
        for (const auto& way : ways) {
            INFO(way.button);
            app.click(way.button);
            CHECK(panel(app) == way.panel);
            app.pump(150);
            // The panel covers the lesson: nothing under it can be pressed.
            CHECK(app.find(way.button) == nullptr);

            app.click("lesson.back");
            CHECK(panel(app).isEmpty());
            REQUIRE(app.screen() == "lesson");
            wait_for_control(app, way.button);
        }
        // Esc closes a panel too, and then the lesson.
        app.click("lesson.help");
        app.pump(80);
        app.key(Qt::Key_Escape);
        CHECK(panel(app).isEmpty());
        CHECK(app.screen() == "lesson");
        app.key(Qt::Key_Escape);
        wait_for_screen(app, "learn");
    }
}

TEST_CASE("I've done it ticks the lesson, celebrates and offers the next", "[system][learn]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_path(layout);
        static_cast<void>(cube::systest::take_qml_warnings());
        wait_for_control(app, "learn.row2");
        app.click("learn.row2");
        wait_for_lesson(app, LearnController::Daisy);
        CHECK(app.find("lesson.next") == nullptr);

        app.click("lesson.done");
        CHECK(is_ticked(app, LearnController::Daisy));
        wait_for_control(app, "lesson.celebrate.next");
        CHECK(text_of(app, "lesson.celebrate.headline") == qtTrId("learn.lesson.wellDone"));
        CHECK(app.find("lesson.celebrate.otherCourse") == nullptr);
        CHECK(app.find("lesson.check") == nullptr);
        app.click("lesson.celebrate.next");
        wait_for_lesson(app, LearnController::WhiteCross);
        CHECK(learn(app).celebrating() == -1);

        // The daisy again, done now: Next lesson where I've done it was.
        app.click("lesson.back");
        wait_for_screen(app, "learn");
        wait_for_control(app, "learn.row2");
        app.click("learn.row2");
        wait_for_lesson(app, LearnController::Daisy);
        CHECK(app.find("lesson.done") == nullptr);
        CHECK(app.find("lesson.ticked") != nullptr);
        app.click("lesson.next");
        wait_for_lesson(app, LearnController::WhiteCross);

        // Back from a celebration is the path, as from the lesson.
        app.click("lesson.done");
        wait_for_control(app, "lesson.celebrate.path");
        app.click("lesson.back");
        wait_for_screen(app, "learn");
        CHECK(learn(app).celebrating() == -1);

        // And so is All lessons.
        wait_for_control(app, "learn.row4");
        app.click("learn.row4");
        wait_for_lesson(app, LearnController::WhiteCorners);
        app.click("lesson.done");
        wait_for_control(app, "lesson.celebrate.path");
        app.click("lesson.celebrate.path");
        wait_for_screen(app, "learn");
        CHECK(learn(app).celebrating() == -1);
        expect_no_qml_warnings();
    }
}

TEST_CASE("finishing a course gets the bigger celebration, and offers the other",
          "[system][learn]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        constexpr std::uint32_t kAllButTheLast = bit(LearnController::Meet2) |
                                                 bit(LearnController::WhiteSide2) |
                                                 bit(LearnController::PlaceCorners2);
        App& app = at_path(layout, kAllButTheLast, LearnController::TwistCorners2);
        static_cast<void>(cube::systest::take_qml_warnings());
        wait_for_control(app, "learn.row4");
        app.click("learn.row4");
        wait_for_lesson(app, LearnController::TwistCorners2);

        app.click("lesson.done");
        wait_for_control(app, "lesson.celebrate.otherCourse");
        CHECK(text_of(app, "lesson.celebrate.headline") == qtTrId("learn.course.cube2.done"));
        CHECK(app.find("lesson.celebrate.next") == nullptr);
        // The crowned cube is the 2x2 that was solved.
        CHECK(expect_drawings_of(app, 2) == 1);
        app.click("lesson.celebrate.otherCourse");
        wait_for_screen(app, "learn");
        CHECK(learn(app).course() == LearnController::Cube3);

        // The finished course says so on the path.
        wait_for_control(app, "learn.course2");
        app.click("learn.course2");
        app.pump(200);
        if (layout == Layout::wide) {
            CHECK(text_of(app, "learn.upNext") == qtTrId("learn.course.cube2.done"));
            CHECK(app.find("learn.start") == nullptr);
            wait_for_control(app, "learn.courseDone");
            CHECK(expect_drawings_of(app, 2) == 1);
            wait_for_control(app, "learn.otherCourse");
            app.click("learn.otherCourse");
            CHECK(learn(app).course() == LearnController::Cube3);
        } else {
            CHECK(app.find_text(qtTrId("learn.course.cube2.done")) != nullptr);
        }

        // With both courses done there is no other to offer.
        set_learner(app, kEveryLesson & ~bit(LearnController::TwistCorners2),
                    LearnController::TwistCorners2);
        app.pump(150);
        wait_for_control(app, "learn.row4");
        app.click("learn.row4");
        wait_for_lesson(app, LearnController::TwistCorners2);
        app.click("lesson.done");
        wait_for_control(app, "lesson.celebrate.path");
        CHECK(app.find("lesson.celebrate.otherCourse") == nullptr);
        app.click("lesson.celebrate.path");
        wait_for_screen(app, "learn");
        CHECK(app.find("learn.otherCourse") == nullptr);
        expect_no_qml_warnings();
    }
}

TEST_CASE("two turns on the cube finish Meet your cube", "[system][learn]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_path(layout);
        static_cast<void>(cube::systest::take_qml_warnings());
        wait_for_control(app, "learn.row1");
        app.click("learn.row1");
        wait_for_lesson(app, LearnController::Meet3);
        // Nothing to check, ask help with or practise.
        CHECK(app.find("lesson.check") == nullptr);
        CHECK(app.find("lesson.help") == nullptr);
        CHECK(app.find("lesson.drill") == nullptr);
        CHECK(app.find("lesson.done") != nullptr);
        QQuickItem* turnable = app.find("lesson.turnable");
        REQUIRE(turnable != nullptr);
        // On a phone the cube takes the whole width, to be swiped.
        if (layout == Layout::narrow) {
            CHECK(box_of(app, "learn.cube.area").width() >= cube::systest::kPhone.width() - 8);
        }

        // The cube's keys work with the keyboard on the lesson, not only once
        // Tab has reached the cube.
        const auto turning = [&]() { return turnable->property("turning").toBool(); };
        const auto turn = [&](Qt::Key key, Qt::KeyboardModifiers modifiers = Qt::NoModifier) {
            app.key(key, modifiers);
            REQUIRE(app.wait_for([&]() { return !turning(); }));
            app.pump(60);
        };
        turn(Qt::Key_R, Qt::ShiftModifier);  // right down, which is not asked for
        turn(Qt::Key_U);
        CHECK_FALSE(is_ticked(app, LearnController::Meet3));

        // The arrow keys still scroll the words.
        QQuickItem* words = app.find("lesson.words");
        REQUIRE(words != nullptr);
        REQUIRE(words->property("contentHeight").toDouble() > words->height());
        app.key(Qt::Key_Down);
        CHECK(words->property("contentY").toDouble() > 0);

        // From a button as well; a shortcut is not a turn.
        for (int i = 0; i < 30 && app.focus_name() != "lesson.done"; ++i) {
            app.key(Qt::Key_Tab);
        }
        REQUIRE(app.focus_name() == "lesson.done");
        app.key(Qt::Key_R, Qt::ControlModifier);
        CHECK_FALSE(turning());
        CHECK_FALSE(is_ticked(app, LearnController::Meet3));
        // The second turn the lesson asks for: right up.
        app.key(Qt::Key_R);
        REQUIRE(app.wait_for([&]() { return is_ticked(app, LearnController::Meet3); }));
        wait_for_control(app, "lesson.celebrate.next");
        app.click("lesson.celebrate.next");
        wait_for_lesson(app, LearnController::Daisy);

        // I've done it does as well.
        set_learner(app, 0U, LearnController::Meet3);
        app.go("learn");
        wait_for_control(app, "learn.row1");
        app.click("learn.row1");
        wait_for_lesson(app, LearnController::Meet3);
        app.click("lesson.done");
        CHECK(is_ticked(app, LearnController::Meet3));
        expect_no_qml_warnings();
    }
}

TEST_CASE("a lesson's cube can be looked round, by dragging and with the keys", "[system][learn]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_path(layout);
        wait_for_control(app, "learn.row2");
        app.click("learn.row2");
        wait_for_lesson(app, LearnController::Daisy);
        QQuickItem* cube = app.find("lesson.cube");
        REQUIRE(cube != nullptr);
        app.drag(cube, QPoint(60, 20));

        const double yaw = cube->property("viewYaw").toDouble();
        const double pitch = cube->property("viewPitch").toDouble();
        cube->forceActiveFocus(Qt::TabFocusReason);
        app.key(Qt::Key_Left);
        CHECK(cube->property("viewYaw").toDouble() == yaw + 30);
        app.key(Qt::Key_Right);
        CHECK(cube->property("viewYaw").toDouble() == yaw);
        app.key(Qt::Key_Down);
        CHECK(cube->property("viewPitch").toDouble() == pitch - 30);
        // No further than from straight above.
        for (int i = 0; i < 8; ++i) {
            app.key(Qt::Key_Up);
        }
        CHECK(cube->property("viewPitch").toDouble() == 90);
        app.key(Qt::Key_Escape);
        wait_for_screen(app, "learn");
    }
}

TEST_CASE("when wide, the path stays beside a lesson and opens another", "[system][learn]") {
    App& app = at_path(Layout::wide);
    static_cast<void>(cube::systest::take_qml_warnings());
    wait_for_control(app, "learn.row2");
    app.click("learn.row2");
    wait_for_lesson(app, LearnController::Daisy);
    wait_for_control(app, "lesson.path");

    app.click("lesson.row4");
    wait_for_lesson(app, LearnController::WhiteCorners);
    CHECK(text_of(app, "lesson.title") == qtTrId("learn.lesson.whiteCorners.title"));

    // A path that has been scrolled stays where it is when a step in view is
    // chosen.
    QQuickItem* path = app.find("lesson.path");
    REQUIRE(path != nullptr);
    path->setProperty("contentY", 100.0);
    app.pump(80);
    app.click("lesson.row5");
    wait_for_lesson(app, LearnController::MiddleLayer);
    CHECK(path->property("contentY").toDouble() == 100.0);

    app.resize(cube::systest::kPhone);
    app.pump(150);
    CHECK(app.find("lesson.path") == nullptr);
    expect_no_qml_warnings();
}

TEST_CASE("a lesson lays itself out for the room there is", "[system][learn][layout]") {
    App& app = at_path(Layout::narrow);
    wait_for_control(app, "learn.row2");
    app.click("learn.row2");
    wait_for_lesson(app, LearnController::Daisy);
    QQuickItem* cube = app.find("lesson.cube");
    REQUIRE(cube != nullptr);

    const struct {
        const char* what;
        QSize size;
        bool path;    // down the leading side
        bool beside;  // the words beside the cube, not under it
    } rooms[] = {
        {"a phone", {390, 844}, false, false},
        {"an iPad held upright", {834, 1210}, true, false},
        {"an iPad on its side", {1210, 834}, true, true},
        {"a desktop window", {900, 640}, true, true},
        {"the smallest window", {360, 560}, false, false},
        {"a phone again", {390, 844}, false, false},
    };
    for (const auto& room : rooms) {
        INFO(room.what);
        app.resize(room.size);
        app.pump(150);
        CHECK((app.find("lesson.path") != nullptr) == room.path);
        const QRectF stage = box_of(app, "lesson.stage");
        const QRectF words = box_of(app, "lesson.words");
        if (room.beside) {
            CHECK(words.right() <= stage.left() + 0.5);
        } else {
            CHECK(stage.bottom() <= words.top() + 0.5);
        }
        if (room.path) {
            CHECK(box_of(app, "lesson.path").right() <= words.left() + 0.5);
        }
        // Check and Help at the very bottom, under the thumbs.
        const QRectF check = box_of(app, "lesson.check");
        CHECK(check.bottom() >= room.size.height() - 20);
        CHECK(check.bottom() <= room.size.height());
        CHECK(box_of(app, "lesson.help").top() == check.top());
        // And each button's words on one line.
        for (const char* name : {"lesson.drill", "lesson.done", "lesson.help", "lesson.check"}) {
            INFO(name);
            QQuickItem* button = app.find(name);
            REQUIRE(button != nullptr);
            const QQuickItem* label = first_of(button, "QQuickText");
            REQUIRE(label != nullptr);
            CHECK(label->property("lineCount").toInt() == 1);
        }
        // The same cube, moved: turning an iPad does not make it again.
        CHECK(app.find("lesson.cube") == cube);
    }
}

TEST_CASE("the arrow keys scroll a lesson's words", "[system][learn]") {
    App& app = at_path(Layout::narrow);
    wait_for_control(app, "learn.row2");
    app.click("learn.row2");
    wait_for_lesson(app, LearnController::Daisy);
    QQuickItem* words = app.find("lesson.words");
    REQUIRE(words != nullptr);
    REQUIRE(words->property("contentHeight").toDouble() > words->height());
    app.key(Qt::Key_Down);
    CHECK(words->property("contentY").toDouble() > 0);
    app.key(Qt::Key_Up);
    CHECK(words->property("contentY").toDouble() == 0);
}

TEST_CASE("every lesson opens with its words and nothing to complain of", "[system][learn]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_path(layout);
        static_cast<void>(cube::systest::take_qml_warnings());
        for (int number = 0; number < static_cast<int>(cube::teach::kLessonCount); ++number) {
            INFO("lesson " << number);
            REQUIRE(QMetaObject::invokeMethod(&app.app_state(), "openLesson",
                                              Q_ARG(QVariant, QVariant(number))));
            wait_for_lesson(app, static_cast<LearnController::Lesson>(number));
            // An id on show is a string that was never written.
            CHECK_FALSE(text_of(app, "lesson.title").startsWith("learn."));
            CHECK(app.find("lesson.words") != nullptr);
            // Every lesson but meeting the 2x2 has a drawing.
            const int size = number >= LearnController::Meet2 ? 2 : 3;
            CHECK((expect_drawings_of(app, size) > 0) == (number != LearnController::Meet2));
        }
        expect_no_qml_warnings();
    }
}

TEST_CASE("with less motion the celebration is a still picture", "[system][learn]") {
    App& app = at_path(Layout::narrow);
    app.settings_state().setProperty("motion", "reduced");
    wait_for_control(app, "learn.row2");
    app.click("learn.row2");
    wait_for_lesson(app, LearnController::Daisy);
    app.click("lesson.done");
    QQuickItem* art = app.find("lesson.celebrate.art");
    REQUIRE(art != nullptr);
    QQuickItem* drawing = first_of(art, "ArtCelebration");
    REQUIRE(drawing != nullptr);
    // Its pieces are where they land from the start.
    CHECK(drawing->property("progress").toDouble() == 1.0);
}
