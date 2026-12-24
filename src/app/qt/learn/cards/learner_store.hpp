// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "interfaces/platform_info.hpp"

#include <cube/learner/learner.hpp>

#include <QByteArray>
#include <QObject>
#include <QString>
#include <QVariantList>
#include <QVariantMap>

#include <cstdint>
#include <vector>

namespace cube::app {

// The people learning on this device, each with how far they have got
// (docs/design/teaching/README.md, "Who wants to learn?", and
// docs/design/screens/learners.md). Kept on the device; nothing is sent
// anywhere. QML knows it as `LearnerStore`, and the screens that only need to
// read it ask `Learn`.
//
// There is always someone learning. Until a person has chosen the picture for
// their card they have a card that is only the default; on an iPhone, and on
// the web until someone adds a person, it is never shown.
//
// The records are kept as text (cube::teach::write_learners): in a file in the
// app's data folder, or, in a browser, where files do not survive a reload, in
// QSettings. Which card is the current one, and which has no picture of its own
// yet, are in QSettings everywhere. Every change is written at once.
class LearnerStore : public QObject {
    Q_OBJECT

    // Whose the device is, which decides how a person finds their place:
    // "onePerson" (an iPhone), "family" (an iPad, a computer) or "visitor" (the
    // web).
    Q_PROPERTY(QString deviceKind READ deviceKind NOTIFY deviceKindChanged)
    // What opening Learn shows first: "path" (the lessons), "cards" (Who's
    // learning?) or "lesson" (straight into the current learner's lesson, as on
    // a first visit on the web).
    Q_PROPERTY(QString opensOn READ opensOn NOTIFY learnersChanged)
    // One map per learner: id, picture, name, ticked (one bit per lesson), last
    // (the lesson last open), readAloud, pictureChosen, upTo (the lesson they
    // are up to) and finished (every lesson of that course is ticked).
    Q_PROPERTY(QVariantList learners READ learners NOTIFY learnersChanged)
    // The one who is learning now, as above. There is always one.
    Q_PROPERTY(QVariantMap current READ current NOTIFY currentChanged)
    // Whether people are told apart by picture cards here: always on a family's
    // device, never on one person's, and on the web once someone has added a
    // person.
    Q_PROPERTY(bool showsCards READ showsCards NOTIFY learnersChanged)
    // Whether there is room for another person.
    Q_PROPERTY(bool canAdd READ canAdd NOTIFY learnersChanged)
    // Whether to ask the one learning to pick a picture: they have ticked a
    // lesson, on a device with cards, have not picked one, and have not already
    // been to pick one since the app started.
    Q_PROPERTY(bool wantsPicture READ wantsPicture NOTIFY learnersChanged)

public:
    // Whose a device is, and where its records are kept.
    struct Place {
        cube::platform::platform_info::DeviceKind kind;
        // The file the records are in. Empty: they are in QSettings.
        QString file;
    };
    // This device's, as the platform says. The file is beside the history of
    // solves (so CUBEULATOR_DATA_DIR moves both).
    [[nodiscard]] static Place thisDevice();

    // The records of this device.
    explicit LearnerStore(QObject* parent = nullptr);
    explicit LearnerStore(Place place, QObject* parent = nullptr);

    // Reads what is kept at `place`, as a launch there would. For the tests:
    // how they see a restart, or another kind of device.
    void open(Place place);
    // Forgets everyone, here and where they are kept, leaving the app as it is
    // the first time.
    void forgetEveryone();

    [[nodiscard]] QString deviceKind() const;
    [[nodiscard]] QString opensOn() const;
    [[nodiscard]] QVariantList learners() const;
    [[nodiscard]] QVariantMap current() const;
    [[nodiscard]] bool showsCards() const;
    [[nodiscard]] bool canAdd() const;
    [[nodiscard]] bool wantsPicture() const;

    // The record of the one who is learning now.
    [[nodiscard]] const cube::teach::Learner& currentLearner() const;
    // Keeps what has changed in a record, found by its id.
    void update(const cube::teach::Learner& learner);

    // A new card, which becomes the current one. Its id, or 0 if it was not
    // made. The name may be empty.
    Q_INVOKABLE int add(int picture, const QString& name);
    // Makes this learner the current one. False if there is none with the id.
    Q_INVOKABLE bool select(int id);
    // Takes a card away. False if it was not. Taking the last one away leaves a
    // new default card, as the first time.
    Q_INVOKABLE bool remove(int id);
    // Gives the current learner this picture and name: their own card. False,
    // and nothing changes, for a picture there is none of.
    Q_INVOKABLE bool setPicture(int picture, const QString& name);
    // Clears the current learner's ticks, back to the first lesson.
    Q_INVOKABLE void startAgain();

    // What the path's menu asks Who wants to learn? to do when it opens: "add"
    // (someone new) or "picture" (the current learner's own).
    Q_INVOKABLE void request(const QString& what);
    // The request, which is then forgotten. "" when there is none.
    Q_INVOKABLE QString takeRequest();

signals:
    void deviceKindChanged();
    void learnersChanged();
    void currentChanged();

private:
    void load();
    void save() const;
    [[nodiscard]] QByteArray readRecords() const;
    // Keeps records that cannot be read out of the way, rather than writing over
    // them: a later version of the app may have written them.
    void setAside(const QByteArray& text) const;
    void announce();
    [[nodiscard]] cube::teach::Learner* find(std::uint32_t id);
    [[nodiscard]] const cube::teach::Learner* find(std::uint32_t id) const;
    [[nodiscard]] std::uint32_t unusedId() const;

    Place place_;
    // Never empty, and current_ is the id of one of them.
    std::vector<cube::teach::Learner> learners_;
    std::uint32_t current_ = 0;
    // The id of the one whose picture is only the default, or 0.
    std::uint32_t no_picture_ = 0;
    // The id of the one who has been to pick a picture since the app started, or 0.
    std::uint32_t asked_ = 0;
    // Someone has opened a lesson or chosen a card since the app started.
    bool arrived_ = false;
    QString request_;
};

}  // namespace cube::app
