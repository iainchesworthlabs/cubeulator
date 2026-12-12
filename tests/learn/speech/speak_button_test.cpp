// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The speaker button (SpeakButton.qml), loaded for real behind the app's
// controllers, with a voice that makes no sound.
#include "qml_test_app.hpp"
#include "silent_voice.hpp"

#include <catch2/catch_test_macros.hpp>

#include <QCoreApplication>
#include <QLocale>
#include <QMetaObject>
#include <QQmlComponent>
#include <QQuickItem>
#include <QString>
#include <QUrl>

#include <memory>

using cube::test::silent_voice_of;

namespace {

const QString kWords = QStringLiteral("Hold your cube with yellow on top.");
const QString kMore = QStringLiteral("Find an edge with white on it.");

// What QML put off with Qt.callLater has happened.
void settle() {
    QCoreApplication::processEvents();
    QCoreApplication::processEvents();
}

// A column with one speaker button in it, as a lesson has, for a learner who
// has not asked to be read to.
class Page {
public:
    Page() {
        speech().setLanguage(QLocale(QLocale::English));
        speech().setWanted(false);
        speech().stop();
        voice().said.clear();

        QQmlComponent component(&cube::test::qml_engine());
        component.setData(
            "import QtQuick\n"
            "import Cubeulator\n"
            "Column {\n"
            "    width: 400\n"
            "    SpeakButton { objectName: \"speak\" }\n"
            "}\n",
            QUrl());
        column_.reset(qobject_cast<QQuickItem*>(component.create()));
        INFO(component.errorString().toStdString());
        REQUIRE(column_ != nullptr);
        speak_ = column_->childItems().value(0);
        REQUIRE(speak_ != nullptr);
        speak_->setProperty("words", kWords);
        settle();
    }
    ~Page() {
        column_.reset();
        speech().setLanguage(QLocale(QLocale::English));
        speech().setWanted(false);
    }
    Page(const Page&) = delete;
    Page& operator=(const Page&) = delete;
    Page(Page&&) = delete;
    Page& operator=(Page&&) = delete;

    static cube::app::ReadAloud& speech() { return cube::test::app_controllers().readAloud; }
    static cube::test::SilentVoice& voice() { return silent_voice_of(speech()); }

    [[nodiscard]] QQuickItem& speak() { return *speak_; }
    [[nodiscard]] qreal height() {
        column_->polish();
        column_->ensurePolished();
        settle();
        return column_->implicitHeight();
    }
    // The button a person presses, and what it says.
    [[nodiscard]] QQuickItem& button() {
        QQuickItem* inside = speak_->childItems().value(0);
        REQUIRE(inside != nullptr);
        return *inside;
    }
    [[nodiscard]] QString label() { return button().property("text").toString(); }
    void press() {
        REQUIRE(QMetaObject::invokeMethod(&button(), "clicked"));
        settle();
    }
    void destroy() {
        column_.reset();
        speak_ = nullptr;
    }

private:
    std::unique_ptr<QQuickItem> column_;
    QQuickItem* speak_ = nullptr;
};

}  // namespace

TEST_CASE("the speaker button is there only where there is a voice", "[learn][speech]") {
    Page page;
    CHECK(page.speak().isVisible());
    CHECK(page.speak().implicitHeight() >= 44);

    // Yiddish, which the voice here cannot speak, as most devices cannot.
    Page::speech().setLanguage(QLocale(QLocale::Yiddish));
    settle();
    CHECK_FALSE(page.speak().isVisible());

    Page::speech().setLanguage(QLocale(QLocale::German));
    settle();
    CHECK(page.speak().isVisible());
}

TEST_CASE("nothing is read until the speaker button is pressed", "[learn][speech]") {
    Page page;
    page.speak().setProperty("words", kMore);
    settle();
    CHECK(Page::voice().said.isEmpty());
    CHECK(page.label() == qtTrId("learn.speak.button"));

    page.press();
    CHECK(Page::voice().said == QStringList{kMore});
    CHECK(Page::speech().wanted());
    CHECK(page.label() == qtTrId("learn.speak.stop"));

    Page::voice().finish();
    CHECK(page.label() == qtTrId("learn.speak.button"));
    // Heard to the end, it still reads the next ones.
    CHECK(Page::speech().wanted());
}

TEST_CASE("pressing the button while it reads stops it, for good", "[learn][speech]") {
    Page page;
    page.press();
    page.press();
    CHECK_FALSE(Page::voice().speaking());
    CHECK_FALSE(Page::speech().wanted());
    CHECK(page.label() == qtTrId("learn.speak.button"));

    page.speak().setProperty("words", kMore);
    settle();
    CHECK(Page::voice().said == QStringList{kWords});
}

TEST_CASE("a learner who is read to hears new words as they come", "[learn][speech]") {
    Page page;
    page.press();
    Page::voice().finish();

    page.speak().setProperty("words", kMore);
    settle();
    CHECK(Page::voice().said == QStringList{kWords, kMore});
    CHECK(page.label() == qtTrId("learn.speak.stop"));
}

TEST_CASE("words that are covered stop, and do not start over by themselves", "[learn][speech]") {
    Page page;
    page.press();
    REQUIRE(Page::voice().speaking());

    // A panel over the lesson, and closed again.
    page.speak().setVisible(false);
    settle();
    CHECK_FALSE(Page::voice().speaking());
    page.speak().setVisible(true);
    settle();
    CHECK(Page::voice().said == QStringList{kWords});
    CHECK_FALSE(Page::voice().speaking());
    CHECK(Page::speech().wanted());

    // Words that changed while they were covered are new, and are read.
    page.speak().setVisible(false);
    page.speak().setProperty("words", kMore);
    settle();
    CHECK(Page::voice().said == QStringList{kWords});
    page.speak().setVisible(true);
    settle();
    CHECK(Page::voice().said == QStringList{kWords, kMore});
}

TEST_CASE("a screen that is left stops being read", "[learn][speech]") {
    Page page;
    page.press();
    REQUIRE(Page::voice().speaking());
    page.destroy();
    CHECK_FALSE(Page::voice().speaking());
    CHECK(Page::speech().reading().isEmpty());
    // They are still read to, on the next one.
    CHECK(Page::speech().wanted());
}
