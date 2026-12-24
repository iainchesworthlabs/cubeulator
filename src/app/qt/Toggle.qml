// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// A switch: a check box and its label. Tab reaches it, Space and Enter turn
// it, and a screen reader says what it is, whether it is on, and turns it.
// The whole line takes the press, and is 44 points high at least: the box
// alone is too small a thing to hit.
Item {
    id: toggleRoot
    property bool checked: false
    property string label: ""
    signal toggled()
    width: parent ? parent.width : implicitWidth
    implicitWidth: toggleBox.width + Theme.space2 + toggleLabel.implicitWidth
    implicitHeight: Math.max(44, toggleLabel.height)

    activeFocusOnTab: true
    Accessible.role: Accessible.CheckBox
    Accessible.name: toggleRoot.label
    Accessible.focusable: true
    Accessible.checkable: true
    Accessible.checked: toggleRoot.checked
    Accessible.onToggleAction: toggleRoot.toggled()
    Accessible.onPressAction: toggleRoot.toggled()
    Keys.onPressed: (event) => {
        if (event.key === Qt.Key_Space || event.key === Qt.Key_Return || event.key === Qt.Key_Enter) {
            event.accepted = true;
            if (!event.isAutoRepeat)
                toggleRoot.toggled();
        }
    }

    Rectangle {
        id: toggleBox
        width: 20; height: 20
        anchors.left: parent.left; anchors.verticalCenter: parent.verticalCenter
        color: "transparent"
        border.width: 1.5; border.color: Theme.divider
        Icon { anchors.centerIn: parent; visible: toggleRoot.checked; name: "check"; color: Theme.accent; width: 14; height: 14; strokeWidth: 3 }
        // The ring goes round the box, on its edge: the row has no room of
        // its own, and the list it is in clips what is outside it.
        FocusRing { active: toggleRoot.activeFocus }
    }
    Text {
        id: toggleLabel
        text: toggleRoot.label
        anchors.left: toggleBox.right; anchors.leftMargin: Theme.space2
        anchors.verticalCenter: parent.verticalCenter
        width: Math.min(implicitWidth, toggleRoot.width - toggleBox.width - Theme.space2)
        wrapMode: Text.Wrap
        font.family: Theme.fontHeading; font.pixelSize: Theme.px(13); color: Theme.ink
        Accessible.ignored: true
    }
    MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; onClicked: toggleRoot.toggled() }
}
