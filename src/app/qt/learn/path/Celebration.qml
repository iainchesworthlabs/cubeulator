// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// What a lesson ticked off is met with: its drawing, and the way on. Finishing a
// course gets a bigger one. The drawing (LessonArt) bursts open once as it
// appears; with less motion it is the same picture, still.
//
// It covers the lesson until one of its buttons, or back, is pressed.
Rectangle {
    id: root

    // The lesson that has been done, and the one to offer next (-1: none).
    property int lesson: -1
    property int next: -1
    // Every lesson of the course is done, and whether the other course has any
    // left to offer.
    property bool wholeCourse: false
    property bool offerOtherCourse: false

    signal nextChosen()
    signal otherCourseChosen()
    signal pathChosen()

    readonly property bool cube3: Learn.course === Learn.Cube3
    readonly property string headline: !wholeCourse ? qsTrId("learn.lesson.wellDone")
        : cube3 ? qsTrId("learn.course.cube3.done") : qsTrId("learn.course.cube2.done")
    readonly property string line: wholeCourse ? qsTrId("learn.course.allDone")
        : qsTrId("learn.lesson.finished").arg(LessonText.title(lesson))
    readonly property real drawingSize: wholeCourse ? 320 : 240
    // Going on from the cube on the screen to a real one is said here as well
    // as at the top of the next lesson.
    readonly property string cubeNews: next >= 0 && LessonText.onScreen(lesson) && !LessonText.onScreen(next)
        ? qsTrId("learn.lesson.nextOwnCube") : ""

    color: Theme.paper
    Accessible.role: Accessible.Pane
    Accessible.name: headline

    Flickable {
        id: page
        anchors.fill: parent
        contentWidth: width
        contentHeight: Math.max(height, content.height + 2 * Theme.space6)
        clip: true
        boundsBehavior: Flickable.StopAtBounds

        Column {
            id: content
            width: Math.min(440, page.width - 2 * Theme.space6)
            x: (page.width - width) / 2
            y: Math.max(Theme.space6, (page.height - height) / 2)
            spacing: Theme.space3

            // The picture: decoration, which the words beneath say. Smaller
            // where the window is short, so that the buttons are in sight.
            LessonArt {
                objectName: "lesson.celebrate.art"
                anchors.horizontalCenter: parent.horizontalCenter
                width: Math.min(root.drawingSize, parent.width,
                                Math.max(120, page.height - (root.cubeNews === "" ? 270 : 340)))
                height: width
                drawing: root.wholeCourse ? "courseDone" : "lessonDone"
                cubeSize: Learn.cubeSize
            }

            Text {
                objectName: "lesson.celebrate.headline"
                width: parent.width
                horizontalAlignment: Text.AlignHCenter
                text: root.headline
                wrapMode: Text.WordWrap
                font.family: Theme.fontHeading; font.weight: Font.ExtraBold
                font.pixelSize: Theme.px(root.wholeCourse ? 38 : 32)
                color: Theme.ink
                Accessible.role: Accessible.Heading
                Accessible.name: text
            }
            Text {
                width: parent.width
                horizontalAlignment: Text.AlignHCenter
                text: root.line
                wrapMode: Text.WordWrap
                lineHeight: 1.2
                font.family: Theme.fontHeading; font.pixelSize: Theme.px(17)
                color: Theme.inkMuted(0.75)
            }

            Text {
                objectName: "lesson.celebrate.cubeNews"
                visible: text !== ""
                width: parent.width
                horizontalAlignment: Text.AlignHCenter
                text: root.cubeNews
                wrapMode: Text.WordWrap
                lineHeight: 1.2
                font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(20)
                color: Theme.ink
            }

            Item { width: 1; height: Theme.space2 }

            AppButton {
                objectName: "lesson.celebrate.next"
                visible: root.next >= 0
                width: parent.width; height: Math.max(52, implicitHeight)
                variant: "primary"
                text: root.next >= 0 ? qsTrId("learn.lesson.nextNamed").arg(LessonText.title(root.next)) : ""
                trailingIcon: "chevron-right"
                onClicked: root.nextChosen()
            }
            AppButton {
                objectName: "lesson.celebrate.otherCourse"
                visible: root.wholeCourse && root.offerOtherCourse
                width: parent.width; height: Math.max(52, implicitHeight)
                variant: "primary"
                text: root.cube3 ? qsTrId("learn.course.tryCube2") : qsTrId("learn.course.tryCube3")
                trailingIcon: "chevron-right"
                onClicked: root.otherCourseChosen()
            }
            AppButton {
                objectName: "lesson.celebrate.path"
                width: parent.width; height: Math.max(48, implicitHeight)
                // The main thing to do when there is nothing further to offer.
                variant: root.next < 0 && !(root.wholeCourse && root.offerOtherCourse) ? "primary" : "secondary"
                text: qsTrId("learn.lesson.toPath")
                onClicked: root.pathChosen()
            }
        }
    }

    // Said to a screen reader when it appears: nothing else would tell them.
    Announcer {
        objectName: "lesson.celebrate.announcement"
        message: root.headline + " " + root.line + (root.cubeNews === "" ? "" : " " + root.cubeNews)
    }
}
