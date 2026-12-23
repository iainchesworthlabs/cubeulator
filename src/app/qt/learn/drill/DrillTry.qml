// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// Have a go: one thing to do, on the cube on screen or the learner's own. On
// screen the app sees the cube and says when it is done; on their own cube they
// say so. Either way, Show the turns is there.
DrillPage {
    id: root

    // The cube on screen, instead.
    signal screenChosen()

    readonly property bool onScreen: LessonDrill.onScreen
    readonly property string goalWords: DrillWords.goal(LessonDrill.lesson, onScreen)
    readonly property string turnRoundWords: !onScreen && LessonDrill.newHold
        ? qsTrId("learn.drill.turnRound") + " "
          + DrillWords.hold(LessonDrill.topColour, LessonDrill.frontColour) : ""

    spoken: DrillWords.spoken([qsTrId("learn.drill.try.title"), goalWords, turnRoundWords])

    function undo() {
        if (pictureItem && pictureItem.back)
            pictureItem.back();
    }
    // The letters of the cube on screen, and Left to undo.
    function handleKey(event) {
        if (!onScreen || (event.modifiers & (Qt.ControlModifier | Qt.AltModifier | Qt.MetaModifier)))
            return;
        if (event.key === Qt.Key_Left) {
            event.accepted = true;
            undo();
            return;
        }
        const side = DrillWords.sideOfKey(event.key);
        if (side !== "" && pictureItem && pictureItem.key) {
            event.accepted = true;
            if (!event.isAutoRepeat)
                pictureItem.key(side, (event.modifiers & Qt.ShiftModifier) ? 3 : 1);
        }
    }

    pictureShare: 0.46
    picture: onScreen ? screenCube : ownPicture

    property Component screenCube: Component { DrillTurnable {} }
    property Component ownPicture: Component { DrillPicture {} }

    DrillText {
        objectName: "drill.heading"
        width: parent.width
        look: "eyebrow"
        text: qsTrId("learn.drill.try.title")
    }
    DrillText {
        objectName: "drill.goal"
        width: parent.width
        look: "strong"
        text: root.goalWords
    }
    DrillNotice {
        objectName: "drill.turnRound"
        width: parent.width
        text: root.turnRoundWords
    }
    DrillText {
        objectName: "drill.move"
        visible: text !== ""
        width: parent.width
        look: "small"
        text: DrillWords.move(LessonDrill.lesson)
    }
    // One thing at a time: not while there is a cube to turn round. (The cube on
    // screen says how to turn it, just under itself.)
    DrillText {
        objectName: "drill.how"
        visible: !root.onScreen && root.turnRoundWords === ""
        width: parent.width
        text: qsTrId("learn.drill.try.own")
    }
    // Part way through the Twist the cube looks broken.
    DrillText {
        objectName: "drill.warning"
        visible: text !== ""
        width: parent.width
        look: "small"
        text: LessonText.warning(LessonDrill.lesson)
    }
    DrillText {
        objectName: "drill.screenOnly"
        visible: !LessonDrill.canUseOwnCube
        width: parent.width
        look: "small"
        text: qsTrId("learn.drill.screenOnly")
    }

    actions: [
        AppButton {
            objectName: "drill.didIt"
            visible: !root.onScreen
            width: parent ? parent.width : 0
            height: Math.max(56, implicitHeight)
            leadingIcon: "check"
            text: qsTrId("learn.drill.didIt")
            onClicked: LessonDrill.didIt()
        },
        AppButton {
            objectName: "drill.showHow"
            width: parent ? parent.width : 0
            height: Math.max(52, implicitHeight)
            variant: root.onScreen ? "primary" : "secondary"
            leadingIcon: "help-circle"
            text: qsTrId("learn.drill.showHow")
            onClicked: LessonDrill.showMe()
        },
        Row {
            visible: root.onScreen
            width: parent ? parent.width : 0
            spacing: Theme.space2
            AppButton {
                id: undoButton
                objectName: "drill.undo"
                enabled: LessonDrill.canGoBack
                width: Math.floor((parent.width - Theme.space2) / 2)
                height: Math.max(48, implicitHeight, anotherButton.implicitHeight)
                variant: "secondary"
                leadingIcon: "chevron-left"
                text: qsTrId("learn.drill.undo")
                onClicked: root.undo()
            }
            AppButton {
                id: anotherButton
                objectName: "drill.another"
                width: parent.width - Theme.space2 - undoButton.width
                height: Math.max(48, implicitHeight, undoButton.implicitHeight)
                variant: "secondary"
                leadingIcon: "refresh"
                text: qsTrId("learn.drill.different")
                onClicked: LessonDrill.another()
            }
        },
        AppButton {
            objectName: "drill.useOwn"
            visible: root.onScreen && LessonDrill.canUseOwnCube
            width: parent ? parent.width : 0
            height: Math.max(44, implicitHeight)
            variant: "ghost"
            text: qsTrId("learn.drill.useOwn")
            onClicked: LessonDrill.useOwnCube()
        },
        AppButton {
            objectName: "drill.useScreen"
            visible: !root.onScreen
            width: parent ? parent.width : 0
            height: Math.max(44, implicitHeight)
            variant: "ghost"
            text: qsTrId("learn.drill.useScreen")
            onClicked: root.screenChosen()
        }
    ]
}
