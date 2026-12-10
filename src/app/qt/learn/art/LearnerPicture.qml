// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator
import "art_animals.js" as Animals

// One of the twelve pictures a learner's card can carry: 0 fox, 1 frog, 2 owl,
// 3 cat, 4 dog, 5 rabbit, 6 lion, 7 penguin, 8 turtle, 9 whale, 10 bee,
// 11 octopus. It draws itself square, as large as it will go, with nothing
// behind it. Its name for a screen reader is the card's to give.
Item {
    id: root

    // Which one, 0 to 11. Anything else draws nothing.
    property int picture: 0

    implicitWidth: 96
    implicitHeight: 96
    LayoutMirroring.enabled: false
    LayoutMirroring.childrenInherit: true
    Accessible.ignored: true

    Canvas {
        id: canvas
        anchors.centerIn: parent
        width: Math.min(root.width, root.height)
        height: width

        // The theme's ink: dark on a light page, light on a dark one.
        readonly property color outline: Theme.ink

        onOutlineChanged: requestPaint()
        onWidthChanged: requestPaint()
        Connections {
            target: root
            function onPictureChanged() { canvas.requestPaint(); }
        }

        onPaint: {
            const ctx = getContext("2d");
            ctx.reset();
            ctx.clearRect(0, 0, width, height);
            if (width > 0)
                Animals.paint(ctx, width, root.picture, String(outline));
        }
    }
}
