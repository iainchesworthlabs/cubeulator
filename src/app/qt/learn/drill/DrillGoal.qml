// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// What a lesson leaves a cube looking like (GoalCube), with words under it
// saying what to make of it. For coming back: where the learner's cube has to
// get to.
Item {
    id: root

    // A Learn.Lesson.
    property int lesson: 0
    property string label: ""

    LayoutMirroring.enabled: false
    LayoutMirroring.childrenInherit: true

    GoalCube {
        id: goal
        cubeName: "comeBack.goal"
        lesson: root.lesson
        width: Math.max(0, Math.min(420, root.width, root.height - words.height - Theme.space1))
        height: width
        anchors.horizontalCenter: parent.horizontalCenter
        y: Math.max(0, Math.round((root.height - words.height - Theme.space1 - height) / 2))
    }
    Text {
        id: words
        objectName: "comeBack.goalWords"
        anchors.bottom: parent.bottom
        anchors.horizontalCenter: parent.horizontalCenter
        width: Math.min(implicitWidth, parent.width - 2 * Theme.space2)
        horizontalAlignment: Text.AlignHCenter
        wrapMode: Text.WordWrap
        font.family: Theme.fontHeading; font.weight: Font.Bold; font.pixelSize: Theme.px(13)
        color: Theme.inkMuted(0.75)
        text: goal.fromBelow ? root.label + " " + qsTrId("learn.drill.fromUnderneath") : root.label
    }
}
