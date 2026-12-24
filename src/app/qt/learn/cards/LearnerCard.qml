// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// A card to press on Who wants to learn?: a person's, with their picture, their name
// and the lesson they are up to, or the one for someone new, with a plus.
//
// It is a button to a screen reader and to the keyboard, as AppButton is.
Item {
    id: root

    // The person, as LearnerStore.learners lists them; null for someone new.
    property var learner: null
    property bool large: false

    signal clicked()

    readonly property bool someoneNew: root.learner === null || root.learner === undefined
    readonly property string title: root.someoneNew ? qsTrId("learn.cards.someoneNew")
                                                    : LearnerWords.name(root.learner)
    readonly property string detail: root.someoneNew ? "" : LearnerWords.progress(root.learner)
    readonly property real artSize: root.large ? 112 : 72

    implicitWidth: root.large ? 200 : 150
    implicitHeight: Math.max(root.large ? 224 : 172, content.implicitHeight + Theme.space4 * 2)

    activeFocusOnTab: true
    Accessible.role: Accessible.Button
    Accessible.name: root.someoneNew ? root.title
        : root.learner.finished ? qsTrId("learn.cards.card.finished").arg(root.title)
        : qsTrId("learn.cards.card").arg(root.title).arg(root.detail)
    Accessible.focusable: true
    Accessible.onPressAction: root.clicked()

    Keys.onPressed: (event) => {
        if (event.key === Qt.Key_Space || event.key === Qt.Key_Return || event.key === Qt.Key_Enter) {
            event.accepted = true;
            if (!event.isAutoRepeat)
                root.clicked();
        }
    }

    Rectangle {
        anchors.fill: parent
        color: mouse.containsMouse ? Theme.neutral200 : Theme.surface
        border.width: 1
        border.color: Theme.divider
    }

    Column {
        id: content
        anchors.centerIn: parent
        width: parent.width - Theme.space3 * 2
        spacing: Theme.space2

        Item {
            width: parent.width
            height: root.artSize
            LearnerPicture {
                visible: !root.someoneNew
                anchors.centerIn: parent
                width: root.artSize; height: root.artSize
                picture: root.someoneNew ? 0 : root.learner.picture
                // The card says who it is.
                Accessible.ignored: true
            }
            Text {
                visible: root.someoneNew
                anchors.centerIn: parent
                text: "+"
                font.family: Theme.fontHeading; font.pixelSize: Theme.px(root.artSize * 0.7)
                color: Theme.ink
                Accessible.ignored: true
            }
        }
        Text {
            width: parent.width
            text: root.title
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.Wrap
            font.family: Theme.fontHeading; font.weight: Font.ExtraBold
            font.pixelSize: Theme.px(root.large ? 20 : 16)
            color: Theme.ink
            Accessible.ignored: true
        }
        Text {
            visible: root.detail !== ""
            width: parent.width
            text: root.detail
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.Wrap
            font.family: Theme.fontHeading; font.pixelSize: Theme.px(root.large ? 15 : 13)
            color: Theme.inkMuted(0.7)
            Accessible.ignored: true
        }
    }

    FocusRing {}

    MouseArea {
        id: mouse
        anchors.fill: parent
        hoverEnabled: true
        cursorShape: Qt.PointingHandCursor
        onClicked: root.clicked()
    }
}
