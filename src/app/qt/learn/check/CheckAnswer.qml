// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// What Check my cube found: the cube with what matters lit, the words, and what
// to do about it. Narrow, the cube is above the words; wide (`beside`), the
// words are beside a large cube, as on the lesson. The buttons stay at the
// bottom, under the thumbs, and the words scroll if they must. Every answer has
// a way back to the lesson.
Item {
    id: root

    property bool beside: false
    // Back to the lesson, from any answer.
    signal back()
    signal again()
    signal iveDoneIt()
    signal help()
    signal comeBack()

    readonly property bool done: LessonCheck.answer === LessonCheck.Done
    readonly property bool nearly: LessonCheck.answer === LessonCheck.Nearly
    readonly property bool broke: LessonCheck.answer === LessonCheck.EarlierBroke
    readonly property bool unseen: LessonCheck.answer === LessonCheck.Unseen
    // Help can put it right: something came undone, or the whole cube was
    // turned round in the last lesson. Then that is the button to press.
    readonly property bool turnedRound: nearly && LessonCheck.turnedWholeCube
    readonly property bool canBeFixed: (broke && LessonCheck.cameLoose) || turnedRound

    // With nothing seen there is no cube to show.
    readonly property real wordsWidth: beside && !unseen
        ? Math.round(Math.min(440, Math.max(300, width * 0.48))) : width
    readonly property real stageHeight: unseen ? 0
        : beside ? height : Math.round(Math.min(width, height * (height < 620 ? 0.36 : 0.44)))
    readonly property real margin: beside ? Theme.space6 : Theme.space4

    Rectangle {
        id: stage
        objectName: "check.stage"
        visible: !root.unseen
        x: root.beside ? root.wordsWidth : 0
        width: root.width - x
        height: root.stageHeight
        color: root.beside ? Theme.surface : "transparent"

        readonly property real pad: root.beside ? Theme.space4 : Theme.space1
        readonly property real side: Math.max(0, Math.min(
            480, width - 2 * pad, height - captions.height - 2 * pad - Theme.space1))

        Loader {
            id: cube
            active: !root.unseen
            width: stage.side; height: stage.side
            anchors.horizontalCenter: parent.horizontalCenter
            y: Math.round((stage.height - captions.height - height) / 2)
            sourceComponent: CheckCube {
                cubeName: "check.cube"
                picture: LessonCheck.picture
                interactive: true
                name: picture.goal ? qsTrId("learn.lesson.goal") : qsTrId("learn.check.cube.yours")
                description: CheckWords.piece
            }
        }
        // Which piece is lit, and how to hold the real cube to match.
        Column {
            id: captions
            anchors.bottom: parent.bottom; anchors.bottomMargin: stage.pad
            anchors.horizontalCenter: parent.horizontalCenter
            width: parent.width - 2 * Theme.space4
            spacing: 2

            Text {
                objectName: "check.piece"
                visible: text !== ""
                width: parent.width
                horizontalAlignment: Text.AlignHCenter
                text: CheckWords.piece
                wrapMode: Text.WordWrap
                font.family: Theme.fontHeading; font.weight: Font.Bold; font.pixelSize: Theme.px(14)
                color: Theme.ink
            }
            Text {
                objectName: "check.hold"
                visible: text !== ""
                width: parent.width
                horizontalAlignment: Text.AlignHCenter
                text: CheckWords.hold
                wrapMode: Text.WordWrap
                font.family: Theme.fontHeading; font.pixelSize: Theme.px(13)
                color: Theme.inkMuted(0.7)
            }
        }
    }

    Flickable {
        id: words
        y: root.beside ? 0 : root.stageHeight
        width: root.wordsWidth
        height: Math.max(0, actions.y - y)
        contentWidth: width
        contentHeight: column.height + 2 * Theme.space3
        clip: true
        boundsBehavior: Flickable.StopAtBounds

        Column {
            id: column
            width: Math.min(480, words.width - 2 * root.margin)
            x: Math.round((words.width - width) / 2)
            // In the middle where there is room to spare, so the words are
            // not stranded at the top of an empty page.
            y: root.beside || root.unseen
                ? Math.max(Theme.space3, Math.round((words.height - height) / 2)) : Theme.space3
            spacing: Theme.space3

            // A mark beside the words, so that the answers are told apart at a
            // glance and not by colour alone.
            Rectangle {
                width: 56; height: 56; radius: 28
                anchors.horizontalCenter: root.unseen ? parent.horizontalCenter : undefined
                visible: root.done || root.unseen
                color: root.done ? "#2E7D46" : Theme.surface
                border.width: root.done ? 0 : 2
                border.color: Theme.outline
                Icon {
                    anchors.centerIn: parent
                    width: 30; height: 30
                    name: root.done ? "check" : "camera"
                    color: root.done ? "#FFFFFF" : Theme.ink
                }
            }
            Text {
                objectName: "check.heading"
                width: parent.width
                horizontalAlignment: root.unseen ? Text.AlignHCenter : Text.AlignLeft
                text: CheckWords.heading
                wrapMode: Text.WordWrap
                font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(28)
                color: Theme.ink
                Accessible.role: Accessible.Heading
                Accessible.name: text
            }
            Text {
                objectName: "check.message"
                width: parent.width
                horizontalAlignment: root.unseen ? Text.AlignHCenter : Text.AlignLeft
                text: CheckWords.message
                wrapMode: Text.WordWrap
                lineHeight: 1.15
                font.family: Theme.fontHeading; font.pixelSize: Theme.px(19)
                color: Theme.ink
            }
            Text {
                objectName: "check.more"
                visible: text !== ""
                width: parent.width
                horizontalAlignment: root.unseen ? Text.AlignHCenter : Text.AlignLeft
                text: CheckWords.more
                wrapMode: Text.WordWrap
                lineHeight: 1.15
                font.family: Theme.fontHeading; font.pixelSize: Theme.px(17)
                color: Theme.inkMuted(0.75)
            }
            SpeakButton {
                objectName: "check.speak"
                anchors.horizontalCenter: root.unseen ? parent.horizontalCenter : undefined
                words: CheckWords.answer
            }
        }
    }

    Item {
        id: actions
        anchors.bottom: parent.bottom
        width: root.wordsWidth
        height: buttons.height + 2 * Theme.space3

        Rectangle { width: parent.width; height: 2; color: Theme.divider }

        Column {
            id: buttons
            width: Math.min(480, parent.width - 2 * root.margin)
            anchors.horizontalCenter: parent.horizontalCenter
            y: Theme.space3
            spacing: Theme.space2

            readonly property real half: Math.floor((width - Theme.space2) / 2)

            // The one to press, first and filled.
            AppButton {
                objectName: "check.carryOn"
                visible: root.done
                width: parent.width; height: Math.max(56, implicitHeight)
                trailingIcon: "chevron-right"
                text: qsTrId("common.carryOn")
                onClicked: root.back()
            }
            AppButton {
                objectName: "check.putItBack"
                visible: root.canBeFixed
                width: parent.width; height: Math.max(56, implicitHeight)
                leadingIcon: "help-circle"
                text: qsTrId("learn.check.putItBack")
                onClicked: root.help()
            }
            AppButton {
                objectName: "check.getReady"
                visible: root.broke && !LessonCheck.cameLoose
                width: parent.width; height: Math.max(56, implicitHeight)
                text: qsTrId("learn.check.getReady")
                onClicked: root.comeBack()
            }
            AppButton {
                objectName: "check.tryAgain"
                visible: root.unseen
                width: parent.width; height: Math.max(56, implicitHeight)
                leadingIcon: "refresh"
                text: qsTrId("common.tryAgain")
                onClicked: root.again()
            }
            AppButton {
                objectName: "check.iveDoneIt"
                visible: root.unseen
                width: parent.width; height: Math.max(52, implicitHeight)
                variant: "secondary"
                leadingIcon: "check"
                text: qsTrId("learn.lesson.iveDoneIt")
                onClicked: root.iveDoneIt()
            }
            // The way back. Nearly there, it is what to do next, and so the
            // filled one.
            AppButton {
                objectName: "check.back"
                visible: !root.done
                width: parent.width; height: Math.max(52, implicitHeight)
                variant: root.nearly && !root.turnedRound ? "primary" : "secondary"
                leadingIcon: "chevron-left"
                text: qsTrId("learn.check.back")
                onClicked: root.back()
            }
            Row {
                visible: root.nearly && !root.turnedRound
                spacing: Theme.space2
                AppButton {
                    objectName: "check.help"
                    width: buttons.half; height: Math.max(48, implicitHeight, again.implicitHeight)
                    variant: "secondary"
                    leadingIcon: "help-circle"
                    text: qsTrId("learn.check.helpMe")
                    onClicked: root.help()
                }
                AppButton {
                    id: again
                    objectName: "check.again"
                    width: buttons.half; height: Math.max(48, implicitHeight)
                    variant: "secondary"
                    leadingIcon: "camera"
                    text: qsTrId("learn.check.again")
                    onClicked: root.again()
                }
            }
            AppButton {
                objectName: "check.again"
                visible: root.broke || root.turnedRound
                width: parent.width; height: Math.max(48, implicitHeight)
                variant: "ghost"
                leadingIcon: "camera"
                text: qsTrId("learn.check.again")
                onClicked: root.again()
            }
        }
    }
}
