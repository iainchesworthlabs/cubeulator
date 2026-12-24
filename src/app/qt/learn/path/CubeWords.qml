// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// Cube words: what the words in the lessons mean (docs/design/screens/lesson.md,
// "Cube words"). The moves of the lesson on show come first, then the parts of
// the cube, then the other moves of the course.
//
// It opens over the whole window, from the path, from a lesson and from whatever
// panel is up on it, and leaves what is under it as it was: a learner in the
// middle of Help comes back to the same turn. It is put in the window, as the
// learners' menu is, and not in the place this item has.
Item {
    id: root

    // The lesson it is opened from (a Learn.Lesson), or -1 on the path.
    property int lesson: -1
    property bool open: false
    // The window is told which way the screen reads; what is put there directly
    // does not inherit it from the screen.
    readonly property bool mirrored: LayoutMirroring.enabled
    // What had the keyboard when it opened, and gets it back.
    property Item focusBefore: null

    function show() {
        root.focusBefore = root.Window.activeFocusItem;
        root.open = true;
    }
    function close() {
        root.open = false;
        if (root.focusBefore)
            root.focusBefore.forceActiveFocus();
    }

    component Eyebrow: Text {
        width: parent ? parent.width : 0
        wrapMode: Text.WordWrap
        font.capitalization: Font.AllUppercase
        font.family: Theme.fontHeading; font.weight: Font.Bold; font.pixelSize: Theme.px(13); font.letterSpacing: 1.3
        color: Theme.accentOnPage
        Accessible.role: Accessible.Heading
        Accessible.name: text
    }
    component Body: Text {
        width: parent ? parent.width : 0
        wrapMode: Text.WordWrap
        lineHeight: 1.25
        font.family: Theme.fontHeading; font.pixelSize: Theme.px(17)
        color: Theme.ink
    }
    // Some of the moves, a card for each.
    component Moves: Column {
        id: moves
        property var names: []
        visible: names.length > 0
        width: parent ? parent.width : 0
        spacing: Theme.space3
        Repeater {
            model: moves.names
            MoveCard {
                required property string modelData
                width: parent ? parent.width : 0
                move: modelData
                place: "words"
            }
        }
    }

    Item {
        id: sheet
        objectName: "words.sheet"
        parent: root.Window.contentItem
        anchors.fill: parent
        visible: root.open
        focus: root.open
        z: 20
        LayoutMirroring.enabled: root.mirrored
        LayoutMirroring.childrenInherit: true

        Accessible.role: Accessible.Dialog
        Accessible.name: qsTrId("learn.words.title")

        // To a screen reader what is beneath is not there either (LearnMenu).
        onVisibleChanged: {
            if (visible) {
                forceActiveFocus();
                ScreenReader.hideBehind(sheet);
            } else {
                ScreenReader.showBehind(sheet);
            }
        }

        function scroll(by) {
            const words = page.item;
            if (words)
                words.contentY = Math.max(0, Math.min(Math.max(0, words.contentHeight - words.height),
                                                      words.contentY + by));
        }
        Keys.onEscapePressed: root.close()
        Keys.onBackPressed: root.close()
        Keys.onUpPressed: sheet.scroll(-60)
        Keys.onDownPressed: sheet.scroll(60)
        // The lesson's own keys (the turns of a cube on the screen) are not for
        // here, and Tab stays here until it closes.
        KeyNavigation.tab: closeButton
        KeyNavigation.backtab: closeButton

        Rectangle {
            anchors.fill: parent
            color: Theme.ink
            opacity: 0.45
        }
        MouseArea {
            anchors.fill: parent
            onClicked: root.close()
        }

        Rectangle {
            id: panel
            objectName: "words.panel"
            anchors.centerIn: parent
            width: Math.min(sheet.width - 2 * Theme.space3, 640)
            height: sheet.height - 2 * Theme.space3
            color: Theme.paper
            border.width: 2
            border.color: Theme.divider

            // Presses on it stay on it, and so does the wheel.
            MouseArea {
                anchors.fill: parent
                onWheel: (wheel) => { wheel.accepted = true; }
            }

            Item {
                id: head
                width: parent.width
                height: Math.max(64, title.implicitHeight + 2 * Theme.space3,
                                 closeButton.implicitHeight + 2 * Theme.space2)
                Text {
                    id: title
                    anchors.left: parent.left; anchors.leftMargin: Theme.space4
                    anchors.right: closeButton.left; anchors.rightMargin: Theme.space2
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTrId("learn.words.title")
                    wrapMode: Text.Wrap
                    font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(22)
                    color: Theme.ink
                    Accessible.role: Accessible.Heading
                    Accessible.name: text
                }
                AppButton {
                    id: closeButton
                    objectName: "words.close"
                    anchors.right: parent.right; anchors.rightMargin: Theme.space3
                    anchors.verticalCenter: parent.verticalCenter
                    maxWidth: Math.round(parent.width * 0.5)
                    variant: "secondary"
                    leadingIcon: "cross"
                    text: qsTrId("common.close")
                    KeyNavigation.tab: page.item ? page.item.speaker : null
                    KeyNavigation.backtab: page.item ? page.item.speaker : null
                    onClicked: root.close()
                }
                Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 2; color: Theme.divider }
            }

            // Made each time it opens: from the top, and nothing drawn while it
            // is closed.
            Loader {
                id: page
                anchors.top: head.bottom; anchors.bottom: parent.bottom; anchors.bottomMargin: 2
                x: 2
                width: parent.width - 4
                active: root.open
                sourceComponent: Flickable {
                    id: words
                    objectName: "words.page"
                    readonly property Item speaker: speak.control
                    readonly property var here: LessonText.lessonMoves(root.lesson)
                    contentWidth: width
                    contentHeight: column.height + 2 * column.y
                    clip: true
                    boundsBehavior: Flickable.StopAtBounds

                    Column {
                        id: column
                        x: Theme.space4; y: Theme.space4
                        width: words.width - 2 * x
                        spacing: Theme.space4

                        SpeakButton {
                            id: speak
                            objectName: "words.speak"
                            tabTo: closeButton
                            words: LessonText.wordsSpeech(root.lesson)
                        }

                        Eyebrow {
                            visible: words.here.length > 0
                            text: qsTrId("learn.words.here")
                        }
                        Body {
                            visible: words.here.length > 0
                            text: qsTrId("learn.words.moveLine")
                        }
                        Moves { names: words.here }

                        Eyebrow { text: qsTrId("learn.words.parts") }
                        Repeater {
                            model: LessonText.words()
                            Item {
                                id: word
                                required property var modelData
                                objectName: "words.word." + modelData.key
                                readonly property bool drawn: modelData.drawing !== ""
                                width: parent ? parent.width : 0
                                height: Math.max(drawn ? art.height : 0, meaning.implicitHeight)
                                LessonArt {
                                    id: art
                                    visible: word.drawn
                                    anchors.left: parent.left
                                    drawing: word.modelData.drawing
                                    cubeSize: Learn.cubeSize
                                    width: 96; height: 96
                                }
                                Column {
                                    id: meaning
                                    anchors.left: word.drawn ? art.right : parent.left
                                    anchors.leftMargin: word.drawn ? Theme.space4 : 0
                                    anchors.right: parent.right
                                    anchors.verticalCenter: parent.verticalCenter
                                    spacing: Theme.space1
                                    Text {
                                        width: parent.width
                                        text: word.modelData.name
                                        wrapMode: Text.WordWrap
                                        font.family: Theme.fontHeading; font.weight: Font.ExtraBold
                                        font.pixelSize: Theme.px(19)
                                        color: Theme.ink
                                    }
                                    Body { text: word.modelData.line }
                                }
                            }
                        }

                        Eyebrow {
                            text: words.here.length > 0 ? qsTrId("learn.words.otherMoves")
                                                        : qsTrId("learn.words.moves")
                        }
                        Body {
                            visible: words.here.length === 0
                            text: qsTrId("learn.words.moveLine")
                        }
                        Moves { names: LessonText.otherMoves(root.lesson) }
                    }
                }
            }
        }
    }
}
