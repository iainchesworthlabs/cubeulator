// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// A lesson's words and drawings, one under another in the order they are used:
// what will be made and why, the move to remember, the steps, and what to do
// when stuck (docs/design/screens/lesson.md). As tall as it needs to be: the
// lesson screen scrolls it.
Column {
    id: root

    // A Learn.Lesson.
    property int lesson: Learn.lesson
    property bool ticked: false
    // The first lesson's two turns, once each has been made on the cube.
    property bool turnedTop: false
    property bool turnedRight: false

    spacing: Theme.space6

    function digits(n) { return Qt.locale(Qt.uiLanguage).toString(n); }

    // A small heading above a part.
    component Eyebrow: Text {
        wrapMode: Text.WordWrap
        font.capitalization: Font.AllUppercase
        font.family: Theme.fontHeading; font.weight: Font.Bold; font.pixelSize: 13; font.letterSpacing: 1.3
        color: Theme.accent
        Accessible.role: Accessible.Heading
        Accessible.name: text
    }
    // Running words, big enough to read with a cube in the hands.
    component Body: Text {
        wrapMode: Text.WordWrap
        lineHeight: 1.25
        font.family: Theme.fontHeading; font.pixelSize: 17
        color: Theme.ink
    }
    component Strong: Text {
        wrapMode: Text.WordWrap
        font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: 18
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
            font.pixelSize: 16
        }
    }

    Strong {
        objectName: "lesson.make"
        visible: text !== ""
        width: parent.width
        text: LessonText.make(root.lesson)
        font.pixelSize: 21
        lineHeight: 1.15
    }

    Column {
        visible: LessonText.why(root.lesson) !== ""
        width: parent.width
        spacing: Theme.space1
        Eyebrow { width: parent.width; text: qsTrId("learn.lesson.why") }
        Body { width: parent.width; text: LessonText.why(root.lesson) }
    }

    Column {
        visible: drawings.count > 0
        width: parent.width
        spacing: Theme.space4
        Repeater {
            id: drawings
            model: LessonText.drawings(root.lesson)
            LessonArt {
                required property string modelData
                objectName: "lesson.art." + modelData
                drawing: modelData
                cubeSize: Learn.cubeSize
                anchors.horizontalCenter: parent ? parent.horizontalCenter : undefined
                // The three pieces are side by side, twice as wide as tall.
                width: Math.min(parent ? parent.width : 0, wide ? 360 : 180)
                height: wide ? width / 2 : width
            }
        }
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
                    Body { width: parent.width; text: LessonText.patternMoves(card.modelData) }
                    // The memory trick, which is the part to take away.
                    Row {
                        width: parent.width
                        spacing: Theme.space3
                        Rectangle { width: 4; height: trick.height; color: Theme.accent }
                        Strong {
                            id: trick
                            width: parent.width - 4 - Theme.space3
                            text: LessonText.patternTrick(card.modelData)
                            font.pixelSize: 17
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

    // Have a go: the numbered steps.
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
            Item {
                id: step
                required property string modelData
                required property int index
                width: parent ? parent.width : 0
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
                        font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: 15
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
        }
    }

    // The yellow cross is done by the shape on top: each, and what to do.
    Column {
        visible: shapes.count > 0
        width: parent.width
        spacing: Theme.space3
        Eyebrow { width: parent.width; text: qsTrId("learn.lesson.haveAGo") }
        Body { width: parent.width; text: LessonText.shapesIntro(root.lesson) }
        Repeater {
            id: shapes
            model: LessonText.shapes(root.lesson)
            Item {
                id: shape
                required property var modelData
                width: parent ? parent.width : 0
                height: Math.max(shapeArt.height, shapeWords.implicitHeight)
                LessonArt {
                    id: shapeArt
                    objectName: "lesson.art." + drawing
                    anchors.left: parent.left
                    drawing: shape.modelData.drawing
                    width: 96; height: 96
                }
                Column {
                    id: shapeWords
                    anchors.left: shapeArt.right; anchors.leftMargin: Theme.space3
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    spacing: 2
                    Strong { width: parent.width; text: shape.modelData.name; font.pixelSize: 17 }
                    Body { width: parent.width; text: shape.modelData.todo }
                }
            }
        }
        Body { width: parent.width; text: LessonText.shapesOutro(root.lesson) }
    }

    // The first lesson's two turns, ticked as they are made on the cube.
    Column {
        objectName: "lesson.turns"
        visible: root.lesson === Learn.Meet3
        width: parent.width
        spacing: Theme.space2
        Repeater {
            model: [
                { name: "lesson.turnTop", words: qsTrId("learn.say.topLeft"), made: root.turnedTop },
                { name: "lesson.turnRight", words: qsTrId("learn.say.rightUp"), made: root.turnedRight }
            ]
            Item {
                id: turn
                required property var modelData
                objectName: modelData.name
                readonly property bool made: modelData.made || root.ticked
                width: parent ? parent.width : 0
                height: Math.max(34, turnWords.implicitHeight)
                Accessible.role: Accessible.StaticText
                Accessible.name: modelData.words + ", "
                    + (made ? qsTrId("learn.path.done") : qsTrId("learn.path.toDo"))
                Rectangle {
                    id: box
                    anchors.left: parent.left
                    anchors.verticalCenter: parent.verticalCenter
                    width: 30; height: 30
                    color: "transparent"
                    border.width: turn.made ? 3 : 2
                    border.color: turn.made ? Theme.detected : Theme.outline
                    Icon {
                        visible: turn.made
                        anchors.centerIn: parent
                        width: 20; height: 20
                        name: "check"
                        strokeWidth: 3.5
                        color: Theme.detected
                    }
                }
                Strong {
                    id: turnWords
                    anchors.left: box.right; anchors.leftMargin: Theme.space3
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    text: turn.modelData.words
                    Accessible.ignored: true
                }
            }
        }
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
