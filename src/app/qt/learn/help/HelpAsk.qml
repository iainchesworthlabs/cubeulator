// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// Help before it can help: the app does not know the learner's cube (or has read
// one that makes no sense, or could not tell its colours apart), or the cube has
// not got as far as this lesson. The words in the middle, with what to do about
// it under them, at the bottom under the thumbs.
Item {
    id: root

    property bool beside: false
    // The other ways to get a cube that is not ready there.
    signal otherWays()

    readonly property bool notReady: LessonHelp.stage === LessonHelp.NotReady
    readonly property bool unreadable: LessonHelp.stage === LessonHelp.Unreadable
    readonly property bool coloursAlike: LessonHelp.stage === LessonHelp.ColoursAlike

    readonly property string title: notReady ? qsTrId("learn.help.notReady.title")
                                             : qsTrId("learn.help.need.title")
    readonly property string body: {
        if (notReady)
            return qsTrId("learn.help.notReady.body").arg(LessonText.title(LessonHelp.stepLesson));
        if (unreadable)
            return qsTrId("learn.help.unreadable");
        if (coloursAlike)
            return qsTrId("learn.check.unseen.colours");
        return LessonHelp.cameraRefused ? qsTrId("learn.help.need.noCamera")
                                        : qsTrId("learn.help.need.body");
    }
    readonly property string spoken: title + ". " + body

    Flickable {
        id: words
        width: parent.width
        height: Math.max(0, actions.y)
        contentWidth: width
        contentHeight: Math.max(height, column.height + 2 * Theme.space4)
        clip: true
        boundsBehavior: Flickable.StopAtBounds

        Column {
            id: column
            width: Math.min(440, words.width - 2 * Theme.space4)
            x: Math.round((words.width - width) / 2)
            y: Math.round((words.contentHeight - height) / 2)
            spacing: Theme.space3

            Rectangle {
                visible: !root.notReady
                width: 64; height: 64; radius: 32
                anchors.horizontalCenter: parent.horizontalCenter
                color: Theme.surface
                border.width: 2
                border.color: Theme.outline
                Icon {
                    anchors.centerIn: parent
                    width: 32; height: 32
                    name: root.unreadable ? "alert-triangle" : "camera"
                    color: Theme.ink
                }
            }
            // What the lesson that comes first makes.
            Loader {
                active: root.notReady
                visible: active
                anchors.horizontalCenter: parent.horizontalCenter
                width: Math.max(0, Math.min(220, parent.width, words.height * 0.42))
                height: width
                sourceComponent: GoalCube {
                    cubeName: "help.goal"
                    lesson: LessonHelp.stepLesson
                }
            }
            Text {
                objectName: "help.heading"
                width: parent.width
                horizontalAlignment: Text.AlignHCenter
                text: root.title
                wrapMode: Text.WordWrap
                font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(26)
                color: Theme.ink
                Accessible.role: Accessible.Heading
                Accessible.name: text
            }
            Text {
                objectName: "help.body"
                width: parent.width
                horizontalAlignment: Text.AlignHCenter
                text: root.body
                wrapMode: Text.WordWrap
                lineHeight: 1.2
                font.family: Theme.fontHeading; font.pixelSize: Theme.px(17)
                color: Theme.ink
            }
        }
    }

    Item {
        id: actions
        anchors.bottom: parent.bottom
        width: parent.width
        height: buttons.height + 2 * Theme.space3

        Rectangle { width: parent.width; height: 2; color: Theme.divider }

        Column {
            id: buttons
            width: Math.min(440, parent.width - 2 * Theme.space4)
            anchors.horizontalCenter: parent.horizontalCenter
            y: Theme.space3
            spacing: Theme.space2

            AppButton {
                objectName: "help.fromHere"
                visible: root.notReady
                width: parent.width; height: Math.max(56, implicitHeight)
                text: qsTrId("learn.help.notReady.fromHere")
                onClicked: LessonHelp.helpFromHere()
            }
            AppButton {
                objectName: "help.getReady"
                visible: root.notReady
                width: parent.width; height: Math.max(52, implicitHeight)
                variant: "secondary"
                text: qsTrId("learn.drill.comeBack.otherWays")
                onClicked: root.otherWays()
            }
            AppButton {
                objectName: "help.scan"
                visible: !root.notReady
                width: parent.width; height: Math.max(56, implicitHeight)
                leadingIcon: root.coloursAlike ? "refresh" : "camera"
                text: root.coloursAlike ? qsTrId("common.tryAgain") : qsTrId("learn.help.need.scan")
                onClicked: LessonHelp.scan()
            }
            AppButton {
                objectName: "help.screen"
                width: parent.width; height: Math.max(52, implicitHeight)
                variant: "secondary"
                text: qsTrId("learn.help.need.screen")
                onClicked: LessonHelp.useScreenCube()
            }
            AppButton {
                objectName: "help.rescan"
                visible: root.notReady
                width: parent.width; height: Math.max(44, implicitHeight)
                variant: "ghost"
                leadingIcon: "camera"
                text: qsTrId("learn.help.scanAgain")
                onClicked: LessonHelp.scan()
            }
        }
    }
}
