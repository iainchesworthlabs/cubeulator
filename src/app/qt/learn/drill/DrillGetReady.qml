// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// Practising on their own cube starts from a solved one: a few turns then make
// something to practise. With one that is not solved, the app helps them solve
// it, or the cube on screen will do.
DrillPage {
    id: root

    // The cube on screen, instead.
    signal screenChosen()

    spoken: DrillWords.spoken([title.text, body.text, hold.text])
    picture: Component { DrillPicture { label: qsTrId("learn.drill.picture.solved") } }

    DrillText {
        id: title
        objectName: "drill.heading"
        width: parent.width
        look: "title"
        text: qsTrId("learn.drill.solvedFirst.title")
    }
    DrillText {
        id: body
        width: parent.width
        text: qsTrId("learn.drill.solvedFirst.body")
    }
    DrillText {
        id: hold
        objectName: "drill.hold"
        width: parent.width
        look: "small"
        text: DrillWords.hold(LessonDrill.topColour, LessonDrill.frontColour)
    }

    actions: [
        AppButton {
            objectName: "drill.isSolved"
            width: parent ? parent.width : 0
            height: Math.max(56, implicitHeight)
            leadingIcon: "check"
            text: qsTrId("learn.drill.solvedFirst.yes")
            onClicked: LessonDrill.cubeIsSolved()
        },
        AppButton {
            objectName: "drill.helpSolve"
            width: parent ? parent.width : 0
            height: Math.max(48, implicitHeight)
            variant: "secondary"
            leadingIcon: "camera"
            text: qsTrId("learn.drill.solvedFirst.no")
            onClicked: LessonDrill.helpMeSolve()
        },
        AppButton {
            objectName: "drill.useScreen"
            width: parent ? parent.width : 0
            height: Math.max(44, implicitHeight)
            variant: "ghost"
            text: qsTrId("learn.drill.useScreen")
            onClicked: root.screenChosen()
        }
    ]
}
