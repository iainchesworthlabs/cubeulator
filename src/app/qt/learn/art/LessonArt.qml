// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// A drawing in a lesson, asked for by name. Flat, in the app's colours, with no
// words in it. A stub until package P4 draws them: it takes the room and shows
// nothing.
//
// The names a screen may ask for (docs/design/teaching/README.md, "Pictures"):
//   pieces                           the three kinds of piece
//   daisy, whiteCross
//   cornerAbove                      a corner waiting above its space
//   tGoesLeft, tGoesRight            the upside-down T
//   yellowDot, yellowL, yellowLine, yellowPlus
//   matchingPair                     at the back and right
//   twistedCorner                    home, but twisted
//   lift, slideRight, slideLeft, door, fish, chase, twist
//                                    each pattern, as a strip of turns
//   lessonDone, courseDone           the two celebrations
Item {
    property string drawing: ""

    implicitWidth: 160
    implicitHeight: 160
    // A picture of the cube is never mirrored in a right-to-left language.
    LayoutMirroring.enabled: false
    LayoutMirroring.childrenInherit: true
}
