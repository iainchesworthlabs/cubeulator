// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// Check my cube (docs/design/screens/check.md): the learner shows the camera
// their cube and the app says how they got on. It fills the lesson under the top
// bar while AppState.lessonPanel is "check".
//
// It looks as soon as it opens: AppState.useLessonCamera runs the camera and
// LessonCheck reads what it sees. As soon as there is an answer the camera goes
// off.
//
// There is always a way back, whatever the camera is doing: "Back to the
// lesson" (or "Carry on" when it is done), the Back in the top bar, Esc and the
// system's back. All of them are AppState.closeLessonPanel; the offers of help
// open those panels instead.
Rectangle {
    id: root
    color: Theme.paper

    // Side by side where there is width for it; the camera taking over the
    // screen on a phone; and one above the other in between (an iPad held
    // upright).
    readonly property bool beside: width >= 560 && width > height * 0.9
    readonly property bool takeover: !beside && width < 480
    readonly property int answer: LessonCheck.answer
    readonly property bool looking: answer === LessonCheck.Looking
    // None for the moment before the check starts, and as it ends.
    readonly property bool answered: !looking && answer !== LessonCheck.None

    function lookAgain() {
        LessonCheck.look(Learn.lesson);
        AppState.useLessonCamera("scan");
    }
    function goBack() {
        AppState.closeLessonPanel();
    }
    // "I've done it": the camera is not needed to learn.
    function takeTheirWord() {
        Learn.tick(LessonCheck.lesson);
        AppState.closeLessonPanel();
    }
    function handOver(panel) {
        AppState.useLessonCamera("");
        AppState.openLessonPanel(panel);
    }

    focus: true
    Keys.onEscapePressed: root.goBack()
    Keys.onBackPressed: root.goBack()
    // What had the keyboard went with the view before: the panel takes it, so
    // that Esc still has somewhere to go.
    onAnswerChanged: {
        if (answer !== LessonCheck.None && AppState.lessonPanel === "check")
            root.forceActiveFocus();
    }

    Component.onCompleted: {
        root.forceActiveFocus();
        CheckVisit.begin();
        if (LessonCheck.answer === LessonCheck.None || LessonCheck.lesson !== Learn.lesson) {
            root.lookAgain();
        } else if (LessonCheck.answer === LessonCheck.Looking) {
            // Back from Settings or the permission screen: AppState has the
            // camera on again, unless it was not allowed.
            if (AppState.lessonCamera === "scan")
                LessonCheck.look(Learn.lesson);
            else
                LessonCheck.notAllowed();
        }
    }

    onAnsweredChanged: if (answered && AppState.lessonCamera !== "") AppState.useLessonCamera("")

    Accessible.role: Accessible.Pane
    Accessible.name: qsTrId("learn.check.title")
    Announcer {
        lead: root.looking ? qsTrId("learn.check.looking.title") : ""
        message: root.looking ? CheckWords.looking : CheckWords.answer
        settle: 500
    }

    // The lesson under the panel is not to be pressed through it.
    MouseArea {
        anchors.fill: parent
    }

    Loader {
        anchors.fill: parent
        sourceComponent: root.looking ? lookingView : root.answered ? answerView : null
    }

    Component {
        id: lookingView
        CheckLooking {
            beside: root.beside
            takeover: root.takeover
            onIveDoneIt: root.takeTheirWord()
            onBack: root.goBack()
        }
    }
    Component {
        id: answerView
        CheckAnswer {
            beside: root.beside
            onBack: root.goBack()
            onAgain: root.lookAgain()
            onIveDoneIt: root.takeTheirWord()
            onHelp: root.handOver("help")
            onComeBack: root.handOver("comeBack")
        }
    }
}
