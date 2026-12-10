// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The words of each lesson (LessonText.qml). No translator is installed here, so
// each string comes back as its id, which says whose words they are: what this
// holds is that every lesson has its own parts, in order.
#include <catch2/catch_test_macros.hpp>

#include "qml_test_app.hpp"

#include <cube/teach/teach.hpp>

#include <QJSValue>
#include <QMetaObject>
#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariant>
#include <QVariantList>
#include <QVariantMap>

namespace {

[[nodiscard]] QVariant ask(const char* function, const QVariant& of) {
    QObject* words =
        cube::test::qml_engine().singletonInstance<QObject*>("Cubeulator", "LessonText");
    REQUIRE(words != nullptr);
    QVariant answer;
    REQUIRE(QMetaObject::invokeMethod(words, function, Q_RETURN_ARG(QVariant, answer),
                                      Q_ARG(QVariant, of)));
    if (answer.metaType() == QMetaType::fromType<QJSValue>()) {
        return answer.value<QJSValue>().toVariant();
    }
    return answer;
}

[[nodiscard]] QString text(const char* function, const QVariant& of) {
    return ask(function, of).toString();
}

[[nodiscard]] QStringList list(const char* function, const QVariant& of) {
    return ask(function, of).toStringList();
}

constexpr int kLessons = static_cast<int>(cube::teach::kLessonCount);

}  // namespace

TEST_CASE("every lesson has a title, and something to follow", "[learn][path][qml]") {
    for (int lesson = 0; lesson < kLessons; ++lesson) {
        INFO("lesson " << lesson);
        CHECK(text("title", lesson).startsWith("learn.lesson."));
        CHECK(text("title", lesson).endsWith(".title"));
        // Numbered steps, cases to look for, or (meeting the cube) the pieces.
        CHECK((!list("steps", lesson).isEmpty() || !ask("shapes", lesson).toList().isEmpty() ||
               !ask("pieces", lesson).toList().isEmpty()));
        for (const QString& step : list("steps", lesson)) {
            CHECK(step.contains(".step"));
        }
    }
    CHECK(text("title", kLessons).isEmpty());
}

TEST_CASE("only meeting the 3x3 is done on the screen's cube, and every other says to pick one up",
          "[learn][path][qml]") {
    for (int lesson = 0; lesson < kLessons; ++lesson) {
        INFO("lesson " << lesson);
        const bool on_screen = lesson == static_cast<int>(cube::teach::LessonId::Meet3);
        CHECK(ask("onScreen", lesson).toBool() == on_screen);
        const bool two = lesson >= static_cast<int>(cube::teach::LessonId::Meet2);
        const QString expected = on_screen ? QStringLiteral("learn.lesson.useScreen")
                                 : two     ? QStringLiteral("learn.lesson.useOwn2")
                                           : QStringLiteral("learn.lesson.useOwn");
        CHECK(text("cubeTitle", lesson) == expected);
        // Read aloud says which as well, before anything else but the title.
        if (!on_screen) {
            CHECK(text("speech", lesson).indexOf(expected) == text("title", lesson).size() + 2);
        }
    }
}

TEST_CASE("the daisy teaches the five places the white can be", "[learn][path][qml]") {
    const int daisy = static_cast<int>(cube::teach::LessonId::Daisy);
    const QVariantList cases = ask("shapes", daisy).toList();
    REQUIRE(cases.size() == 5);
    const QStringList drawings{"whiteOnRight", "whiteOnLeft", "whiteAtTop", "whiteAtBottom",
                               "whiteUnder"};
    const QString said = text("speech", daisy);
    qsizetype at = 0;
    for (qsizetype i = 0; i < cases.size(); ++i) {
        const QVariantMap one = cases[i].toMap();
        CHECK(one.value("drawing").toString() == drawings[i]);
        // Each is read out, in the order it is on screen, after the rule that
        // goes with all of them.
        const qsizetype found = said.indexOf(one.value("name").toString() + ".", at);
        CHECK(found > at);
        at = said.indexOf(one.value("todo").toString(), found);
        CHECK(at > found);
    }
    CHECK(said.indexOf(text("shapesIntro", daisy)) < said.indexOf("learn.lesson.daisy.caseRight"));
}

TEST_CASE("the white cross shows what there is now, what to make and what is not it",
          "[learn][path][qml]") {
    const int cross = static_cast<int>(cube::teach::LessonId::WhiteCross);
    const QVariantList both = ask("beforeAndAfter", cross).toList();
    REQUIRE(both.size() == 2);
    CHECK(both[0].toMap().value("drawing").toString() == "daisy");
    CHECK(both[1].toMap().value("drawing").toString() == "crossUnder");
    CHECK(ask("notThis", cross).toMap().value("drawing").toString() == "crossWrong");
    const QString said = text("speech", cross);
    for (const char* part : {"before", "after", "yellowStays", "noMatch"}) {
        INFO(part);
        CHECK(said.contains(QStringLiteral("learn.lesson.whiteCross.") + part));
    }
}

TEST_CASE("meeting the cube names its pieces, and read aloud says them", "[learn][path][qml]") {
    const int meet = static_cast<int>(cube::teach::LessonId::Meet3);
    CHECK(ask("pieces", meet).toList().size() == 3);
    CHECK(ask("pieces", static_cast<int>(cube::teach::LessonId::Meet2)).toList().size() == 1);
    const QString said = text("speech", meet);
    for (const char* part : {"centre", "centreLine", "edge", "edgeLine", "corner", "cornerLine"}) {
        INFO(part);
        CHECK(said.contains(QStringLiteral("learn.lesson.meet3.") + part + "."));
    }
}

TEST_CASE("every pattern a lesson uses has its name, its turns and its trick",
          "[learn][path][qml]") {
    QStringList taught;
    for (int lesson = 0; lesson < kLessons; ++lesson) {
        for (const QString& pattern : list("patterns", lesson)) {
            INFO("lesson " << lesson << ", " << pattern.toStdString());
            CHECK(text("patternName", pattern) == "learn.pattern." + pattern + ".name");
            CHECK(text("patternMoves", pattern) == "learn.pattern." + pattern + ".moves");
            // And one by one, for the list on screen (an id has no commas).
            CHECK(list("patternTurns", pattern) ==
                  QStringList{"Learn.pattern." + pattern + ".moves"});
            CHECK(text("patternTrick", pattern) == "learn.pattern." + pattern + ".trick");
            taught.append(pattern);
        }
    }
    // The six patterns of lessons.md, the Slide with its mirror image.
    taught.removeDuplicates();
    taught.sort();
    CHECK(taught ==
          QStringList{"chase", "door", "fish", "lift", "slideLeft", "slideRight", "twist"});
}

TEST_CASE("the 2x2's last lesson is the 3x3's, under its own title", "[learn][path][qml]") {
    const int three = static_cast<int>(cube::teach::LessonId::TwistCorners3);
    const int two = static_cast<int>(cube::teach::LessonId::TwistCorners2);
    for (const char* part : {"make", "warning", "slip", "stuck"}) {
        INFO(part);
        CHECK(text(part, two) == text(part, three));
    }
    CHECK(list("steps", two) == list("steps", three));
    CHECK(list("patterns", two) == list("patterns", three));
    CHECK(text("title", two) != text("title", three));
}

TEST_CASE("read aloud says the whole lesson, in the order it is on screen", "[learn][path][qml]") {
    for (int lesson = 0; lesson < kLessons; ++lesson) {
        INFO("lesson " << lesson);
        const QString said = text("speech", lesson);
        CHECK(said.startsWith(text("title", lesson)));
        qsizetype at = 0;
        for (const QString& step : list("steps", lesson)) {
            const qsizetype found = said.indexOf(step, at);
            CHECK(found >= at);
            at = found;
        }
        if (const QString slip = text("slip", lesson); !slip.isEmpty()) {
            CHECK(said.indexOf(slip) > at);
        }
    }
}
