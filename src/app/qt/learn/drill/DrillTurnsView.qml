// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// One turn to make, and then the next: setting a practice up on the learner's
// own cube, showing how it is done, or taking them to where a lesson starts.
// Which cube is said every time. On their own cube the camera follows where it
// can, and there is always Next; on the cube on screen they make the turn
// themselves, or press Do it automatically.
DrillPage {
    id: root

    // "The cube is different": read it again.
    signal lookAgainChosen()

    readonly property bool onScreen: LessonDrill.onScreen
    readonly property int purpose: LessonDrill.purpose
    // The turns started from a cube the camera read, which can be read again.
    readonly property bool fromRead: purpose === LessonDrill.TakeMeThere
        || purpose === LessonDrill.WarmUpStep || purpose === LessonDrill.SolveIt
    // The camera is following the turns.
    readonly property bool following: LessonDrill.following && !LessonDrill.cameraRefused
                                      && DirectScan.cameraError === ""
    readonly property bool wrongTurn: following && LessonHeld.sight === "wrong"
    readonly property bool mismatch: following && LessonHeld.sight === "unknown"
    // The camera sees the cube held another way round from the one the words are
    // for: "the right side" would be the wrong side.
    readonly property bool heldAnotherWay: following && LessonHeld.seen
        && (LessonHeld.up !== LessonDrill.holdUp || LessonHeld.front !== LessonDrill.holdFront)

    readonly property string heading: {
        switch (purpose) {
        case LessonDrill.SetUp: return qsTrId("learn.drill.turns.setUp");
        case LessonDrill.ShowMe: return qsTrId("learn.drill.turns.showMe");
        case LessonDrill.SolveIt: return qsTrId("learn.drill.turns.solveIt");
        }
        return qsTrId("learn.drill.turns.getThere");
    }
    // What the turns are making, on the way somewhere.
    readonly property string about: {
        if (purpose === LessonDrill.SetUp)
            return qsTrId("learn.drill.turns.setUp.body");
        if (purpose === LessonDrill.TakeMeThere || purpose === LessonDrill.WarmUpStep)
            return qsTrId("learn.drill.turns.making").arg(LessonText.title(LessonDrill.stepLesson));
        return "";
    }
    // Something went another way, and has to be put right first.
    readonly property string problemWords: {
        if (LessonDrill.offTrack)
            return qsTrId("learn.drill.turns.different");
        if (wrongTurn)
            return LessonHeld.wrongSide === LessonSolve.currentMoveFace
                ? qsTrId("learn.drill.camera.wrongWay") : qsTrId("learn.drill.camera.wrongSide");
        if (mismatch)
            return qsTrId("learn.drill.camera.mismatch");
        if (heldAnotherWay)
            return holdWords;
        return "";
    }
    readonly property string holdWords: DrillWords.hold(LessonDrill.topColour, LessonDrill.frontColour)
    readonly property string turnRoundWords: !LessonDrill.newHold ? ""
        : onScreen ? qsTrId("learn.drill.turnedRound")
        : qsTrId("learn.drill.turnRound") + " " + holdWords
    readonly property string statusWords: {
        if (onScreen)
            return LessonDrill.halfDone ? qsTrId("learn.drill.turns.onceMore")
                                        : qsTrId("learn.drill.turns.swipe");
        if (!following)
            return qsTrId("learn.drill.turns.pressNext");
        if (DirectScan.frameSeq === 0)
            return qsTrId("learn.drill.camera.starting");
        if (LessonHeld.moveHidden)
            return qsTrId("learn.drill.camera.hidden");
        return LessonHeld.sight === "matched" ? qsTrId("learn.drill.camera.watching")
                                              : qsTrId("learn.drill.camera.show");
    }

    spoken: DrillWords.spoken([turnRoundWords, problemWords, DrillWords.turn(LessonDrill.turn)])

    function next() {
        if (onScreen && pictureItem && pictureItem.next)
            pictureItem.next();
        else
            LessonDrill.next();
    }
    function back() {
        if (onScreen && pictureItem && pictureItem.back)
            pictureItem.back();
        else
            LessonDrill.back();
    }
    // Right for the next turn, Left to go back one, and on the cube on screen its
    // own letters.
    function handleKey(event) {
        if (event.modifiers & (Qt.ControlModifier | Qt.AltModifier | Qt.MetaModifier))
            return;
        if (event.key === Qt.Key_Right) {
            event.accepted = true;
            if (!event.isAutoRepeat)
                next();
            return;
        }
        if (event.key === Qt.Key_Left) {
            event.accepted = true;
            back();
            return;
        }
        const side = DrillWords.sideOfKey(event.key);
        if (side !== "" && onScreen && pictureItem && pictureItem.key) {
            event.accepted = true;
            if (!event.isAutoRepeat)
                pictureItem.key(side, (event.modifiers & Qt.ShiftModifier) ? 3 : 1);
        }
    }

    Connections {
        target: LessonHeld
        enabled: root.following
        function onMoveSeen() {
            if (root.pictureItem && root.pictureItem.flash)
                root.pictureItem.flash();
        }
    }

    pictureShare: 0.46
    picture: onScreen ? screenCube : following ? cameraAndPicture : ownPicture

    property Component screenCube: Component {
        DrillTurnable { asked: LessonDrill.turn }
    }
    property Component ownPicture: Component {
        DrillPicture {
            guide: LessonDrill.turn
            label: qsTrId("learn.drill.picture.copy")
        }
    }
    // The camera and the picture to copy share the room: side by side, or one
    // above the other where the room is tall.
    property Component cameraAndPicture: Component {
        Item {
            id: both
            readonly property bool across: width >= height * 0.9
            function flash() { camera.flash(); }
            DrillCamera {
                id: camera
                following: true
                width: both.across ? Math.round(both.width / 2) - Theme.space1 : both.width
                height: both.across ? both.height : Math.round(both.height / 2) - Theme.space1
            }
            DrillPicture {
                x: both.across ? Math.round(both.width / 2) + Theme.space1 : 0
                y: both.across ? 0 : Math.round(both.height / 2) + Theme.space1
                width: both.width - x
                height: both.height - y
                guide: LessonDrill.turn
                label: qsTrId("learn.drill.picture.copy")
            }
        }
    }

    DrillText {
        objectName: "drill.heading"
        width: parent.width
        look: "eyebrow"
        text: root.heading
    }
    DrillText {
        objectName: "drill.about"
        // Why the cube is being mixed up is said once; which part of the way
        // this is, all along it.
        visible: text !== "" && (root.purpose !== LessonDrill.SetUp || LessonDrill.turnNumber === 1)
        width: parent.width
        look: "small"
        text: root.about
    }
    DrillNotice {
        objectName: "drill.turnRound"
        width: parent.width
        text: root.turnRoundWords
    }
    DrillNotice {
        objectName: "drill.problem"
        width: parent.width
        text: root.problemWords
    }
    // The turn, and on which cube.
    Rectangle {
        width: parent.width
        height: Math.max(96, turnWords.implicitHeight + 2 * Theme.space3)
        color: "transparent"
        border.width: 2
        border.color: root.problemWords !== "" ? Theme.accent : Theme.outline

        TurnArrow {
            id: arrow
            anchors.left: parent.left; anchors.leftMargin: Theme.space3
            anchors.verticalCenter: parent.verticalCenter
            width: 48; height: 48
            strokeWidth: 4
            kind: DrillWords.arrow(LessonDrill.turn)
        }
        Column {
            id: turnWords
            anchors.left: arrow.right; anchors.leftMargin: Theme.space4
            anchors.right: parent.right; anchors.rightMargin: Theme.space3
            anchors.verticalCenter: parent.verticalCenter
            spacing: 2
            DrillText {
                objectName: "drill.where"
                width: parent.width
                look: "eyebrow"
                color: root.onScreen ? Theme.detected : Theme.accentOnPage
                text: root.onScreen ? qsTrId("learn.drill.onScreen") : qsTrId("learn.drill.onYours")
            }
            DrillText {
                objectName: "drill.turn"
                width: parent.width
                look: "strong"
                font.pixelSize: Theme.px(22)
                text: DrillWords.turn(LessonDrill.turn)
            }
            DrillText {
                objectName: "drill.progress"
                width: parent.width
                look: "small"
                font.pixelSize: Theme.px(13)
                text: qsTrId("learn.drill.turnOf").arg(DrillWords.digits(Math.min(LessonDrill.turnNumber,
                                                                                  LessonDrill.turnCount)))
                    .arg(DrillWords.digits(LessonDrill.turnCount))
            }
        }
    }
    DrillText {
        objectName: "drill.status"
        visible: root.problemWords === ""
        width: parent.width
        look: "small"
        text: root.statusWords
    }
    DrillText {
        objectName: "drill.hold"
        // Not twice: a note above may be saying it already.
        visible: !root.onScreen && !LessonDrill.newHold && !root.heldAnotherWay
        width: parent.width
        look: "small"
        text: root.holdWords
    }
    // Part way through the Twist the cube looks broken.
    DrillText {
        objectName: "drill.warning"
        visible: text !== "" && root.purpose !== LessonDrill.SetUp
        width: parent.width
        look: "small"
        text: LessonText.warning(LessonDrill.stepLesson)
    }

    actions: [
        Row {
            width: parent ? parent.width : 0
            spacing: Theme.space2
            AppButton {
                id: backOne
                objectName: "drill.back"
                enabled: LessonDrill.canGoBack
                width: Math.round((parent.width - Theme.space2) * 0.4)
                height: Math.max(64, implicitHeight, nextTurn.implicitHeight)
                variant: "secondary"
                text: qsTrId("learn.drill.back")
                onClicked: root.back()
            }
            AppButton {
                id: nextTurn
                objectName: "drill.next"
                width: parent.width - Theme.space2 - backOne.width
                height: Math.max(64, implicitHeight, backOne.implicitHeight)
                trailingIcon: "chevron-right"
                text: root.onScreen ? qsTrId("learn.drill.doItForMe") : qsTrId("learn.drill.next")
                onClicked: root.next()
            }
        },
        AppButton {
            objectName: "drill.lookAgain"
            visible: root.fromRead && !root.onScreen
            width: parent ? parent.width : 0
            height: Math.max(44, implicitHeight)
            variant: "ghost"
            leadingIcon: "camera"
            text: qsTrId("learn.drill.looksDifferent")
            onClicked: root.lookAgainChosen()
        }
    ]
}
