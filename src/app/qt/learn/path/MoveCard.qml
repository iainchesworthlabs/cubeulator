// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// One move to remember: its name, what it is for, when to use it where that is
// drawn, its turns as pictures and in words, and the trick. A lesson shows the
// ones it uses (LessonWords) and Cube words shows them all (CubeWords).
Rectangle {
    id: root

    // The move, as LessonText names it ("lift").
    property string move: ""
    // The start of its parts' objectNames: "lesson" or "words".
    property string place: "lesson"

    function digits(n) { return Qt.locale(Qt.uiLanguage).toString(n); }

    objectName: place + ".pattern." + move
    height: cardWords.implicitHeight + 2 * Theme.space4
    color: "transparent"
    border.width: 2
    border.color: Theme.divider

    component Body: Text {
        wrapMode: Text.WordWrap
        lineHeight: 1.25
        font.family: Theme.fontHeading; font.pixelSize: Theme.px(17)
        color: Theme.ink
    }
    component Strong: Text {
        wrapMode: Text.WordWrap
        font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(19)
        color: Theme.ink
    }

    Column {
        id: cardWords
        x: Theme.space4; y: Theme.space4
        width: parent.width - 2 * Theme.space4
        spacing: Theme.space3
        Strong { width: parent.width; text: LessonText.patternName(root.move) }
        Body {
            objectName: root.place + ".use." + root.move
            width: parent.width
            text: LessonText.patternUse(root.move)
        }
        LessonArt {
            objectName: visible ? root.place + ".art." + drawing : ""
            visible: drawing !== ""
            drawing: LessonText.patternDrawing(root.move)
            anchors.horizontalCenter: parent.horizontalCenter
            width: Math.min(parent.width, 180); height: width
        }
        // One small cube a turn, as many across as can each be seen: the
        // drawing arranges them in the room it is given.
        LessonArt {
            objectName: root.place + ".art." + root.move
            drawing: root.move
            cubeSize: Learn.cubeSize
            readonly property int turns: scene.turns ? scene.turns.length : 4
            readonly property int across: Math.max(1, Math.min(turns, 4, Math.floor(width / 68)))
            width: parent.width
            height: Math.ceil(turns / across) * Math.min(96, width / across)
        }
        // The turns, one to a line and numbered, to be followed with a finger;
        // side by side in twos where there is room.
        Grid {
            id: turnList
            objectName: root.place + ".turns." + root.move
            width: parent.width
            columns: width >= 400 ? 2 : 1
            columnSpacing: Theme.space3
            rowSpacing: Theme.space1
            Repeater {
                model: LessonText.patternTurns(root.move)
                Body {
                    required property string modelData
                    required property int index
                    width: Math.floor((turnList.width - (turnList.columns - 1) * turnList.columnSpacing)
                                      / turnList.columns)
                    text: root.digits(index + 1) + ". " + modelData
                }
            }
        }
        // The memory trick, which is the part to take away.
        Row {
            width: parent.width
            spacing: Theme.space3
            Rectangle { width: 4; height: trick.height; color: Theme.accent }
            Strong {
                id: trick
                width: parent.width - 4 - Theme.space3
                text: LessonText.patternTrick(root.move)
                font.pixelSize: Theme.px(17)
            }
        }
    }
}
