// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// The camera in Help: its picture, with a dot on each sticker it has found.
// While it is reading the cube the dots go green as a side counts; while it is
// following turns (`following`), the frame and the dots say whether it sees the
// cube as it should be, and it flashes when it sees a turn made.
Rectangle {
    id: root
    color: "#141312"

    property bool following: false

    readonly property int size: DirectScan.size
    readonly property var points: DirectScan.stickerPoints
    readonly property bool cubeInView: points.length === size * size

    readonly property color good: "#3FE05A"
    readonly property color seen: "#FFD21F"
    readonly property color sightColor: {
        switch (LessonHeld.sight) {
        case "matched": return good;
        case "unsure": return "#FFB347";
        case "wrong":
        case "unknown": return Theme.accent;
        }
        return "transparent";
    }

    function flash() {
        if (!Theme.reducedMotion)
            flashing.restart();
    }

    LessonCameraView {
        id: view
        objectName: "help.camera"
        anchors.fill: parent

        // A point of the frame on screen, flipped when the picture is.
        function at(point) {
            const x = frameLeft + point.x * frameScale;
            return Qt.point(mirrored ? width - x : x, frameTop + point.y * frameScale);
        }

        // One dot per sticker of the side in view.
        Repeater {
            model: root.cubeInView ? root.size * root.size : 0
            delegate: Rectangle {
                required property int index
                readonly property point where: view.at(root.points[index] ?? Qt.point(0, 0))
                width: 12; height: 12; radius: 6
                x: where.x - width / 2
                y: where.y - height / 2
                color: (root.following ? LessonHeld.sight === "matched" : DirectScan.reading)
                    ? root.good : root.seen
                border.color: "#141312"; border.width: 2
            }
        }
        // A corner of the cube, which settles a scan that fits two ways: a dot
        // on each sticker of each side of it, one colour to a side.
        Repeater {
            model: root.cubeInView || root.following ? [] : DirectScan.cornerPoints
            delegate: Item {
                id: side
                required property int index
                required property var modelData
                Repeater {
                    model: side.modelData.length
                    delegate: Rectangle {
                        required property int index
                        readonly property point where: view.at(side.modelData[index])
                        width: 10; height: 10; radius: 5
                        x: where.x - width / 2
                        y: where.y - height / 2
                        color: ["#4CC9F0", "#C39BFF", "#FF8FD0"][side.index % 3]
                        border.color: "#141312"; border.width: 2
                    }
                }
            }
        }
    }

    // The camera saw the turn made.
    Rectangle {
        id: seenFlash
        anchors.fill: parent
        color: root.good
        opacity: 0
        SequentialAnimation {
            id: flashing
            NumberAnimation { target: seenFlash; property: "opacity"; to: 0.55; duration: 90 }
            NumberAnimation { target: seenFlash; property: "opacity"; to: 0; duration: 420 }
        }
    }
    Rectangle {
        anchors.fill: parent
        visible: root.following
        color: "transparent"
        border.width: 3
        border.color: root.sightColor
    }
}
