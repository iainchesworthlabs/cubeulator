// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "learn/path/learn_controller.hpp"

#include "learn/cards/learner_store.hpp"

#include <cstdint>

namespace cube::app {

namespace {

using cube::teach::CourseId;
using cube::teach::LessonId;

// QML's numbers are the library's.
static_assert(static_cast<int>(LearnController::Cube2) == static_cast<int>(CourseId::Cube2));
static_assert(static_cast<int>(LearnController::Meet2) == static_cast<int>(LessonId::Meet2));
static_assert(static_cast<int>(LearnController::TwistCorners2) ==
              static_cast<int>(cube::teach::kLessonCount) - 1);

[[nodiscard]] bool is_lesson(int number) noexcept {
    return number >= 0 && number < static_cast<int>(cube::teach::kLessonCount);
}

}  // namespace

LearnController::LearnController(LearnerStore& learners, QObject* parent)
    : QObject(parent), store_(learners) {
    connect(&store_, &LearnerStore::learnersChanged, this, &LearnController::learnersChanged);
    connect(&store_, &LearnerStore::currentChanged, this, [this]() {
        emit learnerChanged();
        emit lessonsChanged();
    });
}

QString LearnController::deviceKind() const {
    return store_.deviceKind();
}

QVariantList LearnController::learners() const {
    return store_.learners();
}

QVariantMap LearnController::learner() const {
    return store_.current();
}

CourseId LearnController::courseId() const noexcept {
    return static_cast<CourseId>(course_);
}

void LearnController::setCourse(Course course) {
    if (course == course_) {
        return;
    }
    course_ = course;
    emit courseChanged();
    emit lessonsChanged();
}

int LearnController::cubeSize() const noexcept {
    return cube::teach::cube_size(courseId());
}

QVariantList LearnController::lessons() const {
    const std::uint32_t ticked = store_.currentLearner().ticked;
    QVariantList list;
    for (const LessonId id : cube::teach::lessons_of(courseId())) {
        const auto number = static_cast<unsigned>(id);
        list.append(QVariantMap{
            {QStringLiteral("lesson"), static_cast<int>(number)},
            {QStringLiteral("ticked"), (ticked & (1U << number)) != 0U},
        });
    }
    return list;
}

bool LearnController::openLesson(int lesson) {
    if (!is_lesson(lesson)) {
        return false;
    }
    const auto id = static_cast<LessonId>(lesson);
    setCourse(static_cast<Course>(cube::teach::course_of(id)));
    if (const auto opened = static_cast<Lesson>(lesson); opened != lesson_) {
        lesson_ = opened;
        emit lessonChanged();
    }
    cube::teach::Learner learner = store_.currentLearner();
    learner.last = id;
    store_.update(learner);
    return true;
}

void LearnController::tick(int lesson) {
    if (!is_lesson(lesson)) {
        return;
    }
    cube::teach::Learner learner = store_.currentLearner();
    learner.ticked |= 1U << static_cast<unsigned>(lesson);
    store_.update(learner);
}

}  // namespace cube::app
