// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// Something to notice before carrying on: a turn that was not the one asked for,
// a cube to turn round. Tinted, with a bar at the side, so that colour is not the
// only thing that says so. Gone when there is nothing to say.
Rectangle {
    id: root

    property alias text: words.text

    visible: words.text !== ""
    height: words.implicitHeight + 2 * Theme.space3
    color: Theme.accent100

    Rectangle {
        width: 5
        height: parent.height
        color: Theme.accent
    }
    Text {
        id: words
        x: Theme.space4
        y: Theme.space3
        width: parent.width - Theme.space4 - Theme.space3
        wrapMode: Text.WordWrap
        font.family: Theme.fontHeading; font.weight: Font.Bold; font.pixelSize: Theme.px(16)
        color: Theme.ink
    }
}
