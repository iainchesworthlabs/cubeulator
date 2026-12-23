// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The three ways into Learn, with the app's own controllers and QML
// (docs/design/teaching/README.md, "Finding your place, by device"): an
// iPhone's, a family's (an iPad, a computer) and the web's. Each is walked with
// the buttons a person would press, with the app closed and opened again on the
// way: what was done is still there.
#include <catch2/catch_test_macros.hpp>

#include "qml_test_app.hpp"

#include "learn/cards/learner_store.hpp"
#include "learn/path/learn_controller.hpp"

#include <QAccessible>
#include <QDir>
#include <QMetaObject>
#include <QObject>
#include <QQmlComponent>
#include <QQuickItem>
#include <QQuickWindow>
#include <QString>
#include <QTemporaryDir>
#include <QVariant>

#include <memory>

using cube::app::LearnController;
using cube::app::LearnerStore;
using cube::platform::platform_info::DeviceKind;

namespace {

[[nodiscard]] QObject& app_state() {
    auto* state = cube::test::qml_engine().singletonInstance<QObject*>("Cubeulator", "AppState");
    REQUIRE(state != nullptr);
    return *state;
}

[[nodiscard]] QString screen() {
    return app_state().property("screen").toString();
}

void call(const char* function) {
    INFO(function);
    REQUIRE(QMetaObject::invokeMethod(&app_state(), function));
}

void call(const char* function, int argument) {
    INFO(function);
    REQUIRE(QMetaObject::invokeMethod(&app_state(), function, Q_ARG(QVariant, QVariant(argument))));
}

[[nodiscard]] LearnerStore& store() {
    return cube::test::app_controllers().learners;
}

[[nodiscard]] LearnController& learn() {
    return cube::test::app_controllers().learn;
}

[[nodiscard]] bool ticked(int lesson) {
    return (store().currentLearner().ticked & (1U << static_cast<unsigned>(lesson))) != 0U;
}

// A device of a kind, new: the app's own store turned to it, and put back as it
// was afterwards. Its records are in a file, or, as in the browser, in QSettings.
class Device {
public:
    explicit Device(DeviceKind kind)
        : place_{.kind = kind,
                 .file = kind == DeviceKind::visitor ? QString()
                                                     : QDir(dir_.path()).filePath("learners.txt")} {
        store().open(place_);
        store().forgetEveryone();
        learn().setCourse(LearnController::Cube3);
        REQUIRE(app_state().setProperty("screen", QStringLiteral("launch")));
    }
    ~Device() {
        store().forgetEveryone();
        store().open(LearnerStore::thisDevice());
        store().forgetEveryone();
        learn().setCourse(LearnController::Cube3);
        app_state().setProperty("screen", QStringLiteral("launch"));
    }
    Device(const Device&) = delete;
    Device& operator=(const Device&) = delete;
    Device(Device&&) = delete;
    Device& operator=(Device&&) = delete;

    // The app closed, opened again, and Learn pressed on Home.
    void restart_and_open_learn() {
        store().open(place_);
        learn().setCourse(LearnController::Cube3);
        REQUIRE(app_state().setProperty("screen", QStringLiteral("launch")));
        call("openLearn");
    }

private:
    QTemporaryDir dir_;
    LearnerStore::Place place_;
};

// A part of the app's own QML, loaded for real, in a window that is never shown:
// the path's menu covers the window it is in.
class Loaded {
public:
    explicit Loaded(const char* type) {
        QQmlComponent component(&cube::test::qml_engine());
        component.loadFromModule("Cubeulator", type);
        if (component.isError()) {
            FAIL(component.errorString().toStdString());
        }
        item_.reset(qobject_cast<QQuickItem*>(component.create()));
        if (item_ == nullptr) {
            FAIL(component.errorString().toStdString());
        }
        window_.resize(900, 640);
        item_->setParentItem(window_.contentItem());
        item_->setWidth(900);
        item_->setHeight(640);
    }

    [[nodiscard]] QObject& require(const QString& name) const {
        QObject* found = item_->findChild<QObject*>(name);
        if (found == nullptr) {
            found = find_visual(item_.get(), name);
        }
        INFO(name.toStdString());
        REQUIRE(found != nullptr);
        return *found;
    }
    void click(const char* name) const {
        INFO(name);
        REQUIRE(QMetaObject::invokeMethod(&require(name), "clicked"));
    }
    [[nodiscard]] bool visible(const char* name) const {
        return require(name).property("visible").toBool();
    }
    [[nodiscard]] QString view() const { return item_->property("view").toString(); }
    [[nodiscard]] QQuickItem& item() const { return *item_; }

private:
    // The items a Repeater made are visual children, not QObject children.
    static QQuickItem* find_visual(QQuickItem* item, const QString& name) {
        if (item->objectName() == name) {
            return item;
        }
        for (QQuickItem* child : item->childItems()) {
            if (QQuickItem* found = find_visual(child, name)) {
                return found;
            }
        }
        return nullptr;
    }

    // Before the item, so that the item is gone before its window is.
    QQuickWindow window_;
    std::unique_ptr<QQuickItem> item_;
};

}  // namespace

TEST_CASE("an iPhone's way in: straight to the path, with Start again in the menu",
          "[learn][learners][ways-in]") {
    Device device(DeviceKind::one_person);
    call("openLearn");
    CHECK(screen() == "learn");

    call("openLesson", LearnController::Daisy);
    learn().tick(LearnController::Daisy);

    device.restart_and_open_learn();
    CHECK(screen() == "learn");
    CHECK(ticked(LearnController::Daisy));

    const Loaded menu("LearnMenu");
    // One person: no picture to pick, and nothing about other people.
    menu.click("learn.menu");
    CHECK_FALSE(menu.visible("learn.menu.who"));
    CHECK_FALSE(menu.visible("learn.menu.add"));
    CHECK_FALSE(menu.visible("learn.menu.picture"));
    CHECK(menu.visible("learn.menu.startAgain"));

    menu.click("learn.menu.startAgain");
    menu.click("learn.startAgainDialog.keep");
    CHECK(ticked(LearnController::Daisy));

    menu.click("learn.menu");
    menu.click("learn.menu.startAgain");
    menu.click("learn.startAgainDialog.confirm");
    CHECK_FALSE(ticked(LearnController::Daisy));
    device.restart_and_open_learn();
    CHECK(screen() == "learn");
    CHECK_FALSE(ticked(LearnController::Daisy));
}

TEST_CASE("a family's way in: the path the first time, a picture after a tick, then the cards",
          "[learn][learners][ways-in]") {
    Device device(DeviceKind::family);
    // The first ever visit: nothing stands between a new person and a lesson.
    call("openLearn");
    CHECK(screen() == "learn");
    call("openLesson", LearnController::Meet3);
    learn().tick(LearnController::Meet3);
    call("closeLesson");

    // After the first tick the path asks for a picture.
    {
        const Loaded menu("LearnMenu");
        menu.click("learn.pickPicture");
        CHECK(screen() == "learners");
        const Loaded who("LearnersScreen");
        CHECK(who.view() == "choosing");
        who.click("learners.picture2");
        REQUIRE(who.require("learners.name").setProperty("text", QStringLiteral("Ada")));
        who.click("learners.done");
        CHECK(screen() == "learn");
    }

    // One card: nothing to choose.
    device.restart_and_open_learn();
    CHECK(screen() == "learners");
    {
        const Loaded who("LearnersScreen");
        CHECK(who.view() == "one");
        CHECK(who.visible("learners.carryOn"));
        CHECK(who.visible("learners.notMe"));
        who.click("learners.carryOn");
        CHECK(screen() == "learn");
        CHECK(store().currentLearner().name == "Ada");
        CHECK(store().currentLearner().picture == 2);
    }

    // Not me: someone new, with nothing ticked, doing the 2x2.
    call("openLearn");
    {
        const Loaded who("LearnersScreen");
        who.click("learners.notMe");
        CHECK(who.view() == "choosing");
        who.click("learners.picture7");
        who.click("learners.done");
        CHECK(screen() == "learn");
        CHECK(store().currentLearner().ticked == 0);
    }
    call("openLesson", LearnController::WhiteSide2);

    // Several: each finds their own place by their card.
    device.restart_and_open_learn();
    CHECK(screen() == "learners");
    {
        const Loaded who("LearnersScreen");
        CHECK(who.view() == "cards");
        CHECK(who.visible("learners.someoneNew"));
        who.click("learners.card1");
        CHECK(screen() == "learn");
        CHECK(store().currentLearner().name == "Ada");
        CHECK(ticked(LearnController::Meet3));
        CHECK(learn().course() == LearnController::Cube3);
    }
    call("openLearn");
    {
        const Loaded who("LearnersScreen");
        who.click("learners.card2");
        CHECK(store().currentLearner().picture == 7);
        CHECK(learn().course() == LearnController::Cube2);
    }

    // A card is removed after being asked about.
    call("openLearn");
    {
        const Loaded who("LearnersScreen");
        who.click("learners.remove2");
        CHECK(who.visible("learners.removeDialog"));
        who.click("learners.removeDialog.keep");
        CHECK(store().learners().size() == 2);
        who.click("learners.remove2");
        who.click("learners.removeDialog.confirm");
        CHECK(store().learners().size() == 1);
        CHECK(who.view() == "one");
        CHECK(screen() == "learners");

        // And the last one: it is the first time again.
        who.click("learners.remove1");
        who.click("learners.removeDialog.confirm");
        CHECK(screen() == "learn");
        CHECK(store().currentLearner().ticked == 0);
    }
    device.restart_and_open_learn();
    CHECK(screen() == "learn");
}

TEST_CASE("the web's way in: straight into lesson one, then carry on or start fresh",
          "[learn][learners][ways-in]") {
    Device device(DeviceKind::visitor);
    call("openLearn");
    CHECK(screen() == "lesson");
    CHECK(learn().lesson() == LearnController::Meet3);
    learn().tick(LearnController::Meet3);
    call("openLesson", LearnController::Daisy);

    // Back in the same browser: Carry on goes back into the lesson.
    device.restart_and_open_learn();
    CHECK(screen() == "learners");
    {
        const Loaded who("LearnersScreen");
        CHECK(who.view() == "welcome");
        CHECK(who.visible("learners.carryOn"));
        CHECK(who.visible("learners.startFresh"));
        CHECK_FALSE(who.visible("learners.notMe"));
        who.click("learners.carryOn");
        CHECK(screen() == "lesson");
        CHECK(learn().lesson() == LearnController::Daisy);
    }

    // Start from the beginning asks first, then it is the first visit again.
    device.restart_and_open_learn();
    {
        const Loaded who("LearnersScreen");
        who.click("learners.startFresh");
        CHECK(who.visible("learners.freshDialog"));
        who.click("learners.freshDialog.keep");
        CHECK(ticked(LearnController::Meet3));
        who.click("learners.startFresh");
        who.click("learners.freshDialog.confirm");
        CHECK(screen() == "lesson");
        CHECK(learn().lesson() == LearnController::Meet3);
        CHECK_FALSE(ticked(LearnController::Meet3));
    }

    // Add a person, in the menu, turns the picture cards on.
    learn().tick(LearnController::Meet3);
    call("closeLesson");
    {
        const Loaded menu("LearnMenu");
        menu.click("learn.menu");
        CHECK_FALSE(menu.visible("learn.menu.who"));
        CHECK_FALSE(menu.visible("learn.menu.picture"));
        CHECK(menu.visible("learn.menu.startAgain"));
        menu.click("learn.menu.add");
        CHECK(screen() == "learners");
        const Loaded who("LearnersScreen");
        CHECK(who.view() == "choosing");
        who.click("learners.done");
        CHECK(screen() == "learn");
        CHECK(store().showsCards());
    }
    device.restart_and_open_learn();
    CHECK(screen() == "learners");
    const Loaded who("LearnersScreen");
    CHECK(who.view() == "cards");
    CHECK(who.visible("learners.card1"));
    CHECK(who.visible("learners.card2"));
}

TEST_CASE("leaving the picking of a picture goes back to where it was asked for",
          "[learn][learners][ways-in]") {
    Device device(DeviceKind::family);
    learn().tick(LearnController::Meet3);

    // Asked for from the path's menu: back is the path, and nothing has changed.
    {
        const Loaded menu("LearnMenu");
        menu.click("learn.pickPicture");
        const Loaded who("LearnersScreen");
        who.click("learners.cancel");
        CHECK(screen() == "learn");
        CHECK_FALSE(store().current().value("pictureChosen").toBool());
    }
    // Asked for on the cards: back is the cards.
    call("openLearners");
    const Loaded who("LearnersScreen");
    who.click("learners.notMe");
    who.click("learners.back");
    CHECK(who.view() == "one");
    CHECK(screen() == "learners");
    CHECK(store().learners().size() == 1);
    // And from the cards, back is Home.
    who.click("learners.back");
    CHECK(screen() == "launch");
}

TEST_CASE("every picture has a name a screen reader says, in the order they are drawn",
          "[learn][learners][ways-in]") {
    Device device(DeviceKind::family);
    store().request("add");
    const Loaded who("LearnersScreen");
    REQUIRE(who.view() == "choosing");
    const char* const ids[] = {
        "learn.cards.picture.fox",   "learn.cards.picture.frog",    "learn.cards.picture.owl",
        "learn.cards.picture.cat",   "learn.cards.picture.dog",     "learn.cards.picture.rabbit",
        "learn.cards.picture.lion",  "learn.cards.picture.penguin", "learn.cards.picture.turtle",
        "learn.cards.picture.whale", "learn.cards.picture.bee",     "learn.cards.picture.octopus",
    };
    int picture = 0;
    for (const char* id : ids) {
        CAPTURE(picture);
        QObject& choice = who.require(QStringLiteral("learners.picture%1").arg(picture));
        QAccessibleInterface* const read = QAccessible::queryAccessibleInterface(&choice);
        REQUIRE(read != nullptr);
        CHECK(read->text(QAccessible::Name) == qtTrId(id));
        CHECK(read->role() == QAccessible::RadioButton);
        ++picture;
    }
}
