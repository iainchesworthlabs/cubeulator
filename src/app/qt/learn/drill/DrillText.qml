// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// A line or two of words on Practise this and Coming back, in one of a few
// looks, big enough to read with a cube in the hands.
Text {
    // "title", "strong", "body", "small" or "eyebrow".
    property string look: "body"

    wrapMode: Text.WordWrap
    lineHeight: 1.15
    font.family: Theme.fontHeading
    font.pixelSize: Theme.px(look === "title" ? 26 : look === "strong" ? 21 : look === "small" ? 15
                             : look === "eyebrow" ? 13 : 17)
    font.weight: look === "title" || look === "strong" ? Font.ExtraBold
                 : look === "eyebrow" ? Font.Bold : Font.Normal
    font.capitalization: look === "eyebrow" ? Font.AllUppercase : Font.MixedCase
    font.letterSpacing: look === "eyebrow" ? 1.2 : 0
    color: look === "eyebrow" ? Theme.accentOnPage : look === "small" ? Theme.inkMuted(0.75) : Theme.ink
    Accessible.role: look === "title" ? Accessible.Heading : Accessible.StaticText
    Accessible.name: text
}
