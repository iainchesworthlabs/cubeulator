// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator
import "../art/art_cube.js" as Art

// A cube on screen that the learner turns by swiping a layer, with buttons and
// keys for anyone who cannot swipe (docs/design/teaching/README.md, "Practise
// this"). It draws what it is given and says what was asked of it; whoever uses
// it keeps the cube.
//
// Swiping: a finger or the mouse put on the cube and moved takes hold of the
// layer under it that runs that way. The layer follows, the rest of the cube
// sits back and the words under the cube name the turn, so which layer will
// move is on show before it does. Let go and it goes the quarter turn; go back
// to where the swipe began and nothing happens. The middle layer of a 3x3 does
// not turn. A swipe that begins beside the cube turns no layer: it looks round
// the cube, which comes back when let go.
//
// Keys, while the cube or one of its buttons has focus: U, D, L, R, F and B
// turn that side clockwise, with Shift the other way; the arrow keys look round.
// A screen that wants them wherever focus is gives the cube its own with
// Keys.forwardTo.
//
// Whoever uses it can ask for a turn (`asked`): that layer leans the way it has
// to go, over and over, with an arrow along it. And can leave out the line and
// the button under the cube (`footerShown`), to say and offer its own.
//
// It fills the width it is given, or as much of it as the height leaves room
// for.
Item {
    id: root

    // The side length: 2 or 3.
    property int size: 3
    // The stickers, as Cube3DView.faceletColors takes them: side letter ("U",
    // "D", "L", "R", "F", "B") -> size * size colours, each side as seen from
    // outside it. null is a solved cube, yellow on top and green in front, as
    // the lessons hold it. A new object is a new cube: whatever has been turned
    // since the last one is forgotten.
    property var faceletColors: null

    // The learner has turned a side: its letter, and the quarter turns
    // clockwise as seen from outside it (1, 2 or 3). The cube on screen has
    // already shown it. (A playMove of that same turn from the handler, asking
    // for it to be shown, does not turn it again.)
    signal turned(string face, int turns)

    // Plays a turn, so that the learner sees it made. False if it is no turn.
    // A turn still under way lands first. The learner's swipes, buttons and
    // keys do nothing while it plays.
    function playMove(face, turns) {
        const report = root.reporting;
        if (report !== null && !report.shown && report.face === face && report.turns === turns) {
            report.shown = true;
            return true;
        }
        return root.start(face, turns, false);
    }

    // A turn asked for with playMove has been shown.
    signal movePlayed()

    // True while a layer is going all the way round.
    readonly property bool turning: cube !== null && cube.playing

    // The turn buttons are up. The button under the cube, which says Show or
    // Hide, flips it.
    property bool buttonsShown: false

    // A turn the learner is asked to make ("U1"), or "".
    property string asked: ""
    // The line under the cube and the button that brings the turn buttons up.
    property bool footerShown: true

    implicitWidth: 280
    implicitHeight: (width > 0 ? width : implicitWidth) + footer.height
                    + (buttonsShown ? padHeight(width) + Theme.space2 : 0)
    // The cube is the same way round in every language.
    LayoutMirroring.enabled: false
    LayoutMirroring.childrenInherit: true

    // ---- the words for a turn ----------------------------------------------
    // By move: the side's letter and its quarter turns. The back is said as it
    // is seen from the front, as everywhere in the app.
    readonly property var moveWords: ({
        U1: qsTrId("learn.say.topLeft"), U3: qsTrId("learn.say.topRight"),
        R1: qsTrId("learn.say.rightUp"), R3: qsTrId("learn.say.rightDown"),
        L3: qsTrId("learn.say.leftUp"), L1: qsTrId("learn.say.leftDown"),
        D3: qsTrId("learn.say.bottomLeft"), D1: qsTrId("learn.say.bottomRight"),
        F1: qsTrId("learn.say.frontClockwise"), F3: qsTrId("learn.say.frontAnticlockwise"),
        B1: qsTrId("learn.cube.say.backAnticlockwise"), B3: qsTrId("learn.cube.say.backClockwise")
    })
    readonly property var moveArrows: ({
        U1: "left", U3: "right", R1: "up", R3: "down", L3: "up", L1: "down",
        D3: "left", D1: "right", F1: "cw", F3: "ccw", B1: "ccw", B3: "cw"
    })
    // The words for a move ("U1"), as the start of a line.
    function labelFor(move) {
        if (move === "")
            return "";
        const side = move.charAt(0);
        const words = move.charAt(1) === "2" ? qsTrId("learn.cube.twice").arg(moveWords[side + "1"])
                                             : moveWords[move];
        if (!words)
            return "";
        return words.charAt(0).toLocaleUpperCase() + words.slice(1);
    }
    function arrowFor(move) {
        return move.charAt(1) === "2" ? "either" : (moveArrows[move] || "either");
    }

    // ---- turning -----------------------------------------------------------
    readonly property Item cube: viewLoader.item
    // The turn under way: { face, turns, byLearner }, or null.
    property var pending: null
    // The turn `turned` is being emitted for, while it is: { face, turns, shown }.
    property var reporting: null

    function isTurn(face, turns) {
        return "UDLRFB".indexOf(face) >= 0 && face.length === 1
               && (turns === 1 || turns === 2 || turns === 3);
    }

    function playingForTheApp() {
        return pending !== null && !pending.byLearner && cube !== null && cube.playing;
    }

    // Lands whatever is turning, and whatever its landing starts.
    function landAll() {
        for (let i = 0; cube !== null && cube.playing && i < 100; ++i)
            cube.finishPlaying();
    }

    function start(face, turns, byLearner) {
        if (cube === null || !isTurn(face, turns))
            return false;
        landAll();
        gesture = null;
        dragMove = "";
        snapBack.stop();
        preview = "";
        pending = { face: face, turns: turns, byLearner: byLearner };
        say("turn", face + turns);
        if (size === 2)
            cube.playMove(face, 0, 0, turns);
        else
            cube.playMove(face, turns);
        return true;
    }

    // A turn the learner asked for, by swipe, button or key.
    function learnerTurn(face, turns) {
        if (!root.enabled || playingForTheApp())
            return;
        start(face, turns, true);
    }

    function chooseTurn(move) {
        learnerTurn(move.charAt(0), Number(move.charAt(1)));
    }

    function landed() {
        const move = pending;
        pending = null;
        if (move === null)
            return;
        if (!move.byLearner) {
            root.movePlayed();
            return;
        }
        const report = { face: move.face, turns: move.turns, shown: false };
        reporting = report;
        root.turned(move.face, move.turns);
        reporting = null;
        // Whoever asked to see it is told that they have.
        if (report.shown)
            root.movePlayed();
    }

    Connections {
        target: root.cube
        function onMovePlayed() { root.landed(); }
    }

    // A new cube: nothing is in hand and nothing is under way.
    function forget() {
        pending = null;
        gesture = null;
        dragMove = "";
        snapBack.stop();
    }
    onFaceletColorsChanged: forget()
    onSizeChanged: {
        forget();
        homeSpring.stop();
    }

    // ---- where things are on screen ----------------------------------------
    // The cube from above and to the right of the front: the top, the front and
    // the right side, which between them have a part of every layer.
    readonly property real viewPitch: 28
    readonly property real viewYaw: -32
    // Both 3D views look at a cube from eight half-edges away through a lens of
    // 26 degrees, top to bottom. cube_system_test.cpp holds what follows to
    // what they draw.
    readonly property real cameraAway: 8
    readonly property real halfLens: Math.tan(13 * Math.PI / 180)
    // Pixels to a unit of the scene at one unit from the camera.
    function focalLength() { return (cubeArea.height / 2) / halfLens; }
    // The length of an edge of the cube on screen, near enough.
    function edgeLength() { return 2 * focalLength() / cameraAway; }
    // The cube's own x (to the right side), y (to the top) and z (to the front)
    // as directions in the scene, as it is looked at now.
    function cubeAxes() {
        const sides = cube.sideDirections();
        return [sides.R, sides.U, sides.F];
    }

    // Where a point of the cube is in cubeArea. The cube runs from -1 to 1 along
    // each of its own axes.
    function project(point) {
        const axes = cubeAxes();
        const scene = [0, 1, 2].map(i => axes[0][i] * point[0] + axes[1][i] * point[1]
                                         + axes[2][i] * point[2]);
        const scale = focalLength() / (cameraAway - scene[2]);
        return Qt.point(cubeArea.width / 2 + scene[0] * scale,
                        cubeArea.height / 2 - scene[1] * scale);
    }
    // The same in this item's coordinates.
    function cubePoint(x, y, z) {
        const at = project([x, y, z]);
        return Qt.point(cubeArea.x + at.x, cubeArea.y + at.y);
    }

    // What of the cube is under a point of cubeArea: { axis, sign, at } - the
    // side it is on (the axis it faces along, and which way) and where on the
    // cube - or null beside the cube.
    function hitTest(x, y) {
        const axes = cubeAxes();
        const ray = [(x - cubeArea.width / 2) / focalLength(),
                     -(y - cubeArea.height / 2) / focalLength(), -1];
        const from = axes.map(axis => axis[2] * cameraAway);
        const along = axes.map(axis => axis[0] * ray[0] + axis[1] * ray[1] + axis[2] * ray[2]);
        let near = -Infinity;
        let far = Infinity;
        let side = null;
        for (let i = 0; i < 3; ++i) {
            if (Math.abs(along[i]) < 1e-9) {
                if (Math.abs(from[i]) > 1)
                    return null;
                continue;
            }
            const low = (-1 - from[i]) / along[i];
            const high = (1 - from[i]) / along[i];
            if (Math.min(low, high) > near) {
                near = Math.min(low, high);
                side = { axis: i, sign: low < high ? -1 : 1 };
            }
            far = Math.min(far, Math.max(low, high));
        }
        if (side === null || near > far)
            return null;
        side.at = from.map((value, i) => value + along[i] * near);
        return side;
    }

    // ---- the arrow for the turn asked for ----------------------------------
    // Where a point of the cube is in cubeArea with the cube held still, as it
    // is seen when nobody is looking round it: turned about the upright by
    // viewYaw, then tipped by viewPitch. [x, y].
    function projectStill(point) {
        const yaw = viewYaw * Math.PI / 180;
        const pitch = viewPitch * Math.PI / 180;
        const x = Math.cos(yaw) * point[0] + Math.sin(yaw) * point[2];
        const z = -Math.sin(yaw) * point[0] + Math.cos(yaw) * point[2];
        const y = Math.cos(pitch) * point[1] - Math.sin(pitch) * z;
        const near = Math.sin(pitch) * point[1] + Math.cos(pitch) * z;
        const scale = focalLength() / (cameraAway - near);
        return [cubeArea.width / 2 + x * scale, cubeArea.height / 2 - y * scale];
    }
    // The way a move's layer goes across the front of the cube, as points of
    // the cube, from the tail of the arrow to its head. The back has no part of
    // the front: [].
    function arrowPoints(move) {
        const out = size === 3 ? 2 / 3 : 0.5;  // the middle of an outer layer
        const reach = 0.86;
        const z = 1.02;
        let line = [];
        // Each as a quarter turn clockwise goes ("U1", "R1"...).
        switch (move.charAt(0)) {
        case "U": line = [[reach, out, z], [-reach, out, z]]; break;
        case "D": line = [[-reach, -out, z], [reach, -out, z]]; break;
        case "R": line = [[out, -reach, z], [out, reach, z]]; break;
        case "L": line = [[-out, reach, z], [-out, -reach, z]]; break;
        case "F":
            for (let i = 0; i <= 30; ++i) {
                const a = (150 - 210 * i / 30) * Math.PI / 180;
                line.push([0.66 * Math.cos(a), 0.66 * Math.sin(a), z]);
            }
            break;
        }
        return move.charAt(1) === "3" ? line.reverse() : line;
    }

    // ---- swiping -----------------------------------------------------------
    // Within this much of the middle of a 3x3, in half-edges, a swipe is on the
    // middle layer. The middle sticker reaches a third of the way out; the
    // layers that turn are given the rest of it.
    readonly property real middleBand: 0.22

    // The layer a swipe takes hold of: the one under where it began that runs
    // the way it goes. { face, layer, spin, x, y } - the side ("" for the middle
    // layer), which end of its axis it is, which way round that axis the finger
    // is pushing, and the direction of the swipe on screen.
    function readSwipe(hit, dx, dy) {
        const here = project(hit.at);
        let best = null;
        for (let i = 0; i < 3; ++i) {
            if (i === hit.axis)
                continue;
            const there = hit.at.slice();
            there[i] += 0.2;
            const to = project(there);
            const length = Math.hypot(to.x - here.x, to.y - here.y) || 1;
            const x = (to.x - here.x) / length;
            const y = (to.y - here.y) / length;
            const far = dx * x + dy * y;
            if (best === null || Math.abs(far) > Math.abs(best.far))
                best = { axis: i, x: x, y: y, far: far };
        }
        const way = best.far >= 0 ? 1 : -1;
        const normal = [0, 0, 0];
        normal[hit.axis] = hit.sign;
        const go = [0, 0, 0];
        go[best.axis] = way;
        // The axis that carries a point on this side that way.
        const about = [normal[1] * go[2] - normal[2] * go[1],
                       normal[2] * go[0] - normal[0] * go[2],
                       normal[0] * go[1] - normal[1] * go[0]];
        const axis = about[0] !== 0 ? 0 : (about[1] !== 0 ? 1 : 2);
        const where = hit.at[axis];
        const layer = root.size === 2 ? (where >= 0 ? 1 : -1)
                    : where > middleBand ? 1 : (where < -middleBand ? -1 : 0);
        return {
            face: layer === 0 ? "" : ["LR", "DU", "BF"][axis].charAt(layer > 0 ? 1 : 0),
            layer: layer,
            spin: about[axis],
            x: best.x * way,
            y: best.y * way
        };
    }

    // The finger or the mouse that is down: { look: true, x, y } beside the
    // cube, { look: false, x, y, hit, swipe } on it. null when nothing is.
    property var gesture: null
    // The move the layer in hand would make if let go now, or "".
    property string dragMove: ""

    // How far a swipe goes before it takes hold of a layer, and before letting
    // go turns it.
    function holdDistance() { return Math.max(8, Math.min(16, edgeLength() * 0.08)); }
    function turnDistance() { return Math.max(holdDistance() + 8, edgeLength() * 0.18); }

    // The layer of `face`, as the view's own turn describes it.
    function viewTurn(face) {
        return size === 2 ? cube.moveTurn(face, 0, 0, 1) : cube.moveTurn(face, 1);
    }
    function lift(face) {
        const turn = viewTurn(face);
        const held = size === 2 ? cube.held : cube.heldLayer;
        if (held && held.axis === turn.axis
                && (size === 2 ? held.first === turn.first : held.layer === turn.layer))
            return;
        cube.setDown(0);
        cube.pickUp(turn);
    }
    // A layer let go of short of a turn goes back.
    function putBack() {
        dragMove = "";
        if (cube === null)
            return;
        if (Theme.reducedMotion)
            cube.setDown(0);
        else
            snapBack.restart();
    }

    function press(x, y) {
        gesture = null;
        if (cube === null || playingForTheApp())
            return;
        homeSpring.stop();
        // Before looking for the layer: what is still turning lands first.
        landAll();
        // (Landing it may have set the app turning.)
        if (playingForTheApp())
            return;
        if (snapBack.running) {
            snapBack.stop();
            cube.setDown(0);
        }
        preview = "";
        const hit = hitTest(x, y);
        gesture = hit === null ? { look: true, x: x, y: y }
                               : { look: false, x: x, y: y, hit: hit, swipe: null };
    }

    function drag(x, y) {
        const now = gesture;
        if (now === null)
            return;
        if (now.look) {
            cube.dragYaw += (x - now.x) * 0.5;
            cube.dragPitch = Math.max(-85 - viewPitch,
                                      Math.min(85 - viewPitch, cube.dragPitch + (y - now.y) * 0.5));
            now.x = x;
            now.y = y;
            return;
        }
        const dx = x - now.x;
        const dy = y - now.y;
        const distance = Math.hypot(dx, dy);
        if (now.swipe === null) {
            if (distance < holdDistance())
                return;
            now.swipe = readSwipe(now.hit, dx, dy);
            if (now.swipe.layer === 0)
                say("middle", "");
        } else if (distance < holdDistance() / 2) {
            // Back where it began: let go of the layer, and any may be taken.
            now.swipe = null;
            dragMove = "";
            cube.setDown(0);
            return;
        }
        const swipe = now.swipe;
        if (swipe.layer === 0)
            return;
        const far = dx * swipe.x + dy * swipe.y;
        const degrees = 90 * swipe.spin * Math.max(-1, Math.min(1, far / (edgeLength() * 0.8)));
        lift(swipe.face);
        cube.turnAngle = degrees;
        dragMove = degrees === 0 ? "" : swipe.face + (degrees * swipe.layer < 0 ? 1 : 3);
    }

    function release(x, y) {
        drag(x, y);
        const now = gesture;
        gesture = null;
        if (now === null)
            return;
        if (now.look) {
            lookHome();
            return;
        }
        if (now.swipe === null || now.swipe.layer === 0)
            return;
        const far = (x - now.x) * now.swipe.x + (y - now.y) * now.swipe.y;
        if (Math.abs(far) < turnDistance() || dragMove === "") {
            putBack();
            return;
        }
        const move = dragMove;
        dragMove = "";
        chooseTurn(move);
    }

    // The press was taken away (another window, a call): nothing turns.
    function cancel() {
        const now = gesture;
        gesture = null;
        if (now === null)
            return;
        if (now.look)
            lookHome();
        else
            putBack();
    }

    NumberAnimation {
        id: snapBack
        target: root.cube
        property: "turnAngle"
        to: 0
        duration: 140
        easing.type: Easing.OutCubic
        onFinished: root.cube.setDown(0)
    }

    // ---- looking round -----------------------------------------------------
    function lookHome() {
        if (cube === null)
            return;
        // Whole turns wound on are dropped: it looks the same without them and
        // comes home the short way.
        cube.dragYaw = ((cube.dragYaw + 180) % 360 + 360) % 360 - 180;
        if (Theme.reducedMotion) {
            cube.dragYaw = 0;
            cube.dragPitch = 0;
        } else {
            homeSpring.restart();
        }
    }
    ParallelAnimation {
        id: homeSpring
        NumberAnimation { target: root.cube; property: "dragYaw"; to: 0; duration: 450; easing.type: Easing.OutCubic }
        NumberAnimation { target: root.cube; property: "dragPitch"; to: 0; duration: 450; easing.type: Easing.OutCubic }
    }

    // ---- keys ----------------------------------------------------------------
    // The arrow key that is looking round, or 0.
    property int lookKey: 0
    Keys.onPressed: (event) => {
        if (event.modifiers & (Qt.ControlModifier | Qt.AltModifier | Qt.MetaModifier))
            return;
        const side = event.key === Qt.Key_U ? "U" : event.key === Qt.Key_D ? "D"
                   : event.key === Qt.Key_L ? "L" : event.key === Qt.Key_R ? "R"
                   : event.key === Qt.Key_F ? "F" : event.key === Qt.Key_B ? "B" : "";
        if (side !== "") {
            event.accepted = true;
            // Held down it does not turn again and again.
            if (!event.isAutoRepeat)
                root.learnerTurn(side, (event.modifiers & Qt.ShiftModifier) ? 3 : 1);
            return;
        }
        // Far enough round to see the side the arrow points to.
        const yaw = event.key === Qt.Key_Left ? 80 : event.key === Qt.Key_Right ? -80 : 0;
        const pitch = event.key === Qt.Key_Up ? 45 : event.key === Qt.Key_Down ? -75 : 0;
        if ((yaw === 0 && pitch === 0) || root.cube === null)
            return;
        event.accepted = true;
        homeSpring.stop();
        root.lookKey = event.key;
        root.cube.dragYaw = yaw;
        root.cube.dragPitch = pitch;
    }
    Keys.onReleased: (event) => {
        if (event.key !== root.lookKey || event.isAutoRepeat)
            return;
        event.accepted = true;
        root.lookKey = 0;
        root.lookHome();
    }

    // ---- the buttons -------------------------------------------------------
    // The move whose button the pointer or the keyboard is on: its layer leans
    // the way it would go.
    property string preview: ""
    // The move the cube leans towards now: the one asked for, or the one under
    // the pointer. None while a finger has hold of the cube.
    readonly property string leaning: gesture !== null ? "" : asked !== "" ? asked : preview
    function pointAt(move, on) {
        if (on)
            preview = move;
        else if (preview === move)
            preview = "";
    }
    // A button that goes with the pointer on it never says that it has left.
    onButtonsShownChanged: preview = ""

    // About how tall the buttons are under a cube this wide (TurnButtons.qml:
    // rows of 48, and a little more where a label takes two lines).
    function padHeight(width) {
        const rows = width - 2 * Theme.space2 >= 706 ? 3 : 6;
        return rows * 48 + (rows - 1) * 6 + 12;
    }
    // Under the cube where there is room for them with the cube still a good
    // size; otherwise on a sheet of their own.
    readonly property bool buttonsUnder: buttonsShown && width >= 360
        && height >= 220 + footer.height + padHeight(width) + Theme.space2
    readonly property bool sheetUp: buttonsShown && !buttonsUnder && visible
        && Window.contentItem !== null

    function closeButtons() {
        buttonsShown = false;
        toggle.forceActiveFocus();
    }

    // ---- what is said under the cube ----------------------------------------
    // "turn" or "middle" for a while after one happens, or "".
    property string note: ""
    property string noteMove: ""
    function say(what, move) {
        note = what;
        noteMove = move;
        noteGone.restart();
        voice.say(what === "turn" ? labelFor(move) : qsTrId("learn.cube.middle"));
    }
    Timer {
        id: noteGone
        interval: 2500
        onTriggered: root.note = ""
    }
    readonly property string shownMove: dragMove !== "" ? dragMove : (note === "turn" ? noteMove : "")
    readonly property string words: shownMove !== "" ? labelFor(shownMove)
        : note === "middle" ? qsTrId("learn.cube.middle")
        : cubeArea.activeFocus ? qsTrId("learn.cube.keys") : qsTrId("learn.cube.hint")

    // ---- the cube ----------------------------------------------------------
    readonly property real underCube: footer.height
        + (buttonsUnder ? under.height + Theme.space2 : 0)
    readonly property real cubeSide: Math.max(0, Math.min(width, height - underCube))

    Item {
        id: cubeArea
        objectName: "learn.cube.area"
        width: root.cubeSide
        height: root.cubeSide
        x: Math.round((root.width - width) / 2)
        y: Math.max(0, Math.round((root.height - root.underCube - height) / 2))

        activeFocusOnTab: true
        Accessible.role: Accessible.Graphic
        Accessible.name: qsTrId("learn.cube.title")
        Accessible.description: qsTrId("learn.cube.help")
        Accessible.focusable: true
        // Pressed by a screen reader, it brings the buttons up.
        Accessible.onPressAction: if (root.footerShown) root.buttonsShown = !root.buttonsShown

        // Each turn is said as it is made.
        Announcer {
            id: voice
            objectName: "learn.cube.voice"
            repeatAfter: 0
        }

        Loader {
            id: viewLoader
            anchors.fill: parent
            sourceComponent: root.size === 2 ? cube2 : cube3
        }

        // The way the turn asked for goes, drawn on the cube. Gone while the
        // cube is moving or being looked round, when it would be somewhere else.
        Canvas {
            id: askedArrow
            objectName: "learn.cube.arrow"
            anchors.fill: parent
            readonly property string move: root.asked
            visible: move !== "" && root.gesture === null && !root.turning && root.lookKey === 0
            Accessible.ignored: true
            onMoveChanged: requestPaint()
            onVisibleChanged: requestPaint()
            onWidthChanged: requestPaint()
            onHeightChanged: requestPaint()
            onPaint: {
                const ctx = getContext("2d");
                ctx.reset();
                ctx.clearRect(0, 0, width, height);
                const points = root.arrowPoints(move).map((point) => root.projectStill(point));
                if (points.length < 2 || width <= 0)
                    return;
                Art.arrow(ctx, points, root.edgeLength() * 0.085, "end",
                          { halo: "#FFFFFF", arrow: Theme.accent });
            }
        }

        MouseArea {
            anchors.fill: parent
            // A swipe on the cube turns it; it does not scroll the page.
            preventStealing: true
            cursorShape: pressed ? Qt.ClosedHandCursor : Qt.OpenHandCursor
            onPressed: (mouse) => root.press(mouse.x, mouse.y)
            onPositionChanged: (mouse) => root.drag(mouse.x, mouse.y)
            onReleased: (mouse) => root.release(mouse.x, mouse.y)
            onCanceled: root.cancel()
        }

        FocusRing {}
    }

    // A solved cube as the lessons hold it: yellow on top, green in front.
    function oneColour(colour) {
        return new Array(size * size).fill(colour);
    }
    readonly property var solved: ({
        U: oneColour(Theme.faceD), D: oneColour(Theme.faceU),
        F: oneColour(Theme.faceF), B: oneColour(Theme.faceB),
        R: oneColour(Theme.faceL), L: oneColour(Theme.faceR)
    })
    readonly property var painting: faceletColors ? faceletColors : solved

    Component {
        id: cube3
        Cube3DView {
            interactive: false  // the swipes here are the cube's drags
            autoRotate: false
            // The colours are matched against a real cube.
            evenLight: true
            shaderStyle: SettingsState.shaderStyleIndex
            showStats: SettingsState.statsForNerds
            homeRotation: Qt.vector3d(0, 0, 0)
            viewPitch: root.viewPitch
            viewYaw: root.viewYaw
            faceletColors: root.painting
            guideFace: root.leaning.charAt(0)
            guideTurns: root.leaning === "" ? 1 : Number(root.leaning.charAt(1))
            // The rest of the cube sits back while a layer is in hand.
            guideDim: 0.45
        }
    }
    Component {
        id: cube2
        CubeNView {
            size: 2
            interactive: false
            autoRotate: false
            evenLight: true
            shaderStyle: SettingsState.shaderStyleIndex
            showStats: SettingsState.statsForNerds
            homeRotation: Qt.vector3d(0, 0, 0)
            viewPitch: root.viewPitch
            viewYaw: root.viewYaw
            faceletColors: root.painting
            guideFace: root.leaning.charAt(0)
            guideTurns: root.leaning === "" ? 1 : Number(root.leaning.charAt(1))
            guideDim: 0.45
        }
    }

    // ---- under the cube ----------------------------------------------------
    Item {
        id: footer
        width: root.width
        visible: root.footerShown
        height: visible ? Math.max(48, toggle.implicitHeight) : 0
        y: cubeArea.y + cubeArea.height

        TurnArrow {
            id: wordsArrow
            visible: root.shownMove !== ""
            anchors.left: parent.left; anchors.leftMargin: Theme.space2
            anchors.verticalCenter: parent.verticalCenter
            width: 22; height: 22
            kind: root.arrowFor(root.shownMove)
        }
        Text {
            objectName: "learn.cube.words"
            anchors.left: wordsArrow.visible ? wordsArrow.right : parent.left
            anchors.leftMargin: Theme.space2
            anchors.right: toggle.left; anchors.rightMargin: Theme.space2
            anchors.verticalCenter: parent.verticalCenter
            height: parent.height
            verticalAlignment: Text.AlignVCenter
            text: root.words
            wrapMode: Text.WordWrap
            fontSizeMode: Text.Fit
            minimumPixelSize: 10
            font.family: Theme.fontHeading
            font.pixelSize: root.shownMove !== "" ? 17 : 13
            font.weight: root.shownMove !== "" ? Font.ExtraBold : Font.Normal
            color: root.shownMove !== "" ? Theme.ink : Theme.inkMuted(0.7)
            // A reader is told each turn as it is made, and the cube says how
            // it is turned.
            Accessible.ignored: true
        }
        AppButton {
            id: toggle
            objectName: "learn.cube.buttons"
            anchors.right: parent.right; anchors.rightMargin: Theme.space2
            anchors.verticalCenter: parent.verticalCenter
            maxWidth: Math.max(80, parent.width * 0.55)
            variant: root.buttonsShown ? "secondary" : "ghost"
            // It says what pressing it will do.
            text: root.buttonsShown ? qsTrId("learn.cube.buttons.hide")
                                    : qsTrId("learn.cube.buttons.show")
            onClicked: {
                const byKeyboard = toggle.activeFocus;
                root.buttonsShown = !root.buttonsShown;
                // The sheet is at the end of the Tab order; take the keyboard
                // to it.
                if (byKeyboard && root.sheetUp)
                    sheetClose.forceActiveFocus();
            }
        }
    }

    Loader {
        id: under
        active: root.buttonsUnder
        x: Theme.space2
        y: footer.y + footer.height + Theme.space2
        width: root.width - 2 * Theme.space2
        sourceComponent: TurnButtons {
            cube: root
            width: under.width
        }
    }

    // ---- the sheet ---------------------------------------------------------
    // Over the whole screen, and not inside the cube's own box, which may be
    // small: at the bottom where that leaves the cube clear, otherwise beside
    // it. The rest of the screen, the cube too, goes on working.
    Rectangle {
        id: sheet
        objectName: "learn.cube.sheet"
        parent: root.Window.contentItem
        visible: root.sheetUp
        z: 20
        width: parent ? Math.min(parent.width, 390) : 390
        height: sheetColumn.height + 2 * Theme.space3
        color: Theme.paper
        border.width: 2
        border.color: Theme.divider
        LayoutMirroring.enabled: false
        LayoutMirroring.childrenInherit: true
        Accessible.role: Accessible.Pane
        Accessible.name: qsTrId("learn.cube.buttons.title")

        // The cube's keys work from the buttons too.
        Keys.forwardTo: [root]
        Keys.onEscapePressed: root.closeButtons()
        Keys.onBackPressed: root.closeButtons()

        function place() {
            if (!parent || !root.sheetUp)
                return;
            const at = cubeArea.mapToItem(parent, 0, 0);
            const middle = at.x + cubeArea.width / 2 - width / 2;
            let left = Math.max(0, Math.min(parent.width - width, middle));
            let top = parent.height - height;
            if (top < at.y + cubeArea.height) {
                // No room below. Beside all of this item if it fits there, so
                // that the words under the cube stay in view; else beside the
                // cube itself.
                const box = root.mapToItem(parent, 0, 0);
                const room = [[box.x, root.width], [at.x, cubeArea.width]];
                for (const [from, across] of room) {
                    const before = from >= width;
                    if (before || parent.width - from - across >= width) {
                        left = before ? from - width : from + across;
                        top = Math.max(0, Math.min(parent.height - height,
                                                   at.y + cubeArea.height / 2 - height / 2));
                        break;
                    }
                }
            }
            x = Math.round(left);
            y = Math.round(top);
        }
        onVisibleChanged: placeSoon.restart()
        onHeightChanged: placeSoon.restart()
        onWidthChanged: placeSoon.restart()

        // Presses on the sheet stay on the sheet.
        MouseArea { anchors.fill: parent }

        Column {
            id: sheetColumn
            x: Theme.space3; y: Theme.space3
            width: parent.width - 2 * Theme.space3
            spacing: Theme.space2

            Item {
                width: parent.width
                height: sheetClose.height
                Text {
                    anchors.left: parent.left; anchors.right: sheetClose.left
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTrId("learn.cube.buttons.title")
                    wrapMode: Text.WordWrap
                    font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: 16
                    color: Theme.ink
                    Accessible.role: Accessible.Heading
                    Accessible.name: text
                }
                AppButton {
                    id: sheetClose
                    objectName: "learn.cube.buttons.close"
                    anchors.right: parent.right
                    variant: "ghost"
                    text: qsTrId("common.close")
                    onClicked: {
                        const byKeyboard = sheetClose.activeFocus;
                        root.buttonsShown = false;
                        if (byKeyboard)
                            toggle.forceActiveFocus();
                    }
                }
            }
            Loader {
                width: parent.width
                active: root.sheetUp
                sourceComponent: TurnButtons {
                    cube: root
                    width: sheetColumn.width
                }
            }
        }
    }
    // The screen has laid itself out by then. (A Timer, not Qt.callLater, which
    // outlives the item it was called for.)
    Timer {
        id: placeSoon
        interval: 0
        onTriggered: sheet.place()
    }
    Connections {
        target: root.Window.contentItem
        function onWidthChanged() { placeSoon.restart(); }
        function onHeightChanged() { placeSoon.restart(); }
    }
    onWidthChanged: placeSoon.restart()
    onHeightChanged: placeSoon.restart()
}
