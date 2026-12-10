// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <cube/teach/teach.hpp>

#include <QObject>
#include <QString>
#include <QVariantList>
#include <QVariantMap>

namespace cube::app {

class LearnerStore;

// What the Learn screens are about: who is learning, the course, its lessons and
// which are ticked, and the lesson that is open. QML knows it as `Learn`. It
// words nothing: LessonText.qml turns a lesson's number into its words.
//
// The first version, for package P3 to build on.
class LearnController : public QObject {
    Q_OBJECT

    // "onePerson", "family" or "visitor" (LearnerStore::deviceKind).
    Q_PROPERTY(QString deviceKind READ deviceKind CONSTANT)
    // Everyone on this device, and the one learning now (LearnerStore).
    Q_PROPERTY(QVariantList learners READ learners NOTIFY learnersChanged)
    Q_PROPERTY(QVariantMap learner READ learner NOTIFY learnerChanged)
    Q_PROPERTY(Course course READ course WRITE setCourse NOTIFY courseChanged)
    // The side length of the course's cube: 3 or 2.
    Q_PROPERTY(int cubeSize READ cubeSize NOTIFY courseChanged)
    // The course's lessons in order, each { lesson, ticked }.
    Q_PROPERTY(QVariantList lessons READ lessons NOTIFY lessonsChanged)
    // The lesson that is open, or was last.
    Q_PROPERTY(Lesson lesson READ lesson NOTIFY lessonChanged)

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
    [[nodiscard]] Lesson lesson() const noexcept { return lesson_; }

    // Opens a lesson - any of them: none is locked - and its course. False for a
    // number that is no lesson's.
    Q_INVOKABLE bool openLesson(int lesson);
    // Ticks a lesson off for the one who is learning.
    Q_INVOKABLE void tick(int lesson);

signals:
    void learnersChanged();
    void learnerChanged();
    void courseChanged();
    void lessonsChanged();
    void lessonChanged();

private:
    [[nodiscard]] cube::teach::CourseId courseId() const noexcept;

    LearnerStore& store_;
    Course course_ = Cube3;
    Lesson lesson_ = Meet3;
};

}  // namespace cube::app
