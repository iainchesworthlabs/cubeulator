// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// A practice done: another, if they like. Nothing is counted and nothing is
// ticked. Where they did it their own way on their own cube, the app asks
// whether it is solved again, which the next practice needs.
DrillPage {
    id: root

    // Back to the lesson.
    signal finished()

    readonly property bool onScreen: LessonDrill.onScreen
    readonly property bool ask: !onScreen && !LessonDrill.sure
    readonly property string titleWords: !onScreen && LessonDrill.purpose === LessonDrill.SolveIt
        ? qsTrId("learn.drill.solved.cube") : qsTrId("learn.drill.solved.title")
    readonly property string bodyWords: ask ? qsTrId("learn.drill.solved.ask")
                                            : qsTrId("learn.drill.solved.more")

    spoken: DrillWords.spoken([titleWords, bodyWords])
    pictureShare: 0.36
    picture: Component {
        DrillPicture {
            // The bar along the top has said which cube the screen's is.
            label: root.onScreen ? ""
                 : root.ask ? qsTrId("learn.drill.picture.solved")
                 : qsTrId("learn.drill.picture")
        }
    }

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
            objectName: "drill.isSolved"
            visible: root.ask
            width: parent ? parent.width : 0
            height: Math.max(56, implicitHeight)
            leadingIcon: "check"
            text: qsTrId("learn.drill.solved.yes")
            onClicked: LessonDrill.cubeIsSolved()
        },
        AppButton {
            objectName: "drill.helpSolve"
            visible: root.ask
            width: parent ? parent.width : 0
            height: Math.max(48, implicitHeight)
            variant: "secondary"
            leadingIcon: "camera"
            text: qsTrId("learn.drill.solved.no")
            onClicked: LessonDrill.helpMeSolve()
        },
        AppButton {
            objectName: "drill.another"
            visible: !root.ask
            width: parent ? parent.width : 0
            height: Math.max(56, implicitHeight)
            leadingIcon: "refresh"
            text: qsTrId("learn.drill.solved.again")
            onClicked: LessonDrill.another()
        },
        AppButton {
            objectName: "drill.finish"
            width: parent ? parent.width : 0
            height: Math.max(44, implicitHeight)
            variant: "ghost"
            text: qsTrId("learn.drill.close")
            onClicked: root.finished()
        }
    ]
}
