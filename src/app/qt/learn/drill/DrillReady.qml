// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// The learner's cube is where the lesson starts: on with it.
DrillPage {
    id: root

    // Back to the lesson.
    signal finished()

    readonly property string titleWords: qsTrId("learn.drill.ready.title")
    readonly property string bodyWords: qsTrId("learn.drill.ready.body")
        .arg(LessonText.title(LessonDrill.lesson))
    // The cube as it was left, where the app knows it.
    readonly property bool known: LessonDrill.cube.colours !== undefined

    spoken: DrillWords.spoken([titleWords, bodyWords])
    pictureShare: 0.38
    picture: known ? own : null
    property Component own: Component { DrillPicture {} }

    Rectangle {
        width: 56; height: 56; radius: 28
        anchors.horizontalCenter: parent.horizontalCenter
        color: Theme.detected
        Icon { anchors.centerIn: parent; width: 30; height: 30; name: "check"; strokeWidth: 3.5; color: "#FFFFFF" }
    }
    DrillText {
        objectName: "drill.heading"
        width: parent.width
        horizontalAlignment: Text.AlignHCenter
        look: "title"
        text: root.titleWords
    }
    DrillText {
        objectName: "drill.body"
        width: parent.width
        horizontalAlignment: Text.AlignHCenter
        text: root.bodyWords
    }

    actions: [
        AppButton {
            objectName: "comeBack.start"
            width: parent ? parent.width : 0
            height: Math.max(56, implicitHeight)
            trailingIcon: "chevron-right"
            text: qsTrId("learn.drill.ready.start")
            onClicked: root.finished()
        }
    ]
}
