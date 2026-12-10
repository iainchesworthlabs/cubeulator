// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// A cube on screen that the learner turns by swiping a layer, with buttons and
// keys for anyone who cannot swipe (docs/design/teaching/README.md, "Practise
// this"). It draws what it is given and says what was asked of it; whoever uses
// it keeps the cube.
//
// A stub until package P6 builds it: the interface, and nothing drawn.
Item {
    id: root

    // The side length: 2 or 3.
    property int size: 3
    // The stickers, as Cube3DView.faceletColors takes them: side letter ("U",
    // "D", "L", "R", "F", "B") -> size * size colours, each side as seen from
    // outside it.
    property var faceletColors: null

    // The learner has turned a side: its letter, and the quarter turns
    // clockwise as seen from outside it (1, 2 or 3).
    signal turned(string face, int turns)

    // Plays a turn, so that the learner sees it made.
    function playMove(face, turns) {}

    implicitWidth: 280
    implicitHeight: 280
    // The cube is the same way round in every language.
    LayoutMirroring.enabled: false
    LayoutMirroring.childrenInherit: true
}
