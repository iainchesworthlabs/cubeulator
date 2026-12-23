// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// The turning in "Look at your cube", on the cube on the screen: one turn is asked
// for at a time, in words, with an arrow on the cube and its button in red.
//
// A different turn is said to be different, and has to be taken back (Undo, or
// by turning it back) before anything else counts. So taking a wrong turn back
// is never mistaken for making a right one, and "well done" is only ever said
// for what the learner can see they did.
//
// One column, top to bottom: what to do, the cube, the buttons. In a short
// window with room across, such as a computer's at its opening size, the buttons
// go in one row. In a very short one the card says less as well, so that the cube
// and the buttons are both in sight; shorter still, and it scrolls.
Item {
    id: root

    readonly property bool cramped: height < 560
    readonly property bool compact: height < 400

    // The turns asked for, as TurnableCube names them: the top to the left, then
    // the right side upwards.
    readonly property var tasks: ["U1", "R1"]
    // How many of them have been made.
    property int made: 0
    // The turns made that were not asked for and have not been taken back, the
    // oldest first.
    property var astray: []
    // What the last turn did: "" (nothing yet), "yes", "wrong" or "back".
    property string result: ""
    readonly property bool finished: made >= tasks.length
    readonly property bool wrong: astray.length > 0
    // The turn the cube's arrow shows: the one asked for, or the one that takes
    // the last wrong one back.
    readonly property string asked: finished ? "" : wrong ? opposite(astray[astray.length - 1]) : tasks[made]
    // Undo is taking the wrong turns back, one after another.
    property bool undoing: false

    // Every turn asked for has been made.
    signal passed()

    // The cube, for the keys of the screen around it.
    readonly property alias cube: turner

    function opposite(move) {
        return move.charAt(0) + (4 - Number(move.charAt(1)));
    }

    // What to say of a turn that was not the one asked for: the side asked for
    // went the other way, or another side went.
    function oops(move) {
        if (move.charAt(0) === tasks[made].charAt(0))
            return qsTrId("learn.lesson.try.wrongWay");
        const places = {
            U: qsTrId("solve.mistake.place.top"), D: qsTrId("solve.mistake.place.bottom"),
            L: qsTrId("solve.mistake.place.left"), R: qsTrId("solve.mistake.place.right"),
            F: qsTrId("solve.mistake.place.front"), B: qsTrId("solve.mistake.place.back")
        };
        return qsTrId("learn.lesson.try.wrongSide").arg(places[move.charAt(0)]);
    }

    function sawTurn(face, turns) {
        if (finished)
            return;
        const move = face + turns;
        if (wrong) {
            if (move === opposite(astray[astray.length - 1])) {
                astray = astray.slice(0, -1);
                result = astray.length > 0 ? "wrong" : "back";
            } else {
                astray = astray.concat([move]);
                result = "wrong";
            }
        } else if (move === tasks[made]) {
            made += 1;
            result = "yes";
            if (finished)
                passed();
        } else {
            astray = [move];
            result = "wrong";
        }
    }

    function undo() {
        // A turn still going round is made first, so that it is taken back too.
        turner.landAll();
        if (!wrong || undoing)
            return;
        undoing = true;
        undoOne();
    }
    function undoOne() {
        const back = opposite(astray[astray.length - 1]);
        turner.playMove(back.charAt(0), Number(back.charAt(1)));
    }

    // ---- the words ------------------------------------------------------------
    readonly property string progressWords: finished ? ""
        : qsTrId("learn.lesson.try.progress")
            .arg(Qt.locale(Qt.uiLanguage).toString(made + 1))
            .arg(Qt.locale(Qt.uiLanguage).toString(tasks.length))
    // What has just happened, above what to do now.
    readonly property string newsWords: wrong ? ""
        : result === "yes" ? qsTrId("learn.lesson.try.yes")
        : result === "back" ? qsTrId("learn.lesson.try.back") : ""
    readonly property string headWords: finished ? qsTrId("learn.lesson.try.done")
        : wrong ? oops(astray[astray.length - 1]) : turner.labelFor(tasks[made])
    readonly property string howWords: finished ? ""
        : wrong ? qsTrId("learn.lesson.try.wrongHow") : qsTrId("learn.lesson.try.how")

    // A screen reader is told what to do next, and what happened.
    Announcer {
        objectName: "lesson.practice.announcement"
        message: LessonText.sentences([root.newsWords, root.headWords, root.howWords])
    }

    Flickable {
        id: page
        anchors.fill: parent
        contentWidth: width
        contentHeight: Math.max(height, column.height + 2 * column.y)
        clip: true
        boundsBehavior: Flickable.StopAtBounds

        Column {
            id: column
            width: Math.min(560, page.width - 2 * Theme.space3)
            x: Math.round((page.width - width) / 2)
            y: root.compact ? Theme.space1 : Theme.space3
            spacing: root.compact ? Theme.space1 : Theme.space2

            // What to do now.
            Rectangle {
                id: card
                objectName: "lesson.practice.card"
                width: parent.width
                height: cardWords.height + 2 * cardWords.y
                color: root.wrong ? Theme.accent100 : Theme.surface
                border.width: root.wrong ? 3 : 2
                border.color: root.wrong ? Theme.accent : root.finished ? Theme.detected : Theme.divider

                Column {
                    id: cardWords
                    x: Theme.space3; y: root.compact ? Theme.space1 : Theme.space3
                    width: parent.width - 2 * Theme.space3
                    spacing: root.compact ? 0 : Theme.space2

                    Item {
                        width: parent.width
                        height: Math.max(progress.implicitHeight, speak.visible ? speak.height : 0)
                        Text {
                            id: progress
                            objectName: "lesson.practice.progress"
                            anchors.left: parent.left; anchors.right: speak.left
                            anchors.verticalCenter: parent.verticalCenter
                            text: root.progressWords
                            wrapMode: Text.WordWrap
                            font.capitalization: Font.AllUppercase
                            font.family: Theme.fontHeading; font.weight: Font.Bold; font.pixelSize: Theme.px(13)
                            font.letterSpacing: 1.3
                            color: root.wrong ? Theme.ink : Theme.accentOnPage
                        }
                        SpeakButton {
                            id: speak
                            objectName: "lesson.practice.speak"
                            anchors.right: parent.right
                            anchors.verticalCenter: parent.verticalCenter
                            width: visible ? implicitWidth : 0
                            words: LessonText.sentences([root.newsWords, root.headWords, root.howWords])
                        }
                    }

                    Row {
                        visible: root.newsWords !== "" && !root.compact
                        width: parent.width
                        spacing: Theme.space2
                        Icon {
                            visible: root.result === "yes" || root.result === "back"
                            width: 22; height: 22
                            name: "check"
                            strokeWidth: 3.5
                            color: Theme.detected
                        }
                        Text {
                            objectName: "lesson.practice.news"
                            width: parent.width - 22 - Theme.space2
                            text: root.newsWords
                            wrapMode: Text.WordWrap
                            font.family: Theme.fontHeading; font.weight: Font.Bold; font.pixelSize: Theme.px(16)
                            color: Theme.ink
                        }
                    }

                    Row {
                        width: parent.width
                        spacing: Theme.space3
                        Icon {
                            id: mark
                            visible: root.wrong || root.finished
                            width: 28; height: 28
                            name: root.wrong ? "alert-triangle" : "check"
                            strokeWidth: root.wrong ? 2.5 : 3.5
                            color: root.wrong ? Theme.accentOnPage : Theme.detected
                        }
                        Text {
                            objectName: "lesson.practice.head"
                            width: parent.width - (mark.visible ? mark.width + parent.spacing : 0)
                            text: root.headWords
                            wrapMode: Text.WordWrap
                            font.family: Theme.fontHeading; font.weight: Font.ExtraBold
                            font.pixelSize: Theme.px(root.compact ? 18 : 23)
                            color: Theme.ink
                            Accessible.role: Accessible.Heading
                            Accessible.name: text
                        }
                    }

                    Text {
                        objectName: "lesson.practice.how"
                        visible: text !== "" && !root.compact
                        width: parent.width
                        text: root.howWords
                        wrapMode: Text.WordWrap
                        lineHeight: 1.15
                        font.family: Theme.fontHeading; font.pixelSize: Theme.px(16)
                        color: Theme.ink
                    }

                    AppButton {
                        objectName: "lesson.undo"
                        visible: root.wrong
                        width: parent.width
                        height: Math.max(48, implicitHeight)
                        variant: "primary"
                        leadingIcon: "refresh"
                        text: qsTrId("learn.lesson.try.undo")
                        onClicked: root.undo()
                    }
                }
            }

            TurnableCube {
                id: turner
                objectName: "lesson.turnable"
                size: 3
                width: parent.width
                // What the words and the buttons leave, but never too small to
                // drag.
                height: Math.max(root.compact ? 130 : 150,
                                 Math.min(width, page.height - card.height - pad.height
                                          - 2 * column.spacing - 2 * column.y))
                footerShown: false
                asked: root.asked
                onTurned: (face, turns) => root.sawTurn(face, turns)
                onMovePlayed: {
                    if (!root.undoing)
                        return;
                    root.astray = root.astray.slice(0, -1);
                    if (root.wrong) {
                        root.undoOne();
                    } else {
                        root.undoing = false;
                        root.result = "back";
                    }
                }
            }

            // The turns of the two sides the lesson is about, all on show. The
            // one asked for is in red; while there is a turn to take back, that
            // is Undo's job.
            TurnButtons {
                id: pad
                cube: turner
                width: parent.width
                moves: ["U1", "U3", "R1", "R3"]
                asked: root.wrong ? "" : root.asked
                leastCell: root.cramped ? 120 : 172
            }
        }
    }
}
