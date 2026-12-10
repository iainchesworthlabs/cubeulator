// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// Who's learning?, in the real app.

#include "app.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

using cube::systest::App;
using cube::systest::Layout;

TEST_CASE("who is learning: carry on goes to the path, and back goes home", "[system][learn]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = App::fresh(App::Start::elsewhere);
        app.resize(layout == Layout::wide ? cube::systest::kDesktop : cube::systest::kPhone);

        // No control leads here until the cards are made (cards_reach.cpp).
        app.go("learners");
        app.click("learners.carryOn");
        REQUIRE(app.wait_for([&]() { return app.screen() == "learn"; }));

        app.go("learners");
        app.click("learners.back");
        REQUIRE(app.wait_for([&]() { return app.screen() == "launch"; }));
    }
}
