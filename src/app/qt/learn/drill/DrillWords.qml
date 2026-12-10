// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
pragma Singleton
import QtQuick
import Cubeulator

// The words of Practise this and Coming back, from what LessonDrill says, and
// the colours its cube is drawn in. Every id is written out, as an id must be.
QtObject {
    // A turn as LessonDrill gives it ("R1": the side as held, quarter turns
    // clockwise), as a thing to do.
    function turn(move) {
        switch (move) {
        case "U1": return qsTrId("learn.drill.turn.u1");
        case "U2": return qsTrId("learn.drill.turn.u2");
        case "U3": return qsTrId("learn.drill.turn.u3");
        case "D1": return qsTrId("learn.drill.turn.d1");
        case "D2": return qsTrId("learn.drill.turn.d2");
        case "D3": return qsTrId("learn.drill.turn.d3");
        case "R1": return qsTrId("learn.drill.turn.r1");
        case "R2": return qsTrId("learn.drill.turn.r2");
        case "R3": return qsTrId("learn.drill.turn.r3");
        case "L1": return qsTrId("learn.drill.turn.l1");
        case "L2": return qsTrId("learn.drill.turn.l2");
        case "L3": return qsTrId("learn.drill.turn.l3");
        case "F1": return qsTrId("learn.drill.turn.f1");
        case "F2": return qsTrId("learn.drill.turn.f2");
        case "F3": return qsTrId("learn.drill.turn.f3");
        case "B1": return qsTrId("learn.drill.turn.b1");
        case "B2": return qsTrId("learn.drill.turn.b2");
        case "B3": return qsTrId("learn.drill.turn.b3");
        }
        return "";
    }

    // The arrow that goes with it (TurnArrow.kind).
    function arrow(move) {
        const arrows = {
            U1: "left", U3: "right", R1: "up", R3: "down", L3: "up", L1: "down",
            D3: "left", D1: "right", F1: "cw", F3: "ccw", B1: "ccw", B3: "cw"
        };
        return arrows[move] || "either";
    }

    // What a practice of a lesson asks for. On their own cube the daisy's petal
    // is put back afterwards, so that the cube is solved for the next one.
    function goal(lesson, onScreen) {
        switch (lesson) {
        case Learn.Daisy:
            return onScreen ? qsTrId("learn.drill.goal.daisy") : qsTrId("learn.drill.goal.daisyOwn");
        case Learn.WhiteCross: return qsTrId("learn.drill.goal.whiteCross");
        case Learn.WhiteCorners:
        case Learn.WhiteSide2:
            return qsTrId("learn.drill.goal.corner");
        case Learn.MiddleLayer: return qsTrId("learn.drill.goal.middle");
        case Learn.YellowCross: return qsTrId("learn.drill.goal.yellowCross");
        case Learn.MatchEdges: return qsTrId("learn.drill.goal.matchEdges");
        case Learn.PlaceCorners3:
        case Learn.PlaceCorners2:
            return qsTrId("learn.drill.goal.placeCorners");
        case Learn.TwistCorners3:
        case Learn.TwistCorners2:
            return qsTrId("learn.drill.goal.twist");
        }
        return "";
    }

    // The move to remember for it. The middle layer's Slide goes right or left,
    // and which is the thing to work out.
    function move(lesson) {
        switch (lesson) {
        case Learn.WhiteCorners:
        case Learn.WhiteSide2:
            return qsTrId("learn.drill.use.lift");
        case Learn.MiddleLayer: return qsTrId("learn.drill.use.slide");
        case Learn.YellowCross: return qsTrId("learn.drill.use.door");
        case Learn.MatchEdges: return qsTrId("learn.drill.use.fish");
        case Learn.PlaceCorners3:
        case Learn.PlaceCorners2:
            return qsTrId("learn.drill.use.chase");
        case Learn.TwistCorners3:
        case Learn.TwistCorners2:
            return qsTrId("learn.drill.use.twist");
        }
        return "";
    }

    // A colour name from LessonDrill as the colour the app draws it. Theme names
    // its stickers from a white-on-top cube: faceU is white and faceD yellow.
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

    // LessonDrill.cube as the 3D views are painted: a new object every time, or
    // null when there is no cube.
    function painted(picture) {
        const colours = picture.colours;
        if (colours === undefined)
            return null;
        let out = {};
        for (const side in colours)
            out[side] = colours[side].map(name => colourOf(name));
        return out;
    }

    // A colour as a word inside a sentence.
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

    // How to hold the cube in hand for what comes next. A 3x3's centres name two
    // sides; a 2x2 has none, so it is matched to the picture.
    function hold(topColour, frontColour) {
        if (topColour === "" || frontColour === "")
            return qsTrId("learn.drill.holdPicture");
        return qsTrId("learn.drill.hold").arg(colourWord(topColour)).arg(colourWord(frontColour));
    }

    // The side a key turns on the cube on screen, as TurnableCube takes them, or
    // "".
    function sideOfKey(key) {
        return key === Qt.Key_U ? "U" : key === Qt.Key_D ? "D" : key === Qt.Key_L ? "L"
             : key === Qt.Key_R ? "R" : key === Qt.Key_F ? "F" : key === Qt.Key_B ? "B" : "";
    }

    function digits(n) { return Qt.locale(Qt.uiLanguage).toString(n); }

    // Several things said one after another, each ended so that a voice pauses.
    function spoken(parts) {
        return parts.filter(part => part !== "")
            .map(part => /[.?!:。？！：]$/.test(part) ? part : part + ".").join(" ");
    }
}
