// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// A dot on a sticker the camera has found, over LessonCameraView: yellow while
// the side is only seen, green while it counts.
//
// Where the device asks for things not to be told apart by colour alone
// (Theme.colourMarks), it is a ring while the side is only seen and a disc while
// it counts, as the scan screen's dots are. The ring has a dark edge on both
// sides, so that it shows on a yellow or a white sticker too.
Rectangle {
    id: root

    // Its middle, in the camera view.
    property point where
    property real size: 12
    // Whether the side counts, or is the one that is wanted.
    property bool good: false

    readonly property bool hollow: Theme.colourMarks && !good

    // Two larger as a ring, which leaves room for a hole that can be seen.
    width: hollow ? size + 2 : size
    height: width
    radius: width / 2
    x: where.x - width / 2
    y: where.y - height / 2
    color: hollow ? "transparent" : good ? "#3FE05A" : "#FFD21F"
    border.color: "#141312"
    border.width: hollow ? 1 : 2

    Rectangle {
        visible: root.hollow
        anchors.fill: parent
        anchors.margins: 1
        radius: width / 2
        color: "transparent"
        border.color: "#FFD21F"
        border.width: 2

        Rectangle {
            anchors.fill: parent
            anchors.margins: 2
            radius: width / 2
            color: "transparent"
            border.color: "#141312"
            border.width: 1
        }
    }
}
