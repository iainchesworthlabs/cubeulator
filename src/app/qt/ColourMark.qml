// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// A shape on a drawn sticker that says which of the six colours it is, for a
// person who cannot tell them apart by hue (docs/design/system.md, "Cube
// colours"): a ring on yellow, a slash on orange, a plus on red, a dot on green,
// a bar on blue, and white left plain.
//
// Shown when the device asks for things not to be told apart by colour alone
// (iOS: Settings > Accessibility > Display & Text Size > Differentiate Without
// Colour; Theme.colourMarks). It fills the sticker it is put in and takes the
// middle of it.
Item {
    id: root

    // The colour's name, as the controllers give it ("Yellow").
    property string colour: ""

    readonly property string shape: {
        switch (root.colour) {
        case "Yellow": return "ring";
        case "Orange": return "slash";
        case "Red": return "plus";
        case "Green": return "dot";
        case "Blue": return "bar";
        }
        return "";
    }
    // At 3:1 or better against its sticker (docs/design/tokens.json, "cube").
    readonly property color ink: root.colour === "Red" || root.colour === "Blue" ? "#FFFFFF" : "#201E1D"
    readonly property real size: Math.min(width, height) * 0.5
    readonly property real stroke: Math.max(1.5, size * 0.24)

    anchors.fill: parent
    visible: Theme.colourMarks && root.shape !== ""
    // The sticker's name already says its colour.
    Accessible.ignored: true

    Rectangle {
        visible: root.shape === "ring" || root.shape === "dot"
        anchors.centerIn: parent
        width: root.size; height: width; radius: width / 2
        color: root.shape === "dot" ? root.ink : "transparent"
        border.width: root.shape === "ring" ? root.stroke : 0
        border.color: root.ink
    }
    Rectangle {
        visible: root.shape === "bar" || root.shape === "plus" || root.shape === "slash"
        anchors.centerIn: parent
        width: root.shape === "slash" ? root.size * 1.3 : root.size
        height: root.stroke
        rotation: root.shape === "slash" ? -45 : 0
        color: root.ink
    }
    Rectangle {
        visible: root.shape === "plus"
        anchors.centerIn: parent
        width: root.stroke
        height: root.size
        color: root.ink
    }
}
