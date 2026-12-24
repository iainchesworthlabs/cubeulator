// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "learn/common/lesson_parts.hpp"
#include "learn/drill/drill_turns.hpp"

#include <cube/nxn/cube.hpp>
#include <cube/solver/cube.hpp>
#include <cube/solver/hold.hpp>
#include <cube/teach/teach.hpp>

#include <QObject>
#include <QString>
#include <QVariantMap>

#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace cube::app {

// Behind DrillPanel.qml and ComeBackPanel.qml. QML knows it as `LessonDrill`.
// It words nothing: DrillWords.qml turns what it says into words.
//
// PRACTISE THIS (docs/design/screens/drill.md)
//
// One situation to practise a lesson on (cube::teach::make_drill), then another,
// for as long as the learner likes. Either on the cube on screen, or on their
// own: from a solved one, a few turns set the situation up. The last lesson of
// either course is practised on screen only. Nothing is kept of it and nothing
// is ticked, so it can be left at any moment with nothing lost.
//
// COMING BACK (docs/design/screens/comeback.md)
//
// The lesson needs a cube further along than the one in the learner's hand. Warm
// up (the earlier skills again, one at a time), Show the turns (the turns, one at
// a time, until cube::teach::check no longer says EarlierBroken), or the cube on
// screen, which is practice.
//
// THE CUBE
//
// Everything QML is given is as the learner holds the cube: Step::up on top and
// Step::front towards them. A turn is two characters, the side as held ("U",
// "D", "L", "R", "F", "B") and its quarter turns clockwise seen from outside it:
// "R1" is right up.
//
// The learner's own cube is followed by the camera from a scan to the last turn,
// as long as the camera is not closed in between: what a sticker measures drifts
// from one opening of the camera to the next (LessonHelp, "The camera").
// Otherwise, and whenever the camera misses a turn, they press Next.
class LessonDrill : public QObject {
    Q_OBJECT

    // What is on show.
    Q_PROPERTY(Stage stage READ stage NOTIFY changed)
    // While stage is Turns or Scanning: what the turns are for.
    Q_PROPERTY(Purpose purpose READ purpose NOTIFY changed)
    // The cube is the one on screen, and not the learner's own.
    Q_PROPERTY(bool onScreen READ onScreen NOTIFY changed)
    // The lesson being practised, or come back to: a Learn.Lesson.
    Q_PROPERTY(int lesson READ lesson NOTIFY changed)
    // False for the two Twist lessons, which are practised on screen only.
    Q_PROPERTY(bool canUseOwnCube READ canUseOwnCube NOTIFY changed)
    // The lesson whose method the turns in hand are: the one asked for, or an
    // earlier one on the way to it.
    Q_PROPERTY(int stepLesson READ stepLesson NOTIFY changed)
    // How many turns it is, from first to last: on a walk, all of them, however
    // many pieces they are for.
    Q_PROPERTY(int turnCount READ turnCount NOTIFY changed)
    // These turns are held another way round from the ones before: the learner
    // has to turn the whole cube. Until the first of them is made.
    Q_PROPERTY(bool newHold READ newHold NOTIFY cubeChanged)
    // The colours of the sides on top and facing the learner, as the centres say
    // them ("Yellow", "Green"). "" on a 2x2, which has no centres.
    Q_PROPERTY(QString topColour READ topColour NOTIFY changed)
    Q_PROPERTY(QString frontColour READ frontColour NOTIFY changed)
    // The same two sides as the cube's own letters, to hold what the camera
    // sees against (LessonHeld.up and .front).
    Q_PROPERTY(QString holdUp READ holdUp NOTIFY changed)
    Q_PROPERTY(QString holdFront READ holdFront NOTIFY changed)
    // The camera can follow the turns in hand.
    Q_PROPERTY(bool following READ following NOTIFY changed)
    // The panel is to keep the camera on to follow turns: it has been on since
    // it read the cube, and there are turns of it to follow, or may be next.
    Q_PROPERTY(bool watchWanted READ watchWanted NOTIFY changed)
    // The camera was asked for and not given.
    Q_PROPERTY(bool cameraRefused READ cameraRefused NOTIFY changed)
    // The cube just read is none a person could hold.
    Q_PROPERTY(bool unreadable READ unreadable NOTIFY changed)
    // Solved: the app knows the learner's cube is solved again, because it gave
    // them every turn. False when they did it their own way.
    Q_PROPERTY(bool sure READ sure NOTIFY changed)
    // Coming back: the earlier lesson the cube needs first, or -1 when the app
    // does not know the cube (or it needs none).
    Q_PROPERTY(int needed READ needed NOTIFY changed)
    // Warming up: the lesson to do again now (-1 when not), which one of how
    // many it is.
    Q_PROPERTY(int skill READ skill NOTIFY changed)
    Q_PROPERTY(int skillNumber READ skillNumber NOTIFY changed)
    Q_PROPERTY(int skillCount READ skillCount NOTIFY changed)

    // The cube to draw, as it is held:
    //   size    2 or 3
    //   colours side letter -> N x N colour names ("White"), each side as seen
    //           from outside it
    //   pitch, yaw   where to look from, to see the turn asked for
    // Empty when there is no cube to draw.
    Q_PROPERTY(QVariantMap cube READ cube NOTIFY cubeChanged)
    // The turn to make now: the next one, or what is left of a half turn, or the
    // way back from a turn that was not asked for. "" when none is asked.
    Q_PROPERTY(QString turn READ turn NOTIFY cubeChanged)
    // Which of the turns it is, from 1.
    Q_PROPERTY(int turnNumber READ turnNumber NOTIFY cubeChanged)
    // On screen: a turn was made that was not asked for, and `turn` undoes it.
    Q_PROPERTY(bool offTrack READ offTrack NOTIFY cubeChanged)
    // On screen: one quarter of a half turn is made.
    Q_PROPERTY(bool halfDone READ halfDone NOTIFY cubeChanged)
    // Whether there is a turn to go back over (back()).
    Q_PROPERTY(bool canGoBack READ canGoBack NOTIFY cubeChanged)
    // On screen: the turn that shows back() being made, or "" when back() only
    // puts the cube back as it was.
    Q_PROPERTY(QString backTurn READ backTurn NOTIFY cubeChanged)

public:
    enum Stage {
        Closed,    // no panel
        Choose,    // practise: on the cube on screen, or your own?
        GetReady,  // practise on your own cube: it has to be solved first
        Turns,     // turns to make, one at a time (Purpose says why)
        Try,       // practise: have a go
        Solved,    // practise: done. Another?
        Offer,     // coming back: three ways forward
        WarmUp,    // coming back: an earlier skill to do again
        Ready,     // coming back: the cube is ready for the lesson
        Scanning,  // the camera is reading the learner's cube
    };
    Q_ENUM(Stage)

    enum Purpose {
        SetUp,        // set the practice up on the learner's own cube
        ShowMe,       // how to do the practice
        SolveIt,      // get the learner's cube solved, to practise from
        TakeMeThere,  // to where the lesson starts
        WarmUpStep,   // how to do one earlier skill
    };
    Q_ENUM(Purpose)

    explicit LessonDrill(const LessonParts& parts, QObject* parent = nullptr);

    [[nodiscard]] const LessonParts& parts() const noexcept { return parts_; }

    [[nodiscard]] Stage stage() const noexcept { return stage_; }
    [[nodiscard]] Purpose purpose() const noexcept { return purpose_; }
    [[nodiscard]] bool onScreen() const noexcept { return on_screen_; }
    [[nodiscard]] int lesson() const noexcept { return static_cast<int>(lesson_); }
    [[nodiscard]] bool canUseOwnCube() const noexcept;
    [[nodiscard]] int stepLesson() const noexcept { return static_cast<int>(step_lesson_); }
    [[nodiscard]] int turnCount() const noexcept { return total_; }
    [[nodiscard]] bool newHold() const noexcept { return new_hold_ && turns_.made() == 0; }
    [[nodiscard]] QString topColour() const;
    [[nodiscard]] QString frontColour() const;
    [[nodiscard]] QString holdUp() const;
    [[nodiscard]] QString holdFront() const;
    [[nodiscard]] bool following() const noexcept { return following_; }
    [[nodiscard]] bool watchWanted() const noexcept;
    [[nodiscard]] bool cameraRefused() const noexcept { return camera_refused_; }
    [[nodiscard]] bool unreadable() const noexcept { return unreadable_; }
    [[nodiscard]] bool sure() const noexcept { return sure_; }
    [[nodiscard]] int needed() const;
    [[nodiscard]] int skill() const noexcept;
    [[nodiscard]] int skillNumber() const noexcept { return static_cast<int>(skill_index_) + 1; }
    [[nodiscard]] int skillCount() const noexcept { return static_cast<int>(skills_.size()); }
    [[nodiscard]] QVariantMap cube() const;
    [[nodiscard]] QString turn() const;
    [[nodiscard]] int turnNumber() const noexcept {
        return before_ + static_cast<int>(turns_.made()) + 1;
    }
    [[nodiscard]] bool offTrack() const noexcept { return turns_.offTrack(); }
    [[nodiscard]] bool halfDone() const noexcept { return turns_.halfDone(); }
    [[nodiscard]] bool canGoBack() const noexcept;
    [[nodiscard]] QString backTurn() const;

    // The cube on show, in its own frame. Empty when there is none.
    [[nodiscard]] std::optional<cube::nxn::NCube> shownCube() const;
    // The turn to make now, in the cube's own frame.
    [[nodiscard]] std::optional<cube::solver::Move> asked() const;
    // How the shown cube is held.
    [[nodiscard]] cube::solver::Hold hold() const noexcept { return hold_; }

    // A panel has come up. Returns the number it gives back when it goes for
    // good: a panel that has already been replaced puts nothing away.
    Q_INVOKABLE int panelUp() noexcept { return ++visit_; }
    Q_INVOKABLE void panelGone(int visit);

    // Whether this is already open: a panel coming back from Settings or the
    // permission screen.
    Q_INVOKABLE bool isOpen(int lesson, bool comingBack) const noexcept;
    // Practise `lesson`, or come back to it. Does nothing if that is already
    // open.
    Q_INVOKABLE void open(int lesson, bool comingBack);

    // Practise on the cube on screen.
    Q_INVOKABLE void useScreenCube();
    // The practice panel, when it next opens, starts on the cube on screen:
    // coming back's "Use the screen cube".
    Q_INVOKABLE void wantScreenCube() noexcept { want_screen_ = true; }
    // Practise on their own cube. Not for the Twist lessons.
    Q_INVOKABLE void useOwnCube();
    // Their cube is solved: on with setting a practice up on it.
    Q_INVOKABLE void cubeIsSolved();
    // Their cube is not solved: read it, and give them the turns.
    Q_INVOKABLE void helpMeSolve();
    // A turn made on the cube on screen: the side as held, and its quarter
    // turns.
    Q_INVOKABLE void turned(const QString& side, int turns);
    // The turn asked for has been made.
    Q_INVOKABLE void next();
    // One turn back: of the turns asked for, or of the learner's own tries.
    Q_INVOKABLE void back();
    // From Try: how is it done?
    Q_INVOKABLE void showMe();
    // The learner says they have done it on their own cube: a practice, or a
    // warm-up skill.
    Q_INVOKABLE void didIt();
    // A different practice.
    Q_INVOKABLE void another();
    // Coming back's ways forward.
    Q_INVOKABLE void warmUp();
    Q_INVOKABLE void takeMeThere();
    // Warming up: show me how to do this skill.
    Q_INVOKABLE void showSkill();
    // Read the learner's cube (again). The caller asks for the camera.
    Q_INVOKABLE void lookAgain();
    // The camera was asked for and not given.
    Q_INVOKABLE void refuseCamera();

    // Which drill comes next (cube::teach::make_drill). Left alone it is a
    // different one each time the app runs; a test names it.
    void setDrillSeed(std::uint32_t seed) noexcept { seed_ = seed; }
    // Takes `cube` as the learner's own, just read: what a scan that has
    // finished does, for a caller that has the cube already (a test).
    void useCube(const cube::nxn::NCube& cube);

signals:
    // Anything but the turns.
    void changed();
    // The cube on show, or the turn to make.
    void cubeChanged();

private:
    void reset();
    void setStage(Stage stage);
    void startScreen();
    [[nodiscard]] bool newDrill();
    // Have a go at the drill in hand.
    void beginTry();
    void startScan();
    // Starts giving turns from `from` towards `goal`.
    void walk(Purpose purpose, cube::teach::LessonId goal, const cube::nxn::NCube& from);
    // Asks the engine what comes next of the walk, or ends it.
    void walkOn(const cube::nxn::NCube& cube);
    void arrived(const cube::nxn::NCube& cube);
    void takeTurns(const cube::nxn::NCube& from, std::vector<cube::solver::Move> turns);
    // All the turns in hand are made.
    void turnsMade();
    void clearTurns();
    // Gives the lessons back the learner's cube, if it has been turned here: as
    // it now is where the app knows, and otherwise nothing, so that whoever needs
    // it next looks again.
    void handBackCube();
    // Whether `cube` is where the walk is going.
    [[nodiscard]] bool isThere(const cube::nxn::NCube& cube) const;
    void nextSkill();
    // Gives the lessons' solve the turns in hand, and their hold the way the cube
    // is held, for the camera to follow.
    void follow();
    // What the app knows of the learner's own cube after a turn of it.
    void noteOwnCube();
    void cubeScanned();
    void cameraCubeChanged();
    void cameraChanged();
    [[nodiscard]] int cubeSize() const noexcept;
    // A move of the cube's own, as the learner would say it.
    [[nodiscard]] QString said(const cube::solver::Move& move) const;

    LessonParts parts_;
    Stage stage_ = Closed;
    Purpose purpose_ = SetUp;
    cube::teach::LessonId lesson_{};
    bool coming_back_ = false;
    bool on_screen_ = false;
    bool want_screen_ = false;
    bool following_ = false;
    // The camera has not been closed since the scan that last read the cube.
    bool colours_fresh_ = false;
    bool camera_refused_ = false;
    bool unreadable_ = false;
    bool sure_ = false;
    // The learner has turned their own cube since the camera last read it, so
    // what the lessons have (LessonCamera) is not what they hold.
    bool turned_own_ = false;
    int visit_ = 0;
    std::uint32_t seed_ = 0;

    // How the shown cube is held.
    cube::solver::Hold hold_ = cube::solver::kStatedHold;
    bool new_hold_ = false;

    // The practice in hand.
    std::optional<cube::teach::Drill> drill_;
    // The learner's own tries on the cube on screen: the cube, and their turns.
    std::optional<cube::nxn::NCube> try_cube_;
    std::vector<cube::solver::Move> tries_;

    // The turns in hand - one piece's worth, on a walk - and what they are on
    // the way to.
    DrillTurns turns_;
    cube::teach::LessonId goal_{};
    cube::teach::LessonId step_lesson_{};
    // The pieces already done on this walk, so that Back one can go back over
    // them.
    struct Piece {
        DrillTurns turns;
        cube::solver::Hold hold;
        cube::teach::LessonId lesson{};
        bool new_hold = false;
    };
    std::vector<Piece> past_;
    // How many turns those were, and how many the whole walk is.
    int before_ = 0;
    int total_ = 0;
    // The cube a walk ended with.
    std::optional<cube::nxn::NCube> end_cube_;

    // The learner's own cube, as far as the app knows it.
    std::optional<cube::nxn::NCube> known_;

    // Warming up.
    std::vector<cube::teach::LessonId> skills_;
    std::size_t skill_index_ = 0;
};

}  // namespace cube::app
