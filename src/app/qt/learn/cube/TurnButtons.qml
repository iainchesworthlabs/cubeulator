// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// Every turn of the on-screen cube as a button, for anyone who cannot swipe it:
// each says the turn the way the lessons say it ("Top left", "Right up") and
// has the arrow that goes with it. TurnableCube.qml puts it under the cube, or
// on a sheet over the screen where there is no room under the cube.
//
// The buttons sit where their layers are: the top first, the left side on the
// left and the right side on the right, then the bottom, the front and the back.
// A button the pointer is over, or the keyboard is on, makes its layer lean the
// way it would go.
//
// A lesson about a few turns shows only those (`moves`), and may mark the one it
// asks for (`asked`).
Grid {
    id: root

    // The TurnableCube that is turned.
    required property Item cube
    // The turns to offer, or all twelve where there are none.
    property var moves: []
    // The one to draw filled in, or "".
    property string asked: ""

    // A button is never narrower than this: "anticlockwise" has to fit beside
    // its arrow. A lesson that has none of those words may ask for less.
    property real leastCell: 172
    readonly property real rowHeight: 48
    readonly property real cellWidth: Math.floor((width - (columns - 1) * columnSpacing) / columns)

    columns: width >= 4 * leastCell + 3 * columnSpacing ? 4 : 2
    columnSpacing: 6
    rowSpacing: 6

    // How many buttons have been made, for those that look along their row.
    property int made: 0

    Repeater {
        id: turns
        onItemAdded: root.made += 1
        onItemRemoved: root.made -= 1
        // A move is its side's letter and its quarter turns (cube::solver::Move).
        model: root.moves.length > 0 ? root.moves
            : root.columns === 4
            ? ["U1", "U3", "L3", "R1",
               "D3", "D1", "L1", "R3",
               "F3", "F1", "B1", "B3"]
            : ["U1", "U3",
               "L3", "R1",
               "L1", "R3",
               "D3", "D1",
               "F3", "F1",
               "B1", "B3"]

        AppButton {
            id: button
            required property string modelData
            required property int index

            objectName: "learn.cube.turn." + modelData
            width: root.cellWidth
            // As tall as the tallest in its row: a label that takes two lines
            // takes its neighbour with it.
            height: {
                let most = Math.max(root.rowHeight, implicitHeight);
                const first = index - index % root.columns;
                for (let i = first; i < first + root.columns && i < root.made; ++i) {
                    const other = turns.itemAt(i);
                    if (other)
                        most = Math.max(most, other.implicitHeight);
                }
                return most;
            }
            block: true
            variant: modelData === root.asked ? "primary" : "secondary"
            // Keeps the room at the end of the button that the arrow is drawn
            // in (Icon has nothing of this name to draw).
            trailingIcon: "turn"
            text: root.cube.labelFor(modelData)
            onClicked: root.cube.chooseTurn(modelData)
            onActiveFocusChanged: root.cube.pointAt(modelData, activeFocus)

            HoverHandler {
                onHoveredChanged: root.cube.pointAt(button.modelData, hovered)
            }
            TurnArrow {
                // The arrow is the way the layer goes, in every language.
                anchors.right: parent.right; anchors.rightMargin: Theme.space4
                anchors.verticalCenter: parent.verticalCenter
                width: 18; height: 18
                kind: root.cube.arrowFor(button.modelData)
                color: button.primary ? Theme.paper : Theme.ink
            }
        }
    }
}
