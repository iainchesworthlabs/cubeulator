// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// The cube on screen that the learner turns (TurnableCube), painted as
// LessonDrill has it, with the layer to turn leaning the way it goes. It also
// shows a turn the app makes for them, and hands it to LessonDrill once it has
// been seen.
Item {
    id: root

    // The turn to lean towards ("R1"), or "".
    property string lean: ""
    // A turn the app is showing: 1 to take it as the next, -1 to go back one.
    property int pending: 0

    // Shows the turn asked for being made, and then takes it.
    function next() {
        cube.landAll(); // a turn still going lands first
        if (LessonDrill.turn !== "")
            show(LessonDrill.turn, 1);
    }
    // The same for going back one.
    function back() {
        cube.landAll();
        if (!LessonDrill.canGoBack)
            return;
        if (LessonDrill.backTurn === "")
            LessonDrill.back();
        else
            show(LessonDrill.backTurn, -1);
    }
    // A turn by key, "R" and 1 or 3.
    function key(side, turns) { cube.chooseTurn(side + turns); }

    function show(turn, step) {
        pending = step;
        if (!cube.playMove(turn.charAt(0), Number(turn.charAt(1))))
            landed();
    }
    function landed() {
        const step = pending;
        pending = 0;
        if (step > 0)
            LessonDrill.next();
        else if (step < 0)
            LessonDrill.back();
    }

    // The cube drops its lean when it is touched, and a new cube comes with
    // none: it is put back once things are still.
    onLeanChanged: leanSoon.restart()
    Component.onCompleted: leanSoon.restart()
    Timer {
        id: leanSoon
        interval: 0
        onTriggered: cube.preview = root.lean
    }
    Connections {
        target: LessonDrill
        function onCubeChanged() { leanSoon.restart(); }
    }

    TurnableCube {
        id: cube
        objectName: "drill.cube"
        anchors.fill: parent
        size: LessonDrill.cube.size ?? 3
        faceletColors: DrillWords.painted(LessonDrill.cube)
        onTurned: (face, turns) => LessonDrill.turned(face, turns)
        onMovePlayed: root.landed()
        onGestureChanged: if (gesture === null) leanSoon.restart()
    }
}
