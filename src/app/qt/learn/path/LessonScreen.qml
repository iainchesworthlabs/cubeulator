// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// One lesson: the cube as it will look when it is done, the words, and Check,
// Help, Practise and I've done it (docs/design/screens/lesson.md).
//
// Narrow: the cube above, the words below, and the buttons at the bottom under
// the thumbs. Wide: the path stays down the leading side, with the words beside
// a large cube where there is room across, and under it where there is not (an
// iPad held upright). It is one set of items, moved: turning an iPad keeps the
// cube and the place in the words.
//
// The panels are files of their own, one package's each, and which is up is
// AppState.lessonPanel: "check" (CheckPanel), "help" (HelpPanel), "drill"
// (DrillPanel) or "comeBack" (ComeBackPanel), opened with
// AppState.openLessonPanel and closed with AppState.closeLessonPanel. A panel
// covers the lesson, under the top bar and beside the path.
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
    // "Meet your cube" and its 2x2: nothing to check, help with or practise.
    readonly property bool meeting: LessonText.isMeeting(lesson)
    // The first lesson is done by making two turns on the cube on screen.
    readonly property bool turnsToTry: lesson === Learn.Meet3
    readonly property bool panelUp: AppState.lessonPanel !== ""
    readonly property bool celebrating: Learn.celebrating === lesson && !panelUp

    property bool turnedTop: false
    property bool turnedRight: false

    onLessonChanged: {
        turnedTop = false;
        turnedRight = false;
        words.contentY = 0;
    }

    // A turn the learner has made on the cube on screen, counted. "Top left" is
    // the top a quarter turn clockwise, and "right up" the right side the same.
    function sawTurn(face, turns) {
        if (face === "U" && turns === 1)
            turnedTop = true;
        if (face === "R" && turns === 1)
            turnedRight = true;
        if (turnedTop && turnedRight)
            Learn.tick(Learn.Meet3);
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

    // Back closes a panel that is up, and then the lesson, celebration and all.
    function goBack() {
        if (root.panelUp)
            AppState.closeLessonPanel();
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
        const cube = turner.item;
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

    Item {
        id: bar
        width: parent.width
        height: Math.max(64, titleText.implicitHeight + 2 * Theme.space3)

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
            anchors.right: parent.right; anchors.rightMargin: Theme.space3
            anchors.verticalCenter: parent.verticalCenter
            text: root.titleWords
            wrapMode: Text.Wrap
            font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: 22
            color: Theme.ink
            Accessible.role: Accessible.Heading
            Accessible.name: text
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
            font.family: Theme.fontHeading; font.weight: Font.Bold; font.pixelSize: 13; font.letterSpacing: 1.3
            color: Theme.accent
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

            // Words beside the cube where there is width for both; the cube
            // above them where there is not.
            readonly property bool beside: root.wide && width >= 560 && width > height
            // At least wide enough that two buttons side by side each keep their
            // words on one line (in English).
            readonly property real wordsWidth: beside
                ? Math.round(Math.min(480, Math.max(350, width * 0.46))) : width
            // A cube to be turned wants more than one to be looked at: on a
            // phone all the width, with its line of words under it, so long as
            // some of the lesson's words still show beneath.
            readonly property real stageHeight: beside ? height
                : Math.round(root.turnsToTry
                    ? (root.wide ? Math.min(width * 0.8, height * 0.56)
                                 : Math.max(200, Math.min(width + 52, height - actions.height - 150)))
                    : (root.wide ? Math.min(width * 0.8, height * 0.48)
                                 : Math.min(360, Math.max(150, height * 0.33))))

            Rectangle {
                id: stage
                objectName: "lesson.stage"
                anchors.top: parent.top; anchors.right: parent.right
                width: body.beside ? body.width - body.wordsWidth : body.width
                height: body.stageHeight
                color: root.wide ? Theme.surface : "transparent"

                readonly property real pad: root.wide ? Theme.space6 : Theme.space1
                readonly property real captionRoom: caption.visible ? caption.implicitHeight + Theme.space2 : 0
                readonly property real cubeSide:
                    Math.max(0, Math.min(560, width - 2 * pad, height - captionRoom - 2 * pad))

                // What done looks like.
                Item {
                    width: stage.cubeSide; height: stage.cubeSide
                    anchors.horizontalCenter: parent.horizontalCenter
                    y: Math.round((stage.height - stage.captionRoom - height) / 2)
                    Loader {
                        id: goal
                        anchors.fill: parent
                        active: !root.turnsToTry
                        sourceComponent: GoalCube {
                            cubeName: "lesson.cube"
                            lesson: root.lesson
                            interactive: true
                        }
                    }
                }
                // The first lesson's cube is a solved one the learner turns. It
                // takes all of the width it can and puts its own words and
                // buttons under itself.
                Loader {
                    id: turner
                    readonly property real edge: root.wide ? stage.pad : 0
                    active: root.turnsToTry
                    anchors.horizontalCenter: parent.horizontalCenter
                    y: edge
                    width: Math.min(560, stage.width - 2 * edge)
                    height: stage.height - 2 * edge
                    sourceComponent: TurnableCube {
                        objectName: "lesson.turnable"
                        size: 3
                        onTurned: (face, turns) => root.sawTurn(face, turns)
                    }
                }
                Text {
                    id: caption
                    objectName: "lesson.caption"
                    // A lesson that makes nothing has no goal to name.
                    visible: !root.meeting
                    anchors.bottom: parent.bottom; anchors.bottomMargin: root.wide ? Theme.space4 : 0
                    anchors.horizontalCenter: parent.horizontalCenter
                    width: Math.min(implicitWidth, parent.width - 2 * Theme.space4)
                    horizontalAlignment: Text.AlignHCenter
                    text: goal.item ? goal.item.viewWords : ""
                    wrapMode: Text.WordWrap
                    font.family: Theme.fontHeading; font.pixelSize: 13
                    color: Theme.inkMuted(0.65)
                }
            }

            Flickable {
                id: words
                objectName: "lesson.words"
                anchors.left: parent.left
                anchors.top: parent.top; anchors.topMargin: body.beside ? 0 : body.stageHeight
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
                    turnedTop: root.turnedTop
                    turnedRight: root.turnedRight
                }
            }

            // Under the thumbs: Help and Check at the very bottom, Practise and
            // I've done it above them.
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

                    Row {
                        spacing: Theme.space2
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
                            visible: !Learn.lessonTicked
                            width: root.meeting ? buttons.width : buttons.greater
                            height: Math.max(48, implicitHeight)
                            variant: root.meeting ? "primary" : "secondary"
                            leadingIcon: "check"
                            text: qsTrId("learn.lesson.iveDoneIt")
                            onClicked: Learn.tick(root.lesson)
                        }
                        AppButton {
                            objectName: "lesson.next"
                            visible: Learn.lessonTicked && Learn.nextLesson >= 0
                            width: root.meeting ? buttons.width : buttons.greater
                            height: Math.max(48, implicitHeight)
                            variant: root.meeting ? "primary" : "secondary"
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

    Component { id: checkPanel; CheckPanel {} }
    Component { id: helpPanel; HelpPanel {} }
    Component { id: drillPanel; DrillPanel {} }
    Component { id: comeBackPanel; ComeBackPanel {} }
}
