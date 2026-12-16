// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator
import "art_scenes.js" as Scenes

// A drawing in a lesson, asked for by name. Flat, in the app's colours, with no
// words in it. It draws itself as large as it will go in the room it is given;
// the cube is held as the lessons hold it, yellow up and green to the front.
//
// The names a screen may ask for (docs/design/teaching/README.md, "Pictures"):
//   pieces                           the three kinds of piece, in a row
//   pieceCentre, pieceEdge, pieceCorner
//                                    one of them, on its own (the corner on a
//                                    2x2 in its course)
//   daisy, whiteCross
//   whiteOnRight, whiteOnLeft, whiteAtTop, whiteAtBottom, whiteUnder
//                                    the five places a white edge's white can
//                                    be on the way to being a petal, each with
//                                    the arrow for what to turn
//   lineUp, turnTwice                a petal above its colour, and the two
//                                    turns that take it down
//   crossUnder, crossWrong           the white cross from underneath, its side
//                                    colours matching and not
//   cornerAbove                      a corner waiting above its space
//   tGoesLeft, tGoesRight            the upside-down T
//   yellowDot, yellowL, yellowLine, yellowPlus
//   matchingPair                     at the back and right
//   twistedCorner                    home, but twisted
//   lift, slideRight, slideLeft, door, fish, chase, twist
//                                    each pattern, as a strip of turns
//   lessonDone, courseDone           the two celebrations
//
// The pieces and the strips are wider than they are tall, which their implicit
// size says. A drawing says nothing to a screen reader: the words beside it do.
Item {
    id: root

    property string drawing: ""
    // 2 in a lesson of the 2x2 course: the corner above its space, the twisted
    // corner, the strips and the crowned cube are then drawn on a 2x2.
    property int cubeSize: 3

    // What is drawn, for the tests to hold against the solver's cube.
    readonly property var scene: Scenes.scene(drawing, cubeSize)
    readonly property bool wide: scene.kind === "row" || scene.kind === "strip"

    implicitWidth: wide ? 320 : 160
    implicitHeight: 160
    // The drawing is never mirrored in a right-to-left language (the item below), but
    // the place it takes is: this item follows the screen's direction, so that what
    // is anchored to its sides goes on the side the screen reads towards. An item that
    // switched mirroring off for itself would be anchored at its left in Hebrew too,
    // and the words set beside it would be given a width of less than nothing.
    LayoutMirroring.childrenInherit: true
    Accessible.ignored: true

    Item {
        anchors.fill: parent
        LayoutMirroring.enabled: false
        LayoutMirroring.childrenInherit: true

        Loader {
            anchors.fill: parent
            sourceComponent: {
                switch (root.scene.kind) {
                case "cube":
                case "net":
                    return single;
                case "row":
                    return row;
                case "strip":
                    return strip;
                case "celebration":
                    return celebration;
                }
                return null;
            }
        }
    }

    Component {
        id: single
        ArtCube { scene: root.scene }
    }
    Component {
        id: row
        Item {
            id: parts
            readonly property var list: root.scene.parts || []
            // Each part is about two thirds as wide as it is tall: no wider apart
            // than that needs.
            readonly property real each: list.length > 0 ? Math.min(width / list.length, height * 0.8) : 0
            Repeater {
                model: parts.list.length
                delegate: ArtCube {
                    required property int index
                    x: (parts.width - parts.list.length * parts.each) / 2 + index * parts.each + parts.each * 0.07
                    width: parts.each * 0.86
                    height: parts.height
                    scene: parts.list[index]
                }
            }
        }
    }
    Component {
        id: strip
        ArtStrip { turns: root.scene.turns || [] }
    }
    Component {
        id: celebration
        ArtCelebration {
            course: root.scene.course === true
            cubeSize: root.scene.size || 3
        }
    }
}
