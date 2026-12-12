// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// Help with the cube in view: which piece, the idea, Show me, and that it is
// done.
//
// Narrow, the cube is above the words; wide (`beside`), the words are beside it.
// The buttons stay at the bottom, under the thumbs, and the words scroll if they
// must. In Show me with the learner's own cube the camera is next to the picture
// of the cube (or above it, in a tall space), so that both are in view and
// neither covers the other. With the cube on screen, that is the cube they turn.
Item {
    id: root

    property bool beside: false
    // "I've done it", or carrying on from a lesson already done.
    signal finished()

    readonly property int stage: LessonHelp.stage
    readonly property bool pointing: stage === LessonHelp.WhichPiece
    readonly property bool explaining: stage === LessonHelp.Idea
    readonly property bool showing: stage === LessonHelp.ShowMe
    readonly property bool done: stage === LessonHelp.Done
    readonly property bool onScreen: LessonHelp.onScreen
    // The learner turns the cube on screen.
    readonly property bool turning: showing && onScreen
    // The camera is following the turns.
    readonly property bool following: showing && !onScreen && LessonHelp.canFollow
                                      && !LessonHelp.cameraRefused && DirectScan.cameraError === ""

    readonly property real margin: beside ? Theme.space6 : Theme.space4
    readonly property real wordsWidth: beside ? Math.round(Math.min(440, Math.max(300, width * 0.46)))
                                              : width
    // Narrow, the turns get more of the height than the words about them.
    readonly property real stageHeight: beside ? height
        : Math.round(Math.max(150, Math.min(showing ? height * 0.48 : Math.min(width, height * 0.36),
                                            height - actions.height - 170)))

    // How many turns one go at the pattern is, to say which go this is.
    function patternLength(pattern) {
        switch (pattern) {
        case "lift":
        case "twist": return 4;
        case "door": return 6;
        case "slideRight":
        case "slideLeft":
        case "fish":
        case "chase": return 8;
        }
        return 0;
    }
    readonly property int goes: {
        const length = patternLength(LessonHelp.pattern);
        return length > 0 ? Math.max(1, Math.round(LessonHelp.turns.length / length)) : 0;
    }
    readonly property string patternWords: {
        if (LessonHelp.pattern === "")
            return "";
        const name = LessonText.patternName(LessonHelp.pattern);
        if (goes < 2)
            return name;
        const go = Math.floor(LessonHelp.turnIndex / patternLength(LessonHelp.pattern)) + 1;
        return qsTrId("learn.help.patternRound").arg(name)
            .arg(HelpWords.digits(Math.min(go, goes))).arg(HelpWords.digits(goes));
    }
    readonly property string progressWords: showing
        ? qsTrId("learn.help.turnOf").arg(HelpWords.digits(LessonHelp.turnIndex + 1))
              .arg(HelpWords.digits(LessonHelp.turns.length))
        : ""

    // ---- what the camera makes of it ---------------------------------------
    readonly property bool wrongTurn: following && LessonHeld.sight === "wrong"
    readonly property bool mismatch: following && LessonHeld.sight === "unknown"
    readonly property bool heldAnotherWay: following && LessonHeld.seen && LessonHelp.frontColour !== ""
        && (LessonHeld.front !== LessonHelp.holdFront || LessonHeld.up !== LessonHelp.holdUp)
    // A step that puts right a turn of the whole cube is about to start: what
    // happened is said, and how to hold the cube for it.
    readonly property bool slipped: showing && LessonHelp.kind === LessonHelp.WholeCube
                                    && LessonHelp.turnIndex === 0
    readonly property string holdFirst: !slipped ? (showing && LessonHelp.turnedRound
                                                    ? HelpWords.turnRound : "")
        : onScreen ? qsTrId("learn.help.screenTurned") : HelpWords.hold
    // Something is not as asked, and has to be put right.
    readonly property bool problem: showing && (LessonHelp.offTrack || wrongTurn || mismatch)
    readonly property string statusWords: {
        if (!showing)
            return "";
        if (LessonHelp.offTrack)
            return qsTrId("learn.help.strayed");
        if (LessonHelp.halfDone)
            return qsTrId("learn.help.onceMore");
        if (onScreen)
            return qsTrId("learn.help.screenTurn");
        if (!following)
            return qsTrId("learn.help.camera.off");
        if (DirectScan.frameSeq === 0)
            return qsTrId("learn.help.scan.starting");
        if (wrongTurn) {
            const side = LessonHeld.wrongSide;
            return side === LessonSolve.currentMoveFace
                ? qsTrId("learn.help.camera.wrongWay")
                : qsTrId("learn.help.camera.wrongSide").arg(HelpWords.place(LessonHeld.places[side]));
        }
        if (mismatch)
            return qsTrId("learn.help.camera.mismatch");
        if (LessonHeld.sight === "unsure")
            return qsTrId("learn.help.camera.unsure");
        if (LessonHeld.sight === "matched") {
            // Seen held some other way round: the words are for this one.
            if (heldAnotherWay)
                return HelpWords.hold;
            return LessonHeld.moveHidden ? qsTrId("learn.help.camera.hidden")
                                         : qsTrId("learn.help.camera.following");
        }
        return qsTrId("learn.help.camera.show");
    }

    // The whole of what is on show, for read aloud and a screen reader.
    readonly property string spoken: {
        var said = [];
        if (pointing)
            said = [HelpWords.earlier, HelpWords.piece, HelpWords.find, HelpWords.hold];
        else if (explaining)
            said = [HelpWords.idea,
                    HelpWords.pattern !== "" ? LessonText.patternName(HelpWords.pattern) : "",
                    HelpWords.pattern !== "" ? LessonText.patternMoves(HelpWords.pattern) : ""];
        else if (showing)
            said = [slipped ? HelpWords.piece : "", holdFirst,
                    HelpWords.turn(LessonHelp.turn), progressWords,
                    problem ? statusWords : ""];
        else if (done)
            said = [qsTrId("learn.help.done.title"),
                    qsTrId("learn.help.done.body").arg(LessonText.title(LessonHelp.lesson))];
        return said.filter(part => part !== "")
            .map(part => /[.?!:。？！：]$/.test(part) ? part : part + ".").join(" ");
    }

    // ---- turning ------------------------------------------------------------
    // A turn being shown on the cube, to be taken when it lands: 1 for the next,
    // -1 for back one.
    property int pending: 0
    onStageChanged: pending = 0

    function shownCube() {
        return turning ? turnable.item : cubeLoader.item;
    }
    function land() {
        const cube = shownCube();
        if (!cube)
            return;
        if (turning)
            cube.landAll();
        else
            cube.finishPlaying();
    }
    function show(turn) {
        const cube = shownCube();
        if (!cube)
            return false;
        return turning ? cube.playMove(turn.charAt(0), Number(turn.charAt(1))) : cube.play(turn);
    }
    function next() {
        if (!showing)
            return;
        land(); // a turn still going lands first
        if (!showing || LessonHelp.turn === "")
            return;
        pending = 1;
        if (!show(LessonHelp.turn))
            landed();
    }
    function back() {
        if (!showing)
            return;
        land();
        if (!showing || !LessonHelp.canGoBack)
            return;
        // A turn half made, or one not asked for, is just taken off.
        if (LessonHelp.offTrack || LessonHelp.halfDone || LessonHelp.turnIndex === 0) {
            LessonHelp.back();
            return;
        }
        const last = LessonHelp.turns[LessonHelp.turnIndex - 1];
        pending = -1;
        if (!show(last.charAt(0) + (4 - Number(last.charAt(1)))))
            landed();
    }
    function landed() {
        const step = pending;
        pending = 0;
        if (step > 0)
            LessonHelp.advance();
        else if (step < 0)
            LessonHelp.back();
    }

    // The camera saw the turn made. If a press got there first and the layer is
    // already turning, that turn is this one.
    Connections {
        target: LessonHeld
        enabled: root.following
        function onMoveSeen() {
            if (camera.item)
                camera.item.flash();
            if (root.pending === 0)
                root.next();
        }
    }

    // The keys, while Show me is up: Right, Space or Enter for the next turn,
    // Left for back one, and on the cube on screen its own letters.
    function handleKey(event) {
        if (!showing || (event.modifiers & (Qt.ControlModifier | Qt.AltModifier | Qt.MetaModifier)))
            return;
        if (event.key === Qt.Key_Right || event.key === Qt.Key_Space
                || event.key === Qt.Key_Return || event.key === Qt.Key_Enter) {
            event.accepted = true;
            if (!event.isAutoRepeat)
                next();
            return;
        }
        if (event.key === Qt.Key_Left) {
            event.accepted = true;
            back();
            return;
        }
        const side = event.key === Qt.Key_U ? "U" : event.key === Qt.Key_D ? "D"
                   : event.key === Qt.Key_L ? "L" : event.key === Qt.Key_R ? "R"
                   : event.key === Qt.Key_F ? "F" : event.key === Qt.Key_B ? "B" : "";
        if (side !== "" && turning && turnable.item) {
            event.accepted = true;
            if (!event.isAutoRepeat)
                turnable.item.chooseTurn(side + ((event.modifiers & Qt.ShiftModifier) ? 3 : 1));
        }
    }

    // ---- the cube, and the camera -------------------------------------------
    Rectangle {
        id: stageArea
        objectName: "help.stage"
        x: root.beside ? root.wordsWidth : 0
        width: root.width - x
        height: root.stageHeight
        color: root.beside ? Theme.surface : "transparent"

        // The camera and the picture share the room: side by side, or one
        // above the other where the room is tall.
        readonly property bool across: root.following && width >= height * 0.9
        readonly property bool stacked: root.following && !across

        Loader {
            id: camera
            active: root.following
            width: stageArea.across ? Math.round(stageArea.width / 2) : stageArea.width
            height: stageArea.stacked ? Math.round(stageArea.height / 2) : stageArea.height
            sourceComponent: HelpCamera { following: true }
        }
        Tag {
            objectName: "help.yourCube"
            visible: root.following
            x: Theme.space2; y: Theme.space2
            maxWidth: camera.width - 2 * Theme.space2
            text: qsTrId("learn.help.yourCube")
        }

        Item {
            id: cubeBox
            visible: !root.turning
            x: stageArea.across ? Math.round(stageArea.width / 2) : 0
            y: stageArea.stacked ? Math.round(stageArea.height / 2) : 0
            width: stageArea.width - x
            height: stageArea.height - y
            // What the picture is, so that it is not taken for the cube to turn.
            readonly property string label: root.following ? qsTrId("learn.help.copyThis")
                : !root.onScreen && !root.done ? qsTrId("learn.help.picture") : ""
            readonly property real labelRoom: label !== "" ? pictureTag.height + Theme.space1 : 0

            Loader {
                id: cubeLoader
                active: !root.turning
                readonly property real pad: root.beside ? Theme.space4 : Theme.space1
                width: Math.max(0, Math.min(520, cubeBox.width - 2 * pad,
                                            cubeBox.height - cubeBox.labelRoom - 2 * pad))
                height: width
                anchors.horizontalCenter: parent.horizontalCenter
                y: Math.round((cubeBox.height - cubeBox.labelRoom - height) / 2)
                sourceComponent: HelpCube {
                    guide: root.showing ? LessonHelp.turn : ""
                    description: root.showing ? HelpWords.turn(LessonHelp.turn) : HelpWords.piece
                    onMovePlayed: root.landed()
                }
            }
            Tag {
                id: pictureTag
                objectName: "help.pictureTag"
                visible: cubeBox.label !== ""
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.bottom: parent.bottom; anchors.bottomMargin: Theme.space1
                maxWidth: cubeBox.width - 2 * Theme.space1
                text: cubeBox.label
            }
        }

        Loader {
            id: turnable
            active: root.turning
            anchors.fill: parent
            anchors.margins: root.beside ? Theme.space4 : 0
            sourceComponent: TurnableCube {
                id: onScreenCube
                objectName: "help.turnable"
                size: LessonHelp.cube.size ?? 3
                faceletColors: {
                    const colours = LessonHelp.cube.colours;
                    if (colours === undefined)
                        return null;
                    var out = {};
                    for (var side in colours)
                        out[side] = colours[side].map(name => colourOf(name));
                    return out;
                }
                onTurned: (face, turns) => LessonHelp.turnMade(face, turns)
                onMovePlayed: root.landed()

                function colourOf(name) {
                    switch (name) {
                    case "White": return Theme.faceU;
                    case "Yellow": return Theme.faceD;
                    case "Green": return Theme.faceF;
                    case "Blue": return Theme.faceB;
                    case "Orange": return Theme.faceL;
                    }
                    return Theme.faceR;
                }
                // The layer to turn leans the way it goes, as it does for a
                // turn button under the pointer.
                function lean() {
                    preview = LessonHelp.turn;
                }
                Component.onCompleted: lean()
                Connections {
                    target: LessonHelp
                    function onTurnChanged() { onScreenCube.lean(); }
                }
            }
        }
    }

    // ---- the words ----------------------------------------------------------
    component Body: Text {
        wrapMode: Text.WordWrap
        lineHeight: 1.2
        font.family: Theme.fontHeading; font.pixelSize: Theme.px(17)
        color: Theme.ink
    }
    component Strong: Text {
        wrapMode: Text.WordWrap
        font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(20)
        color: Theme.ink
    }
    // A few words on a picture, saying what it is.
    component Tag: Rectangle {
        property alias text: tagWords.text
        property real maxWidth: 200
        width: Math.min(tagWords.implicitWidth + 2 * Theme.space3, Math.max(0, maxWidth))
        height: tagWords.implicitHeight + Theme.space2
        radius: height / 2
        color: Theme.paper
        border.width: 1
        border.color: Theme.outline
        Text {
            id: tagWords
            anchors.centerIn: parent
            width: Math.min(implicitWidth, parent.width - 2 * Theme.space2)
            horizontalAlignment: Text.AlignHCenter
            fontSizeMode: Text.HorizontalFit; minimumPixelSize: Theme.px(9)
            font.family: Theme.fontHeading; font.weight: Font.Bold; font.pixelSize: Theme.px(13)
            color: Theme.ink
        }
    }
    // Something to notice: tinted, with a bar at the side.
    component Notice: Rectangle {
        property alias text: noticeWords.text
        property alias wordsName: noticeWords.objectName
        visible: text !== ""
        height: noticeWords.implicitHeight + 2 * Theme.space2
        color: Theme.accent100
        Rectangle { width: 4; height: parent.height; color: Theme.accent; anchors.left: parent.left }
        Text {
            id: noticeWords
            x: Theme.space4; y: Theme.space2
            width: parent.width - Theme.space4 - Theme.space3
            wrapMode: Text.WordWrap
            font.family: Theme.fontHeading; font.weight: Font.Bold; font.pixelSize: Theme.px(15)
            color: Theme.ink
        }
    }

    Flickable {
        id: words
        objectName: "help.words"
        y: root.beside ? 0 : root.stageHeight
        width: root.wordsWidth
        height: Math.max(0, actions.y - y)
        contentWidth: width
        contentHeight: column.height + column.y + Theme.space3
        clip: true
        boundsBehavior: Flickable.StopAtBounds
        // A new layer, or a new turn's words, are read from the top.
        readonly property int stageShown: root.stage
        onStageShownChanged: contentY = 0

        Column {
            id: column
            width: Math.min(480, words.width - 2 * root.margin)
            x: Math.round((words.width - width) / 2)
            y: root.beside ? root.margin : Theme.space3
            spacing: Theme.space3

            // The three layers, and which this is: by weight and a heavier
            // line, not by colour alone.
            Row {
                id: layers
                // On a phone the turns need the room, and say where one is.
                visible: !root.done && (!root.showing || root.beside)
                width: parent.width
                spacing: Theme.space2
                readonly property int current: root.pointing ? 0 : root.explaining ? 1 : 2
                readonly property var names: [qsTrId("learn.help.whichPiece"), qsTrId("learn.help.idea"),
                                              qsTrId("learn.help.showMe")]
                Accessible.role: Accessible.Heading
                Accessible.name: names[current]
                Repeater {
                    model: 3
                    Column {
                        id: layer
                        required property int index
                        readonly property bool here: index === layers.current
                        width: Math.floor((layers.width - 2 * layers.spacing) / 3)
                        spacing: 4
                        Text {
                            width: parent.width
                            text: HelpWords.digits(layer.index + 1) + ". " + layers.names[layer.index]
                            fontSizeMode: Text.HorizontalFit; minimumPixelSize: Theme.px(9)
                            font.family: Theme.fontHeading; font.pixelSize: Theme.px(13)
                            font.weight: layer.here ? Font.ExtraBold : Font.Normal
                            color: layer.here ? Theme.ink : Theme.inkMuted(0.6)
                            Accessible.ignored: true
                        }
                        Rectangle {
                            width: parent.width
                            height: layer.here ? 4 : 1
                            color: layer.here ? Theme.accent : Theme.divider
                        }
                    }
                }
            }

            Notice {
                width: parent.width
                wordsName: "help.earlier"
                text: root.pointing || root.showing ? HelpWords.earlier : ""
            }

            // 3. Show me. What has gone wrong, or has to happen first, is
            // above the turn, where it is seen.
            Body {
                objectName: "help.nextPiece"
                visible: root.showing && LessonHelp.stepsDone > 0 && LessonHelp.turnIndex === 0
                         && !root.problem && !root.slipped
                width: parent.width
                text: qsTrId("learn.help.nextPiece")
            }
            Notice {
                width: parent.width
                wordsName: "help.problem"
                text: root.problem ? root.statusWords : ""
            }
            Notice {
                width: parent.width
                wordsName: "help.wholeCube"
                text: root.slipped ? HelpWords.piece : ""
            }
            Notice {
                width: parent.width
                wordsName: "help.turnRound"
                text: root.holdFirst
            }
            // The turn to make, and on which cube.
            Rectangle {
                visible: root.showing
                width: parent.width
                height: Math.max(92, turnWords.implicitHeight + 2 * Theme.space3)
                color: "transparent"
                border.width: 2
                border.color: LessonHelp.offTrack ? Theme.accent : Theme.outline
                TurnArrow {
                    id: turnArrow
                    anchors.left: parent.left; anchors.leftMargin: Theme.space3
                    anchors.verticalCenter: parent.verticalCenter
                    width: 48; height: 48
                    strokeWidth: 4
                    kind: root.showing ? HelpWords.arrow(LessonHelp.turn) : "right"
                }
                Column {
                    id: turnWords
                    anchors.left: turnArrow.right; anchors.leftMargin: Theme.space4
                    anchors.right: parent.right; anchors.rightMargin: Theme.space3
                    anchors.verticalCenter: parent.verticalCenter
                    spacing: 2
                    Text {
                        objectName: "help.where"
                        width: parent.width
                        text: root.onScreen ? qsTrId("learn.help.onTheScreen")
                                            : qsTrId("learn.help.onYourCube")
                        wrapMode: Text.WordWrap
                        font.capitalization: Font.AllUppercase
                        font.family: Theme.fontHeading; font.weight: Font.Bold
                        font.pixelSize: Theme.px(13); font.letterSpacing: 1.2
                        color: root.onScreen ? Theme.detected : Theme.accentOnPage
                    }
                    Strong {
                        objectName: "help.turn"
                        width: parent.width
                        font.pixelSize: Theme.px(24)
                        text: root.showing ? HelpWords.turn(LessonHelp.turn) : ""
                    }
                    Body {
                        objectName: "help.progress"
                        width: parent.width
                        font.pixelSize: Theme.px(13)
                        color: Theme.inkMuted(0.7)
                        text: root.patternWords !== "" ? root.progressWords + " · " + root.patternWords
                                                       : root.progressWords
                    }
                }
            }
            Body {
                objectName: "help.status"
                visible: root.showing && !root.problem
                width: parent.width
                font.pixelSize: Theme.px(15)
                text: root.statusWords
            }
            // The camera has been closed since it read the cube: it can watch
            // again once it has read it again.
            Body {
                objectName: "help.offerCamera"
                visible: root.showing && !root.onScreen && !root.following
                         && !LessonHelp.cameraRefused
                width: parent.width
                font.pixelSize: Theme.px(15)
                color: Theme.inkMuted(0.75)
                text: qsTrId("learn.help.camera.offer")
            }

            // 1. Which piece, and 2. how to do it.
            Strong {
                objectName: "help.hint"
                visible: root.pointing || root.explaining
                width: parent.width
                text: root.pointing ? HelpWords.piece : HelpWords.idea
            }

            // Done.
            Rectangle {
                visible: root.done
                width: 64; height: 64; radius: 32
                anchors.horizontalCenter: parent.horizontalCenter
                color: Theme.detected
                Icon { anchors.centerIn: parent; width: 34; height: 34; name: "check"; strokeWidth: 3.5; color: "#FFFFFF" }
            }
            Strong {
                objectName: "help.heading"
                visible: root.done
                width: parent.width
                horizontalAlignment: Text.AlignHCenter
                font.pixelSize: Theme.px(28)
                text: qsTrId("learn.help.done.title")
                Accessible.role: Accessible.Heading
                Accessible.name: text
            }
            Body {
                objectName: "help.body"
                visible: root.done
                width: parent.width
                horizontalAlignment: Text.AlignHCenter
                text: root.done ? qsTrId("learn.help.done.body").arg(LessonText.title(LessonHelp.lesson)) : ""
            }

            // Read aloud, after the words that matter most, so that it is seen
            // without scrolling. To a learner who is read to, each turn is read
            // as it comes.
            SpeakButton {
                objectName: "help.speak"
                anchors.horizontalCenter: root.done ? parent.horizontalCenter : undefined
                words: root.spoken
            }

            Body {
                objectName: "help.find"
                visible: root.pointing
                width: parent.width
                text: HelpWords.find
            }

            // 2. The idea: a drawing, and the move to remember.
            LessonArt {
                objectName: "help.art"
                visible: root.explaining && drawing !== ""
                drawing: root.explaining ? HelpWords.drawing : ""
                cubeSize: LessonHelp.cube.size ?? 3
                anchors.horizontalCenter: parent.horizontalCenter
                width: Math.min(parent.width, 130); height: width
            }
            Row {
                objectName: "help.pattern"
                visible: root.explaining && HelpWords.pattern !== ""
                width: parent.width
                spacing: Theme.space3
                Rectangle { width: 4; height: patternText.height; color: Theme.accent }
                Column {
                    id: patternText
                    width: parent.width - 4 - Theme.space3
                    spacing: 2
                    Strong {
                        width: parent.width
                        font.pixelSize: Theme.px(17)
                        text: HelpWords.pattern !== "" ? LessonText.patternName(HelpWords.pattern) : ""
                    }
                    Body {
                        width: parent.width
                        font.pixelSize: Theme.px(15)
                        // One turn to a line, numbered, as the lesson lists them.
                        text: HelpWords.pattern === "" ? "" : LessonText.patternTurns(HelpWords.pattern)
                            .map((turn, i) => HelpWords.digits(i + 1) + ". " + turn).join("
")
                    }
                    Body {
                        width: parent.width
                        font.pixelSize: Theme.px(15)
                        color: Theme.inkMuted(0.75)
                        text: HelpWords.pattern !== "" ? LessonText.patternTrick(HelpWords.pattern) : ""
                    }
                }
            }

            // Half way through the Twist the cube looks broken.
            Body {
                objectName: "help.warning"
                visible: root.showing && LessonHelp.pattern === "twist"
                width: parent.width
                font.pixelSize: Theme.px(15)
                color: Theme.inkMuted(0.75)
                text: LessonText.warning(Learn.TwistCorners3)
            }

            Body {
                objectName: "help.hold"
                visible: text !== "" && (root.pointing || root.explaining
                                         || (root.showing && root.holdFirst === ""
                                             && !root.heldAnotherWay))
                width: parent.width
                font.pixelSize: Theme.px(15)
                color: Theme.inkMuted(0.75)
                text: HelpWords.hold
            }
            // Why the camera light is still on.
            Body {
                objectName: "help.cameraOn"
                visible: (root.pointing || root.explaining) && LessonHelp.canFollow
                         && !LessonHelp.cameraRefused
                width: parent.width
                font.pixelSize: Theme.px(15)
                color: Theme.inkMuted(0.75)
                text: qsTrId("learn.help.camera.staysOn")
            }
            Body {
                objectName: "help.notLikeThis"
                visible: root.pointing && !root.onScreen
                width: parent.width
                font.pixelSize: Theme.px(15)
                color: Theme.inkMuted(0.75)
                text: qsTrId("learn.help.notLikeThis")
            }
        }
    }

    // ---- the buttons --------------------------------------------------------
    Item {
        id: actions
        anchors.bottom: parent.bottom
        width: root.wordsWidth
        height: buttons.height + 2 * Theme.space3

        Rectangle { width: parent.width; height: 2; color: Theme.divider }

        Column {
            id: buttons
            width: Math.min(480, parent.width - 2 * root.margin)
            anchors.horizontalCenter: parent.horizontalCenter
            y: Theme.space3
            spacing: Theme.space2

            // The one to press: one step further.
            AppButton {
                objectName: "help.idea"
                visible: root.pointing
                width: parent.width; height: Math.max(56, implicitHeight)
                trailingIcon: "chevron-right"
                text: qsTrId("learn.help.idea")
                onClicked: LessonHelp.deeper()
            }
            AppButton {
                objectName: "help.showMe"
                visible: root.explaining
                width: parent.width; height: Math.max(56, implicitHeight)
                trailingIcon: "chevron-right"
                text: qsTrId("learn.help.showMe")
                onClicked: LessonHelp.deeper()
            }
            AppButton {
                objectName: "help.done"
                visible: root.done
                width: parent.width; height: Math.max(56, implicitHeight)
                leadingIcon: Learn.lessonTicked ? "" : "check"
                text: Learn.lessonTicked ? qsTrId("common.carryOn") : qsTrId("learn.lesson.iveDoneIt")
                onClicked: root.finished()
            }
            // Going back, and on: Next turn is the bigger, under the thumb.
            Row {
                visible: root.showing
                spacing: Theme.space2
                AppButton {
                    id: backOne
                    objectName: "help.back"
                    enabled: LessonHelp.canGoBack
                    // (No arrow: with one its words run to three lines beside
                    // a desktop's cube.)
                    width: Math.round((buttons.width - Theme.space2) * 0.44)
                    height: Math.max(64, implicitHeight, nextTurn.implicitHeight)
                    variant: "secondary"
                    text: qsTrId("learn.help.back")
                    onClicked: root.back()
                }
                AppButton {
                    id: nextTurn
                    objectName: "help.next"
                    width: buttons.width - Theme.space2 - backOne.width
                    height: Math.max(64, implicitHeight, backOne.implicitHeight)
                    trailingIcon: "chevron-right"
                    text: qsTrId("learn.help.next")
                    onClicked: root.next()
                }
            }
            AppButton {
                objectName: "help.another"
                visible: root.done && root.onScreen
                width: parent.width; height: Math.max(48, implicitHeight)
                variant: "secondary"
                leadingIcon: "refresh"
                text: qsTrId("learn.help.done.another")
                onClicked: LessonHelp.useScreenCube()
            }
            AppButton {
                objectName: "help.rescan"
                visible: !root.onScreen
                width: parent.width; height: Math.max(44, implicitHeight)
                variant: "ghost"
                leadingIcon: "camera"
                text: qsTrId("learn.help.scanAgain")
                onClicked: LessonHelp.scan()
            }
        }
    }
}
