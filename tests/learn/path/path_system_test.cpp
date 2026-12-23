// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// Learn, in the real app: the path and the lesson, with every control on them
// pressed in both layouts (path_reach.cpp is what the reach gate wants seen).

#include "app.hpp"
#include "diagnostics.hpp"

#include "app_runtime.hpp"
#include "learn/cards/learner_store.hpp"
#include "learn/path/learn_controller.hpp"
#include "learn/speech/read_aloud.hpp"

#include <cube/learner/learner.hpp>
#include <cube/teach/teach.hpp>

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include <QByteArray>
#include <QCoreApplication>
#include <QJSValue>
#include <QMetaObject>
#include <QQuickItem>
#include <QQuickWindow>
#include <QRectF>
#include <QString>
#include <QStringList>
#include <QVariant>
#include <QVariantList>
#include <QVariantMap>

#include <algorithm>
#include <cstdint>
#include <functional>
#include <string>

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

TEST_CASE("Cube words says what a move is, from a step that names one", "[system][learn]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_path(layout);
        static_cast<void>(cube::systest::take_qml_warnings());
        REQUIRE(QMetaObject::invokeMethod(
            &app.app_state(), "openLesson",
            Q_ARG(QVariant, QVariant(static_cast<int>(LearnController::WhiteCorners)))));
        wait_for_lesson(app, LearnController::WhiteCorners);

        app.click("lesson.whatMove");
        wait_for_control(app, "words.sheet");
        // The lesson's own move is first, and is not there twice.
        const QRectF lift = box_of(app, "words.pattern.lift");
        CHECK(lift.top() < box_of(app, "words.word.corner").top());
        CHECK(box_of(app, "words.word.corner").top() < box_of(app, "words.pattern.twist").top());
        CHECK(text_of(app, "words.use.lift") == qtTrId("learn.pattern.lift.use"));

        // The arrow keys scroll it, and Tab stays in it.
        QQuickItem* page = app.find("words.page");
        REQUIRE(page != nullptr);
        app.key(Qt::Key_Down);
        CHECK(page->property("contentY").toDouble() > 0);
        app.key(Qt::Key_Up);
        CHECK(page->property("contentY").toDouble() == 0);
        for (int i = 0; i < 4; ++i) {
            app.key(Qt::Key_Tab);
            CHECK(app.focus_name().startsWith("words."));
        }
        // Read aloud, and to stop (which leaves the learner not read to).
        app.click("words.speak");
        app.click("words.speak");
        app.click("words.close");
        CHECK(app.find("words.sheet") == nullptr);
        CHECK(app.screen() == "lesson");
        expect_no_qml_warnings();
    }
}

TEST_CASE("Cube words opens over Help and Practise, and leaves them as they were",
          "[system][learn]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_path(layout);
        REQUIRE(QMetaObject::invokeMethod(
            &app.app_state(), "openLesson",
            Q_ARG(QVariant, QVariant(static_cast<int>(LearnController::MiddleLayer)))));
        wait_for_lesson(app, LearnController::MiddleLayer);
        for (const char* way : {"lesson.help", "lesson.drill"}) {
            INFO(way);
            wait_for_control(app, way);
            app.click(way);
            app.pump(150);
            const QString up = panel(app);
            REQUIRE_FALSE(up.isEmpty());
            app.click("lesson.cubeWords");
            wait_for_control(app, "words.sheet");
            CHECK(app.find("words.pattern.slideRight") != nullptr);
            CHECK(app.find("words.pattern.slideLeft") != nullptr);
            // Esc closes only the words, and then the panel.
            app.key(Qt::Key_Escape);
            CHECK(app.find("words.sheet") == nullptr);
            CHECK(panel(app) == up);
            app.key(Qt::Key_Escape);
            CHECK(panel(app).isEmpty());
        }
    }
}

TEST_CASE("Cube words opens from the path, with the words of the course on show",
          "[system][learn]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_path(layout);
        wait_for_control(app, "learn.cubeWords");
        app.click("learn.cubeWords");
        wait_for_control(app, "words.sheet");
        for (const char* name : {"words.word.centre", "words.word.edge", "words.word.petal",
                                 "words.pattern.slideRight", "words.pattern.door"}) {
            INFO(name);
            CHECK(app.find(name) != nullptr);
        }
        app.click("words.close");

        // A 2x2 has only corners and three moves.
        set_learner(app, 0U, LearnController::Meet2);
        app.pump(120);
        app.click("learn.cubeWords");
        wait_for_control(app, "words.sheet");
        CHECK(app.find("words.word.corner") != nullptr);
        CHECK(app.find("words.word.edge") == nullptr);
        CHECK(app.find("words.word.petal") == nullptr);
        CHECK(app.find("words.pattern.lift") != nullptr);
        CHECK(app.find("words.pattern.slideRight") == nullptr);
        app.key(Qt::Key_Escape);
        CHECK(app.find("words.sheet") == nullptr);
        CHECK(app.screen() == "learn");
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

namespace {

// The first lesson, on its turning page.
App& at_turning(Layout layout) {
    App& app = at_path(layout);
    wait_for_control(app, "learn.row1");
    app.click("learn.row1");
    wait_for_lesson(app, LearnController::Meet3);
    wait_for_control(app, "lesson.try");
    app.click("lesson.try");
    wait_for_control(app, "lesson.turnable");
    return app;
}

[[nodiscard]] QQuickItem* practice(App& app) {
    QQuickItem* item = app.find("lesson.practice");
    REQUIRE(item != nullptr);
    return item;
}

// The turn the arrow on the cube shows now ("U1").
[[nodiscard]] QString asked(App& app) {
    return app.find("lesson.turnable")->property("asked").toString();
}

[[nodiscard]] int made(App& app) {
    return practice(app)->property("made").toInt();
}

// The cube has stopped moving, Undo and all.
void wait_for_the_cube(App& app) {
    REQUIRE(app.wait_for([&]() {
        return !app.find("lesson.turnable")->property("turning").toBool() &&
               !practice(app)->property("undoing").toBool();
    }));
    app.pump(80);
}

void press_turn(App& app, const char* button) {
    app.click(button);
    wait_for_the_cube(app);
}

// What is said when the side asked for went the other way, and when another
// side went.
[[nodiscard]] QString wrong_way() {
    return qtTrId("learn.lesson.try.wrongWay");
}
[[nodiscard]] QString wrong_side(const char* place) {
    return qtTrId("learn.lesson.try.wrongSide").arg(qtTrId(place));
}

// Where every sticker of the cube on screen is: its colour, its piece and the
// way it faces, in a fixed order.
[[nodiscard]] QStringList stickers(App& app) {
    QObject* view = qvariant_cast<QObject*>(app.find("lesson.turnable")->property("cube"));
    REQUIRE(view != nullptr);
    QVariant result;
    REQUIRE(QMetaObject::invokeMethod(view, "stickerPlacements", Q_RETURN_ARG(QVariant, result)));
    QStringList all;
    const QVariantList placements = result.value<QJSValue>().toVariant().toList();
    for (const QVariant& entry : placements.isEmpty() ? result.toList() : placements) {
        const QVariantMap sticker = entry.toMap();
        QString one = sticker.value("color").toString();
        for (const char* key : {"cubie", "facing"}) {
            for (const QVariant& part : sticker.value(key).toList()) {
                one += ' ' + QString::number(qRound(part.toDouble()));
            }
        }
        all.append(one);
    }
    REQUIRE(all.size() == 54);
    all.sort();
    return all;
}

}  // namespace

TEST_CASE("meeting the cube shows its pieces first, and then the turning", "[system][learn]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_path(layout);
        static_cast<void>(cube::systest::take_qml_warnings());
        wait_for_control(app, "learn.row1");
        app.click("learn.row1");
        wait_for_lesson(app, LearnController::Meet3);

        // The three pieces, each with a picture; no cube to turn yet, and
        // nothing to check, ask help with or practise.
        for (const char* drawing :
             {"lesson.art.pieceCentre", "lesson.art.pieceEdge", "lesson.art.pieceCorner"}) {
            CHECK(app.find(drawing) != nullptr);
        }
        CHECK(app.find("lesson.turnable") == nullptr);
        CHECK(app.find("lesson.whichCube") == nullptr);
        CHECK(app.find("lesson.check") == nullptr);
        CHECK(app.find("lesson.help") == nullptr);
        CHECK(app.find("lesson.drill") == nullptr);
        CHECK(app.find("lesson.done") == nullptr);
        // The arrow keys scroll the words.
        QQuickItem* words = app.find("lesson.words");
        REQUIRE(words != nullptr);
        if (words->property("contentHeight").toDouble() > words->height()) {
            app.key(Qt::Key_Down);
            CHECK(words->property("contentY").toDouble() > 0);
        }

        // On to the turning, which says outright that it uses the screen's cube.
        app.click("lesson.try");
        wait_for_control(app, "lesson.turnable");
        CHECK(text_of(app, "lesson.whichCube.title") == qtTrId("learn.lesson.useScreen"));
        CHECK(app.find("lesson.words") == nullptr);
        CHECK(text_of(app, "lesson.practice.head") == qtTrId("learn.say.topLeft"));
        CHECK(asked(app) == "U1");
        CHECK(app.find("learn.cube.arrow") != nullptr);
        // Its buttons are there without asking for them, and only these.
        for (const char* turn : {"learn.cube.turn.U1", "learn.cube.turn.U3", "learn.cube.turn.R1",
                                 "learn.cube.turn.R3"}) {
            INFO(turn);
            CHECK(app.find(turn) != nullptr);
        }
        CHECK(app.find("learn.cube.turn.L1") == nullptr);
        CHECK(app.find("learn.cube.buttons") == nullptr);
        // All four in sight with nothing to scroll, and all of what is said,
        // in the window the app opens at as on a phone.
        for (const char* turn : {"learn.cube.turn.U1", "learn.cube.turn.U3", "learn.cube.turn.R1",
                                 "learn.cube.turn.R3"}) {
            INFO(turn);
            CHECK(box_of(app, turn).bottom() <= box_of(app, "lesson.done").top());
        }
        CHECK(app.find("lesson.practice.how") != nullptr);
        // The one asked for is the one filled in.
        CHECK(app.find("learn.cube.turn.U1")->property("variant").toString() == "primary");
        CHECK(app.find("learn.cube.turn.U3")->property("variant").toString() == "secondary");

        // Back to the pieces, by the button, by Back and by Esc; and from there
        // Back leaves the lesson.
        app.click("lesson.pieces");
        wait_for_control(app, "lesson.try");
        app.click("lesson.try");
        wait_for_control(app, "lesson.turnable");
        app.click("lesson.back");
        wait_for_control(app, "lesson.try");
        app.click("lesson.try");
        wait_for_control(app, "lesson.turnable");
        app.key(Qt::Key_Back);
        wait_for_control(app, "lesson.try");
        app.key(Qt::Key_Escape);
        wait_for_screen(app, "learn");
        expect_no_qml_warnings();
    }
}

TEST_CASE("a turn that was not asked for is said to be, and taken back before anything counts",
          "[system][learn]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_turning(layout);
        static_cast<void>(cube::systest::take_qml_warnings());

        const QStringList solved = stickers(app);

        // The wrong way: the top to the right.
        press_turn(app, "learn.cube.turn.U3");
        CHECK(text_of(app, "lesson.practice.head") == wrong_way());
        CHECK(text_of(app, "lesson.practice.how") == qtTrId("learn.lesson.try.wrongHow"));
        CHECK(asked(app) == "U1");
        CHECK(app.find("lesson.undo") != nullptr);

        // Turned back by hand. That is the same turn as the one asked for, and
        // it only puts the cube back: nothing is ticked off.
        press_turn(app, "learn.cube.turn.U1");
        CHECK(made(app) == 0);
        CHECK(app.find("lesson.undo") == nullptr);
        CHECK(text_of(app, "lesson.practice.news") == qtTrId("learn.lesson.try.back"));
        CHECK(text_of(app, "lesson.practice.head") == qtTrId("learn.say.topLeft"));

        // Two wrong ones, and Undo takes back both.
        press_turn(app, "learn.cube.turn.R3");
        CHECK(text_of(app, "lesson.practice.head") == wrong_side("solve.mistake.place.right"));
        CHECK(asked(app) == "R1");
        press_turn(app, "learn.cube.turn.R3");
        press_turn(app, "lesson.undo");
        CHECK(app.find("lesson.undo") == nullptr);
        CHECK(asked(app) == "U1");
        CHECK(made(app) == 0);
        CHECK(stickers(app) == solved);

        // Undo pressed while a second wrong turn is still going round takes
        // that one back as well.
        press_turn(app, "learn.cube.turn.R3");
        app.click("learn.cube.turn.U3");
        app.click("lesson.undo");
        wait_for_the_cube(app);
        CHECK(app.find("lesson.undo") == nullptr);
        CHECK(made(app) == 0);
        CHECK(stickers(app) == solved);

        // The right one counts, and says so.
        press_turn(app, "learn.cube.turn.U1");
        CHECK(made(app) == 1);
        CHECK(text_of(app, "lesson.practice.news") == qtTrId("learn.lesson.try.yes"));
        CHECK(text_of(app, "lesson.practice.head") == qtTrId("learn.say.rightUp"));
        CHECK(asked(app) == "R1");

        // Undoing it is a different turn from the next one, and is said to be.
        press_turn(app, "learn.cube.turn.U3");
        CHECK(text_of(app, "lesson.practice.head") == wrong_side("solve.mistake.place.top"));
        press_turn(app, "lesson.undo");
        CHECK(made(app) == 1);
        CHECK_FALSE(is_ticked(app, LearnController::Meet3));

        // The speaker button reads what is on the card.
        auto& speech = app.runtime().controllers().readAloud;
        app.click("lesson.practice.speak");
        CHECK(speech.reading().contains(qtTrId("learn.say.rightUp")));
        app.click("lesson.practice.speak");
        CHECK_FALSE(speech.wanted());

        press_turn(app, "learn.cube.turn.R1");
        REQUIRE(app.wait_for([&]() { return is_ticked(app, LearnController::Meet3); }));
        // The turn is looked at for a moment, and then comes the celebration,
        // which says to fetch a real cube.
        CHECK(text_of(app, "lesson.practice.head") == qtTrId("learn.lesson.try.done"));
        wait_for_control(app, "lesson.celebrate.next");
        CHECK(text_of(app, "lesson.celebrate.cubeNews") == qtTrId("learn.lesson.nextOwnCube"));
        app.click("lesson.celebrate.next");
        wait_for_lesson(app, LearnController::Daisy);
        CHECK(text_of(app, "lesson.whichCube.title") == qtTrId("learn.lesson.useOwn"));
        expect_no_qml_warnings();
    }
}

TEST_CASE("the keys turn the first lesson's cube from anywhere on it",
          "[system][learn][keyboard]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_turning(layout);
        static_cast<void>(cube::systest::take_qml_warnings());
        // On a phone the cube is big enough to drag a finger across. Not asked
        // where the screen cannot hold a phone's window: macOS keeps a window
        // inside its screen, and a build server's is short.
        if (layout == Layout::narrow && app.window().size() == cube::systest::kPhone) {
            CHECK(box_of(app, "learn.cube.area").width() >= 280);
        }
        const auto turn = [&](Qt::Key key, Qt::KeyboardModifiers modifiers = Qt::NoModifier) {
            app.key(key, modifiers);
            wait_for_the_cube(app);
        };
        turn(Qt::Key_U);
        CHECK(made(app) == 1);

        // From a button as well; a shortcut is not a turn.
        for (int i = 0; i < 30 && app.focus_name() != "lesson.done"; ++i) {
            app.key(Qt::Key_Tab);
        }
        REQUIRE(app.focus_name() == "lesson.done");
        turn(Qt::Key_R, Qt::ControlModifier);
        CHECK(made(app) == 1);
        turn(Qt::Key_R);
        REQUIRE(app.wait_for([&]() { return is_ticked(app, LearnController::Meet3); }));
        wait_for_control(app, "lesson.celebrate.path");

        // Done already: the turning again, with Next lesson in its place.
        set_learner(app, bit(LearnController::Meet3), LearnController::Meet3);
        app.go("learn");
        wait_for_control(app, "learn.row1");
        app.click("learn.row1");
        wait_for_lesson(app, LearnController::Meet3);
        wait_for_control(app, "lesson.next");
        app.click("lesson.try");
        wait_for_control(app, "lesson.turnable");
        turn(Qt::Key_U);
        turn(Qt::Key_R);
        CHECK(made(app) == 2);
        CHECK(app.find("lesson.celebrate.path") == nullptr);
        app.click("lesson.next");
        wait_for_lesson(app, LearnController::Daisy);

        // I've done it does as well.
        set_learner(app, 0U, LearnController::Meet3);
        app.go("learn");
        wait_for_control(app, "learn.row1");
        app.click("learn.row1");
        wait_for_lesson(app, LearnController::Meet3);
        app.click("lesson.try");
        wait_for_control(app, "lesson.done");
        app.click("lesson.done");
        CHECK(is_ticked(app, LearnController::Meet3));
        expect_no_qml_warnings();
    }
}

TEST_CASE("every lesson done on a real cube says so as it opens", "[system][learn]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_path(layout);
        static_cast<void>(cube::systest::take_qml_warnings());
        for (int number = 1; number < static_cast<int>(cube::teach::kLessonCount); ++number) {
            INFO("lesson " << number);
            REQUIRE(QMetaObject::invokeMethod(&app.app_state(), "openLesson",
                                              Q_ARG(QVariant, QVariant(number))));
            wait_for_lesson(app, static_cast<LearnController::Lesson>(number));
            const bool two = number >= LearnController::Meet2;
            CHECK(text_of(app, "lesson.whichCube.title") ==
                  qtTrId(two ? "learn.lesson.useOwn2" : "learn.lesson.useOwn"));
            // Above everything else of the lesson.
            CHECK(box_of(app, "lesson.whichCube").bottom() <=
                  box_of(app, "lesson.words").top() + 0.5);
        }
        expect_no_qml_warnings();
    }
}

TEST_CASE("Esc and the system's back lead out of a panel that has lost the keyboard",
          "[system][learn][keyboard]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_path(layout);
        wait_for_control(app, "learn.row2");
        app.click("learn.row2");
        wait_for_lesson(app, LearnController::Daisy);
        for (const char* button : {"lesson.check", "lesson.help", "lesson.drill"}) {
            for (const Qt::Key way : {Qt::Key_Escape, Qt::Key_Back}) {
                INFO(button << " left by key " << static_cast<int>(way));
                wait_for_control(app, button);
                app.click(button);
                app.pump(150);
                REQUIRE_FALSE(panel(app).isEmpty());
                // Whatever had the keyboard goes, as a view inside a panel does
                // when the panel changes it for another.
                if (QQuickItem* held = app.focus_item()) {
                    held->setFocus(false);
                }
                app.pump(80);
                app.key(way);
                CHECK(panel(app).isEmpty());
                REQUIRE(app.screen() == "lesson");
            }
        }
        // And the system's back leaves the lesson, and the path.
        app.key(Qt::Key_Back);
        wait_for_screen(app, "learn");
        app.key(Qt::Key_Back);
        wait_for_screen(app, "launch");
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
        // macOS keeps a window inside its screen, and a build server's is too
        // short for some of these. There is nothing to hold the layout to.
        if (app.window().size() != room.size) {
            WARN(room.what << " does not fit on this screen");
            continue;
        }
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
            // Every lesson has a drawing, of its own course's cube.
            const int size = number >= LearnController::Meet2 ? 2 : 3;
            CHECK(expect_drawings_of(app, size) > 0);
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

// Not a test: pictures of what a beginner sees first, in the folder the system
// tests write theirs to. cube_system_tests "[clarity-shot]"
TEST_CASE("pictures for a beginner's eyes", "[.clarity-shot]") {
    const QString prefix = qEnvironmentVariable("CUBE_SHOT_PREFIX", QStringLiteral("shot"));
    App& app = App::fresh(App::Start::launch, App::Scene3D::full);
    const struct {
        const char* name;
        QSize size;
    } sizes[] = {{"phone", {390, 844}}, {"desktop", {1280, 800}}};
    const auto shot = [&](const char* what, const char* size) {
        app.park_pointer();
        app.settle();
        app.pump(700);
        app.shot(QStringLiteral("%1-%2-%3")
                     .arg(prefix, QString::fromLatin1(what), QString::fromLatin1(size)));
    };
    const auto open = [&](LearnController::Lesson lesson) {
        REQUIRE(QMetaObject::invokeMethod(&app.app_state(), "openLesson",
                                          Q_ARG(QVariant, QVariant(static_cast<int>(lesson)))));
        wait_for_lesson(app, lesson);
        app.pump(300);
    };
    const auto key = [&](Qt::Key which, Qt::KeyboardModifiers modifiers = Qt::NoModifier) {
        app.key(which, modifiers);
        app.pump(900);
    };
    // The words from the top to the bottom, a screenful at a time.
    const auto read_through = [&](const char* what, const char* size) {
        QQuickItem* words = app.find("lesson.words");
        REQUIRE(words != nullptr);
        const double tall = words->property("contentHeight").toDouble();
        const double room = words->height();
        int page = 1;
        for (double at = 0.0; page <= 12; ++page) {
            words->setProperty("contentY", at);
            shot((std::string(what) + "-" + std::to_string(page)).c_str(), size);
            if (at + room >= tall - 1.0) {
                break;
            }
            at = std::min(at + room * 0.85, tall - room);
        }
    };
    for (const auto& size : sizes) {
        set_learner(app, 0U, LearnController::Meet3);
        app.go("launch");
        app.resize(size.size);
        app.pump(800);
        shot("home", size.name);

        open(LearnController::Meet3);
        read_through("meet-0-pieces", size.name);
        app.click("lesson.try");
        shot("meet-1-arrive", size.name);
        // The wrong way: the top to the right.
        key(Qt::Key_U, Qt::ShiftModifier);
        shot("meet-2-wrong-turn", size.name);
        app.click("lesson.undo");
        app.pump(900);
        shot("meet-3-undone", size.name);
        key(Qt::Key_U);
        shot("meet-4-first-done", size.name);
        key(Qt::Key_R);
        shot("meet-5-both-done", size.name);
        app.pump(1500);
        shot("meet-6-well-done", size.name);

        set_learner(app, 0U, LearnController::Daisy);
        open(LearnController::Daisy);
        read_through("daisy", size.name);

        open(LearnController::WhiteCross);
        read_through("white-cross", size.name);
    }
}

// Not a test: Cube words and the ways into it. cube_system_tests "[words-shot]"
TEST_CASE("pictures of Cube words", "[.words-shot]") {
    const QString prefix = qEnvironmentVariable("CUBE_SHOT_PREFIX", QStringLiteral("words"));
    App& app = App::fresh(App::Start::elsewhere, App::Scene3D::full);
    set_learner(app, 0U, LearnController::Meet3);
    const struct {
        const char* name;
        QSize size;
    } sizes[] = {{"small", {360, 560}}, {"phone", {390, 844}}, {"ipad", {834, 1210}}};
    for (const auto& size : sizes) {
        const auto shot = [&](const char* what) {
            app.park_pointer();
            app.settle();
            app.pump(500);
            app.shot(QStringLiteral("%1-%2-%3").arg(prefix, size.name, what));
        };
        app.resize(size.size);
        app.go("learn");
        wait_for_control(app, "learn.cubeWords");
        shot("path");
        app.click("learn.cubeWords");
        shot("from-path");
        app.key(Qt::Key_Escape);
        REQUIRE(QMetaObject::invokeMethod(
            &app.app_state(), "openLesson",
            Q_ARG(QVariant, QVariant(static_cast<int>(LearnController::MiddleLayer)))));
        wait_for_lesson(app, LearnController::MiddleLayer);
        shot("lesson");
        app.reveal("lesson.whatMove");
        shot("step");
        app.click("lesson.whatMove");
        shot("move");
        app.reveal("words.word.petal");
        shot("parts");
        app.key(Qt::Key_Escape);
        app.click("lesson.drill");
        shot("practise");
        app.key(Qt::Key_Escape);
    }
}

// Not a test: every other lesson, from top to bottom, to read as a beginner.
// cube_system_tests "[lesson-shot]"
TEST_CASE("pictures of the other lessons", "[.lesson-shot]") {
    const QString prefix = qEnvironmentVariable("CUBE_SHOT_PREFIX", QStringLiteral("shot"));
    App& app = App::fresh(App::Start::elsewhere, App::Scene3D::full);
    app.resize({390, 844});
    for (int number = 3; number < static_cast<int>(cube::teach::kLessonCount); ++number) {
        REQUIRE(QMetaObject::invokeMethod(&app.app_state(), "openLesson",
                                          Q_ARG(QVariant, QVariant(number))));
        wait_for_lesson(app, static_cast<LearnController::Lesson>(number));
        app.pump(400);
        QQuickItem* words = app.find("lesson.words");
        REQUIRE(words != nullptr);
        const double tall = words->property("contentHeight").toDouble();
        const double room = words->height();
        double at = 0.0;
        for (int page = 1; page <= 12; ++page) {
            words->setProperty("contentY", at);
            app.settle();
            app.pump(500);
            app.shot(QStringLiteral("%1-lesson%2-%3").arg(prefix).arg(number).arg(page));
            if (at + room >= tall - 1.0) {
                break;
            }
            at = std::min(at + room * 0.85, tall - room);
        }
    }
    // The smallest window the app is laid out for.
    app.resize({360, 560});
    for (const int number : {0, 1, 2}) {
        REQUIRE(QMetaObject::invokeMethod(&app.app_state(), "openLesson",
                                          Q_ARG(QVariant, QVariant(number))));
        wait_for_lesson(app, static_cast<LearnController::Lesson>(number));
        app.pump(600);
        app.shot(QStringLiteral("%1-small-lesson%2").arg(prefix).arg(number));
    }
    app.go("launch");
    app.pump(900);
    app.shot(prefix + "-small-home");
    // The narrowest wide window, where Home has the least room across.
    app.resize({720, 640});
    app.pump(900);
    app.shot(prefix + "-narrowest-wide-home");
    app.resize({360, 560});
    REQUIRE(QMetaObject::invokeMethod(&app.app_state(), "openLesson", Q_ARG(QVariant, 0)));
    wait_for_lesson(app, LearnController::Meet3);
    app.click("lesson.try");
    app.pump(900);
    app.shot(prefix + "-small-turning");
    app.set_theme(QStringLiteral("dark"));
    app.resize({390, 844});
    app.pump(900);
    app.shot(prefix + "-dark-turning");
    app.go("launch");
    app.pump(900);
    app.shot(prefix + "-dark-home");
    REQUIRE(QMetaObject::invokeMethod(&app.app_state(), "openLesson", Q_ARG(QVariant, 2)));
    wait_for_lesson(app, LearnController::WhiteCross);
    app.pump(600);
    app.shot(prefix + "-dark-white-cross");
    // The upright iPad.
    app.set_theme(QStringLiteral("light"));
    app.resize({834, 1210});
    app.pump(900);
    app.shot(prefix + "-ipad-white-cross");
    REQUIRE(QMetaObject::invokeMethod(&app.app_state(), "openLesson", Q_ARG(QVariant, 0)));
    wait_for_lesson(app, LearnController::Meet3);
    app.click("lesson.try");
    app.pump(900);
    app.shot(prefix + "-ipad-turning");
}
