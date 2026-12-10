// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
pragma Singleton
import QtQuick
import Cubeulator

// What Help says: LessonHelp's facts turned into words, for someone of about
// eight who has never solved a cube. A turn is a whole instruction ("Turn the
// right side up"), a side is a colour or a place, and a step is its lesson's two
// hints, or words of its own where the step is not the usual one
// (LessonHelp.Kind). Every id is written out, as an id must be.
QtObject {
    function digits(n) {
        return Qt.locale(Qt.uiLanguage).toString(n);
    }
    // A cube colour as a bare word inside a sentence, from the name the
    // controller gives it.
    function colour(name) {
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
    // Where a side is for the person holding the cube, inside a sentence.
    function place(name) {
        switch (name) {
        case "top": return qsTrId("solve.mistake.place.top");
        case "bottom": return qsTrId("solve.mistake.place.bottom");
        case "left": return qsTrId("solve.mistake.place.left");
        case "right": return qsTrId("solve.mistake.place.right");
        case "front": return qsTrId("solve.mistake.place.front");
        case "back": return qsTrId("solve.mistake.place.back");
        }
        return "";
    }

    // A turn as LessonHelp names it, "R1": the side as held, and quarter turns
    // clockwise seen from outside it. The back is said as it is seen from the
    // front, as everywhere in the app.
    function turn(code) {
        switch (code) {
        case "U1": return qsTrId("learn.help.turn.topLeft");
        case "U2": return qsTrId("learn.help.turn.topTwice");
        case "U3": return qsTrId("learn.help.turn.topRight");
        case "R1": return qsTrId("learn.help.turn.rightUp");
        case "R2": return qsTrId("learn.help.turn.rightTwice");
        case "R3": return qsTrId("learn.help.turn.rightDown");
        case "L1": return qsTrId("learn.help.turn.leftDown");
        case "L2": return qsTrId("learn.help.turn.leftTwice");
        case "L3": return qsTrId("learn.help.turn.leftUp");
        case "D1": return qsTrId("learn.help.turn.bottomRight");
        case "D2": return qsTrId("learn.help.turn.bottomTwice");
        case "D3": return qsTrId("learn.help.turn.bottomLeft");
        case "F1": return qsTrId("learn.help.turn.frontClockwise");
        case "F2": return qsTrId("learn.help.turn.frontTwice");
        case "F3": return qsTrId("learn.help.turn.frontAnticlockwise");
        case "B1": return qsTrId("learn.help.turn.backAnticlockwise");
        case "B2": return qsTrId("learn.help.turn.backTwice");
        case "B3": return qsTrId("learn.help.turn.backClockwise");
        }
        return "";
    }
    // The TurnArrow that goes with a turn.
    function arrow(code) {
        if (code.charAt(1) === "2")
            return "either";
        switch (code) {
        case "U1": case "D3": return "left";
        case "U3": case "D1": return "right";
        case "R1": case "L3": return "up";
        case "R3": case "L1": return "down";
        case "F1": case "B3": return "cw";
        }
        return "ccw";
    }

    // A lesson's own two hints, which docs/design/teaching/lessons.md writes.
    function pieceHint(lesson) {
        switch (lesson) {
        case Learn.Daisy: return qsTrId("learn.lesson.daisy.hintPiece");
        case Learn.WhiteCross: return qsTrId("learn.lesson.whiteCross.hintPiece");
        case Learn.WhiteCorners: return qsTrId("learn.lesson.whiteCorners.hintPiece");
        case Learn.MiddleLayer: return qsTrId("learn.lesson.middleLayer.hintPiece");
        case Learn.YellowCross: return qsTrId("learn.lesson.yellowCross.hintPiece");
        case Learn.MatchEdges: return qsTrId("learn.lesson.matchEdges.hintPiece");
        case Learn.PlaceCorners3: return qsTrId("learn.lesson.placeCorners3.hintPiece");
        case Learn.TwistCorners3: return qsTrId("learn.lesson.twistCorners3.hintPiece");
        case Learn.WhiteSide2: return qsTrId("learn.lesson.whiteSide2.hintPiece");
        case Learn.PlaceCorners2: return qsTrId("learn.lesson.placeCorners2.hintPiece");
        // The last lesson of the 2x2 is the last of the 3x3, hints and all.
        case Learn.TwistCorners2: return qsTrId("learn.lesson.twistCorners3.hintPiece");
        }
        return "";
    }
    function ideaHint(lesson) {
        switch (lesson) {
        case Learn.Daisy: return qsTrId("learn.lesson.daisy.hintIdea");
        case Learn.WhiteCross: return qsTrId("learn.lesson.whiteCross.hintIdea");
        case Learn.WhiteCorners: return qsTrId("learn.lesson.whiteCorners.hintIdea");
        case Learn.MiddleLayer: return qsTrId("learn.lesson.middleLayer.hintIdea");
        case Learn.YellowCross: return qsTrId("learn.lesson.yellowCross.hintIdea");
        case Learn.MatchEdges: return qsTrId("learn.lesson.matchEdges.hintIdea");
        case Learn.PlaceCorners3: return qsTrId("learn.lesson.placeCorners3.hintIdea");
        case Learn.TwistCorners3: return qsTrId("learn.lesson.twistCorners3.hintIdea");
        case Learn.WhiteSide2: return qsTrId("learn.lesson.whiteSide2.hintIdea");
        case Learn.PlaceCorners2: return qsTrId("learn.lesson.placeCorners2.hintIdea");
        case Learn.TwistCorners2: return qsTrId("learn.lesson.twistCorners3.hintIdea");
        }
        return "";
    }

    // The first layer: which piece.
    readonly property string piece: {
        switch (LessonHelp.kind) {
        case LessonHelp.TakeOut:
            if (LessonHelp.stepLesson === Learn.WhiteCross)
                return qsTrId("learn.help.takeOut.petal");
            if (LessonHelp.stepLesson === Learn.MiddleLayer)
                return qsTrId("learn.help.takeOut.edge");
            return qsTrId("learn.help.takeOut.corner");
        case LessonHelp.OppositePair: return qsTrId("learn.help.opposite");
        case LessonHelp.AllMatch: return qsTrId("learn.help.allMatch");
        case LessonHelp.NoneHome: return qsTrId("learn.help.noneHome");
        case LessonHelp.AllHome: return qsTrId("learn.help.allHome");
        case LessonHelp.NextTwisted: return qsTrId("learn.help.nextTwisted");
        case LessonHelp.FinishSpin: return qsTrId("learn.help.finish");
        case LessonHelp.WholeCube: return qsTrId("learn.help.wholeCube");
        }
        return pieceHint(LessonHelp.stepLesson);
    }

    // The second: what to do with it.
    readonly property string idea: {
        switch (LessonHelp.kind) {
        case LessonHelp.TakeOut:
            if (LessonHelp.stepLesson === Learn.WhiteCross)
                return qsTrId("learn.help.takeOut.petal.idea");
            if (LessonHelp.stepLesson === Learn.MiddleLayer)
                return qsTrId("learn.help.takeOut.edge.idea");
            return qsTrId("learn.help.takeOut.corner.idea");
        case LessonHelp.OppositePair: return qsTrId("learn.help.opposite.idea");
        case LessonHelp.AllMatch: return qsTrId("learn.help.allMatch.idea");
        case LessonHelp.NoneHome: return qsTrId("learn.help.noneHome.idea");
        case LessonHelp.AllHome: return qsTrId("learn.help.allHome.idea");
        case LessonHelp.NextTwisted: return qsTrId("learn.help.nextTwisted.idea");
        case LessonHelp.FinishSpin: return qsTrId("learn.help.finish.idea");
        // The Twist is four turns.
        case LessonHelp.WholeCube:
            return qsTrId("learn.help.wholeCube.idea").arg(digits(LessonHelp.turns.length / 4));
        }
        return ideaHint(LessonHelp.stepLesson);
    }

    // The pattern the idea leads to: the step's own, or the one that follows
    // once the top has been spun into place. "" for free turns.
    readonly property string pattern: LessonHelp.pattern !== "" ? LessonHelp.pattern
                                                               : LessonHelp.patternAfter

    // The drawing that goes with the idea (LessonArt), or "".
    readonly property string drawing: {
        if (LessonHelp.kind === LessonHelp.TakeOut)
            return "";
        switch (LessonHelp.stepLesson) {
        case Learn.Daisy: return "daisy";
        case Learn.WhiteCross: return "whiteCross";
        case Learn.WhiteCorners:
        case Learn.WhiteSide2: return "cornerAbove";
        case Learn.MiddleLayer: return pattern === "slideLeft" ? "tGoesLeft" : "tGoesRight";
        case Learn.YellowCross: return LessonHelp.shape;
        case Learn.MatchEdges: return LessonHelp.kind === LessonHelp.Usual ? "matchingPair" : "";
        case Learn.PlaceCorners3:
        case Learn.PlaceCorners2:
        case Learn.TwistCorners3:
        case Learn.TwistCorners2: return "twistedCorner";
        }
        return "";
    }

    // That something earlier is being put right first, or "".
    readonly property string earlier: LessonHelp.stepLesson !== LessonHelp.lesson
        ? qsTrId("learn.help.earlier").arg(LessonText.title(LessonHelp.stepLesson)) : ""

    // Where to look for the piece. After a slip there is something else to say
    // first: that it can be put right.
    readonly property string find: LessonHelp.kind === LessonHelp.WholeCube
        ? qsTrId("learn.help.wholeCube.find")
        : LessonHelp.onScreen ? qsTrId("learn.help.find.screen") : qsTrId("learn.help.find.yours")
    // How to hold the cube in the hand to match the picture. Nothing to say of
    // the cube on screen, which is already held that way.
    readonly property string hold: LessonHelp.onScreen ? ""
        : LessonHelp.topColour !== ""
        ? qsTrId("learn.help.hold").arg(colour(LessonHelp.topColour)).arg(colour(LessonHelp.frontColour))
        : qsTrId("learn.help.holdPicture")
    // The whole cube goes round before the next turn: the learner's by their
    // hands, the one on screen by itself.
    readonly property string turnRound: LessonHelp.onScreen ? qsTrId("learn.help.screenTurned")
        : LessonHelp.frontColour !== ""
        ? qsTrId("learn.help.turnRound").arg(colour(LessonHelp.frontColour))
        : qsTrId("learn.help.turnRoundPicture")
}
