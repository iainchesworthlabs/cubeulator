// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import QtQuick.Controls
import Cubeulator

// Making a card on Who wants to learn?: one of twelve pictures, and a name if the
// person wants one. The pictures are a set of choices, each named for a screen
// reader and under its drawing; the chosen one has a heavy edge and a tick, so
// that it is not told apart by colour.
Column {
    id: root

    // The picture chosen, 0 to 11.
    property int picture: 0
    property alias name: field.text
    property bool wide: false

    signal accepted()
    signal cancelled()

    spacing: Theme.space6

    Grid {
        id: pictures
        anchors.horizontalCenter: parent.horizontalCenter
        columns: root.wide ? 6 : 3
        spacing: Theme.space2
        readonly property real cell: Math.min(112, Math.floor((root.width - spacing * (columns - 1)) / columns))

        Repeater {
            model: 12
            delegate: Item {
                id: choice
                required property int index
                readonly property bool chosen: root.picture === choice.index

                signal clicked()
                onClicked: root.picture = choice.index

                objectName: "learners.picture" + choice.index
                width: pictures.cell
                height: Math.max(pictures.cell, words.implicitHeight + Theme.space2 * 2)

                activeFocusOnTab: true
                Accessible.role: Accessible.RadioButton
                Accessible.name: LearnerWords.picture(choice.index)
                Accessible.focusable: true
                Accessible.checkable: true
                Accessible.checked: choice.chosen
                Accessible.onPressAction: choice.clicked()
                Keys.onPressed: (event) => {
                    if (event.key === Qt.Key_Space || event.key === Qt.Key_Return
                            || event.key === Qt.Key_Enter) {
                        event.accepted = true;
                        choice.clicked();
                    }
                }

                Rectangle {
                    anchors.fill: parent
                    color: choice.chosen ? Theme.accent100 : Theme.surface
                    border.width: choice.chosen ? 3 : 1
                    border.color: choice.chosen ? Theme.ink : Theme.divider
                }
                Column {
                    id: words
                    anchors.centerIn: parent
                    width: parent.width - Theme.space2
                    spacing: Theme.space1
                    LearnerPicture {
                        anchors.horizontalCenter: parent.horizontalCenter
                        width: pictures.cell * 0.55; height: width
                        picture: choice.index
                        // The choice says which it is.
                        Accessible.ignored: true
                    }
                    Text {
                        width: parent.width
                        text: LearnerWords.picture(choice.index)
                        horizontalAlignment: Text.AlignHCenter
                        wrapMode: Text.Wrap
                        font.family: Theme.fontHeading; font.pixelSize: Theme.px(13)
                        font.weight: choice.chosen ? Font.ExtraBold : Font.Normal
                        color: Theme.ink
                        Accessible.ignored: true
                    }
                }
                Icon {
                    visible: choice.chosen
                    anchors.top: parent.top; anchors.right: parent.right
                    anchors.margins: Theme.space1
                    name: "check"
                    width: 18; height: 18
                    color: Theme.ink
                }
                FocusRing {}
                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: choice.clicked()
                }
            }
        }
    }

    Column {
        anchors.horizontalCenter: parent.horizontalCenter
        width: Math.min(root.width, 360)
        spacing: Theme.space2

        Text {
            id: nameLabel
            width: parent.width
            text: qsTrId("learn.cards.name")
            wrapMode: Text.Wrap
            font.family: Theme.fontHeading; font.pixelSize: Theme.px(14)
            color: Theme.ink
            // The box says it.
            Accessible.ignored: true
        }
        Rectangle {
            width: parent.width
            height: Math.max(48, field.implicitHeight + 2 * Theme.space2)
            color: Theme.surface
            border.width: field.activeFocus ? 2 : 1
            border.color: field.activeFocus ? Theme.ink : Theme.divider

            TextField {
                id: field
                objectName: "learners.name"
                anchors.fill: parent
                anchors.margins: Theme.space2
                padding: Theme.space1
                maximumLength: 20
                Accessible.name: nameLabel.text
                color: Theme.ink
                selectionColor: Theme.accentFill
                selectedTextColor: Theme.accentInk
                font.family: Theme.fontHeading; font.pixelSize: Theme.px(16)
                background: null
                onAccepted: root.accepted()
            }
        }
    }

    Flow {
        anchors.horizontalCenter: parent.horizontalCenter
        width: Math.min(root.width, implicitRow)
        readonly property real implicitRow: done.implicitWidth + cancel.implicitWidth + spacing
        spacing: Theme.space3

        AppButton {
            id: done
            objectName: "learners.done"
            variant: "primary"
            maxWidth: root.width
            text: qsTrId("common.done")
            onClicked: root.accepted()
        }
        AppButton {
            id: cancel
            objectName: "learners.cancel"
            variant: "secondary"
            maxWidth: root.width
            text: qsTrId("common.cancel")
            onClicked: root.cancelled()
        }
    }
}
