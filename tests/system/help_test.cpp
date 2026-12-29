// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// Help (docs/design/screens/help.md), in the real window: every topic, from the
// list and from the screen that has the question; and that what was going on under
// it - a scan, a solve, a cube half typed in - is there when it is closed.

#include "app.hpp"
#include "fake_camera.hpp"
#include "scan_script.hpp"

#include "app_runtime.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include <QKeySequence>
#include <QMetaObject>
#include <QObject>
#include <QQuickItem>
#include <QQuickWindow>
#include <QString>
#include <QStringList>

namespace {

using cube::systest::App;
using cube::systest::Layout;

[[nodiscard]] QSize size_for(Layout layout) {
    return layout == Layout::wide ? cube::systest::kDesktop : cube::systest::kPhone;
}

void wait_for_screen(App& app, const char* name) {
    INFO("waiting for " << name << ", on " << app.screen().toStdString());
    REQUIRE(app.wait_for([&]() { return app.screen() == name; }));
    app.pump(60);
}

// The topic open in Help; "" is the list.
[[nodiscard]] QString topic(App& app) {
    REQUIRE(app.screen() == "help");
    return app.screen_item()->property("topic").toString();
}

[[nodiscard]] QString title(App& app) {
    const QQuickItem* item = app.find("help.title");
    REQUIRE(item != nullptr);
    return item->property("text").toString();
}

// Whether the colours screen's Undo shortcut would be taken. Qt gives shortcuts to an
// active window only, and the window under test is never made one (App::boot), so
// what is read is the shortcut and not what a press of it does.
[[nodiscard]] bool undo_is_listening(App& app) {
    int found = 0;
    bool listening = false;
    for (const QObject* object : app.window().findChildren<QObject*>()) {
        if (QByteArray(object->metaObject()->className()).startsWith("QQuickShortcut") &&
            object->property("sequences").toList().value(0).toInt() == QKeySequence::Undo) {
            ++found;
            listening = listening || object->property("enabled").toBool();
        }
    }
    REQUIRE(found > 0);
    return listening;
}

// The Help action of the menu and of F1 (DesktopShell.qml).
[[nodiscard]] QObject* help_action(App& app) {
    for (QObject* object : app.window().findChildren<QObject*>()) {
        if (object->property("shortcut").isValid() &&
            object->property("text").toString() == qtTrId("menu.helpItem")) {
            return object;
        }
    }
    return nullptr;
}

// Opened by `control`, Help is at `expected` and one press of back is where it
// was opened from, called `from`.
void opens_at(App& app, const char* control, const char* from, const char* expected) {
    INFO(control);
    app.click(control);
    wait_for_screen(app, "help");
    CHECK(topic(app) == expected);
    app.click("help.back");
    wait_for_screen(app, from);
}

}  // namespace

TEST_CASE("Help lists its topics, opens each and comes back to the row it left", "[system][help]") {
    const Layout layout = GENERATE(Layout::wide, Layout::narrow);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = App::fresh();
        app.resize(size_for(layout));
        app.click("launch.help");
        wait_for_screen(app, "help");
        CHECK(topic(app).isEmpty());
        CHECK(title(app) == qtTrId("help.title"));

        for (const char* key : {"howItWorks", "scanning", "entering", "holding", "turns", "lost",
                                "cubes", "notation", "keys"}) {
            INFO("topic " << key);
            const QString row = QString("help.topic.") + key;
            app.click(row);
            app.pump(60);
            REQUIRE(topic(app) == key);
            CHECK(title(app) == qtTrId((QByteArray("help.") + key).constData()));
            REQUIRE(app.find("help.text") != nullptr);
            CHECK(app.find("help.topics") == nullptr);
            // The words are on the screen, and none of them is an id with no string.
            const QQuickItem* text = app.find("help.text");
            int paragraphs = 0;
            for (const QQuickItem* child : text->childItems()) {
                const QString said = child->property("text").toString();
                paragraphs += said.isEmpty() ? 0 : 1;
                CHECK_FALSE(said.startsWith("help."));
                CHECK_FALSE(said.contains("\n\n"));
            }
            CHECK(paragraphs >= 3);
            CHECK((app.find("help.cube") != nullptr) == (QString(key) == "holding"));

            app.click("help.back");
            app.pump(60);
            CHECK(topic(app).isEmpty());
            CHECK(app.focus_name() == row);
        }
        app.click("help.back");
        wait_for_screen(app, "launch");
    }
}

TEST_CASE("Help is worked from the keyboard, and scrolls", "[system][help][keyboard]") {
    App& app = App::fresh();
    app.resize({390, 300});
    app.screen_item()->forceActiveFocus();
    for (int i = 0; i < 8 && app.focus_name() != "launch.help"; ++i) {
        app.key(Qt::Key_Tab);
    }
    REQUIRE(app.focus_name() == "launch.help");
    app.press_focused();
    wait_for_screen(app, "help");

    app.find("help.topic.howItWorks")->forceActiveFocus(Qt::TabFocusReason);
    app.key(Qt::Key_Down);
    app.pump(30);
    CHECK(app.focus_name() == "help.topic.scanning");
    // The last row is below the fold until the keyboard gets to it.
    QQuickItem* scroller = app.find("help.scroll");
    REQUIRE(scroller != nullptr);
    CHECK(scroller->property("contentY").toDouble() == 0.0);
    for (int i = 0; i < 7; ++i) {
        app.key(Qt::Key_Down);
    }
    app.pump(30);
    CHECK(app.focus_name() == "help.topic.keys");
    CHECK(scroller->property("contentY").toDouble() > 0.0);
    app.key(Qt::Key_Down);
    CHECK(app.focus_name() == "help.topic.keys");
    app.key(Qt::Key_Up);
    app.pump(30);
    REQUIRE(app.focus_name() == "help.topic.notation");
    app.key(Qt::Key_Return);
    app.pump(60);
    REQUIRE(topic(app) == "notation");
    CHECK(scroller->property("contentY").toDouble() == 0.0);

    // In a topic the arrows and the page keys scroll, and stop at its ends.
    app.key(Qt::Key_Down);
    CHECK(scroller->property("contentY").toDouble() > 0.0);
    app.key(Qt::Key_Home);
    CHECK(scroller->property("contentY").toDouble() == 0.0);
    app.key(Qt::Key_PageUp);
    CHECK(scroller->property("contentY").toDouble() == 0.0);
    app.key(Qt::Key_End);
    const double end = scroller->property("contentY").toDouble();
    CHECK(end > 0.0);
    app.key(Qt::Key_PageDown);
    CHECK(scroller->property("contentY").toDouble() == end);

    app.key(Qt::Key_Escape);
    app.pump(60);
    CHECK(topic(app).isEmpty());
    app.key(Qt::Key_Escape);
    wait_for_screen(app, "launch");
    // The keys are the screen's again.
    CHECK(app.focus_item() != nullptr);
}

TEST_CASE("Each screen opens Help at its own topic, and is as it was when Help closes",
          "[system][help]") {
    const Layout layout = GENERATE(Layout::wide, Layout::narrow);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = App::fresh();
        app.resize(size_for(layout));

        app.click("launch.settings");
        wait_for_screen(app, "settings");
        opens_at(app, "settings.help", "settings", "");
        app.click("settings.back");
        wait_for_screen(app, "launch");

        // A cube being typed in keeps its colours, and Undo is not pressed through Help.
        app.click("launch.other");
        wait_for_screen(app, "entry");
        app.click("entry.colours");
        wait_for_screen(app, "colours");
        auto& colours = app.runtime().controllers().colours;
        app.click("colours.grid");
        app.pump(40);
        REQUIRE(colours.canUndo());
        app.click("colours.help");
        wait_for_screen(app, "help");
        CHECK(topic(app) == "entering");
        CHECK_FALSE(undo_is_listening(app));
        app.key(Qt::Key_Escape);
        wait_for_screen(app, "colours");
        CHECK(colours.canUndo());
        CHECK(undo_is_listening(app));

        // A solve stays at its turn.
        auto& solve = app.runtime().solve();
        solve.solveCube(cube::systest::scramble(43));
        REQUIRE(app.wait_for([&]() { return !solve.isSolving(); }, 180'000));
        app.go("solve");
        app.settle();
        solve.nextMove();
        const int turn = solve.moveIndex();
        REQUIRE(turn > 0);
        opens_at(app, "solve.help", "solve", "holding");
        CHECK(solve.moveIndex() == turn);
    }
}

TEST_CASE("The Help key opens the topic of the screen on show", "[system][help]") {
    App& app = App::fresh();
    QObject* action = help_action(app);
    REQUIRE(action != nullptr);
    const auto press = [&](const char* from, const char* expected) {
        INFO("on " << from);
        app.go(from);
        REQUIRE(action->property("enabled").toBool());
        REQUIRE(QMetaObject::invokeMethod(action, "trigger"));
        wait_for_screen(app, "help");
        CHECK(topic(app) == expected);
        // Nothing to open twice.
        CHECK_FALSE(action->property("enabled").toBool());
        app.key(Qt::Key_Escape);
        wait_for_screen(app, from);
    };
    press("launch", "");
    press("settings", "");
    press("colours", "entering");
    press("scan", "scanning");

    // Going somewhere else closes it: Settings, from its own key.
    REQUIRE(QMetaObject::invokeMethod(action, "trigger"));
    wait_for_screen(app, "help");
    REQUIRE(QMetaObject::invokeMethod(&app.app_state(), "openSettings"));
    wait_for_screen(app, "settings");
    CHECK(app.find("help.back") == nullptr);
}

TEST_CASE("A scan goes on under Help, and its solution waits for Help to close",
          "[system][help][scan]") {
    const Layout layout = GENERATE(Layout::wide, Layout::narrow);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = App::fresh();
        app.resize(size_for(layout));
        auto& scan = app.runtime().directScan();
        app.click("launch.startScan");
        wait_for_screen(app, "scan");
        REQUIRE(app.wait_for([&]() { return scan.running(); }));
        const auto cube = cube::systest::scramble(43);
        cube::systest::show_sides(cube, 2);
        REQUIRE(app.wait_for([&]() { return scan.sidesRead() == 2; }, 60'000));

        opens_at(app, "scan.help", "scan", "scanning");
        CHECK(scan.running());
        CHECK(scan.sidesRead() == 2);

        app.click("scan.help");
        wait_for_screen(app, "help");
        cube::systest::show_cube(cube);
        REQUIRE(app.wait_for([&]() { return scan.complete(); }, 60'000));
        REQUIRE(app.wait_for([&]() { return !app.runtime().solve().isSolving(); }, 180'000));
        app.pump(1500);  // longer than the scan shows the finished cube for
        CHECK(app.screen() == "help");
        app.click("help.back");
        wait_for_screen(app, "solve");
    }
}
