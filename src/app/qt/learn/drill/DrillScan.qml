// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// The camera reads the learner's cube, so that the turns can start from it.
// Whatever goes wrong, there is a way on: look again, or the cube on screen.
DrillPage {
    id: root

    signal lookAgainChosen()
    signal screenChosen()
    // Coming back's button for the cube on screen has a name of its own.
    property bool comingBack: false

    readonly property bool noCamera: LessonDrill.cameraRefused
        || (DirectScan.cameraError !== "" && !DirectScan.starting)
    readonly property bool unread: LessonDrill.unreadable || (DirectScan.conflicted && !DirectScan.ambiguous)
    readonly property string problemWords: noCamera ? qsTrId("learn.drill.scan.noCamera")
        : unread ? qsTrId("learn.drill.scan.unreadable") : ""
    readonly property string bodyWords: DirectScan.ambiguous ? qsTrId("learn.drill.scan.corner")
        : DirectScan.sidesRead > 0 ? qsTrId("learn.drill.scan.next")
        : qsTrId("learn.drill.scan.body")

    spoken: DrillWords.spoken([qsTrId("learn.drill.scan.title"), problemWords !== "" ? problemWords : bodyWords])
    pictureShare: 0.52
    picture: noCamera ? null : camera
    // No taller than it is wide: a taller box would cut the sides off the
    // camera's picture, and the cube with them.
    property Component camera: Component {
        Item {
            DrillCamera {
                width: parent.width
                height: Math.min(parent.height, parent.width)
                anchors.centerIn: parent
            }
        }
    }

    DrillText {
        objectName: "drill.heading"
        width: parent.width
        look: "strong"
        text: qsTrId("learn.drill.scan.title")
    }
    DrillNotice {
        objectName: "drill.problem"
        width: parent.width
        text: root.problemWords
    }
    DrillText {
        objectName: "drill.body"
        visible: !root.noCamera
        width: parent.width
        text: root.bodyWords
    }
    DrillText {
        objectName: "drill.progress"
        visible: !root.noCamera
        width: parent.width
        look: "small"
        text: qsTrId("learn.drill.scan.progress").arg(DrillWords.digits(DirectScan.sidesRead))
    }

    actions: [
        AppButton {
            objectName: "drill.lookAgain"
            visible: root.problemWords !== ""
            width: parent ? parent.width : 0
            height: Math.max(52, implicitHeight)
            leadingIcon: "refresh"
            text: qsTrId("common.tryAgain")
            onClicked: root.lookAgainChosen()
        },
        AppButton {
            objectName: root.comingBack ? "comeBack.screen" : "drill.useScreen"
            width: parent ? parent.width : 0
            height: Math.max(48, implicitHeight)
            variant: "secondary"
            text: qsTrId("learn.drill.useScreen")
            onClicked: root.screenChosen()
        }
    ]
}
