// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// Read aloud, in the real app: the speaker button on a lesson, pressed in both
// layouts. Here, as in every case of this program, the voice is the silent one
// (silent_voice.cpp): nothing comes out of the speakers, and there is a voice on
// a machine that has none.

#include "silent_voice.hpp"

#include "app.hpp"
#include "diagnostics.hpp"

#include "app_runtime.hpp"
#include "learn/path/learn_controller.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include <QCoreApplication>
#include <QMetaObject>
#include <QQuickItem>
#include <QString>
#include <QStringList>
#include <QVariant>

namespace {

using cube::app::LearnController;
using cube::systest::App;
using cube::systest::Layout;

[[nodiscard]] cube::app::ReadAloud& speech(App& app) {
    return app.runtime().controllers().readAloud;
}

[[nodiscard]] cube::test::SilentVoice& voice(App& app) {
    return cube::test::silent_voice_of(speech(app));
}

void open_lesson(App& app, LearnController::Lesson lesson) {
    REQUIRE(QMetaObject::invokeMethod(&app.app_state(), "openLesson",
                                      Q_ARG(QVariant, QVariant(static_cast<int>(lesson)))));
    REQUIRE(app.wait_for([&]() {
        return app.screen() == "lesson" && app.runtime().controllers().learn.lesson() == lesson;
    }));
    app.pump(150);
}

// A lesson on show, for a learner who has not asked to be read to.
App& at_lesson(Layout layout) {
    App& app = App::fresh(App::Start::elsewhere);
    app.runtime().controllers().learn.endCelebration();
    app.resize(layout == Layout::wide ? cube::systest::kDesktop : cube::systest::kPhone);
    app.go("learn");
    voice(app).said.clear();
    open_lesson(app, LearnController::Daisy);
    return app;
}

// What the speaker button on show would read.
[[nodiscard]] QString words_on_show(App& app) {
    QQuickItem* button = app.find("lesson.speak");
    REQUIRE(button != nullptr);
    return button->property("words").toString();
}

void expect_no_qml_warnings() {
    const auto warnings = cube::systest::take_qml_warnings();
    for (const auto& warning : warnings) {
        UNSCOPED_INFO(warning.where.toStdString() << ": " << warning.message.toStdString());
    }
    CHECK(warnings.empty());
}

}  // namespace

TEST_CASE("the speaker button reads the lesson aloud, and pressed again stops", "[system][learn]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_lesson(layout);
        static_cast<void>(cube::systest::take_qml_warnings());
        const QString words = words_on_show(app);
        CHECK(words.startsWith(qtTrId("learn.lesson.daisy.title")));
        // Nothing is said until somebody asks.
        CHECK(voice(app).said.isEmpty());
        CHECK(app.find_button(qtTrId("learn.speak.button")) != nullptr);

        app.click("lesson.speak");
        CHECK(voice(app).said == QStringList{words});
        CHECK(voice(app).speaking());
        CHECK(speech(app).wanted());
        CHECK(app.find_button(qtTrId("learn.speak.stop")) != nullptr);

        app.click("lesson.speak");
        CHECK_FALSE(voice(app).speaking());
        CHECK_FALSE(speech(app).wanted());
        CHECK(app.find_button(qtTrId("learn.speak.button")) != nullptr);
        expect_no_qml_warnings();
    }
}

TEST_CASE("a learner who is read to hears the next lesson, until they leave it",
          "[system][learn]") {
    const Layout layout = GENERATE(Layout::narrow, Layout::wide);
    DYNAMIC_SECTION("in the " << cube::systest::to_string(layout) << " layout") {
        App& app = at_lesson(layout);
        static_cast<void>(cube::systest::take_qml_warnings());
        app.click("lesson.speak");
        voice(app).finish();

        open_lesson(app, LearnController::WhiteCross);
        const QString next = words_on_show(app);
        CHECK(next.startsWith(qtTrId("learn.lesson.whiteCross.title")));
        REQUIRE(app.wait_for([&]() { return voice(app).speaking(); }));
        CHECK(voice(app).said.last() == next);

        // Help over the lesson quiets it, and closing it does not start the
        // lesson over.
        app.click("lesson.help");
        REQUIRE(app.wait_for([&]() { return !voice(app).speaking(); }));
        const qsizetype times = voice(app).said.size();
        app.click("lesson.back");
        REQUIRE(app.wait_for([&]() { return app.find("lesson.speak") != nullptr; }));
        app.pump(150);
        CHECK(voice(app).said.size() == times);

        // Leaving the lesson stops it.
        app.click("lesson.speak");
        REQUIRE(voice(app).speaking());
        app.click("lesson.back");
        REQUIRE(app.wait_for([&]() { return app.screen() == "learn"; }));
        CHECK(app.wait_for([&]() { return !voice(app).speaking(); }));
        expect_no_qml_warnings();
    }
}

TEST_CASE("where there is no voice a lesson has no speaker button", "[system][learn]") {
    App& app = at_lesson(Layout::narrow);
    auto& silent = voice(app);
    REQUIRE(app.find("lesson.speak") != nullptr);

    // As on a device with no voice for the app's language. CHECK, so that the
    // voice comes back for the cases after this one whatever happens.
    silent.setPresent(false);
    CHECK(app.wait_for([&]() { return app.find("lesson.speak") == nullptr; }));
    silent.setPresent(true);
    CHECK(app.wait_for([&]() { return app.find("lesson.speak") != nullptr; }));
}
