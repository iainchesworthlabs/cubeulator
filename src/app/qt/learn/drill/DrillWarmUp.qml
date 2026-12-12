// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// Warming up: the earlier skills again, one at a time, on the learner's own
// cube. They say when they have done one, or ask to be shown.
DrillPage {
    id: root

    readonly property int skill: LessonDrill.skill
    readonly property string titleWords: skill >= 0 ? LessonText.title(skill) : ""
    readonly property string makeWords: skill >= 0 ? LessonText.make(skill) : ""

    spoken: DrillWords.spoken([titleWords, makeWords, qsTrId("learn.drill.warmUp.body")])
    pictureShare: 0.38
    picture: Component {
        DrillGoal {
            lesson: root.skill
            label: qsTrId("learn.drill.warmUp.picture")
        }
    }

    DrillText {
        objectName: "drill.about"
        width: parent.width
        look: "eyebrow"
        text: qsTrId("learn.drill.warmUp.step").arg(DrillWords.digits(LessonDrill.skillNumber))
            .arg(DrillWords.digits(LessonDrill.skillCount))
    }
    DrillText {
        objectName: "drill.heading"
        width: parent.width
        look: "strong"
        text: root.titleWords
    }
    DrillText {
        objectName: "drill.goal"
        visible: text !== ""
        width: parent.width
        text: root.makeWords
    }
    DrillText {
        objectName: "drill.how"
        width: parent.width
        look: "small"
        text: qsTrId("learn.drill.warmUp.body")
    }

    actions: [
        AppButton {
            objectName: "comeBack.didIt"
            width: parent ? parent.width : 0
            height: Math.max(56, implicitHeight)
            leadingIcon: "check"
            text: qsTrId("learn.drill.didIt")
            onClicked: LessonDrill.didIt()
        },
        AppButton {
            objectName: "comeBack.showMe"
            width: parent ? parent.width : 0
            height: Math.max(52, implicitHeight)
            variant: "secondary"
            leadingIcon: "help-circle"
            text: qsTrId("learn.drill.showHow")
            onClicked: LessonDrill.showSkill()
        }
    ]
}
