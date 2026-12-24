// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// The path: the lessons of a course, from meeting the cube to a solved one
// (docs/design/screens/learn.md), with a switch between the 3x3 and the 2x2.
//
// Narrow: the switch and the path. Wide: the path down the leading side, and
// beside it the lesson the learner is up to, with the cube it makes and the way
// in. LearnMenu, in the top bar, is the learners' own.
Rectangle {
    id: root
    color: Theme.paper
    readonly property bool wide: width >= Theme.wideBreakpoint
    // The same width the lesson screen gives its path.
    readonly property real sideWidth: Math.round(Math.min(320, Math.max(240, width * 0.26)))

    readonly property bool cube3: Learn.course === Learn.Cube3
    readonly property int upNext: Learn.upNext
    // Whether the course has been begun: Start, or Carry on.
    readonly property bool begun: Learn.lessons.some((entry) => entry.ticked)
    readonly property string courseWords: cube3 ? qsTrId("learn.course.cube3") : qsTrId("learn.course.cube2")
    readonly property string doneWords: cube3 ? qsTrId("learn.course.cube3.done")
                                              : qsTrId("learn.course.cube2.done")
    // What there is to know about the course before starting it.
    readonly property string aboutWords: cube3 ? qsTrId("learn.course.hold")
        : qsTrId("learn.course.cube2.intro") + "\n\n" + qsTrId("learn.course.hold")

    focus: true
    Component.onCompleted: forceActiveFocus()
    Keys.onEscapePressed: AppState.closeLearn()
    Keys.onBackPressed: AppState.closeLearn()
    Accessible.role: Accessible.Pane
    Accessible.name: qsTrId("learn.path.title")

    Item {
        id: bar
        width: parent.width
        height: Math.max(64, titleText.implicitHeight + 2 * Theme.space3)

        AppButton {
            id: back
            objectName: "learn.back"
            anchors.left: parent.left; anchors.leftMargin: Theme.space3
            anchors.verticalCenter: parent.verticalCenter
            variant: "ghost"; leadingIcon: "chevron-left"
            text: qsTrId("common.back")
            onClicked: AppState.closeLearn()
        }
        Text {
            id: titleText
            objectName: "learn.title"
            anchors.left: back.right; anchors.leftMargin: Theme.space2
            anchors.right: menu.left; anchors.rightMargin: Theme.space2
            anchors.verticalCenter: parent.verticalCenter
            text: qsTrId("learn.path.title")
            wrapMode: Text.Wrap
            font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(22)
            color: Theme.ink
            Accessible.role: Accessible.Heading
            Accessible.name: text
        }
        LearnMenu {
            id: menu
            width: implicitWidth
            height: implicitHeight
            anchors.right: parent.right; anchors.rightMargin: Theme.space3
            anchors.verticalCenter: parent.verticalCenter
        }
        Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 2; color: Theme.divider }
    }

    // The path: the whole screen on a phone, down the leading side when wide.
    Item {
        id: pathPane
        anchors.top: bar.bottom; anchors.bottom: parent.bottom
        anchors.left: parent.left
        anchors.leftMargin: root.wide ? 0 : Math.round((root.width - width) / 2)
        width: root.wide ? root.sideWidth : Math.min(root.width, 640)

        // Which cube: the switch between the two courses.
        Row {
            id: courses
            x: Theme.space4; y: Theme.space3
            width: parent.width - 2 * Theme.space4
            spacing: Theme.space2
            readonly property real half: Math.floor((width - spacing) / 2)
            readonly property real tallest: Math.max(48, course3.implicitHeight, course2.implicitHeight)

            AppButton {
                id: course3
                objectName: "learn.course3"
                width: courses.half; height: courses.tallest
                variant: root.cube3 ? "primary" : "secondary"
                checkable: true
                checked: root.cube3
                text: qsTrId("learn.course.cube3")
                onClicked: Learn.course = Learn.Cube3
            }
            AppButton {
                id: course2
                objectName: "learn.course2"
                width: courses.half; height: courses.tallest
                variant: root.cube3 ? "secondary" : "primary"
                checkable: true
                checked: !root.cube3
                text: qsTrId("learn.course.cube2")
                onClicked: Learn.course = Learn.Cube2
            }
        }

        AppButton {
            id: askWords
            objectName: "learn.cubeWords"
            anchors.top: courses.bottom; anchors.topMargin: Theme.space2
            x: Theme.space4
            width: courses.width
            variant: "ghost"; block: true
            leadingIcon: "book"
            text: qsTrId("learn.words.title")
            onClicked: cubeWords.show()
        }

        PathList {
            objectName: "learn.path"
            rowName: "learn.row"
            anchors.top: askWords.bottom; anchors.topMargin: Theme.space2
            anchors.bottom: parent.bottom
            width: parent.width
            hereLesson: root.upNext
            // Said beside the path when there is room for it there.
            intro: root.wide ? ""
                 : Learn.courseDone ? root.doneWords : root.aboutWords
            onChosen: (number) => AppState.openLesson(number)
        }

        Rectangle {
            visible: root.wide
            anchors.right: parent.right
            width: 2; height: parent.height
            color: Theme.divider
        }
    }

    CubeWords { id: cubeWords }

    // Beside the path when wide: what is next, or that the course is done.
    Rectangle {
        id: overview
        objectName: "learn.overview"
        visible: root.wide
        anchors.top: bar.bottom; anchors.bottom: parent.bottom
        anchors.left: pathPane.right; anchors.right: parent.right
        color: Theme.surface

        Flickable {
            id: scroller
            anchors.fill: parent
            contentWidth: width
            contentHeight: Math.max(height, page.height + 2 * Theme.space6)
            clip: true
            boundsBehavior: Flickable.StopAtBounds

            Column {
                id: page
                width: Math.max(0, Math.min(560, scroller.width - 2 * Theme.space8))
                x: Math.round((scroller.width - width) / 2)
                y: Math.max(Theme.space6, Math.round((scroller.height - height) / 2))
                spacing: Theme.space3

                Text {
                    width: parent.width
                    text: root.upNext >= 0 ? qsTrId("learn.path.upNext") : root.courseWords
                    wrapMode: Text.WordWrap
                    font.capitalization: Font.AllUppercase
                    font.family: Theme.fontHeading; font.weight: Font.Bold; font.pixelSize: Theme.px(13)
                    font.letterSpacing: 1.3
                    color: Theme.accentOnPage
                }
                Text {
                    objectName: "learn.upNext"
                    width: parent.width
                    text: root.upNext >= 0 ? LessonText.title(root.upNext) : root.doneWords
                    wrapMode: Text.WordWrap
                    font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(34)
                    color: Theme.ink
                    Accessible.role: Accessible.Heading
                    Accessible.name: text
                }
                Text {
                    width: parent.width
                    visible: text !== ""
                    text: root.upNext < 0 ? qsTrId("learn.course.allDone")
                        : LessonText.make(root.upNext) || LessonText.steps(root.upNext)[0] || ""
                    wrapMode: Text.WordWrap
                    lineHeight: 1.2
                    font.family: Theme.fontHeading; font.pixelSize: Theme.px(18)
                    color: Theme.inkMuted(0.8)
                }

                // The cube the lesson makes; or, with the course done, the
                // drawing for it.
                Item {
                    width: parent.width
                    height: root.upNext >= 0 ? Math.max(180, Math.min(480, parent.width, scroller.height - 320))
                                             : 260
                    Loader {
                        anchors.horizontalCenter: parent.horizontalCenter
                        width: parent.height; height: width
                        active: root.wide && root.upNext >= 0
                        sourceComponent: GoalCube {
                            cubeName: "learn.upNextCube"
                            lesson: root.upNext >= 0 ? root.upNext : Learn.Daisy
                        }
                    }
                    // Made when there is something to show, so that it bursts
                    // open in sight.
                    Loader {
                        anchors.centerIn: parent
                        width: Math.min(260, parent.width); height: width
                        active: root.wide && root.upNext < 0
                        sourceComponent: LessonArt {
                            objectName: "learn.courseDone"
                            drawing: "courseDone"
                            cubeSize: Learn.cubeSize
                        }
                    }
                }

                AppButton {
                    objectName: "learn.start"
                    visible: root.upNext >= 0
                    anchors.horizontalCenter: parent.horizontalCenter
                    width: Math.min(320, parent.width); height: Math.max(56, implicitHeight)
                    variant: "primary"
                    trailingIcon: "chevron-right"
                    text: root.begun ? qsTrId("common.carryOn") : qsTrId("learn.path.start")
                    onClicked: AppState.openLesson(root.upNext)
                }
                AppButton {
                    objectName: "learn.otherCourse"
                    visible: root.upNext < 0 && !Learn.otherCourseDone
                    anchors.horizontalCenter: parent.horizontalCenter
                    width: Math.min(320, parent.width); height: Math.max(56, implicitHeight)
                    variant: "primary"
                    trailingIcon: "chevron-right"
                    text: root.cube3 ? qsTrId("learn.course.tryCube2") : qsTrId("learn.course.tryCube3")
                    onClicked: Learn.course = root.cube3 ? Learn.Cube2 : Learn.Cube3
                }
                Text {
                    width: parent.width
                    horizontalAlignment: Text.AlignHCenter
                    text: root.aboutWords
                    wrapMode: Text.WordWrap
                    lineHeight: 1.2
                    font.family: Theme.fontHeading; font.pixelSize: Theme.px(14)
                    color: Theme.inkMuted(0.65)
                }
            }
        }
    }
}
