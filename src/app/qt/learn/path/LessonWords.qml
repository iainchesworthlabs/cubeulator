// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// A lesson's words and drawings, one under another in the order they are used:
// what will be made, in a picture, and why; the move to remember; the steps;
// the cases to look for; and what to do when stuck
// (docs/design/screens/lesson.md). As tall as it needs to be: the lesson screen
// scrolls it. LessonText.speech says the same things in the same order.
Column {
    id: root

    // A Learn.Lesson.
    property int lesson: Learn.lesson
    property bool ticked: false

    spacing: Theme.space6

    function digits(n) { return Qt.locale(Qt.uiLanguage).toString(n); }

    // A small heading above a part.
    component Eyebrow: Text {
        wrapMode: Text.WordWrap
        font.capitalization: Font.AllUppercase
        font.family: Theme.fontHeading; font.weight: Font.Bold; font.pixelSize: Theme.px(13); font.letterSpacing: 1.3
        color: Theme.accentOnPage
        Accessible.role: Accessible.Heading
        Accessible.name: text
    }
    // Running words, big enough to read with a cube in the hands.
    component Body: Text {
        wrapMode: Text.WordWrap
        lineHeight: 1.25
        font.family: Theme.fontHeading; font.pixelSize: Theme.px(18)
        color: Theme.ink
    }
    component Strong: Text {
        wrapMode: Text.WordWrap
        font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(19)
        color: Theme.ink
    }

    // Read aloud, where the device has a voice: it takes no room where not.
    SpeakButton {
        objectName: "lesson.speak"
        words: LessonText.speech(root.lesson)
    }

    Row {
        objectName: "lesson.ticked"
        visible: root.ticked
        width: parent.width
        spacing: Theme.space2
        Icon { width: 22; height: 22; name: "check"; strokeWidth: 3.5; color: Theme.detected }
        Strong {
            width: parent.width - 22 - Theme.space2
            text: qsTrId("learn.lesson.ticked")
            font.pixelSize: Theme.px(16)
        }
    }

    Strong {
        objectName: "lesson.make"
        visible: text !== ""
        width: parent.width
        text: LessonText.make(root.lesson)
        font.pixelSize: Theme.px(23)
        lineHeight: 1.15
    }

    // The kinds of piece, each beside a picture of one.
    Column {
        objectName: "lesson.pieces"
        visible: kinds.count > 0
        width: parent.width
        spacing: Theme.space3
        Repeater {
            id: kinds
            model: LessonText.pieces(root.lesson)
            Item {
                id: kind
                required property var modelData
                width: parent ? parent.width : 0
                height: Math.max(kindArt.height, kindWords.implicitHeight)
                LessonArt {
                    id: kindArt
                    objectName: "lesson.art." + drawing
                    anchors.left: parent.left
                    drawing: kind.modelData.drawing
                    cubeSize: Learn.cubeSize
                    width: 112; height: 128
                }
                Column {
                    id: kindWords
                    anchors.left: kindArt.right; anchors.leftMargin: Theme.space4
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    spacing: Theme.space1
                    Strong { width: parent.width; text: kind.modelData.name; font.pixelSize: Theme.px(22) }
                    Body { width: parent.width; text: kind.modelData.line }
                }
            }
        }
        Body {
            visible: text !== ""
            width: parent.width
            topPadding: Theme.space2
            text: LessonText.piecesAfter(root.lesson)
        }
    }

    // What there is now, and what to make of it, side by side.
    Column {
        objectName: "lesson.beforeAndAfter"
        visible: pair.count > 0
        width: parent.width
        spacing: Theme.space3
        Row {
            id: sides
            width: parent.width
            readonly property real arrowRoom: 28
            readonly property real each: Math.floor((width - arrowRoom) / 2)
            Repeater {
                id: pair
                model: LessonText.beforeAndAfter(root.lesson)
                Row {
                    id: side
                    required property var modelData
                    required property int index
                    // From the one to the other: the way the words are read.
                    Item {
                        visible: side.index > 0
                        width: sides.arrowRoom
                        height: Math.min(180, sides.each)
                        Icon {
                            anchors.centerIn: parent
                            width: 24; height: 24
                            name: "chevron-right"
                            strokeWidth: 3.5
                            color: Theme.accentOnPage
                        }
                    }
                    Column {
                        width: sides.each
                        spacing: Theme.space2
                        LessonArt {
                            objectName: "lesson.art." + drawing
                            drawing: side.modelData.drawing
                            anchors.horizontalCenter: parent.horizontalCenter
                            width: Math.min(180, parent.width); height: width
                        }
                        Strong {
                            width: parent.width
                            horizontalAlignment: Text.AlignHCenter
                            text: side.modelData.words
                            font.pixelSize: Theme.px(16)
                        }
                    }
                }
            }
        }
        Body {
            visible: text !== ""
            width: parent.width
            text: LessonText.beforeAndAfterNote(root.lesson)
        }
        // The one that looks right and is not.
        Item {
            id: wrong
            readonly property var of: LessonText.notThis(root.lesson)
            visible: of !== null
            width: parent.width
            height: visible ? Math.max(wrongArt.height, wrongWords.implicitHeight) : 0
            LessonArt {
                id: wrongArt
                objectName: wrong.of ? "lesson.art." + drawing : ""
                anchors.left: parent.left
                drawing: wrong.of ? wrong.of.drawing : ""
                width: 112; height: 112
            }
            Icon {
                id: wrongMark
                anchors.left: wrongArt.right; anchors.leftMargin: Theme.space3
                anchors.verticalCenter: parent.verticalCenter
                width: 28; height: 28
                name: "cross"
                strokeWidth: 3.5
                color: Theme.accentOnPage
            }
            Body {
                id: wrongWords
                anchors.left: wrongMark.right; anchors.leftMargin: Theme.space3
                anchors.right: parent.right
                anchors.verticalCenter: parent.verticalCenter
                text: wrong.of ? wrong.of.words : ""
            }
        }
    }

    Column {
        visible: drawings.count > 0
        width: parent.width
        spacing: Theme.space4
        Repeater {
            id: drawings
            model: LessonText.drawings(root.lesson)
            Column {
                id: drawn
                required property string modelData
                width: parent ? parent.width : 0
                spacing: Theme.space2
                LessonArt {
                    objectName: "lesson.art." + drawn.modelData
                    drawing: drawn.modelData
                    cubeSize: Learn.cubeSize
                    anchors.horizontalCenter: parent.horizontalCenter
                    width: Math.min(parent.width, 180)
                    height: width
                }
                Body {
                    visible: text !== ""
                    width: parent.width
                    horizontalAlignment: Text.AlignHCenter
                    text: LessonText.drawingWords(drawn.modelData)
                }
            }
        }
    }

    Column {
        visible: LessonText.why(root.lesson) !== ""
        width: parent.width
        spacing: Theme.space1
        Eyebrow { width: parent.width; text: qsTrId("learn.lesson.why") }
        Body { width: parent.width; text: LessonText.why(root.lesson) }
    }

    // The move to remember: its name, when to use it where that is drawn, the
    // turns as pictures and in words, and the trick.
    Column {
        visible: moves.count > 0
        width: parent.width
        spacing: Theme.space2
        Eyebrow { width: parent.width; text: qsTrId("learn.lesson.move") }
        Repeater {
            id: moves
            model: LessonText.patterns(root.lesson)
            Rectangle {
                id: card
                required property string modelData
                objectName: "lesson.pattern." + modelData
                width: parent ? parent.width : 0
                height: cardWords.implicitHeight + 2 * Theme.space4
                color: "transparent"
                border.width: 2
                border.color: Theme.divider
                Column {
                    id: cardWords
                    x: Theme.space4; y: Theme.space4
                    width: parent.width - 2 * Theme.space4
                    spacing: Theme.space3
                    Strong { width: parent.width; text: LessonText.patternName(card.modelData) }
                    LessonArt {
                        objectName: visible ? "lesson.art." + drawing : ""
                        visible: drawing !== ""
                        drawing: LessonText.patternDrawing(card.modelData)
                        anchors.horizontalCenter: parent.horizontalCenter
                        width: Math.min(parent.width, 180); height: width
                    }
                    // One small cube a turn, as many across as can each be seen:
                    // the drawing arranges them in the room it is given.
                    LessonArt {
                        id: strip
                        objectName: "lesson.art." + card.modelData
                        drawing: card.modelData
                        cubeSize: Learn.cubeSize
                        readonly property int turns: scene.turns ? scene.turns.length : 4
                        readonly property int across: Math.max(1, Math.min(turns, 4, Math.floor(width / 68)))
                        width: parent.width
                        height: Math.ceil(turns / across) * Math.min(96, width / across)
                    }
                    // The turns, one to a line and numbered, to be followed with
                    // a finger; side by side in twos where there is room.
                    Grid {
                        id: turnList
                        objectName: "lesson.turns." + card.modelData
                        width: parent.width
                        columns: width >= 400 ? 2 : 1
                        columnSpacing: Theme.space3
                        rowSpacing: Theme.space1
                        Repeater {
                            model: LessonText.patternTurns(card.modelData)
                            Body {
                                required property string modelData
                                required property int index
                                width: Math.floor((turnList.width - (turnList.columns - 1) * turnList.columnSpacing)
                                                  / turnList.columns)
                                text: root.digits(index + 1) + ". " + modelData
                                font.pixelSize: Theme.px(17)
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
                            text: LessonText.patternTrick(card.modelData)
                            font.pixelSize: Theme.px(17)
                        }
                    }
                }
            }
        }
    }

    // Something to know before starting.
    Rectangle {
        objectName: "lesson.warning"
        visible: LessonText.warning(root.lesson) !== ""
        width: parent.width
        height: warningWords.implicitHeight + 2 * Theme.space4
        color: Theme.surface
        border.width: 2
        border.color: Theme.outline
        Icon {
            id: warningMark
            anchors.left: parent.left; anchors.leftMargin: Theme.space3
            anchors.top: parent.top; anchors.topMargin: Theme.space4
            width: 22; height: 22
            name: "alert-triangle"
            color: Theme.warning
        }
        Body {
            id: warningWords
            anchors.left: warningMark.right; anchors.leftMargin: Theme.space3
            anchors.right: parent.right; anchors.rightMargin: Theme.space3
            y: Theme.space4
            text: LessonText.warning(root.lesson)
        }
    }

    // Do these steps: the numbered steps, one action each.
    Column {
        visible: steps.count > 0
        width: parent.width
        spacing: Theme.space3
        Eyebrow {
            visible: !LessonText.isMeeting(root.lesson)
            width: parent.width
            text: qsTrId("learn.lesson.haveAGo")
        }
        Repeater {
            id: steps
            model: LessonText.steps(root.lesson)
            Column {
                id: step
                required property string modelData
                required property int index
                width: parent ? parent.width : 0
                spacing: Theme.space2
                Item {
                    width: parent.width
                    height: Math.max(number.height, stepWords.implicitHeight + 4)
                    Rectangle {
                        id: number
                        anchors.left: parent.left
                        width: 30; height: 30
                        color: "transparent"
                        border.width: 2
                        border.color: Theme.outline
                        Text {
                            anchors.centerIn: parent
                            text: root.digits(step.index + 1)
                            font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(15)
                            color: Theme.ink
                            Accessible.ignored: true
                        }
                    }
                    Body {
                        id: stepWords
                        objectName: "lesson.step" + (step.index + 1)
                        anchors.left: number.right; anchors.leftMargin: Theme.space3
                        anchors.right: parent.right
                        y: 3
                        text: step.modelData
                        // "Go back to step 1" needs a reader to hear which is which.
                        Accessible.name: root.digits(step.index + 1) + ". " + step.modelData
                    }
                }
                LessonArt {
                    objectName: visible ? "lesson.art." + drawing : ""
                    visible: drawing !== ""
                    drawing: LessonText.stepDrawing(root.lesson, step.index)
                    x: 30 + Theme.space3
                    width: 150; height: 150
                }
            }
        }
    }

    // The cases to look for, each drawn, with what to do for it: where the
    // white is (the daisy), the shape on top (the yellow cross).
    Column {
        objectName: "lesson.cases"
        visible: shapes.count > 0
        width: parent.width
        spacing: Theme.space3
        Eyebrow { width: parent.width; text: LessonText.shapesTitle(root.lesson) }
        Body { width: parent.width; text: LessonText.shapesIntro(root.lesson) }
        Repeater {
            id: shapes
            model: LessonText.shapes(root.lesson)
            Rectangle {
                id: shape
                required property var modelData
                width: parent ? parent.width : 0
                height: Math.max(shapeArt.height, shapeWords.implicitHeight) + 2 * Theme.space2
                color: "transparent"
                border.width: 2
                border.color: Theme.divider
                LessonArt {
                    id: shapeArt
                    objectName: "lesson.art." + drawing
                    anchors.left: parent.left; anchors.leftMargin: Theme.space2
                    anchors.verticalCenter: parent.verticalCenter
                    drawing: shape.modelData.drawing
                    width: Math.round(Math.max(104, Math.min(144, shape.width * 0.36))); height: width
                }
                Column {
                    id: shapeWords
                    anchors.left: shapeArt.right; anchors.leftMargin: Theme.space3
                    anchors.right: parent.right; anchors.rightMargin: Theme.space3
                    anchors.verticalCenter: parent.verticalCenter
                    spacing: Theme.space2
                    Strong { width: parent.width; text: shape.modelData.name; font.pixelSize: Theme.px(17) }
                    Body { width: parent.width; text: shape.modelData.todo }
                }
            }
        }
        Body { width: parent.width; text: LessonText.shapesOutro(root.lesson) }
    }

    Column {
        objectName: "lesson.stuck"
        visible: LessonText.stuck(root.lesson) !== ""
        width: parent.width
        spacing: Theme.space1
        Strong { width: parent.width; text: LessonText.stuckTitle(root.lesson) }
        Body { width: parent.width; text: LessonText.stuck(root.lesson) }
    }

    Column {
        objectName: "lesson.slip"
        visible: LessonText.slip(root.lesson) !== ""
        width: parent.width
        spacing: Theme.space1
        Eyebrow { width: parent.width; text: qsTrId("learn.lesson.slip") }
        Body { width: parent.width; text: LessonText.slip(root.lesson) }
    }
}
