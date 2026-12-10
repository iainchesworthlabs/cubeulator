// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// What a lesson ticked off is met with: a drawing, a few squares of cube colour
// thrown out round it, and the way on. Finishing a course gets a bigger one.
// With less motion (Theme) nothing flies: it is the same picture, still.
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
    readonly property real drawingSize: wholeCourse ? 200 : 130

    color: Theme.paper
    Accessible.role: Accessible.Pane
    Accessible.name: headline

    // 0 to 1 as the squares fly out. Once, and then they stay where they are.
    property real burst: Theme.reducedMotion ? 1 : 0
    NumberAnimation on burst {
        from: 0; to: 1
        duration: root.wholeCourse ? 1400 : 800
        easing.type: Easing.OutCubic
        running: !Theme.reducedMotion
    }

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

            // The picture: decoration, which the words beneath say.
            Item {
                id: picture
                width: parent.width
                height: root.drawingSize * 1.75
                LayoutMirroring.enabled: false
                LayoutMirroring.childrenInherit: true
                Accessible.ignored: true

                Repeater {
                    model: root.wholeCourse ? 40 : 16
                    Rectangle {
                        required property int index
                        // Round the drawing, nearer and further, by a rule: the
                        // still picture is the same one every time.
                        readonly property real angle: index * 2.39996
                        readonly property real reach: root.drawingSize * (0.55 + 0.07 * ((index * 7) % 5))
                        width: 8 + (index % 3) * 4; height: width
                        x: picture.width / 2 + Math.cos(angle) * reach * root.burst - width / 2
                        y: picture.height / 2 + Math.sin(angle) * reach * root.burst - height / 2
                        rotation: ((index * 37) % 90) * root.burst
                        color: [Theme.faceD, Theme.faceR, Theme.faceF, Theme.faceB, Theme.faceL][index % 5]
                    }
                }
                LessonArt {
                    anchors.centerIn: parent
                    width: root.drawingSize; height: width
                    drawing: root.wholeCourse ? "courseDone" : "lessonDone"
                    scale: 0.6 + 0.4 * root.burst
                }
            }

            Text {
                objectName: "lesson.celebrate.headline"
                width: parent.width
                horizontalAlignment: Text.AlignHCenter
                text: root.headline
                wrapMode: Text.WordWrap
                font.family: Theme.fontHeading; font.weight: Font.ExtraBold
                font.pixelSize: root.wholeCourse ? 38 : 32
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
                font.family: Theme.fontHeading; font.pixelSize: 17
                color: Theme.inkMuted(0.75)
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
        message: root.headline + " " + root.line
    }
}
