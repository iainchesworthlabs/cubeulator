// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// A pattern as a strip of turns, read left to right and then down, with a small
// chevron from each to the next. As many go across as makes the cubes biggest,
// so the same strip fits a phone and an iPad.
Item {
    id: root

    // The turns, in order: the scenes art_scenes.js makes of a pattern.
    property var turns: []

    readonly property int count: turns ? turns.length : 0
    readonly property int columns: columnsFor(width, height, count)
    readonly property int rows: count > 0 ? Math.ceil(count / columns) : 0
    readonly property real cell: count > 0 ? Math.max(0, Math.min(width / columns, height / rows)) : 0
    readonly property real startX: (width - columns * cell) / 2
    readonly property real startY: (height - rows * cell) / 2

    // The number across that gives the biggest cells, preferring full rows
    // where that costs next to nothing.
    function columnsFor(w, h, n) {
        let best = 1;
        let bestSize = 0;
        for (let c = 1; c <= n; ++c) {
            const size = Math.min(w / c, h / Math.ceil(n / c));
            const full = n % c === 0;
            const bestFull = n % best === 0;
            if (size > bestSize * 1.05 || (size > bestSize * 0.95 && (full || !bestFull))) {
                best = c;
                bestSize = Math.max(size, bestSize);
            }
        }
        return best;
    }

    Repeater {
        model: root.count
        delegate: ArtCube {
            required property int index
            objectName: "art.turn"
            // A gap round each, wider at the sides for the chevron.
            x: root.startX + (index % root.columns) * root.cell + root.cell * 0.09
            y: root.startY + Math.floor(index / root.columns) * root.cell + root.cell * 0.05
            width: root.cell * 0.82
            height: root.cell * 0.9
            scene: root.turns[index]
        }
    }

    Canvas {
        id: chevrons
        anchors.fill: parent
        readonly property color ink: Theme.neutral500
        onInkChanged: requestPaint()
        onWidthChanged: requestPaint()
        onHeightChanged: requestPaint()
        Connections {
            target: root
            function onTurnsChanged() { chevrons.requestPaint(); }
            function onColumnsChanged() { chevrons.requestPaint(); }
        }
        onPaint: {
            const ctx = getContext("2d");
            ctx.reset();
            ctx.clearRect(0, 0, width, height);
            const reach = root.cell * 0.045;
            ctx.strokeStyle = ink;
            ctx.lineWidth = Math.max(1.5, root.cell * 0.03);
            ctx.lineCap = "round";
            ctx.lineJoin = "round";
            // One before every turn but the first, so that a row that carries
            // on from the one above starts with one too.
            for (let i = 1; i < root.count; ++i) {
                const x = root.startX + (i % root.columns) * root.cell + root.cell * 0.03;
                const y = root.startY + (Math.floor(i / root.columns) + 0.5) * root.cell;
                ctx.beginPath();
                ctx.moveTo(x - reach * 0.5, y - reach);
                ctx.lineTo(x + reach * 0.5, y);
                ctx.lineTo(x - reach * 0.5, y + reach);
                ctx.stroke();
            }
        }
    }
}
