// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// Who wants to learn? and the path's menu, in the real app: every control pressed,
// for each kind of device, in both layouts. The lessons themselves are not
// driven here: a tick is given to the controller, as the lesson screen's own
// button would give it.

#include "app.hpp"

#include "app_runtime.hpp"
#include "learn/cards/learner_store.hpp"
#include "learn/path/learn_controller.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include <QDir>
#include <QQuickItem>
#include <QString>
#include <QTemporaryDir>
#include <QVariant>

using cube::app::LearnController;
using cube::app::LearnerStore;
using cube::platform::platform_info::DeviceKind;
using cube::systest::App;
using cube::systest::Layout;

namespace {

// The app turned into a new device of a kind, and back into this one, with
// nobody on it, when the case is done.
class Device {
public:
    Device(App& app, DeviceKind kind)
        : app_(app), place_{.kind = kind, .file = QDir(dir_.path()).filePath("learners.txt")} {
        store().open(place_);
        store().forgetEveryone();
        app_.runtime().controllers().learn.setCourse(LearnController::Cube3);
    }
    ~Device() {
        store().forgetEveryone();
        store().open(LearnerStore::thisDevice());
        store().forgetEveryone();
        app_.runtime().controllers().learn.setCourse(LearnController::Cube3);
    }
    Device(const Device&) = delete;
    Device& operator=(const Device&) = delete;
    Device(Device&&) = delete;
    Device& operator=(Device&&) = delete;

    [[nodiscard]] LearnerStore& store() { return app_.runtime().controllers().learners; }
    // What a launch reads.
    void restart() { store().open(place_); }
    void tick(int lesson) { app_.runtime().controllers().learn.tick(lesson); }
    [[nodiscard]] bool ticked(int lesson) {
        return (store().currentLearner().ticked & (1U << static_cast<unsigned>(lesson))) != 0U;
    }

private:
    App& app_;
    QTemporaryDir dir_;
    LearnerStore::Place place_;
};

void wait_for_screen(App& app, const char* name) {
    INFO("waiting for the " << name << " screen");
    REQUIRE(app.wait_for([&]() { return app.screen() == name; }));
    app.settle();
}

[[nodiscard]] QString view(App& app) {
    return app.screen_item()->property("view").toString();
}

// Presses a control and lets what it opens be seen.
void press(App& app, const char* name) {
    app.click(name);
    app.pump(120);
}

[[nodiscard]] bool shown(App& app, const char* name) {
    return app.find(name) != nullptr;
}

}  // namespace

TEST_CASE("a family's device: a picture after the first tick, then each person's own card",
          "[system][learn]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = App::fresh();
        app.resize(layout == Layout::wide ? cube::systest::kDesktop : cube::systest::kPhone);
        Device device(app, DeviceKind::family);

        // The first visit goes straight to the path.
        press(app, "launch.learn");
        wait_for_screen(app, "learn");
        CHECK_FALSE(shown(app, "learn.pickPicture"));
        device.tick(LearnController::Meet3);
        app.pump(120);

        // After a tick, the path asks for a picture: every one can be chosen.
        press(app, "learn.pickPicture");
        wait_for_screen(app, "learners");
        CHECK(view(app) == "choosing");
        for (int picture = 0; picture < 12; ++picture) {
            app.click(QStringLiteral("learners.picture%1").arg(picture));
        }
        press(app, "learners.picture2");
        QQuickItem* name = app.find("learners.name");
        REQUIRE(name != nullptr);
        app.click(name);
        app.key(Qt::Key_A);
        app.key(Qt::Key_D);
        app.key(Qt::Key_A);
        press(app, "learners.done");
        wait_for_screen(app, "learn");
        CHECK(device.store().currentLearner().picture == 2);
        CHECK(device.store().currentLearner().name == "ada");

        // The path's menu: closed by its button, by Escape, and by what it offers.
        press(app, "learn.menu");
        press(app, "learn.menu.close");
        CHECK_FALSE(shown(app, "learn.menu.close"));
        press(app, "learn.menu");
        app.key(Qt::Key_Escape);
        CHECK_FALSE(shown(app, "learn.menu.close"));
        CHECK(app.screen() == "learn");

        // By keyboard: Tab goes round the menu and not out of it, and closing it
        // gives focus back to its button.
        app.screen_item()->forceActiveFocus();
        for (int i = 0; i < 10 && app.focus_name() != "learn.menu"; ++i) {
            app.key(Qt::Key_Tab);
        }
        REQUIRE(app.focus_name() == "learn.menu");
        app.press_focused();
        for (const char* next : {"learn.menu.who", "learn.menu.add", "learn.menu.picture",
                                 "learn.menu.startAgain", "learn.menu.close", "learn.menu.who"}) {
            app.key(Qt::Key_Tab);
            CHECK(app.focus_name() == next);
        }
        app.key(Qt::Key_Escape);
        CHECK(app.focus_name() == "learn.menu");
        app.screen_item()->forceActiveFocus();

        press(app, "learn.menu");
        press(app, "learn.menu.picture");
        wait_for_screen(app, "learners");
        press(app, "learners.cancel");
        wait_for_screen(app, "learn");
        press(app, "learn.menu");
        press(app, "learn.menu.add");
        wait_for_screen(app, "learners");
        press(app, "learners.cancel");
        wait_for_screen(app, "learn");

        press(app, "learn.menu");
        press(app, "learn.menu.startAgain");
        press(app, "learn.startAgainDialog.keep");
        CHECK(device.ticked(LearnController::Meet3));
        press(app, "learn.menu");
        press(app, "learn.menu.startAgain");
        press(app, "learn.startAgainDialog.confirm");
        CHECK_FALSE(device.ticked(LearnController::Meet3));

        // Home and back in: one card, and nothing to choose.
        press(app, "learn.back");
        wait_for_screen(app, "launch");
        device.restart();
        press(app, "launch.learn");
        wait_for_screen(app, "learners");
        CHECK(view(app) == "one");
        press(app, "learners.card1");
        wait_for_screen(app, "learn");
        press(app, "learn.menu");
        press(app, "learn.menu.who");
        wait_for_screen(app, "learners");
        press(app, "learners.carryOn");
        wait_for_screen(app, "learn");

        // Not me: someone new.
        press(app, "learn.menu");
        press(app, "learn.menu.who");
        wait_for_screen(app, "learners");
        press(app, "learners.notMe");
        press(app, "learners.cancel");
        CHECK(view(app) == "one");
        press(app, "learners.notMe");
        press(app, "learners.done");
        wait_for_screen(app, "learn");
        CHECK(device.store().learners().size() == 2);

        // Two cards, and one for someone new.
        press(app, "learn.menu");
        press(app, "learn.menu.who");
        wait_for_screen(app, "learners");
        CHECK(view(app) == "cards");
        press(app, "learners.card2");
        wait_for_screen(app, "learn");
        press(app, "learn.menu");
        press(app, "learn.menu.who");
        wait_for_screen(app, "learners");
        press(app, "learners.someoneNew");
        CHECK(view(app) == "choosing");
        press(app, "learners.back");
        CHECK(view(app) == "cards");

        // Removing a card is asked about first.
        press(app, "learners.remove1");
        press(app, "learners.removeDialog.keep");
        CHECK(device.store().learners().size() == 2);
        press(app, "learners.remove2");
        press(app, "learners.removeDialog.confirm");
        CHECK(device.store().learners().size() == 1);
        CHECK(view(app) == "one");
        press(app, "learners.remove1");
        press(app, "learners.removeDialog.confirm");
        wait_for_screen(app, "learn");

        press(app, "learn.back");
        wait_for_screen(app, "launch");
        press(app, "launch.learn");
        wait_for_screen(app, "learn");
        // And back from the cards is Home.
        app.go("learners");
        app.settle();
        press(app, "learners.back");
        wait_for_screen(app, "launch");
    }
}

TEST_CASE("the web: straight into a lesson, then carry on or start fresh", "[system][learn]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = App::fresh();
        app.resize(layout == Layout::wide ? cube::systest::kDesktop : cube::systest::kPhone);
        Device device(app, DeviceKind::visitor);

        press(app, "launch.learn");
        wait_for_screen(app, "lesson");
        device.tick(LearnController::Meet3);
        press(app, "lesson.back");
        wait_for_screen(app, "learn");
        // Nobody has been added: the menu has no cards to talk about.
        press(app, "learn.menu");
        CHECK_FALSE(shown(app, "learn.menu.who"));
        CHECK_FALSE(shown(app, "learn.menu.picture"));
        CHECK(shown(app, "learn.menu.add"));
        press(app, "learn.menu.close");
        press(app, "learn.back");
        wait_for_screen(app, "launch");

        // Coming back.
        device.restart();
        press(app, "launch.learn");
        wait_for_screen(app, "learners");
        CHECK(view(app) == "welcome");
        press(app, "learners.carryOn");
        wait_for_screen(app, "lesson");
        press(app, "lesson.back");
        wait_for_screen(app, "learn");
        press(app, "learn.back");
        wait_for_screen(app, "launch");

        device.restart();
        press(app, "launch.learn");
        wait_for_screen(app, "learners");
        press(app, "learners.startFresh");
        press(app, "learners.freshDialog.keep");
        CHECK(device.ticked(LearnController::Meet3));
        press(app, "learners.startFresh");
        press(app, "learners.freshDialog.confirm");
        wait_for_screen(app, "lesson");
        CHECK_FALSE(device.ticked(LearnController::Meet3));
    }
}

TEST_CASE("an iPhone: the path, and only Start again in its menu", "[system][learn]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = App::fresh();
        app.resize(layout == Layout::wide ? cube::systest::kDesktop : cube::systest::kPhone);
        Device device(app, DeviceKind::one_person);
        device.tick(LearnController::Daisy);

        press(app, "launch.learn");
        wait_for_screen(app, "learn");
        CHECK_FALSE(shown(app, "learn.pickPicture"));
        press(app, "learn.menu");
        CHECK_FALSE(shown(app, "learn.menu.who"));
        CHECK_FALSE(shown(app, "learn.menu.add"));
        CHECK_FALSE(shown(app, "learn.menu.picture"));
        press(app, "learn.menu.startAgain");
        press(app, "learn.startAgainDialog.confirm");
        CHECK_FALSE(device.ticked(LearnController::Daisy));
    }
}
