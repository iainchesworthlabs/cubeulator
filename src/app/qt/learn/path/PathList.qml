// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// The path: the lessons of the course as a line of steps, ending in a solved
// cube (docs/design/screens/learn.md). It is the whole of the path screen on a
// phone, and down the leading side of the path and of a lesson when there is
// room.
//
// A step that is ticked, the one the learner is on and one still to do differ in
// shape (a tick in an edged box, a filled box, an empty one) and in the words
// under the title, never in colour alone. No step is locked.
//
// Each step is a button: Tab reaches it, Return, Enter and Space press it, and
// Up and Down move along the line.
//
// Not a ListView: a course is nine steps at most, and all of them are there at
// once, for Tab and for a screen reader. A list view makes the ones out of sight
// when it gets round to it.
Flickable {
    id: list

    // The lesson the learner is on (a Learn.Lesson), or -1 for none.
    property int hereLesson: -1
    // A step's objectName is this and its place from 1: "learn.row1".
    property string rowName: ""
    // Said above the first step, where there is something to say.
    property string intro: ""
    signal chosen(int lesson)

    clip: true
    boundsBehavior: Flickable.StopAtBounds
    contentWidth: width
    contentHeight: line.height

    Accessible.role: Accessible.List
    Accessible.name: qsTrId("learn.path.list")

    function digits(n) { return Qt.locale(Qt.uiLanguage).toString(n); }

    // Scrolls as little as it takes to see the step the learner is on: choosing
    // one that is in view moves nothing.
    function showHere() {
        if (list.height <= 0)
            return;
        line.forceLayout();
        let to = list.contentY;
        for (let i = 0; i < steps.count; ++i) {
            const step = steps.itemAt(i);
            if (!step || step.entry.lesson !== list.hereLesson)
                continue;
            if (step.y < to)
                to = step.y;
            else if (step.y + step.height > to + list.height)
                to = step.y + step.height - list.height;
        }
        // Never past the end, which a window made taller would otherwise leave.
        list.contentY = Math.max(0, Math.min(to, list.contentHeight - list.height));
    }
    // Does that once everything has its size. A path newly on show starts from
    // the top, with what is said above it. A timer of the list's own, which goes
    // when the list does: Qt.callLater would run after the screen had gone.
    property bool fromTop: false
    function showLater(startAtTop) {
        if (startAtTop)
            list.fromTop = true;
        settle.restart();
    }
    Timer {
        id: settle
        interval: 0
        onTriggered: {
            if (list.fromTop)
                list.contentY = 0;
            list.fromTop = false;
            list.showHere();
        }
    }
    onHereLessonChanged: list.showLater(false)
    onHeightChanged: list.showLater(false)
    Component.onCompleted: list.showLater(true)

    Column {
        id: line
        width: list.width

        Item {
            visible: list.intro !== ""
            width: line.width
            height: introText.implicitHeight + Theme.space4
            Text {
                id: introText
                x: Theme.space4
                y: Theme.space1
                width: parent.width - 2 * Theme.space4
                text: list.intro
                wrapMode: Text.WordWrap
                lineHeight: 1.2
                font.family: Theme.fontHeading; font.pixelSize: Theme.px(15)
                color: Theme.inkMuted(0.75)
            }
        }

        Repeater {
            id: steps
            model: Learn.lessons.length
            // Another course.
            onCountChanged: list.showLater(true)

            delegate: Item {
                id: row
                required property int index

                readonly property var entry: Learn.lessons[index] || ({ lesson: -1, ticked: false })
                readonly property bool ticked: entry.ticked
                readonly property bool here: entry.lesson === list.hereLesson
                readonly property string titleWords: LessonText.title(entry.lesson)
                readonly property string stateWords: ticked ? qsTrId("learn.path.done")
                    : here ? qsTrId("learn.path.here") : qsTrId("learn.path.toDo")

                function open() { list.chosen(row.entry.lesson); }

                objectName: list.rowName + (index + 1)
                width: line.width
                height: Math.max(68, words.implicitHeight + 2 * Theme.space3)

                activeFocusOnTab: true
                Accessible.role: Accessible.Button
                Accessible.name: qsTrId("learn.path.step")
                    .arg(list.digits(index + 1)).arg(titleWords).arg(stateWords)
                Accessible.focusable: true
                Accessible.selected: here
                Accessible.onPressAction: row.open()

                Keys.onPressed: (event) => {
                    if (event.key === Qt.Key_Space || event.key === Qt.Key_Return || event.key === Qt.Key_Enter) {
                        event.accepted = true;
                        if (!event.isAutoRepeat)
                            row.open();
                    } else if (event.key === Qt.Key_Down || event.key === Qt.Key_Up) {
                        const next = row.nextItemInFocusChain(event.key === Qt.Key_Down);
                        if (next) {
                            event.accepted = true;
                            next.forceActiveFocus(event.key === Qt.Key_Down ? Qt.TabFocusReason
                                                                            : Qt.BacktabFocusReason);
                        }
                    }
                }

                Rectangle {
                    anchors.fill: parent
                    color: row.here ? Theme.accent100 : area.containsMouse ? Theme.inkMuted(0.07) : "transparent"
                }
                Rectangle {
                    visible: row.here
                    anchors.left: parent.left
                    width: 4; height: parent.height
                    color: Theme.accent
                }

                // The line the steps are on: into this one from the one before,
                // and on to the next (the last goes on to the solved cube).
                Rectangle {
                    visible: row.index > 0
                    anchors.horizontalCenter: marker.horizontalCenter
                    anchors.top: parent.top; anchors.bottom: marker.top
                    width: 2
                    color: Theme.divider
                }
                Rectangle {
                    anchors.horizontalCenter: marker.horizontalCenter
                    anchors.top: marker.bottom; anchors.bottom: parent.bottom
                    width: 2
                    color: Theme.divider
                }

                Rectangle {
                    id: marker
                    objectName: row.objectName + ".marker"
                    anchors.left: parent.left; anchors.leftMargin: Theme.space4
                    anchors.verticalCenter: parent.verticalCenter
                    width: 38; height: 38
                    color: row.here && !row.ticked ? Theme.accentFill : Theme.paper
                    border.width: row.ticked ? 3 : row.here ? 0 : 2
                    border.color: row.ticked ? Theme.detected : Theme.outline
                    Icon {
                        visible: row.ticked
                        anchors.centerIn: parent
                        width: 24; height: 24
                        name: "check"
                        strokeWidth: 3.5
                        color: Theme.detected
                    }
                    Text {
                        visible: !row.ticked
                        anchors.centerIn: parent
                        text: list.digits(row.index + 1)
                        font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(17)
                        color: row.here ? Theme.accentInk : Theme.ink
                        Accessible.ignored: true
                    }
                }

                Column {
                    id: words
                    anchors.left: marker.right; anchors.leftMargin: Theme.space3
                    anchors.right: chevron.left; anchors.rightMargin: Theme.space2
                    anchors.verticalCenter: parent.verticalCenter
                    spacing: 2
                    Text {
                        width: parent.width
                        text: row.titleWords
                        wrapMode: Text.Wrap
                        font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(16)
                        color: Theme.ink
                        Accessible.ignored: true
                    }
                    Text {
                        width: parent.width
                        text: row.stateWords
                        wrapMode: Text.Wrap
                        font.family: Theme.fontHeading; font.pixelSize: Theme.px(13)
                        font.weight: row.here ? Font.Bold : Font.Normal
                        color: row.here ? Theme.ink : Theme.inkMuted(0.65)
                        Accessible.ignored: true
                    }
                }

                Icon {
                    id: chevron
                    anchors.right: parent.right; anchors.rightMargin: Theme.space3
                    anchors.verticalCenter: parent.verticalCenter
                    name: "chevron-right"
                    width: 18; height: 18
                    color: Theme.ink
                }

                FocusRing {}

                MouseArea {
                    id: area
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: row.open()
                }
            }
        }

        // Where the line leads: a solved cube, in colour once every step is ticked.
        Item {
            width: line.width
            height: Math.max(68, solvedWords.implicitHeight + 2 * Theme.space3) + Theme.space2

            Rectangle {
                anchors.horizontalCenter: solved.horizontalCenter
                anchors.top: parent.top; anchors.bottom: solved.top
                width: 2
                color: Theme.divider
            }
            Item {
                id: solved
                anchors.left: parent.left; anchors.leftMargin: Theme.space4
                anchors.verticalCenter: parent.verticalCenter
                width: 38; height: 38
                Grid {
                    anchors.fill: parent
                    columns: 3
                    spacing: 1
                    LayoutMirroring.enabled: false
                    Repeater {
                        model: 9
                        Rectangle {
                            width: 12; height: 12
                            color: Learn.courseDone ? Theme.faceD : "transparent"
                            border.width: 1
                            border.color: Learn.courseDone ? Theme.inkMuted(0.5) : Theme.outline
                        }
                    }
                }
            }
            Text {
                id: solvedWords
                anchors.left: solved.right; anchors.leftMargin: Theme.space3
                anchors.right: parent.right; anchors.rightMargin: Theme.space3
                anchors.verticalCenter: parent.verticalCenter
                text: qsTrId("learn.path.solved")
                wrapMode: Text.Wrap
                font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(16)
                color: Learn.courseDone ? Theme.ink : Theme.inkMuted(0.65)
            }
        }
    }
}
