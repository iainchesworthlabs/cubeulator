// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "learn/common/lesson_parts.hpp"

#include <cube/nxn/cube.hpp>
#include <cube/solver/cube.hpp>
#include <cube/solver/hold.hpp>
#include <cube/teach/teach.hpp>

#include <QObject>
#include <QString>
#include <QStringList>
#include <QTimer>
#include <QVariantMap>

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace cube::app {

// Behind HelpPanel.qml: help one layer at a time - which piece, the idea, then
// the exact turns (cube::teach::next_step), followed by the camera through the
// lessons' own solve and hold, or made on a cube on screen. QML knows it as
// `LessonHelp`. It words nothing: HelpWords.qml turns what it says into words.
//
// THE CUBE
//
// Help is about one cube: the learner's own, as the camera read it
// (LessonCamera: by Help's own scan, or by Check my cube), or one on screen, set
// up for the lesson (cube::teach::make_drill). The learner's cube is followed as
// the turns are made, so that the next step, and the next lesson, need no second
// scan.
//
// THE CAMERA
//
// It can follow the turns only from the colours of the scan it is still on: what
// a sticker measures drifts from one opening of the camera to the next
// (docs/investigations/2026-12-10-teach-partial-check.md). So a panel keeps the
// camera on from the scan to the last turn (canFollow), and once it has closed -
// Check my cube closes it, and so does a visit to Settings - the turns are
// counted by Next alone until the cube is read again.
//
// Everything QML is given is as the learner holds the cube: Step::up on top and
// Step::front towards them. A turn is two characters, the side as held ("U",
// "D", "L", "R", "F", "B") and its quarter turns clockwise seen from outside it:
// "R1" is right up.
//
// A new step is asked for only when all the turns of the one before are made:
// part way through a pattern the cube looks broken. So a panel closed part way
// carries on where it was.
class LessonHelp : public QObject {
    Q_OBJECT

    // Where help has got to.
    Q_PROPERTY(Stage stage READ stage NOTIFY changed)
    // The cube is the one on screen, and not the learner's own.
    Q_PROPERTY(bool onScreen READ onScreen NOTIFY changed)
    // The lesson help was asked for, a Learn.Lesson.
    Q_PROPERTY(int lesson READ lesson NOTIFY changed)
    // The lesson whose method the step is, and so whose words fit it: the one
    // asked for, or an earlier one that has come undone.
    Q_PROPERTY(int stepLesson READ stepLesson NOTIFY changed)
    // What sort of step it is, which chooses the words.
    Q_PROPERTY(Kind kind READ kind NOTIFY changed)
    // The pattern the step does - "lift", "slideRight", "slideLeft", "door",
    // "fish", "chase" or "twist" - or "" for free turns and turns of the top.
    Q_PROPERTY(QString pattern READ pattern NOTIFY changed)
    // For a step that only spins the top into place: the pattern that follows.
    Q_PROPERTY(QString patternAfter READ patternAfter NOTIFY changed)
    // The yellow cross: the shape on top, "yellowDot", "yellowL" or
    // "yellowLine" (the drawings' names). "" for any other step.
    Q_PROPERTY(QString shape READ shape NOTIFY changed)
    // The colours of the sides on top and facing the learner, as the centres say
    // them ("Yellow", "Green"). "" on a 2x2, which has no centres.
    Q_PROPERTY(QString topColour READ topColour NOTIFY changed)
    Q_PROPERTY(QString frontColour READ frontColour NOTIFY changed)
    // The same two sides as the cube's own letters, to hold what the camera
    // sees against (LessonHeld.up and .front).
    Q_PROPERTY(QString holdUp READ holdUp NOTIFY changed)
    Q_PROPERTY(QString holdFront READ holdFront NOTIFY changed)
    // This step is held another way round from the one before: the learner has
    // to turn the whole cube. Said until the first turn of the step is made.
    Q_PROPERTY(bool turnedRound READ turnedRound NOTIFY turnChanged)
    // The cube to draw, as it is held:
    //   size    2 or 3
    //   colours side letter -> N x N colour names ("White"), each side as seen
    //           from outside it
    //   light   side letter -> N x N numbers: 2 in full colour, 1 a centre to
    //           find your way by, 0 the rest. Everything is 2 once the turns
    //           are being shown.
    //   pitch, yaw   where to look from
    Q_PROPERTY(QVariantMap cube READ cube NOTIFY turnChanged)
    // The turns of this step, as the learner would say them ("R1").
    Q_PROPERTY(QStringList turns READ turns NOTIFY changed)
    // How many of them are made.
    Q_PROPERTY(int turnIndex READ turnIndex NOTIFY turnChanged)
    // The turn to make now: the next of the step's, or what is left of a half
    // turn half made, or the way back from a turn that was not asked for.
    Q_PROPERTY(QString turn READ turn NOTIFY turnChanged)
    // On screen: a turn was made that was not asked for, and `turn` undoes it.
    Q_PROPERTY(bool offTrack READ offTrack NOTIFY turnChanged)
    // On screen: one quarter of a half turn is made.
    Q_PROPERTY(bool halfDone READ halfDone NOTIFY turnChanged)
    // Whether there is a turn to go back over.
    Q_PROPERTY(bool canGoBack READ canGoBack NOTIFY turnChanged)
    // How many steps have been finished since help was opened.
    Q_PROPERTY(int stepsDone READ stepsDone NOTIFY changed)
    // The camera can follow this cube: it is the learner's own, and the camera
    // has been on since the scan that says what its colours look like.
    Q_PROPERTY(bool canFollow READ canFollow NOTIFY changed)
    // The camera was asked for and not given.
    Q_PROPERTY(bool cameraRefused READ cameraRefused NOTIFY changed)

public:
    enum Stage {
        Closed,        // no panel
        NeedCube,      // the app does not know the cube: a scan, or one on screen
        Scanning,      // the camera is reading it
        NotReady,      // much of an earlier lesson is still to do
        WhichPiece,    // the first layer
        Idea,          // the second
        ShowMe,        // the third: the turns
        Done,          // the cube has what the lesson makes
        Unreadable,    // the cube read is none a person could hold
        ColoursAlike,  // the camera is not sure which colour is which: ask again
    };
    Q_ENUM(Stage)

    enum Kind {
        Usual,         // the lesson's own words
        TakeOut,       // a piece is stuck in the wrong place and comes out first
        OppositePair,  // the two top edges that match are across from each other
        AllMatch,      // a spin of the top matches all four edges
        NoneHome,      // no top corner is in its place
        AllHome,       // a spin of the top puts all four corners in their places
        NextTwisted,   // spin the top to fetch the next twisted corner
        FinishSpin,    // every corner is the right way up: spin the top to finish
        WholeCube,     // the whole cube was turned in the Twist: twisting it back
    };
    Q_ENUM(Kind)

    explicit LessonHelp(const LessonParts& parts, QObject* parent = nullptr);

    [[nodiscard]] const LessonParts& parts() const noexcept { return parts_; }

    [[nodiscard]] Stage stage() const noexcept { return stage_; }
    [[nodiscard]] bool onScreen() const noexcept { return on_screen_; }
    [[nodiscard]] int lesson() const noexcept { return static_cast<int>(lesson_); }
    [[nodiscard]] int stepLesson() const noexcept;
    [[nodiscard]] Kind kind() const noexcept { return kind_; }
    [[nodiscard]] QString pattern() const;
    [[nodiscard]] QString patternAfter() const;
    [[nodiscard]] QString shape() const;
    [[nodiscard]] QString topColour() const;
    [[nodiscard]] QString frontColour() const;
    [[nodiscard]] QString holdUp() const;
    [[nodiscard]] QString holdFront() const;
    [[nodiscard]] bool turnedRound() const noexcept;
    [[nodiscard]] QVariantMap cube() const;
    [[nodiscard]] QStringList turns() const;
    [[nodiscard]] int turnIndex() const noexcept { return static_cast<int>(index_); }
    [[nodiscard]] QString turn() const;
    [[nodiscard]] bool offTrack() const noexcept { return !strayed_.empty(); }
    [[nodiscard]] bool halfDone() const noexcept;
    [[nodiscard]] bool canGoBack() const noexcept;
    [[nodiscard]] int stepsDone() const noexcept { return steps_done_; }
    [[nodiscard]] bool canFollow() const;
    [[nodiscard]] bool cameraRefused() const noexcept { return camera_refused_; }

    // The cube help is about as it stands now, in its own frame: the learner's,
    // or the one on screen. Empty when there is none.
    [[nodiscard]] std::optional<cube::nxn::NCube> shownCube() const;

    // A panel has come up. Returns the number it gives back when it goes for
    // good: a panel that has already been replaced puts nothing away.
    Q_INVOKABLE int panelUp() noexcept { return ++visit_; }
    Q_INVOKABLE void panelGone(int visit);

    // Help with `lesson`, from the first layer: about the learner's cube if the
    // app knows it, and otherwise asking for it. Does nothing if help is
    // already open on that lesson (the panel coming back from Settings).
    Q_INVOKABLE void open(int lesson);
    // The next open() goes straight to helping with a cube that is not ready
    // for its lesson, step by step from where it is: "take me there".
    Q_INVOKABLE void takeMeThere();
    // Read the learner's cube. The caller asks for the camera.
    Q_INVOKABLE void scan();
    // The camera was asked for and not given.
    Q_INVOKABLE void refuseCamera();
    // Help about a cube on screen, set up for the lesson.
    Q_INVOKABLE void useScreenCube();
    // Help about `cube` as the learner's own: what a scan that has finished
    // does, for a caller that has the cube already (a test).
    void useCube(const cube::nxn::NCube& cube);
    // From NotReady: help from where the cube is.
    Q_INVOKABLE void helpFromHere();
    // Gives the lessons the learner's cube as help has it, which may be further
    // on than the one last read: for coming back, which starts from it.
    Q_INVOKABLE void handOverCube();
    // One layer further: which piece, the idea, show me.
    Q_INVOKABLE void deeper();
    // The learner's cube has had `turn` made on it: they pressed Next, or the
    // camera saw it.
    Q_INVOKABLE void advance();
    // A turn made on the cube on screen, asked for or not: the side as held, and
    // its quarter turns.
    Q_INVOKABLE void turnMade(const QString& side, int turns);
    // One turn back.
    Q_INVOKABLE void back();

    // Which drill the next cube on screen is (cube::teach::make_drill). Left
    // alone it is a different one each time; a test names it.
    void setDrillSeed(std::uint32_t seed) noexcept { seed_ = seed; }
    // How long help goes on looking at six sides whose colours it cannot be sure
    // of before it asks to be shown the cube again. As long as Check my cube
    // waits (LessonCheck::Patience).
    void setPatience(std::chrono::milliseconds patience) noexcept { patience_ = patience; }
    // Forgets the learner's cube, as help does by itself when the lessons'
    // camera reads another or lets go of the one it had.
    void forgetCube();

signals:
    // Anything but the turns.
    void changed();
    // The cube, or the turn to make.
    void turnChanged();

private:
    // Looks at `cube` for the open lesson and goes where it says. `first` is the
    // first look of a session, which starts at the first layer; any other comes
    // after a step made, and carries on showing turns.
    void look(const cube::nxn::NCube& cube, bool first);
    // Takes `step` of `cube` as the one in hand.
    void take(const cube::nxn::NCube& cube, const cube::teach::Step& step);
    // Gives the lessons' solve the step in hand, and their hold the way it is
    // held, for the camera to follow.
    void follow();
    // The step in hand is made: on to the next.
    void finishStep();
    // Keeps the learner's cube as it now stands.
    void keep();
    void cubeScanned();
    void cameraChanged();
    // Six sides that fit more than one way, which a 2x2's often do: if all they
    // could be comes to the same, help need not wait for more.
    void sidesChanged();
    void judgeCandidates();
    // Nor can it wait for ever: where the camera is not sure which colour is
    // which, nothing it could be is sure either.
    void askAgainIfColoursAlike();
    void setStage(Stage stage);
    [[nodiscard]] bool hasStep() const noexcept;
    [[nodiscard]] bool stepping() const noexcept;
    [[nodiscard]] int cubeSize() const noexcept;
    // A move of the cube's own, as the learner would say it.
    [[nodiscard]] QString said(const cube::solver::Move& move) const;
    // The turn to make now, in the cube's own frame.
    [[nodiscard]] std::optional<cube::solver::Move> asked() const;

    LessonParts parts_;
    Stage stage_ = Closed;
    cube::teach::LessonId lesson_{};
    bool on_screen_ = false;
    bool camera_refused_ = false;
    bool take_me_there_ = false;
    int visit_ = 0;
    int steps_done_ = 0;
    std::uint32_t seed_ = 0;
    // The camera has not been closed since the scan that read the cube.
    bool colours_fresh_ = false;
    // Sides change many times a second, and listing the cubes they could be
    // takes a moment: they are looked at a little after they change.
    QTimer settling_;
    // Runs from when all six sides are in and no one cube has come of them.
    QTimer waiting_;
    std::chrono::milliseconds patience_{45'000};

    // The step in hand, the cube it starts from, and how many of its turns are
    // made. Without a step (`step_.turns` empty) `start_` is the cube as it is.
    std::optional<cube::nxn::NCube> start_;
    cube::teach::Step step_;
    std::size_t index_ = 0;
    // On screen: quarters made of the turn asked for, and turns made that were
    // not asked for, oldest first.
    int partial_ = 0;
    std::vector<cube::solver::Move> strayed_;
    cube::solver::Hold hold_ = cube::solver::kStatedHold;
    bool turned_round_ = false;
    Kind kind_ = Usual;
    std::optional<cube::teach::Pattern> after_;

    // The learner's own cube as help last left it, for the next time help is
    // opened: the lesson it was in the middle of a step of, if it was.
    struct Left {
        cube::nxn::NCube start;
        cube::teach::Step step;
        std::size_t index = 0;
        cube::teach::LessonId lesson{};
    };
    std::optional<Left> left_;
};

}  // namespace cube::app
