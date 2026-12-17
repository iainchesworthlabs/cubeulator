// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// Coming back: the lesson needs a cube further along than the one in the
// learner's hand. Three ways forward, each saying what happens.
DrillPage {
    id: root

    // The cube on screen, which is already set up.
    signal screenChosen()

    readonly property int needed: LessonDrill.needed
    readonly property string titleWords: qsTrId("learn.drill.comeBack.title")
    readonly property string bodyWords: needed >= 0
        ? qsTrId("learn.drill.comeBack.first").arg(LessonText.title(needed))
        : qsTrId("learn.drill.comeBack.body")
    // The lesson before this one leaves the cube as this one starts.
    readonly property int before: LessonDrill.lesson - 1
    readonly property bool hasBefore: before >= 0 && !LessonText.isMeeting(before)

    spoken: DrillWords.spoken([titleWords, bodyWords])
    pictureShare: 0.3
    picture: hasBefore ? goal : null
    property Component goal: Component {
        DrillGoal {
            lesson: root.before
            label: qsTrId("learn.drill.comeBack.startsLike")
        }
    }

    DrillText {
        objectName: "drill.heading"
        width: parent.width
        look: "strong"
        text: root.titleWords
    }
    DrillText {
        objectName: "drill.body"
        width: parent.width
        text: root.bodyWords
    }

    actions: [
        AppButton {
            objectName: "comeBack.takeMeThere"
            width: parent ? parent.width : 0
            height: Math.max(48, implicitHeight)
            trailingIcon: "chevron-right"
            text: qsTrId("learn.drill.comeBack.takeMe")
            onClicked: LessonDrill.takeMeThere()
        },
        DrillText {
            width: parent ? parent.width : 0
            horizontalAlignment: Text.AlignHCenter
            look: "small"
            font.pixelSize: Theme.px(13)
            text: qsTrId("learn.drill.comeBack.takeMeAbout")
        },
        AppButton {
            objectName: "comeBack.warmUp"
            width: parent ? parent.width : 0
            height: Math.max(48, implicitHeight)
            variant: "secondary"
            trailingIcon: "chevron-right"
            text: qsTrId("learn.drill.comeBack.warmUp")
            onClicked: LessonDrill.warmUp()
        },
        DrillText {
            width: parent ? parent.width : 0
            horizontalAlignment: Text.AlignHCenter
            look: "small"
            font.pixelSize: Theme.px(13)
            text: qsTrId("learn.drill.comeBack.warmUpAbout")
        },
        AppButton {
            objectName: "comeBack.screen"
            width: parent ? parent.width : 0
            height: Math.max(48, implicitHeight)
            variant: "secondary"
            trailingIcon: "chevron-right"
            text: qsTrId("learn.drill.useScreen")
            onClicked: root.screenChosen()
        },
        DrillText {
            width: parent ? parent.width : 0
            horizontalAlignment: Text.AlignHCenter
            look: "small"
            font.pixelSize: Theme.px(13)
            text: qsTrId("learn.drill.comeBack.screenAbout")
        }
    ]
}
