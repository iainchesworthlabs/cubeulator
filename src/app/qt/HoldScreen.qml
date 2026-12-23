// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// The step between Carry on and the solve (docs/design/screens/solve.md,
// solve.hold-resume): the cube as it should be at the turn that was reached, how
// to hold it, and whether the one in the hand is the same. Every turn is named
// for a side as held this way, and the cube may have been turned since, so it is
// asked before the first turn and not found out some turns later.
//
// "It does not match" puts what to try in place of the question, with the
// picture still there to compare against: go back a turn, scan the cube again,
// or carry on anyway.
//
// A screen of its own, so that the solve's clock and its keys do not run while
// the question is up.
Rectangle {
    id: root
    color: Theme.paper
    readonly property bool wide: width >= Theme.wideBreakpoint

    // The cube was said not to match: the advice is up.
    property bool differs: false

    // The solution to a 3x3 is worked out again, so it may not be here yet.
    readonly property bool ready: !SolveController.isSolving
    readonly property int size: SolveController.size
    // An odd size has centre stickers, which the words can name; an even one has
    // none, and is held by the colours of its sides.
    readonly property bool hasCentres: size % 2 === 1

    // ---- the words ------------------------------------------------------------
    function digits(n) { return Qt.locale(Qt.uiLanguage).toString(n); }

    function colourWord(name) {
        switch (name) {
        case "White": return qsTrId("colour.word.white");
        case "Yellow": return qsTrId("colour.word.yellow");
        case "Green": return qsTrId("colour.word.green");
        case "Blue": return qsTrId("colour.word.blue");
        case "Orange": return qsTrId("colour.word.orange");
        case "Red": return qsTrId("colour.word.red");
        }
        return "";
    }

    readonly property string sidesLine: qsTrId("solve.holdLine.hold")
        .arg(colourWord(SolveController.sideColours["U"]))
        .arg(colourWord(SolveController.sideColours["F"]))

    // The turn is the one Home and History say was reached. Gone back to the very
    // start there is no turn to carry on from.
    readonly property string title: differs ? qsTrId("solve.lost.title")
        : SolveController.atStart ? qsTrId("solve.hold.title")
        : qsTrId("solve.holdResume.title").arg(digits(SolveController.moveIndex))
    readonly property string body: differs ? qsTrId("solve.lost.body")
        : hasCentres ? qsTrId("solve.holdResume.body")
        : sidesLine + "\n" + qsTrId("solve.hold.match")
    readonly property var steps: differs
        ? [hasCentres ? qsTrId("solve.lost.step1") : sidesLine,
           qsTrId("solve.lost.step2"), qsTrId("solve.lost.step3")]
        : []

    // ---- the cube's colours ---------------------------------------------------
    // Theme's sticker palette is keyed by colour, under names left over from a
    // white-on-top scheme. SolveScreen.qml keeps the same table.
    function colorHex(name) {
        switch (name) {
        case "White": return Theme.faceU;
        case "Yellow": return Theme.faceD;
        case "Green": return Theme.faceF;
        case "Blue": return Theme.faceB;
        case "Orange": return Theme.faceL;
        case "Red": return Theme.faceR;
        }
        return Theme.paper;
    }
    function painted(stickers) {
        var out = {};
        for (var side in stickers)
            out[side] = stickers[side].map(function (name) { return root.colorHex(name); });
        return out;
    }

    // ---- what can be done -------------------------------------------------------
    function carryOn() {
        if (ready)
            AppState.startResumed();
    }
    function showAdvice() {
        differs = true;
        // The button that was pressed has gone.
        forceActiveFocus();
    }
    function compareAgain() {
        differs = false;
        forceActiveFocus();
    }
    // The picture goes back a turn, and is compared again.
    function goBackOneTurn() {
        SolveController.previousMove();
        compareAgain();
    }
    // Back is one level at a time: the advice, then Home. The solve is kept.
    function leave() {
        if (differs)
            compareAgain();
        else
            AppState.goLaunch();
    }

    // The keys that make the next turn on the solve screen say that it matches.
    // With the advice up they do nothing: none of its answers is the usual one.
    // Not a key still held down from pressing Carry on, which would answer the
    // question before it was read.
    function answerByKey(event) {
        event.accepted = true;
        if (!event.isAutoRepeat && !differs)
            carryOn();
    }

    focus: true
    Component.onCompleted: forceActiveFocus()
    Keys.onEscapePressed: leave()
    // Android's back key.
    Keys.onBackPressed: leave()
    Keys.onRightPressed: (event) => root.answerByKey(event)
    Keys.onSpacePressed: (event) => root.answerByKey(event)
    Keys.onReturnPressed: (event) => root.answerByKey(event)
    Keys.onEnterPressed: (event) => root.answerByKey(event)

    Accessible.role: Accessible.Pane
    Accessible.name: ready ? title : qsTrId("solve.solving")
    Announcer {
        message: root.ready ? [root.title, root.body].concat(root.steps).join(" ")
                            : qsTrId("solve.solving")
    }

    // ---- header -------------------------------------------------------------
    Item {
        id: header
        width: parent.width
        height: Math.max(64, back.height + 2 * Theme.space2)

        AppButton {
            id: back
            objectName: "hold.back"
            anchors.left: parent.left; anchors.leftMargin: Theme.space3
            anchors.verticalCenter: parent.verticalCenter
            maxWidth: parent.width - 2 * Theme.space3
            variant: "ghost"; leadingIcon: "chevron-left"
            text: qsTrId("common.back")
            onClicked: root.leave()
        }
        Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 2; color: Theme.divider }
    }

    Text {
        visible: !root.ready
        anchors.centerIn: parent
        text: qsTrId("solve.solving")
        font.family: Theme.fontHeading; font.pixelSize: Theme.px(14)
        color: Theme.ink
        Accessible.ignored: true
    }

    // ---- the cube -----------------------------------------------------------
    // Over the words, narrow; beside them, wide. Narrow, the words and the
    // buttons have what they need first, down to the smallest cube that can still
    // be compared; past that the words scroll.
    Item {
        id: cubePane
        visible: root.ready
        readonly property real cubeLeast: 150
        readonly property real room: root.height - header.height
        anchors.left: parent.left
        anchors.top: header.bottom
        width: root.wide ? parent.width - panel.width : parent.width
        height: root.wide ? room
                          : Math.max(cubeLeast, Math.min(room - panel.need, width))

        Loader {
            anchors.centerIn: parent
            width: Math.max(0, Math.min(parent.width, parent.height, 560) - 2 * Theme.space2)
            height: width
            sourceComponent: root.size === 3 ? cube3Component : cubeNComponent
        }
        Component {
            id: cube3Component
            Cube3DView {
                objectName: "hold.cube"
                // The picture is what the title and the words are about.
                Accessible.role: Accessible.Graphic
                Accessible.name: root.title
                // Drag it to look round the back; let go and it comes home.
                interactive: true
                dragTurnsView: true
                autoRotate: false
                // The colours are matched against a real cube.
                evenLight: true
                shaderStyle: SettingsState.shaderStyleIndex
                homeRotation: Qt.vector3d(0, 0, 0)
                viewPitch: 24
                viewYaw: -32
                faceletColors: root.painted(SolveController.stickers)
            }
        }
        Component {
            id: cubeNComponent
            CubeNView {
                objectName: "hold.cube"
                Accessible.role: Accessible.Graphic
                Accessible.name: root.title
                interactive: true
                dragTurnsView: true
                autoRotate: false
                evenLight: true
                shaderStyle: SettingsState.shaderStyleIndex
                homeRotation: Qt.vector3d(0, 0, 0)
                viewPitch: 24
                viewYaw: -32
                faceletColors: root.painted(SolveController.stickers)
            }
        }
    }

    // ---- the words and the buttons --------------------------------------------
    Rectangle {
        id: panel
        visible: root.ready
        // Anchored, and not placed at an x, which does not mirror.
        anchors.right: parent.right
        y: root.wide ? header.height : cubePane.y + cubePane.height
        width: root.wide ? Math.min(400, Math.round(parent.width * 0.46)) : parent.width
        height: parent.height - y
        color: root.wide ? Theme.surface : "transparent"

        readonly property real margin: root.wide ? Theme.space6 : Theme.space4
        readonly property real buttonsNeed: buttons.height + Theme.space4 + margin
        readonly property real need: margin + wordsColumn.height + buttonsNeed

        Flickable {
            id: words
            anchors.left: parent.left; anchors.right: parent.right
            anchors.leftMargin: panel.margin; anchors.rightMargin: panel.margin
            // Wide there is room to spare, and the words stand in the middle of it.
            y: panel.margin + (root.wide ? Math.max(0, (panel.height - panel.need) / 2) : 0)
            height: Math.max(0, Math.min(wordsColumn.height,
                                         panel.height - panel.margin - panel.buttonsNeed))
            contentWidth: width
            contentHeight: wordsColumn.height
            clip: true
            boundsBehavior: Flickable.StopAtBounds
            interactive: contentHeight > height + 0.5

            Column {
                id: wordsColumn
                width: words.width
                spacing: Theme.space3

                Text {
                    objectName: "hold.title"
                    width: parent.width
                    text: root.title
                    wrapMode: Text.Wrap
                    font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(22)
                    color: Theme.ink
                    Accessible.role: Accessible.Heading
                    Accessible.name: text
                }
                Text {
                    width: parent.width
                    text: root.body
                    wrapMode: Text.Wrap
                    font.family: Theme.fontHeading; font.pixelSize: Theme.px(15)
                    color: Theme.ink
                    Accessible.role: Accessible.StaticText
                    Accessible.name: text
                }
                Repeater {
                    model: root.steps
                    delegate: Item {
                        id: step
                        required property int index
                        required property string modelData
                        width: wordsColumn.width
                        height: stepWords.height
                        Accessible.role: Accessible.StaticText
                        Accessible.name: stepNumber.text + " " + modelData

                        Text {
                            id: stepNumber
                            anchors.left: parent.left
                            width: Theme.px(24)
                            text: root.digits(step.index + 1)
                            font.family: Theme.fontMono; font.pixelSize: Theme.px(15)
                            color: Theme.accentOnPage
                            Accessible.ignored: true
                        }
                        Text {
                            id: stepWords
                            anchors.left: stepNumber.right; anchors.right: parent.right
                            text: step.modelData
                            wrapMode: Text.Wrap
                            font.family: Theme.fontHeading; font.pixelSize: Theme.px(14)
                            color: Theme.ink
                            Accessible.ignored: true
                        }
                    }
                }
            }
        }
        // Where the words are in what there is, when there is more than shows.
        Rectangle {
            visible: words.interactive
            anchors.right: parent.right; anchors.rightMargin: 2
            y: words.y + words.height * words.visibleArea.yPosition
            width: 3
            height: words.height * words.visibleArea.heightRatio
            color: Theme.divider
        }

        Column {
            id: buttons
            anchors.left: parent.left; anchors.right: parent.right
            anchors.leftMargin: panel.margin; anchors.rightMargin: panel.margin
            y: words.y + words.height + Theme.space4
            spacing: Theme.space2

            AppButton {
                objectName: "hold.matches"
                visible: !root.differs
                width: parent.width
                // The one large target: both hands are about to be on the cube.
                height: Math.max(64, implicitHeight)
                block: true
                variant: "primary"
                text: qsTrId("solve.matches")
                onClicked: root.carryOn()
            }
            AppButton {
                objectName: "hold.differs"
                visible: !root.differs
                width: parent.width
                block: true
                variant: "secondary"
                text: qsTrId("solve.differs")
                onClicked: root.showAdvice()
            }

            AppButton {
                objectName: "hold.goBack"
                visible: root.differs
                enabled: !SolveController.atStart
                width: parent.width
                block: true
                variant: "primary"
                text: qsTrId("solve.lost.goBack")
                onClicked: root.goBackOneTurn()
            }
            AppButton {
                objectName: "hold.rescan"
                visible: root.differs
                width: parent.width
                block: true
                variant: "secondary"
                text: qsTrId("solve.lost.rescan")
                onClicked: AppState.rescan()
            }
            AppButton {
                objectName: "hold.carryOn"
                visible: root.differs
                width: parent.width
                block: true
                variant: "ghost"
                text: qsTrId("solve.lost.carryOn")
                onClicked: root.carryOn()
            }
        }
    }
}
