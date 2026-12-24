// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The Developer screen under About, in the real window (docs/design/screens/
// developer.md): the way to it - five presses of the version, with a pointer, the
// keyboard or a screen reader - and what its switches do.

#include "app.hpp"

#include "app_runtime.hpp"
#include "controllers/profiler_switch.hpp"

#include <cube/profiling.hpp>

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include <QAccessible>
#include <QAccessibleActionInterface>
#include <QQuickItem>
#include <QSettings>
#include <QString>

namespace {

using cube::app::ProfilerSwitch;
using cube::systest::App;
using cube::systest::Layout;

constexpr int kPresses = 5;

[[nodiscard]] QSize size_for(Layout layout) {
    return layout == Layout::wide ? cube::systest::kDesktop : cube::systest::kPhone;
}

void open_about(App& app) {
    app.click("launch.settings");
    REQUIRE(app.wait_for([&]() { return app.screen() == "settings"; }));
    app.settle();
    app.click("settings.about");
    REQUIRE(app.wait_for([&]() { return app.screen() == "about"; }));
    app.settle();
}

// Presses the version with `press` until the row is there, and holds that it
// took all five: a build that profiles by default lists it from the start.
template <typename Press>
void find_the_developer_row(App& app, const Press& press) {
    const bool listed = app.runtime().controllers().profiler.listed();
    for (int i = 0; i < kPresses; ++i) {
        INFO("after " << i << " presses");
        CHECK((app.find("about.developer") != nullptr) == listed);
        press();
        app.pump(40);
    }
    REQUIRE(app.find("about.developer") != nullptr);
    app.settle();
}

// The line under Profile with Tracy.
QString status(App& app) {
    const QQuickItem* line = app.find("developer.profilerStatus");
    return line == nullptr ? QString() : line->property("text").toString();
}

}  // namespace

TEST_CASE("five presses of the version show the way to Developer, and its switches are kept",
          "[system][about][developer][profiler]") {
    const Layout layout = GENERATE(Layout::wide, Layout::narrow);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = App::fresh();
        app.resize(size_for(layout));
        auto& profiler = app.runtime().controllers().profiler;
        open_about(app);

        find_the_developer_row(app, [&]() { app.click("about.version"); });
        app.shot(QString("about-developer-%1").arg(cube::systest::to_string(layout)));
        app.click("about.developer");
        REQUIRE(app.wait_for([&]() { return app.screen() == "developer"; }));
        app.settle();

        if (profiler.available()) {
            CHECK(app.find("developer.none") == nullptr);

            // Off, saying what it is for, and nothing has been started.
            CHECK_FALSE(profiler.enabled());
            CHECK(app.profiler_starts() == 0);
            CHECK(status(app) == qtTrId(profiler.onNetwork() ? "developer.profiler.note.network"
                                                             : "developer.profiler.note.local"));
            app.shot(QString("developer-off-%1").arg(cube::systest::to_string(layout)));

            // On: it starts now, and says where to connect to it.
            app.click("developer.profiler");
            REQUIRE(app.wait_for([&]() { return profiler.enabled(); }));
            app.settle();
            CHECK(app.profiler_starts() == 1);
            CHECK(status(app) == qtTrId("developer.profiler.listening").arg(profiler.address()));
            CHECK(ProfilerSwitch::saved(QSettings()) == true);
            // A screen reader is given the address too.
            QAccessibleInterface* line =
                QAccessible::queryAccessibleInterface(app.find("developer.profilerStatus"));
            REQUIRE(line != nullptr);
            CHECK(line->role() == QAccessible::StaticText);
            CHECK(line->text(QAccessible::Name) == status(app));

            CHECK_FALSE(profiler.waitNextLaunch());
            app.click("developer.wait");
            REQUIRE(app.wait_for([&]() { return profiler.waitNextLaunch(); }));
            app.settle();
            app.shot(QString("profiler-switched-%1").arg(cube::systest::to_string(layout)));

            app.click("developer.wait");
            REQUIRE(app.wait_for([&]() { return !profiler.waitNextLaunch(); }));
            // Off is for the next start, and it says so.
            app.click("developer.profiler");
            REQUIRE(app.wait_for([&]() { return !profiler.enabled(); }));
            app.settle();
            CHECK(status(app) == qtTrId("developer.profiler.stopping"));
            CHECK(ProfilerSwitch::saved(QSettings()) == false);
        } else {
            // A build with no Tracy client says so.
            CHECK(app.find("developer.profiler") == nullptr);
            CHECK(app.find("developer.wait") == nullptr);
            CHECK(app.find("developer.none") != nullptr);
        }

        // Back to About, where the way in is still on show, and out.
        app.click("developer.back");
        REQUIRE(app.wait_for([&]() { return app.screen() == "about"; }));
        app.settle();
        CHECK(app.find("about.developer") != nullptr);
        app.click("about.back");
        REQUIRE(app.wait_for([&]() { return app.screen() == "settings"; }));
    }
}

TEST_CASE("nobody is listened for until the switch is pressed", "[system][developer][profiler]") {
    // The way there, the screen itself and the other switch start nothing.
    App& app = App::fresh();
    app.resize(cube::systest::kPhone);
    open_about(app);
    find_the_developer_row(app, [&]() { app.tap("about.version"); });
    app.click("about.developer");
    REQUIRE(app.wait_for([&]() { return app.screen() == "developer"; }));
    app.settle();
    if (app.runtime().controllers().profiler.available()) {
        app.click("developer.wait");
        app.pump(80);
    }
    CHECK(app.profiler_starts() == 0);
    CHECK(app.runtime().controllers().profiler.status() == "off");
    // Nor has this process's own client been started, by the app or by the test.
    if (cube::app::program_profiler().available()) {
        CHECK_FALSE(cube::profiling::active());
    }
}

TEST_CASE("Developer is found, used and left with the keyboard",
          "[system][about][developer][profiler]") {
    App& app = App::fresh();
    app.resize(cube::systest::kDesktop);
    open_about(app);

    QQuickItem* version = app.find("about.version");
    REQUIRE(version != nullptr);
    version->forceActiveFocus(Qt::TabFocusReason);
    app.pump(30);
    find_the_developer_row(app, [&]() { app.key(Qt::Key_Return); });

    QQuickItem* row = app.find("about.developer");
    row->forceActiveFocus(Qt::TabFocusReason);
    app.pump(30);
    app.key(Qt::Key_Return);
    REQUIRE(app.wait_for([&]() { return app.screen() == "developer"; }));
    app.settle();

    auto& profiler = app.runtime().controllers().profiler;
    if (profiler.available()) {
        QQuickItem* wait = app.find("developer.wait");
        REQUIRE(wait != nullptr);
        wait->forceActiveFocus(Qt::TabFocusReason);
        app.key(Qt::Key_Space);
        CHECK(app.wait_for([&]() { return profiler.waitNextLaunch(); }));
        app.key(Qt::Key_Space);
        CHECK(app.wait_for([&]() { return !profiler.waitNextLaunch(); }));
    }

    app.key(Qt::Key_Escape);
    REQUIRE(app.wait_for([&]() { return app.screen() == "about"; }));
}

TEST_CASE("a screen reader can press the version, and is told what that showed",
          "[system][about][developer][accessibility]") {
    App& app = App::fresh();
    app.resize(cube::systest::kPhone);
    open_about(app);

    QQuickItem* version = app.find("about.version");
    REQUIRE(version != nullptr);
    QAccessibleInterface* seen = QAccessible::queryAccessibleInterface(version);
    REQUIRE(seen != nullptr);
    QAccessibleActionInterface* actions = seen->actionInterface();
    REQUIRE(actions != nullptr);
    REQUIRE(actions->actionNames().contains(QAccessibleActionInterface::pressAction()));

    const bool listed = app.runtime().controllers().profiler.listed();
    find_the_developer_row(app,
                           [&]() { actions->doAction(QAccessibleActionInterface::pressAction()); });

    QQuickItem* announcer = app.find_all("about.announcement").value(0);
    REQUIRE(announcer != nullptr);
    if (!listed) {
        CHECK(app.wait_for([&]() {
            return announcer->property("lastSaid").toString() == qtTrId("developer.title");
        }));
    }
}
