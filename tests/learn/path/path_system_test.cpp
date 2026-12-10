// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// Learn, in the real app: from Home to the path, into a lesson and back.

#include "app.hpp"

#include "learn/path/learn_controller.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include <QCoreApplication>
#include <QMetaObject>
#include <QVariant>

using cube::app::LearnController;
using cube::systest::App;
using cube::systest::Layout;

TEST_CASE("Learn opens the path from Home, and back leads home", "[system][learn]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = App::fresh();
        app.resize(layout == Layout::wide ? cube::systest::kDesktop : cube::systest::kPhone);

        app.click("launch.learn");
        REQUIRE(app.wait_for([&]() { return app.screen() == "learn"; }));
        CHECK(app.find("learn.path") != nullptr);
        app.click("learn.back");
        REQUIRE(app.wait_for([&]() { return app.screen() == "launch"; }));
    }
}

TEST_CASE("a lesson opens under its title, and back leads to the path", "[system][learn]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = App::fresh(App::Start::elsewhere);
        app.resize(layout == Layout::wide ? cube::systest::kDesktop : cube::systest::kPhone);
        app.go("learn");

        // No control opens a lesson until the path lists them (path_reach.cpp).
        REQUIRE(QMetaObject::invokeMethod(
            &app.app_state(), "openLesson",
            Q_ARG(QVariant, QVariant(static_cast<int>(LearnController::Daisy)))));
        REQUIRE(app.wait_for([&]() { return app.screen() == "lesson"; }));
        app.pump(80);
        CHECK(app.find_text(qtTrId("learn.lesson.daisy.title")) != nullptr);

        app.click("lesson.back");
        REQUIRE(app.wait_for([&]() { return app.screen() == "learn"; }));
    }
}
