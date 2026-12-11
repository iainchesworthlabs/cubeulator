// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "learn/check/check_finding.hpp"
#include "learn/common/lesson_parts.hpp"

#include <cube/nxn/cube.hpp>
#include <cube/teach/teach.hpp>

#include <QObject>
#include <QTimer>
#include <QVariantMap>

#include <chrono>
#include <optional>

namespace cube::app {

// Behind CheckPanel.qml: reads the learner's cube through the lessons' camera
// and says how they got on (docs/design/screens/check.md). QML knows it as
// `LessonCheck`. It words nothing: CheckWords.qml turns what it says into words.
//
// A check is Looking until the camera has read the cube - or, where the six
// sides fit several cubes, until every one of those gets the same verdict - and
// then it has one of the four answers. A lesson found done is ticked there and
// then, and the cube read is the lessons' (LessonCamera), for help to work from.
//
// The panel turns the camera on and off (AppState.useLessonCamera); this only
// watches what it reads, and counts nothing the camera does for anyone else.
class LessonCheck : public QObject {
    Q_OBJECT

    Q_PROPERTY(Answer answer READ answer NOTIFY changed)
    // Why it could not see, when the answer is Unseen.
    Q_PROPERTY(Why why READ why NOTIFY changed)
    // The lesson being checked, a Learn.Lesson.
    Q_PROPERTY(int lesson READ lesson NOTIFY changed)
    // The lesson that is short, when Nearly or EarlierBroke; -1 when the cubes
    // the sides could be disagree about it.
    Q_PROPERTY(int shortOf READ shortOf NOTIFY changed)
    // How many pieces that lesson is short of; 0 when that is not known.
    Q_PROPERTY(int piecesLeft READ piecesLeft NOTIFY changed)
    // A piece is in the wrong place and has to come out first.
    Q_PROPERTY(bool misplaced READ misplaced NOTIFY changed)
    // The last lesson, with only the top left to spin.
    Q_PROPERTY(bool spinOnly READ spinOnly NOTIFY changed)
    // The last lesson, with the whole cube turned round instead of its top.
    Q_PROPERTY(bool turnedWholeCube READ turnedWholeCube NOTIFY changed)
    // EarlierBroke: so little is undone that it came loose and can be put back.
    // Otherwise the cube has not got as far as this lesson.
    Q_PROPERTY(bool cameLoose READ cameLoose NOTIFY changed)
    // The cube to show with the answer: the learner's, with what matters lit,
    // or, where there is no one cube to show, what the lesson makes.
    //   size    2 or 3
    //   colours side letter -> N x N colour names ("White"), each side as seen
    //           from outside it
    //   light   side letter -> N x N numbers: 2 lit, 1 a centre to find your
    //           way by, 0 the rest
    //   pitch, yaw   where to look from so that what is lit is in view
    //   front   the colour of the side facing the learner in the picture, ""
    //           on a 2x2
    //   piece   the colours of the lit piece, when it is one edge or corner
    //   marked  something in particular is lit, and not the whole cube
    //   goal    true when it is not the learner's cube
    Q_PROPERTY(QVariantMap picture READ picture NOTIFY changed)

public:
    enum Answer { None, Looking, Done, Nearly, EarlierBroke, Unseen };
    Q_ENUM(Answer)

    enum Why {
        NothingSeen,   // no side was read
        NotAllSides,   // some were
        DoesNotAddUp,  // all six, and they make no cube
        CannotTell,    // all six, and the cubes they could be get different answers
        ColoursAlike,  // all six, and it is not sure which colour is which
        NoCamera,
        CameraFailed,
        NotAllowed,  // the person has not let the app use the camera
    };
    Q_ENUM(Why)

    // How long a check goes on without getting anywhere before it says it
    // could not see. Generous: a child turning a cube to find the side not yet
    // shown takes a while, and "I've done it" is on screen all along.
    struct Patience {
        std::chrono::milliseconds for_first_side{30'000};
        std::chrono::milliseconds for_next_side{45'000};
    };

    explicit LessonCheck(const LessonParts& parts, QObject* parent = nullptr);

    [[nodiscard]] const LessonParts& parts() const noexcept { return parts_; }

    [[nodiscard]] Answer answer() const noexcept { return answer_; }
    [[nodiscard]] Why why() const noexcept { return why_; }
    [[nodiscard]] int lesson() const noexcept { return static_cast<int>(lesson_); }
    [[nodiscard]] int shortOf() const noexcept;
    [[nodiscard]] int piecesLeft() const noexcept;
    [[nodiscard]] bool misplaced() const noexcept;
    [[nodiscard]] bool spinOnly() const noexcept;
    [[nodiscard]] bool turnedWholeCube() const noexcept;
    [[nodiscard]] bool cameLoose() const noexcept;
    [[nodiscard]] QVariantMap picture() const;

    // Starts a check of `lesson` from the beginning. The caller then asks for
    // the camera.
    Q_INVOKABLE void look(int lesson);
    // The camera was asked for and not given.
    Q_INVOKABLE void notAllowed();
    // The check is over: its panel has been closed (CheckVisit.qml).
    Q_INVOKABLE void forget();

    void setPatience(Patience patience) noexcept { patience_ = patience; }

signals:
    void changed();

private:
    [[nodiscard]] bool looking() const;
    void sidesChanged();
    void cameraChanged();
    void scanned();
    // Asks whether every cube the sides could be now gets one answer.
    void judgeCandidates();
    void answerWith(CheckFinding finding);
    void giveUp(Why why);
    // What a lesson makes, as `picture` gives a cube.
    [[nodiscard]] static QVariantMap goalPicture(int lesson);

    LessonParts parts_;
    Patience patience_;
    QTimer waiting_;
    // Sides change many times a second, and listing the cubes they could be
    // takes a moment: they are looked at a little after they change.
    QTimer settling_;
    Answer answer_ = None;
    Why why_ = NothingSeen;
    cube::teach::LessonId lesson_{};
    std::optional<CheckFinding> found_;
    // The sides read so far, to know when the check is getting somewhere.
    int sides_ = 0;
};

}  // namespace cube::app
