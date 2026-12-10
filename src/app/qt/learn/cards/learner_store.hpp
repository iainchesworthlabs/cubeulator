// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <cube/learner/learner.hpp>

#include <QObject>
#include <QString>
#include <QVariantList>
#include <QVariantMap>

#include <vector>

namespace cube::app {

// The people learning on this device, each with how far they have got
// (docs/design/teaching/README.md, "Who's learning?"). Kept on the device;
// nothing is sent anywhere. QML knows it as `LearnerStore`, and the screens
// that only need to read it ask `Learn`.
//
// A stub until package P2 writes it: one learner, in memory, on a family's
// device. Records are to be kept with cube::teach::write_learners - in a file,
// and in the browser, where files do not survive a reload, in QSettings.
class LearnerStore : public QObject {
    Q_OBJECT

    // Whose the device is, which decides how a person finds their place:
    // "onePerson" (an iPhone), "family" (an iPad, a computer) or "visitor" (the
    // web).
    Q_PROPERTY(QString deviceKind READ deviceKind CONSTANT)
    // What opening Learn shows first: "path" (the lessons), "cards" (Who's
    // learning?) or "lesson" (straight into the current learner's lesson, as on
    // a first visit on the web).
    Q_PROPERTY(QString opensOn READ opensOn NOTIFY learnersChanged)
    // One map per learner: id, picture, name, ticked (one bit per lesson), last
    // (the lesson last open) and readAloud.
    Q_PROPERTY(QVariantList learners READ learners NOTIFY learnersChanged)
    // The one who is learning now, as above. There is always one.
    Q_PROPERTY(QVariantMap current READ current NOTIFY currentChanged)

public:
    explicit LearnerStore(QObject* parent = nullptr);

    [[nodiscard]] QString deviceKind() const;
    [[nodiscard]] QString opensOn() const;
    [[nodiscard]] QVariantList learners() const;
    [[nodiscard]] QVariantMap current() const;

    // The record of the one who is learning now.
    [[nodiscard]] const cube::teach::Learner& currentLearner() const;
    // Keeps what has changed in a record, found by its id.
    void update(const cube::teach::Learner& learner);

    // A new card, which becomes the current one. Its id, or 0 if it was not
    // made.
    Q_INVOKABLE int add(int picture, const QString& name);
    // Makes this learner the current one. False if there is none with the id.
    Q_INVOKABLE bool select(int id);
    // Takes a card away. False if it was not.
    Q_INVOKABLE bool remove(int id);

signals:
    void learnersChanged();
    void currentChanged();

private:
    std::vector<cube::teach::Learner> learners_;
};

}  // namespace cube::app
