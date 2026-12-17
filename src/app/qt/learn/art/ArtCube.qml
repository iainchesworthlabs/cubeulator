// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator
import "art_cube.js" as Cube

// One drawing of the cube: a scene from art_scenes.js, either the cube seen from
// a side ("cube") or its top with the sides folded out ("net").
Canvas {
    id: root

    property var scene: null

    // The stickers are the colours of a real cube in both themes. The rest is
    // the drawing's: the plastic (docs/design/system.md, cubeBody and cubeEdge),
    // the grey of a sticker that does not matter here, and the pink of one that
    // is about to move, which no sticker of a cube is.
    readonly property var colours: ({
        "Yellow": Theme.faceD,
        "White": Theme.faceU,
        "Green": Theme.faceF,
        "Blue": Theme.faceB,
        "Orange": Theme.faceL,
        "Red": Theme.faceR,
        "body": Theme.effectiveDark ? "#0E0D0D" : "#201E1D",
        "edge": Theme.effectiveDark ? "#8C8988" : "#201E1D",
        "grey": Theme.effectiveDark ? "#5A5655" : "#8F8B8A",
        "moving": "#FFD3CB",
        "space": Theme.effectiveDark ? "#0E0D0D" : "#201E1D",
        "arrow": Theme.accent,
        "halo": "#FFFFFF",
        // A shape on each sticker, for a person who cannot tell the colours apart (ColourMark).
        "marks": Theme.colourMarks
    })

    onSceneChanged: requestPaint()
    onColoursChanged: requestPaint()
    onWidthChanged: requestPaint()
    onHeightChanged: requestPaint()

    onPaint: {
        const ctx = getContext("2d");
        ctx.reset();
        ctx.clearRect(0, 0, width, height);
        if (width <= 0 || height <= 0 || !root.scene)
            return;
        if (root.scene.kind === "net")
            Cube.paintNet(ctx, width, height, root.scene, root.colours);
        else if (root.scene.kind === "cube")
            Cube.paintCube(ctx, width, height, root.scene, root.colours);
    }
}
