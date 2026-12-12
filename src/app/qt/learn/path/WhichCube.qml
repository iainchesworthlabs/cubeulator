// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// Which cube a lesson is done on, said across the top of it: the one on the
// screen, or the one in the learner's hands. A beginner who picks up the wrong
// one is stuck before the first step, so it is a band of colour with a picture,
// a different one for each, and not a line among the others.
Rectangle {
    id: root

    // The cube on the screen, and not the learner's own.
    property bool screenCube: false
    property string title: ""
    property string line: ""
    // In a short window only the title is shown.
    property bool compact: false

    // The picture jumps once, as the lesson comes up. Not with less motion.
    function arrive() {
        if (!Theme.reducedMotion)
            jump.restart();
    }

    color: screenCube ? Theme.detected : Theme.accentFill
    implicitHeight: Math.max(compact ? 52 : 64, words.implicitHeight + 2 * Theme.space2)

    Accessible.role: Accessible.StaticText
    Accessible.name: title + ". " + line

    // What is drawn and written on the band: the ink that goes with its fill, in
    // both themes (the picture is painted, so it is painted again when it changes).
    readonly property color ink: Theme.accentInk

    onScreenCubeChanged: picture.requestPaint()
    onInkChanged: picture.requestPaint()
    Component.onCompleted: arrive()

    // A cube on a screen, or a cube held in a hand.
    Canvas {
        id: picture
        anchors.left: parent.left; anchors.leftMargin: Theme.space4
        anchors.verticalCenter: parent.verticalCenter
        width: 44; height: 44
        Accessible.ignored: true
        onPaint: {
            const ctx = getContext("2d");
            ctx.reset();
            ctx.clearRect(0, 0, width, height);
            ctx.scale(width / 44, height / 44);
            ctx.strokeStyle = Theme.accentInk;
            ctx.lineWidth = 2.5;
            ctx.lineJoin = "round";
            ctx.lineCap = "round";
            function path(points, closed) {
                ctx.beginPath();
                ctx.moveTo(points[0][0], points[0][1]);
                for (let i = 1; i < points.length; ++i)
                    ctx.lineTo(points[i][0], points[i][1]);
                if (closed)
                    ctx.closePath();
                ctx.stroke();
            }
            // A cube seen from a corner, `r` from its middle to a corner.
            function cube(x, y, r) {
                const w = r * 0.87;
                path([[x, y - r], [x + w, y - r / 2], [x + w, y + r / 2], [x, y + r],
                      [x - w, y + r / 2], [x - w, y - r / 2]], true);
                path([[x - w, y - r / 2], [x, y], [x + w, y - r / 2]], false);
                path([[x, y], [x, y + r]], false);
            }
            if (root.screenCube) {
                path([[3, 5], [41, 5], [41, 33], [3, 33]], true);
                path([[22, 33], [22, 40]], false);
                path([[13, 40], [31, 40]], false);
                cube(22, 19, 9.5);
            } else {
                cube(22, 15, 12);
                // The hand under it: the heel, the palm and the thumb.
                path([[3, 29], [10, 29], [17, 33], [27, 33], [27, 36], [18, 36]], false);
                path([[3, 41], [12, 41], [28, 42], [41, 31], [37, 28], [28, 34]], false);
            }
        }

        SequentialAnimation {
            id: jump
            loops: 2
            NumberAnimation { target: picture; property: "scale"; to: 1.3; duration: 220; easing.type: Easing.OutCubic }
            NumberAnimation { target: picture; property: "scale"; to: 1.0; duration: 260; easing.type: Easing.InCubic }
        }
    }

    Column {
        id: words
        anchors.left: picture.right; anchors.leftMargin: Theme.space3
        anchors.right: parent.right; anchors.rightMargin: Theme.space3
        anchors.verticalCenter: parent.verticalCenter
        spacing: 2
        Text {
            objectName: "lesson.whichCube.title"
            width: parent.width
            text: root.title
            wrapMode: Text.WordWrap
            font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(19)
            color: Theme.accentInk
            Accessible.ignored: true
        }
        Text {
            visible: !root.compact
            width: parent.width
            text: root.line
            wrapMode: Text.WordWrap
            font.family: Theme.fontHeading; font.weight: Font.Bold; font.pixelSize: Theme.px(14)
            color: Theme.accentInk
            Accessible.ignored: true
        }
    }
}
