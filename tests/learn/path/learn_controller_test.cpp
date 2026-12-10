// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// What the Learn screens are about (LearnController).
#include "learn/path/learn_controller.hpp"
#include "learn/cards/learner_store.hpp"

#include <catch2/catch_test_macros.hpp>

#include <QString>
#include <QVariantMap>

using cube::app::LearnController;
using cube::app::LearnerStore;

namespace {

// How many of the lessons listed are ticked.
[[nodiscard]] int ticked(const LearnController& learn) {
    int count = 0;
    for (const QVariant& lesson : learn.lessons()) {
        count += lesson.toMap().value(QStringLiteral("ticked")).toBool() ? 1 : 0;
    }
    return count;
}

}  // namespace

TEST_CASE("opening a lesson opens its course and is remembered", "[learn][path]") {
    LearnerStore learners;
    LearnController learn(learners);
    CHECK(learn.course() == LearnController::Cube3);
    CHECK(learn.cubeSize() == 3);
    CHECK(learn.lessons().size() == 9);

    REQUIRE(learn.openLesson(LearnController::PlaceCorners2));
    CHECK(learn.lesson() == LearnController::PlaceCorners2);
    CHECK(learn.course() == LearnController::Cube2);
    CHECK(learn.cubeSize() == 2);
    CHECK(learn.lessons().size() == 4);
    CHECK(learn.learner().value(QStringLiteral("last")).toInt() == LearnController::PlaceCorners2);
}

TEST_CASE("a number that is no lesson opens and ticks nothing", "[learn][path]") {
    LearnerStore learners;
    LearnController learn(learners);
    CHECK_FALSE(learn.openLesson(-1));
    CHECK_FALSE(learn.openLesson(13));
    learn.tick(13);
    CHECK(learn.learner().value(QStringLiteral("ticked")).toInt() == 0);
}

TEST_CASE("a tick is the learner's, and is listed", "[learn][path]") {
    LearnerStore learners;
    LearnController learn(learners);
    CHECK(ticked(learn) == 0);
    learn.tick(LearnController::Daisy);
    learn.tick(LearnController::Daisy);
    CHECK(ticked(learn) == 1);
    CHECK(learn.lessons().at(1).toMap().value(QStringLiteral("ticked")).toBool());
}
