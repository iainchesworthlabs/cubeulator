// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// One lesson: which cube to use, a picture of what it will look like when it is
// done, the words, and Check, Help, Practise and It is done
// (docs/design/screens/lesson.md).
//
// Across the top, which cube: the learner's own, or the one on the screen.
// Narrow: under that the picture, then the words, and the buttons at the bottom
// under the thumbs. Wide: the path stays down the leading side, with the words
// beside the picture where there is room across, and under it where there is not
// (an iPad held upright). It is one set of items, moved: turning an iPad keeps
// the cube and the place in the words.
//
// "Look at your cube" is two pages: the three kinds of piece, and then turning the
// cube on the screen (TurnPractice).
//
// The panels are files of their own, one package's each, and which is up is
// AppState.lessonPanel: "check" (CheckPanel), "help" (HelpPanel), "drill"
// (DrillPanel) or "comeBack" (ComeBackPanel), opened with
// AppState.openLessonPanel and closed with AppState.closeLessonPanel. A panel
// covers the lesson, under the top bar and beside the path. Whatever it shows,
// Back in the bar, Esc and the system's back close it.
//
// A panel that finds the lesson done calls Learn.tick: the celebration comes up
// once the panel has closed.
Rectangle {
    id: root
    color: Theme.paper
    readonly property bool wide: width >= Theme.wideBreakpoint
    readonly property real sideWidth: wide ? Math.round(Math.min(320, Math.max(240, width * 0.26))) : 0

    readonly property int lesson: Learn.lesson
    readonly property string titleWords: LessonText.title(lesson)
    // "Look at your cube" and its 2x2: nothing to check, help with or practise.
    readonly property bool meeting: LessonText.isMeeting(lesson)
    // The first lesson is done by making two turns on the cube on screen,
    // after reading about the pieces.
    readonly property bool turnsToTry: LessonText.onScreen(lesson)
    property bool trying: false
    readonly property bool practising: turnsToTry && trying
    readonly property bool panelUp: AppState.lessonPanel !== ""
    // The last turn is looked at for a moment before the celebration covers it.
    property bool savouring: false
    readonly property bool celebrating: Learn.celebrating === lesson && !panelUp && !savouring

    onLessonChanged: {
        trying = false;
        savouring = false;
        savour.stop();
        words.contentY = 0;
        which.arrive();
    }

    // Both turns have been made on the cube on screen.
    function turnsMade() {
        if (!Learn.lessonTicked) {
            savouring = true;
            savour.restart();
        }
        Learn.tick(Learn.Meet3);
    }
    Timer {
        id: savour
        interval: 1500
        onTriggered: root.savouring = false
    }

    function tryTurning() {
        root.forceActiveFocus();
        root.trying = true;
        which.arrive();
    }
    function seePieces() {
        root.forceActiveFocus();
        savouring = false;
        savour.stop();
        root.trying = false;
    }

    function openPanel(panel) {
        root.forceActiveFocus();
        AppState.openLessonPanel(panel);
    }

    function leaveForPath() {
        Learn.endCelebration();
        AppState.closeLesson();
    }

    function tryOtherCourse() {
        const other = Learn.course === Learn.Cube3 ? Learn.Cube2 : Learn.Cube3;
        Learn.endCelebration();
        Learn.course = other;
        AppState.openPath();
    }

    // Back closes a panel that is up; from the turning goes back to the pieces;
    // and otherwise leaves the lesson, celebration and all.
    function goBack() {
        if (root.panelUp)
            AppState.closeLessonPanel();
        else if (root.practising && !root.celebrating)
            root.seePieces();
        else
            root.leaveForPath();
    }

    // The arrow keys scroll the words, which a mouse wheel or a finger would.
    function scrollWords(by) {
        const most = Math.max(0, words.contentHeight - words.height);
        words.contentY = Math.max(0, Math.min(most, words.contentY + by));
    }

    focus: true
    Component.onCompleted: forceActiveFocus()
    Keys.onEscapePressed: root.goBack()
    Keys.onBackPressed: root.goBack()
    Keys.onUpPressed: root.scrollWords(-60)
    Keys.onDownPressed: root.scrollWords(60)
    // The turning cube's letters, from wherever the keyboard is on the lesson:
    // U, D, L, R, F and B, with Shift for the other way. Not Keys.forwardTo,
    // which would give the cube the arrow keys that scroll the words as well.
    Keys.onPressed: (event) => {
        const cube = practice.item ? practice.item.cube : null;
        if (!cube || !body.visible
                || (event.modifiers & (Qt.ControlModifier | Qt.AltModifier | Qt.MetaModifier)))
            return;
        const side = event.key === Qt.Key_U ? "U" : event.key === Qt.Key_D ? "D"
                   : event.key === Qt.Key_L ? "L" : event.key === Qt.Key_R ? "R"
                   : event.key === Qt.Key_F ? "F" : event.key === Qt.Key_B ? "B" : "";
        if (side === "")
            return;
        event.accepted = true;
        // Held down it does not turn again and again.
        if (!event.isAutoRepeat)
            cube.chooseTurn(side + ((event.modifiers & Qt.ShiftModifier) ? 3 : 1));
    }
    Accessible.role: Accessible.Pane
    Accessible.name: root.titleWords

    // What had focus has gone with a panel or the celebration: the screen takes
    // it back, so that the keys go on working.
    onPanelUpChanged: if (!panelUp) forceActiveFocus()
    onCelebratingChanged: if (!celebrating) forceActiveFocus()

    // Nobody may be stuck in a panel. If what had the keyboard inside one goes
    // away, the keyboard falls to something around the screen, where Esc and the
    // system's back reach no one: the screen takes it back. Not from anything
    // else, such as a dialog a panel has put up.
    Connections {
        target: root.Window.window
        enabled: root.panelUp
        function onActiveFocusItemChanged() { orphaned.restart(); }
    }
    Timer {
        id: orphaned
        interval: 0
        onTriggered: {
            const window = root.Window.window;
            if (!root.panelUp || !window)
                return;
            const held = window.activeFocusItem;
            let fallen = held === null;
            for (let around = root.parent; around && !fallen; around = around.parent)
                fallen = around === held;
            if (fallen)
                root.forceActiveFocus();
        }
    }

    Item {
        id: bar
        width: parent.width
        height: Math.max(64, titleText.implicitHeight + 2 * Theme.space3, askWords.implicitHeight)
        // Over anything a panel draws: Back is never covered.
        z: 10

        AppButton {
            id: back
            objectName: "lesson.back"
            anchors.left: parent.left; anchors.leftMargin: Theme.space3
            anchors.verticalCenter: parent.verticalCenter
            variant: "ghost"; leadingIcon: "chevron-left"
            text: qsTrId("common.back")
            onClicked: root.goBack()
        }
        Text {
            id: titleText
            objectName: "lesson.title"
            anchors.left: back.right; anchors.leftMargin: Theme.space2
            anchors.right: askWords.left; anchors.rightMargin: Theme.space2
            anchors.verticalCenter: parent.verticalCenter
            text: root.titleWords
            wrapMode: Text.Wrap
            font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(22)
            color: Theme.ink
            Accessible.role: Accessible.Heading
            Accessible.name: text
        }
        // In the bar, so that it is there over Check, Help and Practise too.
        AppButton {
            id: askWords
            objectName: "lesson.cubeWords"
            anchors.right: parent.right; anchors.rightMargin: Theme.space3
            anchors.verticalCenter: parent.verticalCenter
            variant: "ghost"; leadingIcon: "book"
            // On a phone in two lines: the title needs the room.
            maxWidth: root.wide ? 220 : 96
            text: qsTrId("learn.words.title")
            onClicked: cubeWords.show()
        }
        Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 2; color: Theme.divider }
    }

    // The path, down the leading side while there is room for it.
    Item {
        id: side
        visible: root.wide
        anchors.top: bar.bottom; anchors.bottom: parent.bottom; anchors.left: parent.left
        width: root.sideWidth

        Text {
            id: courseName
            x: Theme.space4; y: Theme.space3
            width: parent.width - 2 * Theme.space4
            text: Learn.course === Learn.Cube3 ? qsTrId("learn.course.cube3") : qsTrId("learn.course.cube2")
            wrapMode: Text.WordWrap
            font.capitalization: Font.AllUppercase
            font.family: Theme.fontHeading; font.weight: Font.Bold; font.pixelSize: Theme.px(13); font.letterSpacing: 1.3
            color: Theme.accentOnPage
            Accessible.role: Accessible.Heading
            Accessible.name: text
        }
        PathList {
            objectName: "lesson.path"
            rowName: "lesson.row"
            anchors.top: courseName.bottom; anchors.topMargin: Theme.space2
            anchors.bottom: parent.bottom
            width: parent.width
            hereLesson: root.lesson
            onChosen: (number) => AppState.openLesson(number)
        }
        Rectangle { anchors.right: parent.right; width: 2; height: parent.height; color: Theme.divider }
    }

    // Everything beside the path, under the bar: the lesson, and over it the
    // celebration or the panel that is up.
    Item {
        anchors.top: bar.bottom; anchors.bottom: parent.bottom
        anchors.left: parent.left; anchors.leftMargin: root.sideWidth
        anchors.right: parent.right

        Item {
            id: body
            objectName: "lesson.body"
            anchors.fill: parent
            visible: !root.panelUp && !root.celebrating

            // What is left under the banner that says which cube.
            readonly property real banner: which.visible ? which.height : 0
            readonly property real room: height - banner
            // A lesson done on the learner's own cube has a picture of what it
            // makes. The first lesson's cube is in its turning page instead.
            readonly property bool pictured: !root.turnsToTry
            // Words beside the picture where there is width for both; the
            // picture above them where there is not.
            readonly property bool beside: pictured && root.wide && width >= 560 && width > height
            // The words have the larger share: the cube beside them is only
            // looked at.
            readonly property real wordsWidth: beside
                ? Math.round(Math.min(640, Math.max(380, width * 0.58))) : width
            readonly property real stageHeight: !pictured ? 0 : beside ? room
                : Math.round(root.wide ? Math.min(width * 0.7, room * 0.38)
                                       : Math.min(320, Math.max(120, room * 0.24)))

            WhichCube {
                id: which
                objectName: "lesson.whichCube"
                // Reading about the pieces needs neither.
                visible: !root.turnsToTry || root.practising
                width: parent.width
                height: implicitHeight
                compact: root.height < 600
                screenCube: root.turnsToTry
                title: LessonText.cubeTitle(root.lesson)
                line: LessonText.cubeLine(root.lesson)
            }

            Rectangle {
                id: stage
                objectName: "lesson.stage"
                visible: body.pictured
                anchors.top: parent.top; anchors.topMargin: body.banner
                anchors.right: parent.right
                width: body.beside ? body.width - body.wordsWidth : body.width
                height: body.stageHeight
                color: root.wide ? Theme.surface : "transparent"

                readonly property real pad: root.wide ? Theme.space6 : Theme.space1
                readonly property real captionMargin: root.wide ? Theme.space4 : Theme.space2
                readonly property real captionRoom: caption.visible ? caption.height + captionMargin : 0
                readonly property real cubeSide:
                    Math.max(0, Math.min(440, width - 2 * pad, height - captionRoom - 2 * pad))

                // What done looks like.
                Item {
                    width: stage.cubeSide; height: stage.cubeSide
                    anchors.horizontalCenter: parent.horizontalCenter
                    y: Math.round((stage.height - stage.captionRoom - height) / 2)
                    Loader {
                        id: goal
                        anchors.fill: parent
                        active: body.pictured
                        sourceComponent: GoalCube {
                            cubeName: "lesson.cube"
                            lesson: root.lesson
                            interactive: true
                        }
                    }
                }
                Text {
                    id: caption
                    objectName: "lesson.caption"
                    // A lesson that makes nothing has no goal to name.
                    visible: !root.meeting
                    anchors.bottom: parent.bottom; anchors.bottomMargin: stage.captionMargin
                    anchors.horizontalCenter: parent.horizontalCenter
                    width: parent.width - 2 * Theme.space4
                    horizontalAlignment: Text.AlignHCenter
                    text: goal.item ? goal.item.viewWords : ""
                    wrapMode: Text.WordWrap
                    font.family: Theme.fontHeading; font.weight: Font.Bold; font.pixelSize: Theme.px(14)
                    color: Theme.inkMuted(0.75)
                }
            }

            Flickable {
                id: words
                objectName: "lesson.words"
                visible: !root.practising
                anchors.left: parent.left
                anchors.top: parent.top
                anchors.topMargin: body.banner + (body.beside ? 0 : body.stageHeight)
                anchors.bottom: actions.top
                width: body.wordsWidth
                contentWidth: width
                contentHeight: column.height + 2 * column.y
                clip: true
                boundsBehavior: Flickable.StopAtBounds

                LessonWords {
                    id: column
                    width: Math.min(560, words.width - (root.wide ? 2 * Theme.space6 : 2 * Theme.space4))
                    x: Math.round((words.width - width) / 2)
                    y: root.wide ? Theme.space6 : Theme.space3
                    lesson: root.lesson
                    ticked: Learn.lessonTicked
                    onWordsAsked: cubeWords.show()
                }
            }

            // Where the words scroll away under the picture.
            Rectangle {
                visible: body.pictured && !body.beside
                anchors.bottom: words.top
                width: parent.width
                height: 2
                color: Theme.divider
            }

            // The first lesson's turning, with a cube of its own each time.
            Loader {
                id: practice
                anchors.left: parent.left; anchors.right: parent.right
                anchors.top: parent.top; anchors.topMargin: body.banner
                anchors.bottom: actions.top
                active: root.practising
                sourceComponent: TurnPractice {
                    objectName: "lesson.practice"
                    onPassed: root.turnsMade()
                }
            }

            // Under the thumbs: Help and Check at the very bottom, Practise and
            // It is done above them. In the first lesson, the way from the
            // pieces to the turning and back.
            Item {
                id: actions
                anchors.left: parent.left; anchors.bottom: parent.bottom
                width: body.wordsWidth
                height: buttons.height + 2 * Theme.space3

                Rectangle { width: parent.width; height: 2; color: Theme.divider }

                Column {
                    id: buttons
                    width: Math.min(560, parent.width - (root.wide ? 2 * Theme.space6 : 2 * Theme.space4))
                    anchors.horizontalCenter: parent.horizontalCenter
                    y: Theme.space3
                    spacing: Theme.space2

                    // The trailing buttons are the ones that finish the lesson,
                    // and their words are the longer: they get more of the row.
                    readonly property real lesser: Math.floor((width - Theme.space2) * 0.43)
                    readonly property real greater: width - Theme.space2 - lesser

                    AppButton {
                        objectName: "lesson.try"
                        visible: root.turnsToTry && !root.practising
                        width: buttons.width; height: Math.max(56, implicitHeight)
                        variant: "primary"
                        trailingIcon: "chevron-right"
                        text: qsTrId("learn.lesson.meet3.tryIt")
                        onClicked: root.tryTurning()
                    }
                    Row {
                        spacing: Theme.space2
                        // The first lesson, before the turning, has only its one
                        // way on; a lesson done already offers the next.
                        visible: !root.turnsToTry || root.practising || Learn.lessonTicked
                        // Two across, or one the whole width.
                        readonly property bool pair: !root.meeting || root.practising
                        AppButton {
                            objectName: "lesson.pieces"
                            visible: root.practising
                            width: buttons.lesser; height: Math.max(48, implicitHeight)
                            variant: "ghost"
                            text: qsTrId("learn.lesson.meet3.pieces")
                            onClicked: root.seePieces()
                        }
                        AppButton {
                            id: drill
                            objectName: "lesson.drill"
                            visible: !root.meeting
                            width: buttons.lesser; height: Math.max(48, implicitHeight, done.implicitHeight)
                            variant: "ghost"
                            text: qsTrId("learn.drill.title")
                            onClicked: root.openPanel("drill")
                        }
                        AppButton {
                            id: done
                            objectName: "lesson.done"
                            visible: !Learn.lessonTicked && (!root.turnsToTry || root.practising)
                            width: parent.pair ? buttons.greater : buttons.width
                            height: Math.max(48, implicitHeight)
                            variant: root.meeting && !root.turnsToTry ? "primary" : "secondary"
                            leadingIcon: "check"
                            text: qsTrId("learn.lesson.iveDoneIt")
                            onClicked: Learn.tick(root.lesson)
                        }
                        AppButton {
                            objectName: "lesson.next"
                            visible: Learn.lessonTicked && Learn.nextLesson >= 0
                            width: parent.pair ? buttons.greater : buttons.width
                            height: Math.max(48, implicitHeight)
                            variant: root.practising || (root.meeting && !root.turnsToTry)
                                     ? "primary" : "secondary"
                            trailingIcon: "chevron-right"
                            text: qsTrId("learn.lesson.next")
                            onClicked: AppState.openLesson(Learn.nextLesson)
                        }
                    }
                    Row {
                        visible: !root.meeting
                        spacing: Theme.space2
                        AppButton {
                            objectName: "lesson.help"
                            width: buttons.lesser; height: Math.max(56, implicitHeight, check.implicitHeight)
                            variant: "secondary"
                            leadingIcon: "help-circle"
                            text: qsTrId("common.help")
                            onClicked: root.openPanel("help")
                        }
                        AppButton {
                            id: check
                            objectName: "lesson.check"
                            width: buttons.greater; height: Math.max(56, implicitHeight)
                            variant: "primary"
                            leadingIcon: "camera"
                            text: qsTrId("learn.check.title")
                            onClicked: root.openPanel("check")
                        }
                    }
                }
            }
        }

        Loader {
            objectName: "lesson.celebration"
            anchors.fill: parent
            active: root.celebrating
            sourceComponent: Component {
                Celebration {
                    lesson: root.lesson
                    next: Learn.nextLesson
                    wholeCourse: Learn.courseDone
                    offerOtherCourse: !Learn.otherCourseDone
                    onNextChosen: AppState.openLesson(Learn.nextLesson)
                    onOtherCourseChosen: root.tryOtherCourse()
                    onPathChosen: root.leaveForPath()
                }
            }
        }

        Loader {
            objectName: "lesson.panel"
            anchors.fill: parent
            active: root.panelUp
            sourceComponent: {
                switch (AppState.lessonPanel) {
                case "check": return checkPanel;
                case "help": return helpPanel;
                case "drill": return drillPanel;
                case "comeBack": return comeBackPanel;
                }
                return null;
            }
        }
    }

    CubeWords {
        id: cubeWords
        lesson: root.lesson
    }

    Component { id: checkPanel; CheckPanel {} }
    Component { id: helpPanel; HelpPanel {} }
    Component { id: drillPanel; DrillPanel {} }
    Component { id: comeBackPanel; ComeBackPanel {} }
}
