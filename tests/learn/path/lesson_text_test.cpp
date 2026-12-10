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
        // Numbered steps, or (the yellow cross) shapes to look for.
        CHECK((!list("steps", lesson).isEmpty() || !ask("shapes", lesson).toList().isEmpty()));
        for (const QString& step : list("steps", lesson)) {
            CHECK(step.contains(".step"));
        }
    }
    CHECK(text("title", kLessons).isEmpty());
}

TEST_CASE("every pattern a lesson uses has its name, its turns and its trick",
          "[learn][path][qml]") {
    QStringList taught;
    for (int lesson = 0; lesson < kLessons; ++lesson) {
        for (const QString& pattern : list("patterns", lesson)) {
            INFO("lesson " << lesson << ", " << pattern.toStdString());
            CHECK(text("patternName", pattern) == "learn.pattern." + pattern + ".name");
            CHECK(text("patternMoves", pattern) == "learn.pattern." + pattern + ".moves");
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
