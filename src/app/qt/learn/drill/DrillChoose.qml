// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// Practise this, first: on which cube? The one on screen, or the one in the
// learner's hand. Two buttons, each saying what happens.
DrillPage {
    id: root

    spoken: DrillWords.spoken([title.text, body.text, screenAbout.text, ownAbout.text])

    DrillText {
        id: title
        objectName: "drill.heading"
        width: parent.width
        horizontalAlignment: Text.AlignHCenter
        look: "title"
        text: qsTrId("learn.drill.choose.title")
    }
    DrillText {
        id: body
        objectName: "drill.body"
        width: parent.width
        horizontalAlignment: Text.AlignHCenter
        text: qsTrId("learn.drill.choose.body")
    }

    actions: [
        AppButton {
            objectName: "drill.screen"
            width: parent ? parent.width : 0
            height: Math.max(60, implicitHeight)
            trailingIcon: "chevron-right"
            text: qsTrId("learn.drill.choose.screen")
            onClicked: LessonDrill.useScreenCube()
        },
        DrillText {
            id: screenAbout
            width: parent ? parent.width : 0
            horizontalAlignment: Text.AlignHCenter
            look: "small"
            text: qsTrId("learn.drill.choose.screenAbout")
            bottomPadding: Theme.space2
        },
        AppButton {
            objectName: "drill.own"
            width: parent ? parent.width : 0
            height: Math.max(60, implicitHeight)
            variant: "secondary"
            trailingIcon: "chevron-right"
            text: qsTrId("learn.drill.choose.own")
            onClicked: LessonDrill.useOwnCube()
        },
        DrillText {
            id: ownAbout
            width: parent ? parent.width : 0
            horizontalAlignment: Text.AlignHCenter
            look: "small"
            text: qsTrId("learn.drill.choose.ownAbout")
        }
    ]
}
