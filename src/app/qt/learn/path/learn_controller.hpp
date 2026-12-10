// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <cube/teach/teach.hpp>

#include <QObject>
#include <QString>
#include <QVariantList>
#include <QVariantMap>

#include <cstdint>

namespace cube::app {

class LearnerStore;

// What the Learn screens are about: who is learning, the course, its lessons and
// which are ticked, the lesson that is open and what its cube looks like when it
// is done. QML knows it as `Learn`. It words nothing: LessonText.qml turns a
// lesson's number into its words.
//
// A lesson is ticked with tick(), from the lesson screen or a panel over it. A
// lesson ticked for the first time is then `celebrating` until the lesson screen
// has shown that (endCelebration) or another lesson is opened.
class LearnController : public QObject {
    Q_OBJECT

    // "onePerson", "family" or "visitor" (LearnerStore::deviceKind).
    Q_PROPERTY(QString deviceKind READ deviceKind CONSTANT)
    // Everyone on this device, and the one learning now (LearnerStore).
    Q_PROPERTY(QVariantList learners READ learners NOTIFY learnersChanged)
    Q_PROPERTY(QVariantMap learner READ learner NOTIFY learnerChanged)
    // The course on show. It follows the learner: whoever is learning, from the
    // start of the app on, is shown the course of the lesson they last had open.
    Q_PROPERTY(Course course READ course WRITE setCourse NOTIFY courseChanged)
    // The side length of the course's cube: 3 or 2.
    Q_PROPERTY(int cubeSize READ cubeSize NOTIFY courseChanged)
    // The course's lessons in order, each { lesson, ticked }.
    Q_PROPERTY(QVariantList lessons READ lessons NOTIFY lessonsChanged)
    // The lesson of the course the learner is up to: the one they last had open,
    // or the first not ticked. -1 when every one is ticked.
    Q_PROPERTY(int upNext READ upNext NOTIFY lessonsChanged)
    // Whether every lesson of the course is ticked, and of the other course.
    Q_PROPERTY(bool courseDone READ courseDone NOTIFY lessonsChanged)
    Q_PROPERTY(bool otherCourseDone READ otherCourseDone NOTIFY lessonsChanged)
    // The lesson that is open, or was last.
    Q_PROPERTY(Lesson lesson READ lesson NOTIFY lessonChanged)
    // Whether that lesson is ticked.
    Q_PROPERTY(bool lessonTicked READ lessonTicked NOTIFY progressChanged)
    // The lesson to offer after the open one: the next in its course that is not
    // ticked, going round to the start of the course. -1 when there is none.
    Q_PROPERTY(int nextLesson READ nextLesson NOTIFY progressChanged)
    // The lesson that has just been ticked off and is to be celebrated, or -1.
    Q_PROPERTY(int celebrating READ celebrating NOTIFY celebratingChanged)

public:
    // cube::teach::CourseId, in the same order.
    enum Course { Cube3, Cube2 };
    Q_ENUM(Course)

    // cube::teach::LessonId, in the same order.
    enum Lesson {
        Meet3,
        Daisy,
        WhiteCross,
        WhiteCorners,
        MiddleLayer,
        YellowCross,
        MatchEdges,
        PlaceCorners3,
        TwistCorners3,
        Meet2,
        WhiteSide2,
        PlaceCorners2,
        TwistCorners2,
    };
    Q_ENUM(Lesson)

    explicit LearnController(LearnerStore& learners, QObject* parent = nullptr);

    [[nodiscard]] QString deviceKind() const;
    [[nodiscard]] QVariantList learners() const;
    [[nodiscard]] QVariantMap learner() const;
    [[nodiscard]] Course course() const noexcept { return course_; }
    void setCourse(Course course);
    [[nodiscard]] int cubeSize() const noexcept;
    [[nodiscard]] QVariantList lessons() const;
    [[nodiscard]] int upNext() const;
    [[nodiscard]] bool courseDone() const;
    [[nodiscard]] bool otherCourseDone() const;
    [[nodiscard]] Lesson lesson() const noexcept { return lesson_; }
    [[nodiscard]] bool lessonTicked() const;
    [[nodiscard]] int nextLesson() const;
    [[nodiscard]] int celebrating() const noexcept { return celebrating_; }

    // Opens a lesson - any of them: none is locked - and its course. False for a
    // number that is no lesson's.
    Q_INVOKABLE bool openLesson(int lesson);
    // Ticks a lesson off for the one who is learning.
    Q_INVOKABLE void tick(int lesson);
    // The celebration has been seen.
    Q_INVOKABLE void endCelebration();

    // The cube as a lesson leaves it (cube::teach::goal), as painted() gives
    // it. Empty for a number that is no lesson's.
    Q_INVOKABLE QVariantMap goalStickers(int lesson) const;
    // A goal as the 3D views are painted: side letter -> N x N colour names,
    // each side as seen from outside it, with an empty name for a sticker the
    // lesson does not care about.
    [[nodiscard]] static QVariantMap painted(const cube::teach::Goal& goal);

signals:
    void learnersChanged();
    void learnerChanged();
    void courseChanged();
    void lessonsChanged();
    void lessonChanged();
    void progressChanged();
    void celebratingChanged();

private:
    [[nodiscard]] cube::teach::CourseId courseId() const noexcept;
    [[nodiscard]] bool ticked(cube::teach::LessonId lesson) const;
    [[nodiscard]] bool allTicked(cube::teach::CourseId course) const;
    void setLesson(Lesson lesson);
    void setCelebrating(int lesson);
    void followLearner();

    LearnerStore& store_;
    // Who is being followed, and the lesson they last had open.
    std::uint32_t learnerId_ = 0;
    cube::teach::LessonId lastSeen_{};
    Course course_ = Cube3;
    Lesson lesson_ = Meet3;
    int celebrating_ = -1;
};

}  // namespace cube::app
