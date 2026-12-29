// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// The solve screen: the cube as it stands, in 3D, with the layer the next
// move turns nudging the way it has to go.
//
// The 3D cube on screen is the cube in the hand: never mirrored, and turned the
// way the hold line at the top says it is held. Every move is shown on it by
// moving the layer itself, so nobody has to read notation to follow along.
Rectangle {
    id: root
    color: Theme.paper
    readonly property bool wide: width >= Theme.wideBreakpoint

    // One entry per cube::solver::Stage (Cross, WhiteCorners, MiddleEdges,
    // Oll, Pll, in that order) - display copy lives here rather than in
    // the GUI-free solver lib, matching SolveController's own "no UI copy"
    // contract; SolveController.stageRanges gives the structural (index
    // range) data this pairs with.
    readonly property var stageCopy: [
        { title: qsTrId("stage.1.title"), detail: qsTrId("stage.1.what") },
        { title: qsTrId("stage.2.title"), detail: qsTrId("stage.2.what") },
        { title: qsTrId("stage.3.title"), detail: qsTrId("stage.3.what") },
        { title: qsTrId("stage.4.title"), detail: qsTrId("stage.4.what") },
        { title: qsTrId("stage.5.title"), detail: qsTrId("stage.5.what") }
    ]
    // The three stages the other two methods have (cube::solver::Stage::F2l,
    // Reduce and Finish, which follow the five above in value). Worded through
    // ids, as the five above are, and as the solution screen words them.
    readonly property var extraStageCopy: [
        { title: qsTrId("stage.f2l.title"), detail: qsTrId("stage.f2l.what") },
        { title: qsTrId("stage.reduce.title"), detail: qsTrId("stage.reduce.what") },
        { title: qsTrId("stage.finish.title"), detail: qsTrId("stage.finish.what") }
    ]
    // The stages a cube that is not a 3x3 has before it is one, which follow in value
    // (cube::nxn::StageId: parity 8, centres 9, edges 10, and a 2x2's corners 11).
    readonly property var reductionStageCopy: [
        { title: qsTrId("stage.parity.title"), detail: qsTrId("stage.parity.what") },
        { title: qsTrId("stage.centres.title"), detail: qsTrId("stage.centres.what") },
        { title: qsTrId("stage.edges.title"), detail: qsTrId("stage.edges.what") },
        { title: qsTrId("stage.corners.title"), detail: qsTrId("stage.corners.what") }
    ]
    // The words for a stage value (cube::nxn::StageId, which numbers the 3x3's
    // stages as cube::solver::Stage does). The methods have different stages, so a
    // stage's value says what it is and nothing about its position: that is
    // stagePosition below.
    function copyFor(stage) {
        if (stage >= stageCopy.length + extraStageCopy.length)
            return reductionStageCopy[stage - stageCopy.length - extraStageCopy.length];
        return stage < stageCopy.length ? stageCopy[stage] : extraStageCopy[stage - stageCopy.length];
    }
    readonly property var currentCopy: copyFor(SolveController.currentStageIndex)

    // The stages of this solution in the order they are done, as Stage values;
    // fixed for the length of a solution, so it is set when one lands and not
    // on every move (a model that changed each step would rebuild the list).
    property var stageOrder: []
    function updateStageOrder() {
        // A 3x3 is shown every stage its method has. A bigger cube's reduction has
        // stages that a given cube does not need (no parity to set up, say): those
        // are left out, so that what is listed is what there is to do.
        var every = SolveController.size === 3;
        stageOrder = SolveController.stageRanges
            .filter(function (range) { return every || range.endIndex > range.startIndex; })
            .map(function (range) { return range.stageIndex; });
    }
    // Where a stage is in this solution's moves, by its value; nothing before the
    // solve has landed.
    function rangeOf(stage) {
        var ranges = SolveController.stageRanges;
        for (var i = 0; i < ranges.length; i++) {
            if (ranges[i].stageIndex === stage)
                return ranges[i];
        }
        return undefined;
    }
    Connections {
        target: SolveController
        function onSolutionChanged() { root.updateStageOrder(); }
    }
    // Where the stage being worked on is among them, and how many there are.
    readonly property int stagePosition: Math.max(0, stageOrder.indexOf(SolveController.currentStageIndex))
    readonly property int stageCount: stageOrder.length > 0 ? stageOrder.length : stageCopy.length

    // A method picked here is the method from now on: it is kept (so the next
    // cube is solved the same way) and the cube in hand is solved on from where
    // it stands. SettingsState keeps it and tells the controller.
    function chooseMethod(method) {
        SettingsState.solveMethod = method;
    }

    // Theme's sticker palette is keyed by colour, under names left over from
    // a white-on-top scheme: faceU is white, faceD yellow, faceL orange,
    // faceR red.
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

    // A cube colour as a bare word inside a sentence, and a side as "The green side",
    // from the name the controller gives the colour.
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
    function theSide(name) {
        switch (name) {
        case "White": return qsTrId("solve.theSide.white");
        case "Yellow": return qsTrId("solve.theSide.yellow");
        case "Green": return qsTrId("solve.theSide.green");
        case "Blue": return qsTrId("solve.theSide.blue");
        case "Orange": return qsTrId("solve.theSide.orange");
        case "Red": return qsTrId("solve.theSide.red");
        }
        return "";
    }
    // Where a side is for the person holding the cube, inside a sentence.
    function placeIn(place) {
        switch (place) {
        case "top": return qsTrId("solve.mistake.place.top");
        case "bottom": return qsTrId("solve.mistake.place.bottom");
        case "left": return qsTrId("solve.mistake.place.left");
        case "right": return qsTrId("solve.mistake.place.right");
        case "front": return qsTrId("solve.mistake.place.front");
        case "back": return qsTrId("solve.mistake.place.back");
        }
        return "";
    }
    // A number in the reader's own digits.
    function digits(n) { return Qt.locale(Qt.uiLanguage).toString(n); }

    // SolveController.stickers with each colour name swapped for its colour:
    // what the 3D cube is painted from.
    function painted(stickers) {
        var out = {};
        for (var side in stickers) {
            var names = stickers[side];
            var colors = [];
            for (var i = 0; i < names.length; i++)
                colors.push(colorHex(names[i]));
            out[side] = colors;
        }
        return out;
    }

    readonly property bool guiding: !SolveController.isSolving && !SolveController.atEnd

    // A side is named by the colour of its centre, which never moves. A cube with
    // no centre sticker (an even size) is named by what its corners say.
    function centreColor(side) {
        return SolveController.size === 3 ? SolveController.stickers[side][4]
                                          : SolveController.sideColours[side];
    }

    // How the cube is held, in words: every move is shown on the cube as
    // held this way. An instruction until the camera has seen the cube, a
    // statement of what it saw after.
    readonly property string holdWords: (HeldCube.seen ? qsTrId("solve.holdLine.holding") : qsTrId("solve.holdLine.hold"))
        .arg(colourWord(centreColor(HeldCube.up))).arg(colourWord(centreColor(HeldCube.front)))

    // ---- the camera -----------------------------------------------------------
    // The solve screen keeps the camera to see how the cube is held. A side
    // held square to it is matched against the cube as it should stand, and
    // the cube on screen turns to match the one in the hand.
    readonly property color good: "#3FE05A"
    readonly property color sightColor: {
        switch (HeldCube.sight) {
        case "matched": return good;
        case "unsure": return "#FFB347";
        case "wrong":
        case "unknown": return Theme.accent;
        }
        return Theme.divider;
    }
    readonly property string cameraWords: {
        if (DirectScan.cameraError !== "")
            return qsTrId("scan.title.cameraUnavailable");
        if (DirectScan.frameSeq === 0)
            return DirectScan.starting ? qsTrId("scan.title.starting") : "";
        if (!DirectScan.complete)
            return ""; // no scan, so nothing to match a side against
        switch (HeldCube.sight) {
        case "matched":
            if (!guiding)
                return qsTrId("solve.camera.matched");
            // A layer the side in view does not show is one the camera never
            // sees move (a 3x3: the side facing the holder); say so rather than
            // leave them waiting.
            if (HeldCube.moveHidden)
                return threeByThree
                    ? qsTrId("solve.camera.sideHidden")
                    : qsTrId("solve.camera.layerHidden");
            return qsTrId("solve.camera.matchedMove");
        case "unsure": return qsTrId("solve.camera.unsure");
        case "wrong": return qsTrId("solve.camera.wrongMove");
        case "unknown": return qsTrId("solve.camera.wrongSide");
        }
        return HeldCube.seen ? qsTrId("solve.camera.showAgain")
                             : qsTrId("solve.camera.holdAny");
    }

    // What the camera makes of a cube that is not as the solution has it.
    // When one turn explains what it sees, the side that was turned is
    // named; otherwise all it can say is that something is off. Either way
    // the buttons still step, and the solution does not move by itself.
    function mistakeHeading() {
        if (HeldCube.sight === "wrong")
            return qsTrId("solve.mistake.title.move");
        if (HeldCube.sight === "unknown")
            return qsTrId("solve.mistake.title.side");
        return "";
    }
    readonly property string mistakeTitle: mistakeHeading()
    readonly property string mistakeWords: {
        if (HeldCube.sight === "wrong") {
            var side = HeldCube.wrongSide;
            var name = theSide(centreColor(side));
            if (side === moveSide)
                return qsTrId("solve.mistake.wayWrong").arg(name);
            return qsTrId("solve.mistake.sideWrong").arg(name).arg(placeIn(HeldCube.places[side]));
        }
        if (HeldCube.sight === "unknown")
            return qsTrId("solve.mistake.unknown");
        return "";
    }

    // The camera has seen the move made: take the step without being asked.
    // If a press got there first and the layer is already turning, that
    // turn is this move - a second step would be one too many.
    Connections {
        target: HeldCube
        function onMoveSeen() {
            // A flash is not shown to someone who asked for less motion; the
            // step itself, and the words, say the move was seen.
            if (!Theme.reducedMotion)
                moveSeenNote.restart();
            if (root.pendingStep === 0)
                root.next();
        }
    }

    readonly property string moveSide: guiding ? SolveController.currentMoveFace : ""
    readonly property string moveColor: moveSide !== "" ? centreColor(moveSide) : ""
    // Where that side is for the person holding the cube: "top", "bottom",
    // "left", "right", "front", "back", or "" when there is no move.
    readonly property string movePlace: moveSide !== "" ? HeldCube.places[moveSide] : ""
    readonly property var placeWords: ({
        top: qsTrId("side.top"), bottom: qsTrId("side.bottom"), left: qsTrId("side.left"),
        right: qsTrId("side.right"), front: qsTrId("side.front"), back: qsTrId("side.back")
    })
    readonly property string turnWords: SolveController.currentMoveTurns === 2 ? qsTrId("solve.amount.half") : qsTrId("solve.amount.quarter")
    readonly property bool outerMove: SolveController.currentMoveFirst === 0
                                      && SolveController.currentMoveLast === 0
    readonly property string moveWords: {
        if (moveSide === "")
            return "";
        if (outerMove)
            return placeWords[movePlace] + " · " + turnWords;
        // A layer inside the cube is counted from the side the move is named for.
        if (SolveController.currentMoveFirst === SolveController.currentMoveLast)
            return qsTrId("solve.move.layer").arg(placeWords[movePlace])
                .arg(SolveController.currentMoveFirst + 1).arg(turnWords);
        return qsTrId("solve.move.layers").arg(placeWords[movePlace])
            .arg(SolveController.currentMoveFirst + 1).arg(SolveController.currentMoveLast + 1).arg(turnWords);
    }

    // What a screen reader says of the turn to make: the side, how far, and which
    // way - clockwise or anticlockwise as the person looks at that side from
    // outside, which is how a quarter turn is counted and does not depend on how
    // the cube is held. A half turn has no direction.
    readonly property string moveSpeech: {
        if (moveSide === "")
            return SolveController.atEnd ? qsTrId("complete.title") : "";
        const turns = SolveController.currentMoveTurns;
        if (turns === 2)
            return moveWords;
        return qsTrId("solve.a11y.move").arg(moveWords).arg(turns === 1 ? qsTrId("dir.cw") : qsTrId("dir.ccw"));
    }
    // ... and, when there is a turn to make, how far through the solve it is.
    readonly property string progressSpeech: SolveController.atEnd || SolveController.isSolving ? ""
        : qsTrId("solve.progress").arg(Qt.locale(Qt.uiLanguage).toString(SolveController.moveIndex + 1))
              .arg(Qt.locale(Qt.uiLanguage).toString(SolveController.totalMoves))

    // ---- where the cube is looked at from ------------------------------------
    // Normally from above and to the right, which shows the top, the front
    // and the right side - and two of the three rows of stickers round the
    // left and bottom layers, enough to see those turn. The back layer is
    // the one that turns out of sight, so a move on the back swings the
    // view round behind the cube, and it swings home afterwards. It is the
    // view that turns: the cube in the hand stays as it is, and the screen
    // says so while it is turned.
    readonly property var views: ({
        home: { pitch: 24, yaw: -32, words: "" },
        back: { pitch: 24, yaw: -140, words: qsTrId("solve.view.behind") }
    })
    readonly property var view: views[movePlace] || views.home
    readonly property bool viewTurned: view.words !== ""
    // The note's words outlast the turn, so it does not empty as it fades.
    property string viewNoteWords: view.words
    onViewChanged: if (viewTurned) viewNoteWords = view.words

    // ---- stepping ----------------------------------------------------------
    // A step is shown before it is taken: the layer turns all the way on
    // screen, and when it lands the solution moves on and the cube is
    // repainted as it now stands - which, the turn having been the right
    // one, changes nothing on screen.
    property int pendingStep: 0

    // The cube on screen: the 3x3's own view, or the one for any other size.
    readonly property bool threeByThree: SolveController.size === 3

    // Whether this solve is of a cube the camera read as a cube, which it may have read
    // wrongly: the scan screen's own way to look the colours over is only for six sides
    // that made none. Not a typed cube, a scramble, or a solve carried on from the
    // history (none of them has a scan, and solveCamera is off for each), and not a cube
    // the person has already put right (the camera stays on it, but what the scan read is
    // not the cube any more, so there is nothing of the scan's to look over). Any size:
    // every size is scanned, and the colours screen looks over any. A property and not a
    // binding in the tests' way: the layout checks set it to see the screen at its fullest.
    property bool fromScan: AppState.solveCamera && DirectScan.complete && !DirectScan.corrected
    readonly property bool canCheckColours: fromScan
    readonly property Item cube: cubeLoader.item

    // Turns the layers of a move on the cube on screen: all the way, then the
    // cube says so (movePlayed).
    function playOnCube(face, first, last, turns) {
        if (threeByThree)
            cube.playMove(face, turns);
        else
            cube.playMove(face, first, last, turns);
    }

    function next() {
        if (SolveController.isSolving || cube === null)
            return;
        cube.finishPlaying(); // a turn still in flight lands first
        if (SolveController.atEnd)
            return;
        pendingStep = 1;
        playOnCube(SolveController.currentMoveFace, SolveController.currentMoveFirst,
                   SolveController.currentMoveLast, SolveController.currentMoveTurns);
    }

    function previous() {
        if (SolveController.isSolving || cube === null)
            return;
        cube.finishPlaying();
        if (SolveController.atStart)
            return;
        // Going back is the last move undone.
        var last = SolveController.moves[SolveController.moveIndex - 1];
        pendingStep = -1;
        playOnCube(last.face, last.first, last.last, 4 - last.turns);
    }

    Connections {
        target: root.cube
        function onMovePlayed() {
            var step = root.pendingStep;
            root.pendingStep = 0;
            if (step > 0)
                SolveController.nextMove();
            else if (step < 0)
                SolveController.previousMove();
        }
    }

    // The cube is solved: on to the screen that says so. Only the button does
    // this - a key held down to step quickly must not run off the end of the
    // solution and out of the screen.
    function finish() {
        if (SolveController.atEnd && !SolveController.isSolving)
            AppState.screen = "complete";
    }

    // Gives the solve up for now, and goes Home. It asks nothing
    // (docs/design/brief.md, D5): the history already has a solve that has been
    // started, at the turn it has reached, and carries it on from there.
    function leaveSolve() {
        AppState.goLaunch();
    }

    // Hands are on the cube, not the mouse.
    focus: true
    Component.onCompleted: {
        forceActiveFocus();
        updateStageOrder();
    }

    // For a screen reader: entering the screen says how the cube is held (the
    // header's line), and each turn is said as it comes - the stage first when
    // it has changed - with what the camera makes of the cube beside it. The
    // keys are the screen's, so focus is on the screen and not on a button.
    Accessible.role: Accessible.Pane
    Accessible.name: root.holdWords
    Announcer {
        lead: SolveController.isSolving || !root.currentCopy ? "" : root.currentCopy.title
        message: SolveController.isSolving ? qsTrId("solve.solving")
            : (root.progressSpeech !== "" ? root.progressSpeech + ". " : "") + root.moveSpeech
    }
    Announcer {
        message: root.mistakeTitle !== "" ? root.mistakeTitle + ". " + root.mistakeWords : root.cameraWords
        settle: 700
    }
    Keys.onRightPressed: next()
    Keys.onSpacePressed: next()
    Keys.onReturnPressed: next()
    Keys.onLeftPressed: previous()
    Keys.onEscapePressed: leaveSolve()
    // Android's back key.
    Keys.onBackPressed: leaveSolve()

    // ---- header -------------------------------------------------------------
    Item {
        id: header
        width: parent.width
        height: Math.max(44, holdLine.implicitHeight + Theme.space1)

        // Every move is named for a side as held this way; without it the
        // moves mean nothing.
        Text {
            id: holdLine
            // The button that leaves the solve is at this edge.
            anchors.left: parent.left; anchors.leftMargin: quit.width + 2 * Theme.space1
            anchors.right: progress.left
            // Wide, the way-out button sits between this and the count.
            anchors.rightMargin: Theme.space3 + (root.wide ? leave.width + Theme.space3 : 0)
            anchors.verticalCenter: parent.verticalCenter
            text: root.holdWords
            // One line, or two for a language that needs them: the header is tall enough.
            // Where even two do not hold it, the header grows for a third.
            wrapMode: Text.WordWrap; maximumLineCount: 3
            elide: Text.ElideRight
            font.family: Theme.fontMono; font.pixelSize: Theme.px(12); color: Theme.ink
        }
        Text {
            id: progress
            // The Help button is at this edge.
            anchors.right: parent.right; anchors.rightMargin: help.width + 2 * Theme.space1
            anchors.verticalCenter: parent.verticalCenter
            text: (root.wide ? AppState.elapsedLabel() + " · " : "")
                + SolveController.moveIndex + "/" + SolveController.totalMoves
            font.family: Theme.fontMono; font.pixelSize: Theme.px(13); color: Theme.ink
        }
        Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 2; color: Theme.divider }
    }

    // The way out of the solve altogether. Not part of the header, so that it can
    // sit over the cover that is up while a solution is worked out: that is a wait
    // a person may want out of too.
    AppButton {
        id: quit
        objectName: "solve.leave"
        anchors.left: parent.left; anchors.leftMargin: Theme.space1
        y: (header.height - height) / 2
        z: 1
        width: 40; height: 40
        variant: "ghost"; leadingIcon: "cross"
        accessibleName: qsTrId("solve.menu.leave")
        onClicked: root.leaveSolve()
    }

    // How to hold the cube, and the other topics of Help.
    AppButton {
        id: help
        objectName: "solve.help"
        anchors.right: parent.right; anchors.rightMargin: Theme.space1
        y: (header.height - height) / 2
        width: 40; height: 40
        variant: "ghost"; leadingIcon: "help-circle"
        accessibleName: qsTrId("common.help")
        onClicked: AppState.openHelp("holding")
    }

    // ---- the cube -----------------------------------------------------------
    Item {
        id: stage
        anchors.top: header.bottom
        anchors.left: parent.left
        width: root.wide ? parent.width - panel.width : parent.width
        // Narrow, what the panel under the stage needs (the method row, the
        // stage's name and what it asks, the way to skip to the 3x3 stage and
        // the stepping buttons; see panel.need) is kept, and the cube is given
        // the rest - up to the most it can use, which is its own width and
        // what sits above and below.
        //
        // On a short window a 3x3's cube is not given less than it always had
        // (55%). A bigger cube's panel holds more, and is kept whole until
        // the cube it leaves is as small as it can be followed at (cubeLeast):
        // after that the cube stops giving way and what the panel cannot hold
        // scrolls (the stage's words, in the panel).
        readonly property real panelNeed: panel.need
        readonly property real cubeLeast: 150
        readonly property real stageLeast: root.threeByThree
            ? (parent.height - header.height) * 0.55
            : cubeTop + cubeLeast + corner
        height: root.wide ? parent.height - header.height
                          : Math.max(230, Math.min(Math.max(stageLeast,
                                                            parent.height - header.height - panelNeed),
                                                   cubeTop + width + corner + 44))

        // ---- the corners, and so the room the cube has -------------------
        // The move label is top left with the camera's words under it, and
        // the camera's preview top right. The cube is a square that has to
        // be clear of all of them, whatever the move or the words say, so
        // what they take is reserved rather than read off the text: a cube
        // that resized with every move would not be a cube anyone could
        // follow. (The cube's box has air round the cube itself, which it
        // needs to turn a layer in; a box that is clear is a cube that is.)
        readonly property real corner: Theme.space4
        // Every size has the preview: the cube in the hand, with a dot on each sticker of the
        // side the camera has found. (Only a 3x3 is followed from it, see cameraWords.)
        readonly property bool cameraOn: AppState.solveCamera
        // Wide, the preview is 184, but gives way down to 124 where the stage
        // is too narrow for it and the words beside it (an iPad mini held
        // upright): squeezed, the words run to more lines than they are given.
        readonly property real insetWidth: root.wide
            ? Math.max(124, Math.min(184, width - labelMax - 3 * corner)) : 124
        readonly property real insetHeight: Math.round(insetWidth * 3 / 4)
        // The label's column, and the words wrap in it. Room is kept for
        // the words at three lines, the most there are of them at this
        // width in English.
        readonly property real labelMax: 220
        readonly property real labelWidth: Math.max(0, Math.min(labelMax,
            width - (cameraOn ? insetWidth : 0) - 3 * corner))
        readonly property real wordsLineHeight: Theme.px(14)
        readonly property real wordsRoom: 3 * wordsLineHeight
        readonly property real cornersBottom: corner + Math.max(
            cameraOn ? insetHeight : 0,
            moveLabel.implicitHeight + (cameraOn ? Theme.space1 + wordsRoom : 0))
        // Under the corners, full width...
        readonly property real cubeTop: cornersBottom + Theme.space1
        // ...or, where the stage is wide enough for it, between them, which
        // is where the cube was before it was asked to keep clear of them.
        readonly property real sideRoom: corner + Math.max(labelMax, cameraOn ? insetWidth : 0) + Theme.space2
        // Under the cube: wide, the hint in the bottom corner; narrow, the
        // note about a turned view, which gives way when the stage is so
        // short that the cube would be left under 150 for it.
        readonly property real footRoom: root.wide
            ? 2 * corner
            : corner + Math.max(0, Math.min(44, height - cubeTop - corner - 150))
        readonly property real underSide: Math.min(width, height - cubeTop - footRoom)
        readonly property real betweenSide: Math.min(width - 2 * sideRoom, height - corner - footRoom)

        // The cube: the 3x3's own view, or the one that draws any other size.
        Loader {
            id: cubeLoader
            readonly property bool between: stage.betweenSide > stage.underSide
            readonly property real side: Math.max(0, between ? stage.betweenSide : stage.underSide)
            readonly property real boxTop: between ? stage.corner : stage.cubeTop
            width: side; height: side
            anchors.horizontalCenter: parent.horizontalCenter
            y: boxTop + (parent.height - stage.footRoom - boxTop - side) / 2
            sourceComponent: root.threeByThree ? cube3Component : cubeNComponent
        }

        Component {
            id: cube3Component
            Cube3DView {
                // Drag it to look round the back; let go and it comes home. The
                // layer about to move keeps nudging all the while.
                interactive: true
                dragTurnsView: true
                autoRotate: false
                HoverHandler { cursorShape: dragging ? Qt.ClosedHandCursor : Qt.OpenHandCursor }
                // The colours here are matched against a real cube.
                evenLight: true
                shaderStyle: SettingsState.shaderStyleIndex
                showStats: SettingsState.statsForNerds

                objectName: "solve.cube"
                // One GPU surface: the turn in words is what stands in for it.
                Accessible.role: Accessible.Graphic
                Accessible.name: qsTrId("solve.a11y.cube").arg(root.moveSpeech)

                // Turned the way the cube is held, and seen from wherever shows
                // the side about to move.
                homeRotation: Qt.vector3d(0, 0, 0)
                holdRotation: HeldCube.rotation
                viewPitch: root.view.pitch
                viewYaw: root.view.yaw

                faceletColors: root.painted(SolveController.stickers)
                guideFace: root.moveSide
                guideTurns: SolveController.currentMoveTurns
            }
        }

        Component {
            id: cubeNComponent
            CubeNView {
                interactive: true
                dragTurnsView: true
                autoRotate: false
                HoverHandler { cursorShape: dragging ? Qt.ClosedHandCursor : Qt.OpenHandCursor }
                evenLight: true
                shaderStyle: SettingsState.shaderStyleIndex
                showStats: SettingsState.statsForNerds

                objectName: "solve.cube"
                Accessible.role: Accessible.Graphic
                Accessible.name: qsTrId("solve.a11y.cube").arg(root.moveSpeech)

                // Turned the way the cube is held, as the 3x3's is.
                homeRotation: Qt.vector3d(0, 0, 0)
                holdRotation: HeldCube.rotation
                viewPitch: root.view.pitch
                viewYaw: root.view.yaw

                faceletColors: root.painted(SolveController.stickers)
                guideFace: root.moveSide
                guideFirst: SolveController.currentMoveFirst
                guideLast: SolveController.currentMoveLast
                guideTurns: SolveController.currentMoveTurns
            }
        }

        Column {
            id: moveLabel
            objectName: "solve.move"
            anchors.top: parent.top; anchors.left: parent.left; anchors.margins: Theme.space4
            width: stage.labelWidth
            spacing: 4

            Text {
                text: qsTrId("solve.stageOf").arg(root.digits(root.stagePosition + 1)).arg(root.digits(root.stageCount))
                font.capitalization: Font.AllUppercase
                color: Theme.accentOnPage; font.family: Theme.fontHeading; font.pixelSize: Theme.px(11); font.letterSpacing: 1.4
                Accessible.role: Accessible.Heading
                Accessible.name: text
            }
            Text {
                text: SolveController.atEnd ? qsTrId("complete.title") : SolveController.currentMoveNotation
                font.family: Theme.fontMono; font.pixelSize: root.wide ? Theme.px(30) : 22; font.letterSpacing: 1
                color: Theme.ink
            }
            // The move in words: which side, named by where it is and by the
            // colour of its centre, and how far. It keeps its place when
            // there is no move to say (at the end), so the cube does not
            // move for it; and it shrinks to its column rather than run
            // under the preview ("Bottom" or "Right" is the longest name).
            //
            // A cube bigger than 3x3 names layers too ("Left · layer 2 ·
            // half turn"), which is more than one line holds in this column; the
            // room for a second is kept whatever the move says, for the reason
            // above, and the words are made to fit the two lines (or the one) as
            // they are given.
            Row {
                opacity: root.moveWords !== "" ? 1 : 0
                height: Theme.px(root.threeByThree ? 20 : 36)
                spacing: Theme.space2
                Rectangle {
                    y: 3
                    width: 14; height: 14
                    color: root.colorHex(root.moveColor)
                    border.width: 1; border.color: Theme.divider
                    ColourMark { colour: root.moveColor }
                }
                Text {
                    width: Math.max(0, stage.labelWidth - 14 - Theme.space2)
                    height: parent.height
                    topPadding: 1.5
                    text: root.moveWords
                    wrapMode: Text.Wrap
                    elide: Text.ElideRight
                    fontSizeMode: Text.Fit; minimumPixelSize: 10
                    font.family: Theme.fontHeading; font.pixelSize: Theme.px(14); font.weight: Font.DemiBold
                    color: Theme.ink
                }
            }
        }

        // What the camera makes of what it sees, in words: under the move
        // label, where the preview does not reach and the cube is kept
        // clear of. (It was under the preview, a column 124 wide on a phone,
        // and ran across the cube.) At most three lines; room is kept for
        // all three whatever it says.
        Text {
            objectName: "solve.words"
            anchors.top: moveLabel.bottom; anchors.topMargin: Theme.space1
            anchors.left: moveLabel.left
            width: stage.labelWidth
            visible: text !== "" && stage.cameraOn
            text: root.cameraWords
            wrapMode: Text.WordWrap
            maximumLineCount: 3
            elide: Text.ElideRight
            lineHeight: stage.wordsLineHeight; lineHeightMode: Text.FixedHeight
            font.family: Theme.fontHeading; font.pixelSize: Theme.px(11)
            color: HeldCube.sight === "unknown" || HeldCube.sight === "wrong"
                ? Theme.accentOnPage : Theme.inkMuted(0.75)
        }

        // That the cube can be picked up and looked round is not obvious
        // from a cube that is busy showing a move.
        Text {
            // What a note beside it leaves. Where that is too little to set a word in
            // (an iPad mini held upright), the note is what matters and the hint goes.
            readonly property real room: parent.width - 2 * Theme.space4
                - Math.max(mistakeNote.visible ? mistakeNote.width : 0,
                           viewNote.visible ? viewNote.width : 0) - Theme.space2
            readonly property bool fits: room >= 80
            visible: root.wide && fits
            anchors.right: parent.right; anchors.bottom: parent.bottom; anchors.margins: Theme.space4
            // The notes are laid out from the left in either direction, so the hint keeps to the
            // right in either. Beside a note it takes the room the note leaves and wraps, rather
            // than lie over it.
            LayoutMirroring.enabled: false
            width: fits ? Math.min(implicitWidth, room) : implicitWidth
            wrapMode: Text.WordWrap
            horizontalAlignment: Text.AlignRight
            text: qsTrId("solve.hint.drag")
            font.family: Theme.fontHeading; font.pixelSize: Theme.px(11)
            color: Theme.inkMuted(0.5)
        }

        // What the camera sees of the cube, with a dot on each sticker of the
        // side it has found. The picture is shown the way a mirror shows it
        // (CameraController.previewMirrored), as on the scan screen, so the
        // cube moves on it the way the hand moves it. That is only how it is
        // painted: the frame that is read, and so what the camera makes of
        // the cube, is the camera's own, because a mirror image of a side
        // never matches the side.
        //
        // The preview is small, so it does not show the whole picture. It
        // closes in on the cube and follows it about the frame, so that what
        // is being shown to the camera can actually be seen. The camera does
        // not move - this is only which part of its picture is on show - and
        // small movements are not chased, so the view sits still while the
        // cube is roughly where it was.
        Item {
            id: inset
            visible: stage.cameraOn
            anchors.top: parent.top; anchors.right: parent.right
            anchors.margins: stage.corner
            width: stage.insetWidth
            height: preview.height

            // A side of the cube the scan found has size x size stickers.
            readonly property int stickerCount: DirectScan.size * DirectScan.size
            readonly property var points: DirectScan.stickerPoints
            readonly property bool found: points.length === stickerCount
            readonly property real frameW: Math.max(1, DirectScan.frameWidth)
            readonly property real frameH: Math.max(1, DirectScan.frameHeight)
            // The window on the picture, inside the border.
            readonly property real viewW: preview.width - 4
            readonly property real viewH: preview.height - 4
            // Screen pixels per frame pixel with the whole picture in view
            // (filling the window, as the scan screen fills the screen)...
            readonly property real wholeScale: Math.max(viewW / frameW, viewH / frameH)
            // ...and how much of the window's shorter side the cube is given
            // once it has been found.
            readonly property real cubeShare: 0.6

            // Where the view is heading: the frame pixel at its centre, and
            // its scale. Changed only when the cube has moved or changed
            // size by enough to matter.
            property real aimX: frameW / 2
            property real aimY: frameH / 2
            property real aimScale: wholeScale
            // How long without a side in view before the view lets go of
            // where the cube was and opens out to the whole picture.
            property int lostAfter: 2500
            // Whether the picture is shown the way a mirror shows it: the
            // camera faces the user, so it is, unless it is a rear one. A
            // property, not just a read of the controller, so the inset can
            // be seen both ways without a camera of each kind.
            property bool mirrored: CameraController.previewMirrored

            function dist(a, b) { return Math.hypot(a.x - b.x, a.y - b.y); }
            // The middle of the side: the centre sticker of an odd size, the point between
            // the four middle ones of an even size.
            function middle() {
                var n = DirectScan.size;
                var lo = Math.floor((n - 1) / 2), hi = Math.ceil((n - 1) / 2);
                var a = points[lo * n + lo], b = points[hi * n + hi];
                return Qt.point((a.x + b.x) / 2, (a.y + b.y) / 2);
            }
            function follow() {
                // Asked of the points themselves: `found` may not have caught
                // up with them yet when this runs.
                if (points.length !== stickerCount) {
                    if (!lost.running)
                        lost.start();
                    return;
                }
                lost.stop();
                // The corner stickers are (size - 1) spacings apart; the side is size.
                var n = DirectScan.size;
                var last = stickerCount - 1;
                var side = (n / (n - 1)) * Math.max(dist(points[0], points[n - 1]),
                                                    dist(points[last - n + 1], points[last]),
                                                    dist(points[0], points[last - n + 1]),
                                                    dist(points[n - 1], points[last]));
                if (side <= 0)
                    return;
                var centre = middle();
                var wanted = Math.max(wholeScale,
                                      Math.min(4 * wholeScale, cubeShare * Math.min(viewW, viewH) / side));
                var slack = 0.1 * Math.min(viewW, viewH) / aimScale; // in frame pixels
                if (Math.abs(centre.x - aimX) > slack || Math.abs(centre.y - aimY) > slack
                        || Math.abs(wanted / aimScale - 1) > 0.15) {
                    aimX = centre.x;
                    aimY = centre.y;
                    aimScale = wanted;
                }
            }
            onPointsChanged: follow()
            onWholeScaleChanged: if (points.length !== stickerCount) aimScale = wholeScale
            Timer {
                id: lost
                interval: inset.lostAfter
                onTriggered: {
                    inset.aimX = inset.frameW / 2;
                    inset.aimY = inset.frameH / 2;
                    inset.aimScale = inset.wholeScale;
                }
            }

            // What is on show now: eased towards the aim, and never past the
            // edge of the picture.
            property real shownScale: aimScale
            property real shownX: Math.max(viewW / (2 * shownScale),
                                           Math.min(frameW - viewW / (2 * shownScale), aimX))
            property real shownY: Math.max(viewH / (2 * shownScale),
                                           Math.min(frameH - viewH / (2 * shownScale), aimY))
            Behavior on shownScale { enabled: !Theme.reducedMotion; SmoothedAnimation { duration: 350; velocity: -1 } }
            Behavior on shownX { enabled: !Theme.reducedMotion; SmoothedAnimation { duration: 350; velocity: -1 } }
            Behavior on shownY { enabled: !Theme.reducedMotion; SmoothedAnimation { duration: 350; velocity: -1 } }

            Rectangle {
                id: preview
                objectName: "solve.camera"
                Accessible.role: Accessible.Graphic
                Accessible.name: qsTrId("scan.a11y.preview")
                // What the tests read: where a frame pixel lands in here.
                readonly property real pictureX: previewImage.x
                readonly property real pictureY: previewImage.y
                readonly property real pictureScale: inset.shownScale
                readonly property real wholeScale: inset.wholeScale
                property alias lostAfter: inset.lostAfter
                property alias mirrored: inset.mirrored

                anchors.right: parent.right
                width: parent.width
                // Squarer than the camera's picture: it is the cube that
                // has to fit, not the room.
                height: Math.round(width * 3 / 4)
                color: "#141312"
                clip: true

                // The picture and the dots on it are one picture and flip
                // together, about the middle of the window, so a dot stays on
                // its sticker. Everything above works in the camera's own
                // frame pixels and is flipped as a whole afterwards; the flash,
                // the frame and the words are not part of it.
                Item {
                    id: picture
                    objectName: "solve.picture"
                    anchors.fill: parent
                    transform: Scale {
                        origin.x: picture.width / 2
                        xScale: inset.mirrored ? -1 : 1
                    }

                    Image {
                        id: previewImage
                        objectName: "solve.image"
                        x: 2 + inset.viewW / 2 - inset.shownX * inset.shownScale
                        y: 2 + inset.viewH / 2 - inset.shownY * inset.shownScale
                        width: inset.frameW * inset.shownScale
                        height: inset.frameH * inset.shownScale
                        fillMode: Image.Stretch
                        cache: false
                        // Nothing to show until the camera has delivered a frame.
                        source: DirectScan.frameSeq > 0 ? "image://scanFrame/latest#" + DirectScan.frameSeq : ""
                    }
                    Repeater {
                        model: inset.stickerCount
                        delegate: Rectangle {
                            objectName: "solve.dot"
                            readonly property bool there: inset.points.length === inset.stickerCount
                            readonly property var point: there ? inset.points[index] : Qt.point(0, 0)
                            visible: there && DirectScan.frameWidth > 0
                            // Smaller where there are more of them to see between.
                            width: DirectScan.size > 4 ? 5 : 7; height: width; radius: width / 2
                            x: previewImage.x + point.x * inset.shownScale - width / 2
                            y: previewImage.y + point.y * inset.shownScale - height / 2
                            color: HeldCube.sight === "matched" ? root.good : "#FFD21F"
                            border.width: 1; border.color: "#141312"
                        }
                    }
                }
                // The camera saw the move made.
                Rectangle {
                    id: moveSeenFlash
                    objectName: "solve.flash"
                    anchors.fill: parent
                    color: root.good
                    opacity: 0
                    SequentialAnimation {
                        id: moveSeenNote
                        NumberAnimation { target: moveSeenFlash; property: "opacity"; to: 0.55; duration: 90 }
                        NumberAnimation { target: moveSeenFlash; property: "opacity"; to: 0; duration: 420 }
                    }
                }
                // The frame, drawn over the picture, in the colour of what
                // the camera makes of the cube.
                Rectangle {
                    objectName: "solve.frame"
                    anchors.fill: parent
                    color: "transparent"
                    border.width: 2
                    border.color: root.sightColor
                    Behavior on border.color { enabled: !Theme.reducedMotion; ColorAnimation { duration: 180 } }
                }
            }
        }

        // The view has turned to show a side that faces away. Said plainly,
        // because a cube turning on screen looks like an instruction to turn
        // the one in the hand.
        Column {
            id: notes
            anchors.left: parent.left; anchors.bottom: parent.bottom; anchors.margins: Theme.space4
            width: parent.width - 2 * Theme.space4
            spacing: Theme.space2

        // The cube is not as the solution has it. Says what the camera
        // made of it, and offers the way back.
        Rectangle {
            id: mistakeNote
            visible: root.mistakeTitle !== ""
            width: Math.min(380, parent.width)
            height: mistakeNoteText.implicitHeight + 2 * Theme.space2
            color: Theme.accent100
            border.width: 1; border.color: Theme.accent
            Rectangle { width: 4; height: parent.height; color: Theme.accent }
            Column {
                id: mistakeNoteText
                x: Theme.space3 + 4; y: Theme.space2
                width: parent.width - 2 * Theme.space3 - 4
                spacing: 2
                Text {
                    text: root.mistakeTitle
                    font.family: Theme.fontHeading; font.pixelSize: Theme.px(14); font.weight: Font.ExtraBold
                    color: Theme.accentOnPage
                }
                Text {
                    width: parent.width
                    text: root.mistakeWords
                    wrapMode: Text.WordWrap
                    font.family: Theme.fontHeading; font.pixelSize: Theme.px(12)
                    color: Theme.ink
                }
                AppButton {
                    objectName: "solve.rescanFromNote"
                    height: 30
                    variant: "ghost"; text: qsTrId("solve.mistake.rescan")
                    maxWidth: parent.width
                    onClicked: AppState.rescan()
                }
            }
        }

        Rectangle {
            id: viewNote
            width: Math.min(viewNoteText.implicitWidth + 2 * Theme.space3, parent.width)
            height: viewNoteText.implicitHeight + 2 * Theme.space2
            color: Theme.accent100
            border.width: 1; border.color: Theme.accent
            opacity: root.viewTurned ? 1 : 0
            visible: opacity > 0
            Behavior on opacity { NumberAnimation { duration: 180 } }

            Column {
                id: viewNoteText
                x: Theme.space3; y: Theme.space2
                spacing: 2
                Text {
                    text: root.viewNoteWords
                    font.family: Theme.fontHeading; font.pixelSize: Theme.px(14); font.weight: Font.ExtraBold
                    color: Theme.ink
                }
                Text {
                    text: qsTrId("solve.view.note")
                    wrapMode: Text.WordWrap
                    width: Math.min(implicitWidth, notes.width - 2 * Theme.space3)
                    font.family: Theme.fontHeading; font.pixelSize: Theme.px(12)
                    color: Theme.inkMuted(0.75)
                }
            }
        }
        }

        Rectangle {
            visible: root.wide
            anchors.right: parent.right
            width: 2; height: parent.height
            color: Theme.divider
        }
        Rectangle {
            visible: !root.wide
            anchors.bottom: parent.bottom
            width: parent.width; height: 2
            color: Theme.divider
        }
    }

    // ---- stages and stepping -------------------------------------------------
    Component {
        id: stepRow
        Rectangle {
            property int idx: 0
            property int stage: 0
            property var copy: null
            readonly property var range: root.rangeOf(stage)
            readonly property bool isCurrent: range !== undefined
                && SolveController.currentStageIndex === range.stageIndex
            // No range yet while the solve is still running.
            readonly property bool isDone: range !== undefined && SolveController.moveIndex >= range.endIndex
            width: ListView.view ? ListView.view.width : 320
            height: isCurrent ? (detailCol.implicitHeight + Theme.space3 * 2) : Theme.px(56)
            color: isCurrent ? Theme.accent100 : "transparent"
            // Faded, with its tick, but not so far that it cannot be read.
            opacity: isDone && !Theme.highContrast ? 0.75 : 1.0

            // A list of the stages: the title, what it asks of the person once it
            // is the one being worked on, and which one that is. (The tick and the
            // number inside are for the eye.)
            Accessible.role: Accessible.ListItem
            Accessible.name: copy ? copy.title : ""
            Accessible.description: isCurrent && copy ? copy.detail : ""
            Accessible.selectable: true
            Accessible.selected: isCurrent

            Rectangle {
                anchors.bottom: parent.bottom
                width: parent.width; height: 1
                color: Theme.divider
            }

            Row {
                anchors.fill: parent
                anchors.margins: Theme.space3
                spacing: Theme.space3

                Rectangle {
                    width: 30; height: 30
                    color: isCurrent ? Theme.accentFill : "transparent"
                    border.width: isCurrent ? 0 : 1
                    border.color: Theme.divider
                    Text {
                        anchors.centerIn: parent
                        text: isDone ? "✓" : (idx + 1).toString().padStart(2, "0")
                        font.family: Theme.fontMono
                        font.pixelSize: Theme.px(13)
                        color: isCurrent ? Theme.accentInk : Theme.ink
                        Accessible.ignored: true
                    }
                }

                Column {
                    id: detailCol
                    width: parent.width - 42
                    spacing: 4
                    Text {
                        text: copy ? copy.title : ""
                        font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(15)
                        color: Theme.ink
                        width: parent.width; wrapMode: Text.WordWrap
                        Accessible.ignored: true
                    }
                    Text {
                        visible: isCurrent
                        text: copy ? copy.detail : ""
                        font.family: Theme.fontHeading; font.pixelSize: Theme.px(12)
                        color: Theme.inkMuted(0.6)
                        width: parent.width; wrapMode: Text.WordWrap
                        Accessible.ignored: true
                    }
                    Text {
                        visible: isCurrent
                        text: SolveController.currentMoveNotation
                        font.family: Theme.fontMono; font.pixelSize: Theme.px(13)
                        color: Theme.accentOnPage
                    }
                }
            }
        }
    }

    Item {
        id: panel
        // At the edge the stage is not at, wide; under it, narrow (the whole width). Anchored,
        // and not placed at an x: an x does not mirror, and the stage, which is anchored to the
        // left edge, does - the two would lie over each other in a right-to-left language.
        anchors.right: parent.right
        y: root.wide ? stage.y : stage.y + stage.height
        width: root.wide ? 320 : parent.width
        height: parent.height - y

        // What the narrow layout keeps for this panel (stage.panelNeed): the
        // method row, with the label over it on a cube that is reduced first;
        // room for the stage's name and what it asks, three lines of it; the
        // way to skip to the 3x3 stage, kept whether or not it is showing so
        // that the cube does not change size when it goes; and the stepping
        // buttons. A 3x3's is the 240 it always was.
        readonly property real stageWordsRoom: 116
        readonly property real need: methodBox.height + skipBox.room + checkBox.room + stageWordsRoom + buttons.height

        // How the cube is being solved. The same row on both layouts; wide it
        // also says what the chosen method is, narrow there is no room. Choosing
        // a different one solves on from the cube as it stands.
        // A 2x2 has one way to be solved (a single search for its corners), so the three
        // methods have nothing to choose between there: the row is left off, and with it
        // the room it takes.
        Item {
            id: methodBox
            anchors.top: parent.top
            width: parent.width
            visible: SolveController.size !== 2
            height: visible ? methodPicker.height + 2 * Theme.space3 : 0

            SolveMethodPicker {
                id: methodPicker
                objectName: "solve.method"
                groupName: qsTrId("settings.section.solving")
                x: Theme.space3; y: Theme.space3
                width: parent.width - 2 * Theme.space3
                showNote: root.wide
                // Narrow, the three have to stay on one line: a second line
                // takes its height from the cube.
                maxTextScale: root.wide ? Theme.maxTextScale : 1.0
                // A big cube is reduced to a 3x3 first; the methods are for that 3x3.
                core: SolveController.size >= 4
                current: SolveController.method
                choosable: !SolveController.isSolving
                onSelected: (method) => root.chooseMethod(method)
            }
            Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 2; color: Theme.divider }
        }

        // The way to look the colours over, for a cube the camera read as a cube and read
        // wrong. A row of its own over the stepping buttons (a 3x3 has no skip to share
        // it with): beside "Is it different? Scan again" the two do not fit in every language.
        // Narrow, that button sits over this row; wide, this row is all there is.
        Item {
            id: checkBox
            objectName: "solve.check"
            anchors.bottom: skipBox.top
            width: parent.width
            visible: root.canCheckColours && !SolveController.isSolving
            // What it takes when it is there; the panel is given that much for any cube
            // that can have it.
            readonly property real room: root.canCheckColours ? checkButton.height + 2 * Theme.space1 : 0
            height: room

            AppButton {
                id: checkButton
                objectName: "solve.checkColours"
                // The edge the way out is at (narrow), so that the two are one column.
                anchors.right: parent.right; anchors.rightMargin: Theme.space3
                y: Theme.space1
                height: 30
                variant: "ghost"; text: qsTrId("scan.checkColours")
                onClicked: AppState.reviewScanFromSolve()
            }
        }

        // A person who can reduce a big cube themselves may jump over the reduction:
        // the cube on screen goes to the 3x3 it should have become, and the
        // steps carry on from there.
        Item {
            id: skipBox
            objectName: "solve.skip"
            anchors.bottom: buttons.top
            width: parent.width
            visible: SolveController.canSkipToCore && !SolveController.isSolving
            // What it takes when it is there; the panel is given that much
            // for any cube that has it (canSkipToCore: a 4x4 and up).
            readonly property real room: SolveController.size >= 4
                ? skipColumn.implicitHeight + 2 * Theme.space3 : 0
            height: visible ? room : 0

            Rectangle { width: parent.width; height: 2; color: Theme.divider }
            Column {
                id: skipColumn
                x: Theme.space3; y: Theme.space3
                width: parent.width - 2 * Theme.space3
                spacing: Theme.space1
                AppButton {
                    objectName: "solve.skip.button"
                    height: 34
                    variant: "secondary"; text: qsTrId("solve.skipToCore")
                    onClicked: SolveController.skipToCore()
                }
                Text {
                    visible: root.wide
                    width: parent.width
                    text: qsTrId("solve.skipToCore.note")
                    wrapMode: Text.WordWrap
                    font.family: Theme.fontHeading; font.pixelSize: Theme.px(12)
                    color: Theme.inkMuted(0.6)
                }
            }
        }

        // Wide: every stage, the current one opened out.
        Column {
            visible: root.wide
            anchors.top: methodBox.bottom; anchors.bottom: checkBox.top
            width: parent.width

            Text {
                width: parent.width
                padding: Theme.space3
                text: qsTrId("solve.stages")
                font.capitalization: Font.AllUppercase
                font.family: Theme.fontHeading; font.pixelSize: Theme.px(11); font.letterSpacing: 1.4
                color: Theme.inkMuted(0.6)
            }
            Rectangle { width: parent.width; height: 2; color: Theme.divider }
            ListView {
                width: parent.width
                height: parent.height - 46
                clip: true
                model: root.stageOrder
                delegate: Loader {
                    sourceComponent: stepRow
                    onLoaded: { item.idx = index; item.stage = modelData; item.copy = root.copyFor(modelData); }
                }
            }
        }

        // Narrow: the current stage only. Its room is stageWordsRoom; words
        // that need more (a translation, or a window too short to give the
        // panel all it needs) scroll rather than run under what is below,
        // which on a 3x3 includes the way out that sits over the panel's foot.
        Flickable {
            id: stageWords
            visible: !root.wide
            anchors.top: methodBox.bottom; anchors.bottom: checkBox.top
            anchors.left: parent.left; anchors.right: parent.right
            anchors.bottomMargin: leave.visible ? leave.height + Theme.space1 : 0
            contentWidth: width
            contentHeight: stageWordsColumn.y + stageWordsColumn.height
            bottomMargin: Theme.space3 // air under the last line, once scrolled to it
            clip: true
            boundsBehavior: Flickable.StopAtBounds
            interactive: contentHeight > height + 0.5

            Column {
                id: stageWordsColumn
                x: Theme.space4; y: Theme.space4
                width: stageWords.width - 2 * Theme.space4
                spacing: Theme.space1

                Text {
                    text: root.currentCopy ? root.currentCopy.title : ""
                    font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(20); color: Theme.ink
                }
                Text {
                    text: root.currentCopy ? root.currentCopy.detail : ""
                    font.family: Theme.fontHeading; font.pixelSize: Theme.px(13)
                    color: Theme.inkMuted(0.6)
                    width: parent.width; wrapMode: Text.WordWrap
                }
            }
        }
        // Where the words are in what there is, when there is more than shows.
        Rectangle {
            visible: !root.wide && stageWords.interactive
            anchors.right: stageWords.right; anchors.rightMargin: 2
            y: stageWords.y + stageWords.height * stageWords.visibleArea.yPosition
            width: 3
            height: stageWords.height * stageWords.visibleArea.heightRatio
            color: Theme.divider
        }

        Item {
            id: buttons
            anchors.bottom: parent.bottom
            width: parent.width
            height: 42 + 2 * Theme.space3

            Rectangle { width: parent.width; height: 2; color: Theme.divider }
            AppButton {
                id: previousButton
                objectName: "solve.previous"
                // Anchored, and not placed at an x: an x does not mirror, and the
                // button beside it, which is anchored to this one, would be
                // mirrored away from it.
                anchors.left: parent.left; anchors.leftMargin: Theme.space3
                y: Theme.space3 + 1
                height: 42
                variant: "secondary"; text: qsTrId("solution.previous")
                enabled: !SolveController.atStart
                onClicked: root.previous()
            }
            // The same button steps and, once there is nothing left to step,
            // leaves for the screen that says so.
            AppButton {
                objectName: "solve.next"
                anchors.left: previousButton.right; anchors.leftMargin: Theme.space2
                anchors.right: parent.right; anchors.rightMargin: Theme.space3
                y: Theme.space3 + 1
                height: 42
                variant: "primary"; text: SolveController.atEnd ? qsTrId("solve.finish") : qsTrId("solve.next")
                enabled: !SolveController.isSolving
                onClicked: SolveController.atEnd ? root.finish() : root.next()
            }
        }
    }

    // The way back when the cube and the solution have parted company: read
    // the cube again as it is now and solve it from there. Whatever is
    // already done stays done - the new solution starts from the cube as it
    // stands. In the header when there is room for it beside the hold line;
    // narrow, the hold line needs the whole header, and this sits above the
    // stepping buttons.
    AppButton {
        id: leave
        objectName: "solve.rescan"
        // Every size is scanned, so every size can be scanned again (at its own size:
        // AppState.rescan).
        // Anchored to the edge the count is at, and not placed at an x, which does not mirror:
        // wide, clear of the count (the header's own, which this cannot be anchored to: it is
        // not a sibling); narrow, at the same edge, above the stepping buttons and, on a cube
        // that has one, the way to skip to the 3x3 stage.
        anchors.right: parent.right
        anchors.rightMargin: Theme.space3
                             + (root.wide ? progress.width + help.width + 2 * Theme.space1 : 0)
        y: root.wide ? (header.height - height) / 2
                     : root.height - buttons.height - skipBox.height - checkBox.height - height - Theme.space1
        height: 30
        variant: "ghost"; text: qsTrId("solve.rescan")
        onClicked: AppState.rescan()
    }

    // ---- solving overlay: the solve runs off the UI thread (see
    // solve_controller.cpp) but there's nothing sensible to show until it
    // finishes - block interaction with a spinner rather than flashing the
    // previous solve's stale move data.
    Rectangle {
        anchors.fill: parent
        visible: SolveController.isSolving
        color: Theme.paper

        MouseArea { anchors.fill: parent }

        Column {
            anchors.centerIn: parent
            spacing: Theme.space3

            Rectangle {
                id: spinner
                anchors.horizontalCenter: parent.horizontalCenter
                width: 40; height: 40
                radius: 20
                color: "transparent"
                border.width: 4
                border.color: Theme.accent100

                Rectangle {
                    width: 10; height: 10; radius: 5
                    color: Theme.accent
                    anchors.top: parent.top
                    anchors.horizontalCenter: parent.horizontalCenter
                }

                RotationAnimation on rotation {
                    // Still, with the words under it, for reduced motion.
                    running: SolveController.isSolving && !Theme.reducedMotion
                    from: 0; to: 360
                    duration: 900
                    loops: Animation.Infinite
                }
            }
            Text {
                anchors.horizontalCenter: parent.horizontalCenter
                text: qsTrId("solve.solving")
                font.family: Theme.fontHeading; font.pixelSize: Theme.px(14)
                color: Theme.ink
            }
        }
    }
}
