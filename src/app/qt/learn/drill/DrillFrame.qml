// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// What Practise this and Coming back are both made of. It fills the lesson under
// the top bar; AppState.useLessonCamera runs the camera and
// AppState.closeLessonPanel closes both.
//
// Where it has got to is LessonDrill's, so that a visit to Settings or to the
// permission screen comes back to it. This puts up the view for it, and has the
// camera on only while it is wanted: reading the cube, and then, without closing
// it in between, while there are turns to follow (LessonDrill.watchWanted).
//
// Along the top, in every state: which cube is meant - the one in the learner's
// hand or the one on the screen - and the way back to the lesson. The Back in the
// lesson's top bar, Esc and the system's back do the same (LessonScreen).
Rectangle {
    id: root
    color: Theme.paper

    property bool comingBack: false
    readonly property string panelName: comingBack ? "comeBack" : "drill"

    readonly property int stage: LessonDrill.stage
    // Side by side where there is width for it; one above the other where not.
    readonly property bool beside: view.width >= 560 && view.width > view.height * 0.9
    // A cube is being talked about, and it matters which.
    readonly property bool aboutCube: stage === LessonDrill.GetReady || stage === LessonDrill.Turns
        || stage === LessonDrill.Try || stage === LessonDrill.Solved || stage === LessonDrill.Scanning

    // Which visit of a panel this is (LessonDrill.panelUp).
    property int visit: 0
    property bool ready: false

    readonly property string cameraWanted:
        stage === LessonDrill.Scanning && !LessonDrill.cameraRefused ? "scan"
        : LessonDrill.watchWanted ? "watch" : ""
    // On the next tick: the stage can change in the middle of the scanner handing
    // over the cube it has just read.
    onCameraWantedChanged: if (ready) cameraSoon.restart()
    Timer {
        id: cameraSoon
        interval: 0
        onTriggered: root.askForCamera()
    }
    function askForCamera() {
        if (AppState.screen === "lesson" && AppState.lessonPanel === root.panelName
                && AppState.lessonCamera !== cameraWanted)
            AppState.useLessonCamera(cameraWanted);
    }

    function useScreenCube() {
        if (!comingBack) {
            LessonDrill.useScreenCube();
            return;
        }
        // The cube on screen is practice, which is the other panel.
        LessonDrill.wantScreenCube();
        AppState.useLessonCamera("");
        AppState.openLessonPanel("drill");
    }
    function lookAgain() {
        LessonDrill.lookAgain();
        // Asked for even if it is already on: it starts the reading over.
        if (LessonDrill.stage === LessonDrill.Scanning)
            AppState.useLessonCamera("scan");
    }
    function finish() { AppState.closeLessonPanel(); }

    focus: true
    Component.onCompleted: {
        const comingBackToIt = LessonDrill.isOpen(Learn.lesson, root.comingBack);
        root.visit = LessonDrill.panelUp();
        LessonDrill.open(Learn.lesson, root.comingBack);
        // Back from the permission screen without the camera: AppState only has
        // it on again if it was given.
        if (comingBackToIt && cameraWanted !== "" && AppState.lessonCamera === "")
            LessonDrill.refuseCamera();
        root.ready = true;
        askForCamera();
        forceActiveFocus();
    }
    // A visit to Settings or the permission screen comes back to it as it was;
    // anything else ends it.
    Component.onDestruction: {
        const away = AppState.screen === "settings"
            || (AppState.screen === "permission" && AppState.permissionFor === "lesson");
        if (!away || AppState.lessonPanel !== root.panelName)
            LessonDrill.panelGone(root.visit);
    }

    // The keys go to the view; what has focus can change under them.
    Keys.onPressed: (event) => {
        if (view.item && view.item.handleKey)
            view.item.handleKey(event);
    }
    onStageChanged: {
        forceActiveFocus();
        if (view.item)
            view.item.toTop();
    }

    Accessible.role: Accessible.Pane
    Accessible.name: comingBack ? qsTrId("learn.drill.comeBack.heading") : qsTrId("learn.drill.title")
    Announcer {
        objectName: "drill.voice"
        message: view.item ? view.item.spoken : ""
        settle: 400
    }

    // The lesson under the panel is not to be pressed through it.
    MouseArea {
        anchors.fill: parent
    }

    // Which cube, and the way back.
    Rectangle {
        id: header
        objectName: "drill.header"
        width: parent.width
        height: Math.max(58, which.implicitHeight + 2 * Theme.space2,
                         close.implicitHeight + 2 * Theme.space2)
        // The two cubes are told apart by their words, and by the tint.
        color: !root.aboutCube ? "transparent" : LessonDrill.onScreen ? Theme.surface : Theme.accent100

        Rectangle {
            visible: root.aboutCube
            width: 6; height: parent.height
            color: LessonDrill.onScreen ? Theme.detected : Theme.accent
        }
        Text {
            id: which
            objectName: "drill.which"
            anchors.left: parent.left; anchors.leftMargin: Theme.space4
            anchors.right: close.left; anchors.rightMargin: Theme.space2
            anchors.verticalCenter: parent.verticalCenter
            text: !root.aboutCube
                  ? (root.comingBack ? qsTrId("learn.drill.comeBack.heading") : qsTrId("learn.drill.title"))
                  : LessonDrill.onScreen ? qsTrId("learn.drill.cube.screen")
                                         : qsTrId("learn.drill.cube.yours")
            wrapMode: Text.WordWrap
            font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(18)
            color: Theme.ink
            Accessible.role: Accessible.Heading
            Accessible.name: text
        }
        AppButton {
            id: close
            objectName: "drill.close"
            anchors.right: parent.right; anchors.rightMargin: Theme.space2
            anchors.verticalCenter: parent.verticalCenter
            maxWidth: Math.round(parent.width * 0.5)
            variant: "secondary"
            leadingIcon: "cross"
            text: qsTrId("learn.drill.close")
            onClicked: root.finish()
        }
        Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 2; color: Theme.divider }
    }

    Loader {
        id: view
        anchors.top: header.bottom; anchors.bottom: parent.bottom
        width: parent.width
        sourceComponent: {
            switch (root.stage) {
            case LessonDrill.Choose: return choose;
            case LessonDrill.GetReady: return getReady;
            case LessonDrill.Turns: return turns;
            case LessonDrill.Try: return tryIt;
            case LessonDrill.Solved: return solved;
            case LessonDrill.Offer: return offer;
            case LessonDrill.WarmUp: return warmUp;
            case LessonDrill.Ready: return readyToStart;
            case LessonDrill.Scanning: return scan;
            }
            return null;
        }
    }

    Component {
        id: choose
        DrillChoose { beside: root.beside }
    }
    Component {
        id: getReady
        DrillGetReady {
            beside: root.beside
            onScreenChosen: root.useScreenCube()
        }
    }
    Component {
        id: turns
        DrillTurnsView {
            beside: root.beside
            onLookAgainChosen: root.lookAgain()
        }
    }
    Component {
        id: tryIt
        DrillTry {
            beside: root.beside
            onScreenChosen: root.useScreenCube()
        }
    }
    Component {
        id: solved
        DrillSolved {
            beside: root.beside
            onFinished: root.finish()
        }
    }
    Component {
        id: offer
        DrillOffer {
            beside: root.beside
            onScreenChosen: root.useScreenCube()
        }
    }
    Component {
        id: warmUp
        DrillWarmUp { beside: root.beside }
    }
    Component {
        id: readyToStart
        DrillReady {
            beside: root.beside
            onFinished: root.finish()
        }
    }
    Component {
        id: scan
        DrillScan {
            beside: root.beside
            comingBack: root.comingBack
            onLookAgainChosen: root.lookAgain()
            onScreenChosen: root.useScreenCube()
        }
    }
}
