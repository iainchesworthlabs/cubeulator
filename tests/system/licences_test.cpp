// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// About and the Licences screen under it, in the real window (docs/design/screens/
// about.md and licences.md): reached from Settings, the way to the notices the app
// owes to what it is built from, with every component that ships - the bundled
// fonts among them - readable in full.
//
// Replaces the placeholder About dialog of E4a, which named the app and its
// version and closed again; the version, and that it goes back where it came
// from, are still held here.

#include "app.hpp"

#include "app_runtime.hpp"
#include "controllers/about_info.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include <QClipboard>
#include <QGuiApplication>
#include <QQuickItem>
#include <QQuickWindow>
#include <QString>
#include <QStyleHints>
#include <QVariantList>
#include <QVariantMap>

namespace {

using cube::systest::App;
using cube::systest::Layout;

[[nodiscard]] QSize size_for(Layout layout) {
    return layout == Layout::wide ? cube::systest::kDesktop : cube::systest::kPhone;
}

[[nodiscard]] QString version_line(App& app) {
    return qtTrId("about.version").arg(app.runtime().about().displayVersion());
}

[[nodiscard]] QString focused(App& app) {
    QQuickItem* item = app.window().activeFocusItem();
    return item == nullptr ? QString() : item->objectName();
}

// Puts the keyboard on the control called `name`: with Tab where the platform
// lets Tab reach every control, and by asking for the focus where it does not.
// macOS reaches only text fields with Tab unless the person has switched on
// Full Keyboard Access in System Settings (Qt's tabFocusBehavior), and the app
// follows that rather than override it.
void reach_with_the_keyboard(App& app, const QString& name) {
    if (QGuiApplication::styleHints()->tabFocusBehavior() == Qt::TabFocusAllControls) {
        for (int i = 0; i < 6 && focused(app) != name; ++i) {
            app.key(Qt::Key_Tab);
            app.pump(30);
        }
    } else {
        QQuickItem* item = app.find(name);
        REQUIRE(item != nullptr);
        item->forceActiveFocus(Qt::TabFocusReason);
        app.pump(30);
    }
    REQUIRE(focused(app) == name);
}

// To About, from Settings, the way a person gets there on Windows and Linux.
void open_about(App& app) {
    app.click("launch.settings");
    REQUIRE(app.wait_for([&]() { return app.screen() == "settings"; }));
    app.settle();
    app.click("settings.about");
    REQUIRE(app.wait_for([&]() { return app.screen() == "about"; }));
    app.settle();
}

}  // namespace

TEST_CASE("About names the app, its version and its publisher, and goes back to Settings",
          "[system][about]") {
    const Layout layout = GENERATE(Layout::wide, Layout::narrow);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = App::fresh();
        app.resize(size_for(layout));
        open_about(app);

        // The version is the build's, not a string the QML makes up.
        CHECK(app.find_text(QStringLiteral("Cubeulator")) != nullptr);
        QQuickItem* version = app.find("about.version");
        REQUIRE(version != nullptr);
        CHECK(version->property("text").toString() == version_line(app));
        QQuickItem* author = app.find("about.author");
        REQUIRE(author != nullptr);
        CHECK(author->property("text").toString().contains(app.runtime().about().publisher()));
        // The GPL obliges the app to say where its source is, on the screen.
        QQuickItem* source = app.find("about.source");
        REQUIRE(source != nullptr);
        CHECK(source->property("value").toString() == app.runtime().about().sourceUrl());

        app.click("about.back");
        REQUIRE(app.wait_for([&]() { return app.screen() == "settings"; }));
    }
}

TEST_CASE("About copies the build line, and the text for a fault report", "[system][about]") {
    const Layout layout = GENERATE(Layout::wide, Layout::narrow);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = App::fresh();
        app.resize(size_for(layout));
        open_about(app);
        QClipboard* clipboard = QGuiApplication::clipboard();
        REQUIRE(clipboard != nullptr);
        clipboard->clear();
        const auto label = [&](const char* control, const char* property) {
            QQuickItem* item = app.find(control);
            REQUIRE(item != nullptr);
            return item->property(property).toString();
        };

        const auto& about = app.runtime().about();
        const QString line = label("about.build", "text");
        CHECK(line.contains(about.buildPlatform()));
        CHECK(line.contains(about.buildRevision()));

        // The button says that it did it, for two seconds, and then is itself again.
        CHECK(label("about.copyBuild", "text") == qtTrId("about.copyBuild"));
        app.click("about.copyBuild");
        CHECK(clipboard->text() == about.buildLine());
        CHECK(label("about.copyBuild", "text") == qtTrId("about.copied"));
        CHECK(label("about.copyDetails", "title") == qtTrId("about.copyDetails"));

        app.click("about.copyDetails");
        CHECK(label("about.copyDetails", "title") == qtTrId("about.copied"));
        CHECK(label("about.copyBuild", "text") == qtTrId("about.copyBuild"));
        const QString report = clipboard->text();
        INFO(report.toStdString());
        CHECK(report.startsWith(about.buildLine()));
        CHECK(report.contains(app.graphics_api().left(6)));
        CHECK(report.contains(QStringLiteral("Camera: found")));
        CHECK(report.contains(QStringLiteral("Language: en")));
        CHECK(report.contains(QStringLiteral("Theme: light (light)")));
        CHECK(report.contains(QStringLiteral("Motion: full (full)")));
        // The window's own size: on a small screen macOS makes it shorter than was asked for.
        CHECK(report.contains(
            QString("Window: %1 x %2").arg(app.window().width()).arg(app.window().height())));
        // Every value is known, and the camera's own name is not in it.
        CHECK_FALSE(report.contains(QStringLiteral("unknown,")));
        CHECK_FALSE(report.contains(QStringLiteral(": unknown")));
        for (const auto& camera : app.runtime().camera().devices()) {
            const QString name = camera.toMap().value("name").toString();
            if (!name.isEmpty()) {
                CHECK_FALSE(report.contains(name));
            }
        }
        REQUIRE(app.wait_for(
            [&]() { return label("about.copyDetails", "title") == qtTrId("about.copyDetails"); }));

        // The keyboard goes from row to row, over the copy row, and presses it.
        clipboard->clear();
        app.find("about.source")->forceActiveFocus(Qt::TabFocusReason);
        app.key(Qt::Key_Down);
        app.pump(30);
        REQUIRE(focused(app) == QStringLiteral("about.copyDetails"));
        app.key(Qt::Key_Return);
        CHECK(clipboard->text().startsWith(about.buildLine()));
        app.key(Qt::Key_Up);
        app.pump(30);
        CHECK(focused(app) == QStringLiteral("about.source"));
        clipboard->clear();
    }
}

TEST_CASE("Licences lists every component and every bundled font, and opens each to its notice",
          "[system][about][licences]") {
    const Layout layout = GENERATE(Layout::wide, Layout::narrow);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = App::fresh();
        app.resize(size_for(layout));
        open_about(app);

        app.click("about.licences");
        REQUIRE(app.wait_for([&]() { return app.screen() == "licences"; }));
        app.settle();
        REQUIRE(app.find("licences.list") != nullptr);
        CHECK(app.find("licences.detail") == nullptr);  // the list, not a notice

        // Cubeulator's own row, and then a row for each component.
        QQuickItem* own = app.find("licences.own");
        REQUIRE(own != nullptr);
        CHECK(app.find("licences.row1") != nullptr);

        // Archivo and IBM Plex Mono are bundled with the app, so they are in the
        // list: found there by the name the build gave them, and opened.
        const QVariantList components = app.runtime().about().components();
        for (const QString& family : {QStringLiteral("Archivo"), QStringLiteral("IBM Plex Mono")}) {
            INFO("font: " << family.toStdString());
            int row = 0;
            for (int i = 0; i < components.size(); ++i) {
                const QVariantMap component = components[i].toMap();
                if (component.value("kind").toString() == QStringLiteral("font") &&
                    component.value("name").toString().startsWith(family)) {
                    row = i + 1;  // row 0 is Cubeulator's own
                }
            }
            REQUIRE(row > 0);

            // A row far down a scrolling list is made when it comes into view,
            // so the screen is asked to open it (a press on a row scrolls to it
            // first, below).
            REQUIRE(QMetaObject::invokeMethod(app.screen_item(), "open",
                                              Q_ARG(QVariant, QVariant(row))));
            app.settle();
            REQUIRE(app.screen_item()->property("reading").toBool());
            QQuickItem* item = app.find("licences.text");
            REQUIRE(item != nullptr);
            const QString text = item->property("text").toString();
            CHECK(text.contains(QStringLiteral("SIL OPEN FONT LICENSE Version 1.1")));
            CHECK(text.contains(components[row - 1].toMap().value("copyright").toString()));

            // Back: to the list, and the screen is still Licences.
            app.click("licences.back");
            REQUIRE(
                app.wait_for([&]() { return !app.screen_item()->property("reading").toBool(); }));
            CHECK(app.screen() == "licences");
        }

        // A row of the list pressed in the window opens its notice.
        app.click("licences.own");
        REQUIRE(app.wait_for([&]() { return app.find("licences.detail") != nullptr; }));
        QQuickItem* text = app.find("licences.text");
        REQUIRE(text != nullptr);
        CHECK(text->property("text").toString().contains(
            QStringLiteral("GNU GENERAL PUBLIC LICENSE")));

        // Back from the notice, then from the list, then from About.
        app.click("licences.back");
        REQUIRE(app.wait_for([&]() { return app.find("licences.detail") == nullptr; }));
        app.click("licences.back");
        REQUIRE(app.wait_for([&]() { return app.screen() == "about"; }));
        app.click("about.back");
        REQUIRE(app.wait_for([&]() { return app.screen() == "settings"; }));
    }
}

TEST_CASE("About and Licences are reached and left with the keyboard",
          "[system][about][licences]") {
    App& app = App::fresh();
    app.resize(cube::systest::kDesktop);
    open_about(app);

    // Tab reaches the Licences row; Return presses it.
    reach_with_the_keyboard(app, QStringLiteral("about.licences"));
    app.key(Qt::Key_Return);
    REQUIRE(app.wait_for([&]() { return app.screen() == "licences"; }));
    app.settle();

    // Down moves from row to row (the first is Cubeulator's own); Return opens.
    reach_with_the_keyboard(app, QStringLiteral("licences.own"));
    app.key(Qt::Key_Down);
    app.pump(30);
    CHECK(focused(app) == QStringLiteral("licences.row1"));
    app.key(Qt::Key_Up);
    app.pump(30);
    CHECK(focused(app) == QStringLiteral("licences.own"));
    app.key(Qt::Key_Return);
    REQUIRE(app.wait_for([&]() { return app.find("licences.detail") != nullptr; }));

    // The notice has the keyboard: the page keys scroll it, Escape leaves it,
    // and Escape again leaves the list for About, and again About for Settings.
    CHECK(focused(app) == QStringLiteral("licences.text"));
    app.key(Qt::Key_PageDown);
    app.pump(30);
    app.key(Qt::Key_Escape);
    REQUIRE(app.wait_for([&]() { return app.find("licences.detail") == nullptr; }));
    CHECK(focused(app) == QStringLiteral("licences.own"));  // back at the row it left
    app.key(Qt::Key_Escape);
    REQUIRE(app.wait_for([&]() { return app.screen() == "about"; }));
    app.key(Qt::Key_Escape);
    REQUIRE(app.wait_for([&]() { return app.screen() == "settings"; }));
}

TEST_CASE("Licences says so when its notices are missing, and where else they are",
          "[system][about][licences]") {
    App& app = App::fresh();
    app.resize(cube::systest::kPhone);
    app.runtime().about().setNoticesPath(QStringLiteral("no-such-notices.json"));
    app.go("licences");
    app.pump(80);
    CHECK(app.find("licences.unavailable") != nullptr);
    CHECK(app.find("licences.list") == nullptr);
    CHECK(
        app.find_text(qtTrId("licences.unavailable.body").arg(app.runtime().about().sourceUrl())) !=
        nullptr);
    app.runtime().about().setNoticesPath(cube::app::AboutInfo::defaultNoticesPath());
}
