// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// The path: the lessons of a course, from meeting the cube to a solved one
// (docs/design/screens/learn.md). A stub until package P3 lists them: the title
// and the way back to Home, over an empty path.
//
// What there is to list is Learn.lessons; AppState.openLesson opens one.
// LearnMenu, in the top bar, is the learners' own (package P2).
Rectangle {
    id: root
    color: Theme.paper
    readonly property bool wide: width >= Theme.wideBreakpoint

    focus: true
    Component.onCompleted: forceActiveFocus()
    Keys.onEscapePressed: AppState.closeLearn()
    Keys.onBackPressed: AppState.closeLearn()
    Accessible.role: Accessible.Pane
    Accessible.name: qsTrId("learn.path.title")

    Item {
        id: bar
        width: parent.width
        height: Math.max(64, titleText.implicitHeight + 2 * Theme.space3)

        AppButton {
            id: back
            objectName: "learn.back"
            anchors.left: parent.left; anchors.leftMargin: Theme.space3
            anchors.verticalCenter: parent.verticalCenter
            variant: "ghost"; leadingIcon: "chevron-left"
            text: qsTrId("common.back")
            onClicked: AppState.closeLearn()
        }
        Text {
            id: titleText
            objectName: "learn.title"
            anchors.left: back.right; anchors.leftMargin: Theme.space2
            anchors.right: menu.left; anchors.rightMargin: Theme.space2
            anchors.verticalCenter: parent.verticalCenter
            text: qsTrId("learn.path.title")
            wrapMode: Text.Wrap
            font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: 22
            color: Theme.ink
            Accessible.role: Accessible.Heading
            Accessible.name: text
        }
        LearnMenu {
            id: menu
            width: implicitWidth
            height: implicitHeight
            anchors.right: parent.right; anchors.rightMargin: Theme.space3
            anchors.verticalCenter: parent.verticalCenter
        }
        Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 2; color: Theme.divider }
    }

    Item {
        objectName: "learn.path"
        anchors.top: bar.bottom; anchors.bottom: parent.bottom
        width: parent.width
    }
}
