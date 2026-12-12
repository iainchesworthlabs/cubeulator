// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// Help, in layers (docs/design/screens/hint.md): which piece, then the idea,
// then Show me, with the camera following the turns. It fills the lesson under
// the top bar while AppState.lessonPanel is "help"; AppState.useLessonCamera
// runs the camera and AppState.closeLessonPanel closes both.
//
// Where help has got to is LessonHelp's, so that a visit to Settings or to the
// permission screen comes back to it. This puts up the view for it, and has the
// camera on only while it is wanted: reading the cube, and then, without closing
// it in between, until the turns have been followed (LessonHelp, "The camera").
//
// Along the top, in every state: which cube is meant - the one in the learner's
// hand or the one on the screen - and the way back to the lesson. Esc and the
// system's back do the same (LessonScreen).
Rectangle {
    id: root
    color: Theme.paper

    // Side by side where there is width for it; one above the other where not.
    readonly property bool beside: view.width >= 560 && view.width > view.height * 0.9
    readonly property int stage: LessonHelp.stage
    readonly property bool asking: stage === LessonHelp.NeedCube || stage === LessonHelp.NotReady
                                   || stage === LessonHelp.Unreadable
                                   || stage === LessonHelp.ColoursAlike
    readonly property bool scanning: stage === LessonHelp.Scanning
    // A cube is being talked about, and it matters which.
    readonly property bool aboutCube: stage === LessonHelp.WhichPiece || stage === LessonHelp.Idea
                                      || stage === LessonHelp.ShowMe

    // Which visit of a panel this is (LessonHelp.panelUp).
    property int visit: 0
    property bool ready: false

    // On the way to the turns, and while they are made. Closing it earlier
    // would lose what the scan learnt of the colours.
    readonly property bool onTheWay: aboutCube || stage === LessonHelp.NotReady
    readonly property string cameraWanted: scanning ? "scan"
        : onTheWay && LessonHelp.canFollow && !LessonHelp.cameraRefused ? "watch" : ""
    // On the next tick: the stage can change in the middle of the scanner
    // handing over the cube it has just read.
    onCameraWantedChanged: if (ready) cameraSoon.restart()
    Timer {
        id: cameraSoon
        interval: 0
        onTriggered: root.askForCamera()
    }
    function askForCamera() {
        if (AppState.screen === "lesson" && AppState.lessonPanel === "help"
                && AppState.lessonCamera !== cameraWanted)
            AppState.useLessonCamera(cameraWanted);
    }

    function finish() {
        Learn.tick(LessonHelp.lesson);
        AppState.closeLessonPanel();
    }
    // The cube has not got as far as the lesson: warm up, be taken there, or use
    // the cube on screen (ComeBackPanel). The camera is left as it is, so that it
    // can go on to follow.
    function otherWays() {
        LessonHelp.handOverCube();
        AppState.openLessonPanel("comeBack");
    }

    focus: true
    Component.onCompleted: {
        const comingBack = LessonHelp.stage !== LessonHelp.Closed && LessonHelp.lesson === Learn.lesson;
        root.visit = LessonHelp.panelUp();
        LessonHelp.open(Learn.lesson);
        // Back from the permission screen without the camera: AppState only has
        // it on again if it was given.
        if (comingBack && cameraWanted !== "" && AppState.lessonCamera === "")
            LessonHelp.refuseCamera();
        root.ready = true;
        askForCamera();
        forceActiveFocus();
    }
    // A visit to Settings or the permission screen comes back to help as it was;
    // anything else ends it.
    Component.onDestruction: {
        const away = AppState.screen === "settings" || AppState.screen === "permission";
        if (!away || AppState.lessonPanel !== "help")
            LessonHelp.panelGone(root.visit);
    }

    // The keys go to the view; what has focus can change under them.
    Keys.onPressed: (event) => {
        if (view.item && view.item.handleKey)
            view.item.handleKey(event);
    }
    onStageChanged: forceActiveFocus()

    Accessible.role: Accessible.Pane
    Accessible.name: qsTrId("common.help")
    Announcer {
        objectName: "help.voice"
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
        objectName: "help.header"
        width: parent.width
        height: Math.max(58, which.implicitHeight + 2 * Theme.space2,
                         close.implicitHeight + 2 * Theme.space2)
        // The two cubes are told apart by their words, and by the tint.
        color: !root.aboutCube ? "transparent" : LessonHelp.onScreen ? Theme.surface : Theme.accent100

        Rectangle {
            visible: root.aboutCube
            width: 6; height: parent.height
            color: LessonHelp.onScreen ? Theme.detected : Theme.accent
        }
        Text {
            id: which
            objectName: "help.which"
            anchors.left: parent.left; anchors.leftMargin: Theme.space4
            anchors.right: close.left; anchors.rightMargin: Theme.space2
            anchors.verticalCenter: parent.verticalCenter
            text: !root.aboutCube ? qsTrId("common.help")
                  : LessonHelp.onScreen ? qsTrId("learn.help.cube.screen")
                                        : qsTrId("learn.help.cube.yours")
            wrapMode: Text.WordWrap
            font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(18)
            color: Theme.ink
            Accessible.role: Accessible.Heading
            Accessible.name: text
        }
        AppButton {
            id: close
            objectName: "help.close"
            anchors.right: parent.right; anchors.rightMargin: Theme.space2
            anchors.verticalCenter: parent.verticalCenter
            maxWidth: Math.round(parent.width * 0.5)
            variant: "secondary"
            leadingIcon: "cross"
            text: qsTrId("learn.help.close")
            onClicked: AppState.closeLessonPanel()
        }
        Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 2; color: Theme.divider }
    }

    Loader {
        id: view
        anchors.top: header.bottom; anchors.bottom: parent.bottom
        width: parent.width
        sourceComponent: root.stage === LessonHelp.Closed ? null
                         : root.asking ? ask : root.scanning ? scan : step
    }

    Component {
        id: ask
        HelpAsk {
            beside: root.beside
            onOtherWays: root.otherWays()
        }
    }
    Component {
        id: scan
        HelpScan { beside: root.beside }
    }
    Component {
        id: step
        HelpStep {
            beside: root.beside
            onFinished: root.finish()
        }
    }
}
