// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// Who's learning? (docs/design/screens/learners.md): a picture card for each
// person on a family's device. A stub until package P2 draws the cards: the
// title, the way back to Home and the way on to the path.
Rectangle {
    id: root
    color: Theme.paper
    readonly property bool wide: width >= Theme.wideBreakpoint

    focus: true
    Component.onCompleted: forceActiveFocus()
    Keys.onEscapePressed: AppState.closeLearn()
    Keys.onBackPressed: AppState.closeLearn()
    Accessible.role: Accessible.Pane
    Accessible.name: qsTrId("learn.cards.title")

    Item {
        id: bar
        width: parent.width
        height: Math.max(64, titleText.implicitHeight + 2 * Theme.space3)

        AppButton {
            id: back
            objectName: "learners.back"
            anchors.left: parent.left; anchors.leftMargin: Theme.space3
            anchors.verticalCenter: parent.verticalCenter
            variant: "ghost"; leadingIcon: "chevron-left"
            text: qsTrId("common.back")
            onClicked: AppState.closeLearn()
        }
        Text {
            id: titleText
            objectName: "learners.title"
            anchors.left: back.right; anchors.leftMargin: Theme.space2
            anchors.right: parent.right; anchors.rightMargin: Theme.space3
            anchors.verticalCenter: parent.verticalCenter
            text: qsTrId("learn.cards.title")
            wrapMode: Text.Wrap
            font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: 22
            color: Theme.ink
            Accessible.role: Accessible.Heading
            Accessible.name: text
        }
        Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 2; color: Theme.divider }
    }

    AppButton {
        objectName: "learners.carryOn"
        anchors.top: bar.bottom; anchors.topMargin: Theme.space6
        anchors.horizontalCenter: parent.horizontalCenter
        variant: "primary"
        text: qsTrId("common.carryOn")
        onClicked: AppState.openPath()
    }
}
