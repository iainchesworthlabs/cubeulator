// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "learn/path/learn_controller.hpp"

#include "learn/cards/learner_store.hpp"

#include "colour_name.hpp"

#include <cube/nxn/cube.hpp>
#include <cube/solver/cube.hpp>

#include <algorithm>
#include <cstddef>
#include <vector>

namespace cube::app {

namespace {

using cube::solver::Face;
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

[[nodiscard]] std::uint32_t bit_of(LessonId lesson) noexcept {
    return 1U << static_cast<unsigned>(lesson);
}

[[nodiscard]] QString side_letter(Face face) {
    switch (face) {
        case Face::U:
            return QStringLiteral("U");
        case Face::D:
            return QStringLiteral("D");
        case Face::L:
            return QStringLiteral("L");
        case Face::R:
            return QStringLiteral("R");
        case Face::F:
            return QStringLiteral("F");
        case Face::B:
            return QStringLiteral("B");
    }
    return QStringLiteral("U");
}

// The facelet (numbered as NCube numbers them) that is at `row`, `col` of a side
// as someone sees it from outside, which is how the 3D views are painted. The
// same mirroring as cube::nxn::outside_view, which gives colours and not the
// numbers a lesson's goal is written in.
[[nodiscard]] std::size_t facelet_seen_at(const cube::nxn::NCube& cube, Face face, int row,
                                          int col) {
    const int last = cube.size() - 1;
    if (face == Face::R || face == Face::B) {
        col = last - col;
    } else if (face == Face::D) {
        row = last - row;
    }
    return cube.geometry().index(face, row, col);
}

}  // namespace

LearnController::LearnController(LearnerStore& learners, QObject* parent)
    : QObject(parent), store_(learners) {
    followLearner();
    connect(&store_, &LearnerStore::learnersChanged, this, &LearnController::learnersChanged);
    connect(&store_, &LearnerStore::currentChanged, this, [this]() {
        followLearner();
        emit learnerChanged();
        emit lessonsChanged();
    });
    // What is said of the open lesson changes with the ticks and with which
    // lesson is open.
    connect(this, &LearnController::lessonsChanged, this, &LearnController::progressChanged);
    connect(this, &LearnController::lessonChanged, this, &LearnController::progressChanged);
}

// Someone else is learning, or the one who is has been put somewhere else (Start
// again; a card taken away and a new one made, which can have the same number):
// show what they had open. A tick changes neither, so it leaves the course on
// show alone.
void LearnController::followLearner() {
    const cube::teach::Learner& learner = store_.currentLearner();
    if (learner.id == learnerId_ && learner.last == lastSeen_) {
        return;
    }
    learnerId_ = learner.id;
    lastSeen_ = learner.last;
    setCourse(static_cast<Course>(cube::teach::course_of(learner.last)));
    setLesson(static_cast<Lesson>(learner.last));
    setCelebrating(-1);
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

bool LearnController::ticked(LessonId lesson) const {
    return (store_.currentLearner().ticked & bit_of(lesson)) != 0U;
}

bool LearnController::allTicked(CourseId course) const {
    return std::ranges::all_of(cube::teach::lessons_of(course),
                               [this](LessonId lesson) { return ticked(lesson); });
}

QVariantList LearnController::lessons() const {
    QVariantList list;
    for (const LessonId id : cube::teach::lessons_of(courseId())) {
        list.append(QVariantMap{
            {QStringLiteral("lesson"), static_cast<int>(id)},
            {QStringLiteral("ticked"), ticked(id)},
        });
    }
    return list;
}

int LearnController::upNext() const {
    const LessonId last = store_.currentLearner().last;
    if (cube::teach::course_of(last) == courseId() && !ticked(last)) {
        return static_cast<int>(last);
    }
    for (const LessonId id : cube::teach::lessons_of(courseId())) {
        if (!ticked(id)) {
            return static_cast<int>(id);
        }
    }
    return -1;
}

bool LearnController::courseDone() const {
    return allTicked(courseId());
}

bool LearnController::otherCourseDone() const {
    return allTicked(course_ == Cube3 ? CourseId::Cube2 : CourseId::Cube3);
}

bool LearnController::lessonTicked() const {
    return ticked(static_cast<LessonId>(lesson_));
}

int LearnController::nextLesson() const {
    const auto open = static_cast<LessonId>(lesson_);
    const auto course = cube::teach::lessons_of(cube::teach::course_of(open));
    const auto found = std::ranges::find(course, open);
    if (found == course.end()) {
        return -1;
    }
    const auto at = static_cast<std::size_t>(found - course.begin());
    for (std::size_t on = 1; on < course.size(); ++on) {
        const LessonId candidate = course[(at + on) % course.size()];
        if (!ticked(candidate)) {
            return static_cast<int>(candidate);
        }
    }
    return -1;
}

void LearnController::setLesson(Lesson lesson) {
    if (lesson == lesson_) {
        return;
    }
    lesson_ = lesson;
    emit lessonChanged();
}

void LearnController::setCelebrating(int lesson) {
    if (lesson == celebrating_) {
        return;
    }
    celebrating_ = lesson;
    emit celebratingChanged();
}

bool LearnController::openLesson(int lesson) {
    if (!is_lesson(lesson)) {
        return false;
    }
    const auto id = static_cast<LessonId>(lesson);
    setCelebrating(-1);
    setCourse(static_cast<Course>(cube::teach::course_of(id)));
    setLesson(static_cast<Lesson>(lesson));
    cube::teach::Learner learner = store_.currentLearner();
    learner.last = id;
    store_.update(learner);
    return true;
}

void LearnController::tick(int lesson) {
    if (!is_lesson(lesson) || ticked(static_cast<LessonId>(lesson))) {
        return;
    }
    cube::teach::Learner learner = store_.currentLearner();
    learner.ticked |= bit_of(static_cast<LessonId>(lesson));
    store_.update(learner);
    setCelebrating(lesson);
}

void LearnController::endCelebration() {
    setCelebrating(-1);
}

QVariantMap LearnController::goalStickers(int lesson) const {
    if (!is_lesson(lesson)) {
        return {};
    }
    return painted(cube::teach::goal(static_cast<LessonId>(lesson)));
}

QVariantMap LearnController::painted(const cube::teach::Goal& goal) {
    std::vector<bool> matters(goal.cube.facelets().size(), false);
    for (const std::size_t facelet : goal.facelets) {
        if (facelet < matters.size()) {
            matters[facelet] = true;
        }
    }
    QVariantMap sides;
    const int size = goal.cube.size();
    for (const Face face : cube::solver::kAllFaces) {
        QVariantList colours;
        colours.reserve(static_cast<qsizetype>(size) * size);
        for (int row = 0; row < size; ++row) {
            for (int col = 0; col < size; ++col) {
                const std::size_t facelet = facelet_seen_at(goal.cube, face, row, col);
                colours.append(matters[facelet] ? colour_name(goal.cube.facelet(facelet))
                                                : QString());
            }
        }
        sides.insert(side_letter(face), colours);
    }
    return sides;
}

}  // namespace cube::app
