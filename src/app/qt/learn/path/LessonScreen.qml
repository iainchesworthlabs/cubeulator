// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// One lesson: its words, a picture and the cube, with Check, Help and Practise
// over them (docs/design/screens/lesson.md). A stub until package P3 writes it:
// the lesson's title, the way back to the path, and the place the panels go.
//
// The panels are files of their own, one package's each, and which is up is
// AppState.lessonPanel: "check" (CheckPanel), "help" (HelpPanel), "drill"
// (DrillPanel) or "comeBack" (ComeBackPanel), opened with
// AppState.openLessonPanel and closed with AppState.closeLessonPanel.
Rectangle {
    id: root
    color: Theme.paper
    readonly property bool wide: width >= Theme.wideBreakpoint
    readonly property string titleWords: LessonText.title(Learn.lesson)

    // Back closes the panel that is up, and then the lesson.
    function goBack() {
        if (AppState.lessonPanel !== "")
            AppState.closeLessonPanel();
        else
            AppState.closeLesson();
    }

    focus: true
    Component.onCompleted: forceActiveFocus()
    Keys.onEscapePressed: root.goBack()
    Keys.onBackPressed: root.goBack()
    Accessible.role: Accessible.Pane
    Accessible.name: root.titleWords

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

    // Under the bar: the lesson (P3's), and over it the panel that is up.
    Item {
        anchors.top: bar.bottom; anchors.bottom: parent.bottom
        width: parent.width

        Loader {
            objectName: "lesson.panel"
            anchors.fill: parent
            active: AppState.lessonPanel !== ""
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
