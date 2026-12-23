// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
pragma Singleton
import QtQuick
import Cubeulator
import "../art/art_cube.js" as Cube
import "../art/art_scenes.js" as Scenes

// The words of each lesson, by its number (Learn.Lesson), and which drawings go
// with them. Every id is written out, as an id must be. The path, the cards and
// the lesson screen all read them from this one place. The words themselves are
// docs/design/teaching/lessons.md's, written once in docs/design/strings.json,
// to the rules there under "How we write for a beginner".
//
// Where a lesson has no such part, the answer is "" or an empty list.
QtObject {
    function title(lesson) {
        switch (lesson) {
        case Learn.Meet3: return qsTrId("learn.lesson.meet3.title");
        case Learn.Daisy: return qsTrId("learn.lesson.daisy.title");
        case Learn.WhiteCross: return qsTrId("learn.lesson.whiteCross.title");
        case Learn.WhiteCorners: return qsTrId("learn.lesson.whiteCorners.title");
        case Learn.MiddleLayer: return qsTrId("learn.lesson.middleLayer.title");
        case Learn.YellowCross: return qsTrId("learn.lesson.yellowCross.title");
        case Learn.MatchEdges: return qsTrId("learn.lesson.matchEdges.title");
        case Learn.PlaceCorners3: return qsTrId("learn.lesson.placeCorners3.title");
        case Learn.TwistCorners3: return qsTrId("learn.lesson.twistCorners3.title");
        case Learn.Meet2: return qsTrId("learn.lesson.meet2.title");
        case Learn.WhiteSide2: return qsTrId("learn.lesson.whiteSide2.title");
        case Learn.PlaceCorners2: return qsTrId("learn.lesson.placeCorners2.title");
        case Learn.TwistCorners2: return qsTrId("learn.lesson.twistCorners2.title");
        }
        return "";
    }

    // A lesson that only shows the cube and its pieces: nothing to check, no
    // help to give, nothing to practise.
    function isMeeting(lesson) {
        return lesson === Learn.Meet3 || lesson === Learn.Meet2;
    }

    // A lesson done on the cube on the screen. Every other is done on the
    // learner's own, and says so as it opens.
    function onScreen(lesson) {
        return lesson === Learn.Meet3;
    }

    // Which cube to pick up: the banner at the top of a lesson.
    function cubeTitle(lesson) {
        if (onScreen(lesson))
            return qsTrId("learn.lesson.useScreen");
        return lesson >= Learn.Meet2 ? qsTrId("learn.lesson.useOwn2") : qsTrId("learn.lesson.useOwn");
    }
    function cubeLine(lesson) {
        return onScreen(lesson) ? qsTrId("learn.lesson.useScreenLine") : qsTrId("learn.lesson.useOwnLine");
    }

    // What the learner will make.
    function make(lesson) {
        switch (lesson) {
        case Learn.Meet3: return qsTrId("learn.lesson.meet3.make");
        case Learn.Daisy: return qsTrId("learn.lesson.daisy.make");
        case Learn.WhiteCross: return qsTrId("learn.lesson.whiteCross.make");
        case Learn.WhiteCorners: return qsTrId("learn.lesson.whiteCorners.make");
        case Learn.MiddleLayer: return qsTrId("learn.lesson.middleLayer.make");
        case Learn.YellowCross: return qsTrId("learn.lesson.yellowCross.make");
        case Learn.MatchEdges: return qsTrId("learn.lesson.matchEdges.make");
        case Learn.PlaceCorners3: return qsTrId("learn.lesson.placeCorners3.make");
        case Learn.TwistCorners3: return qsTrId("learn.lesson.twistCorners3.make");
        case Learn.WhiteSide2: return qsTrId("learn.lesson.whiteSide2.make");
        case Learn.PlaceCorners2: return qsTrId("learn.lesson.placeCorners2.make");
        // The last lesson of the 2x2 is the last of the 3x3, hints and all.
        case Learn.TwistCorners2: return qsTrId("learn.lesson.twistCorners3.make");
        }
        return "";
    }

    // Why the step matters.
    function why(lesson) {
        switch (lesson) {
        case Learn.Daisy: return qsTrId("learn.lesson.daisy.why");
        case Learn.WhiteCross: return qsTrId("learn.lesson.whiteCross.why");
        case Learn.WhiteCorners: return qsTrId("learn.lesson.whiteCorners.why");
        case Learn.MiddleLayer: return qsTrId("learn.lesson.middleLayer.why");
        case Learn.YellowCross: return qsTrId("learn.lesson.yellowCross.why");
        case Learn.MatchEdges: return qsTrId("learn.lesson.matchEdges.why");
        case Learn.PlaceCorners3: return qsTrId("learn.lesson.placeCorners3.why");
        }
        return "";
    }

    // Something to know before starting.
    function warning(lesson) {
        switch (lesson) {
        case Learn.TwistCorners3:
        case Learn.TwistCorners2:
            return qsTrId("learn.lesson.twistCorners3.warning");
        }
        return "";
    }

    // The kinds of piece the lesson introduces, each with its picture. A 2x2
    // has only the corner.
    function pieces(lesson) {
        const corner = { drawing: "pieceCorner", name: qsTrId("learn.lesson.meet3.corner"),
                         line: qsTrId("learn.lesson.meet3.cornerLine") };
        if (lesson === Learn.Meet2)
            return [corner];
        if (lesson !== Learn.Meet3)
            return [];
        return [
            { drawing: "pieceCentre", name: qsTrId("learn.lesson.meet3.centre"),
              line: qsTrId("learn.lesson.meet3.centreLine") },
            { drawing: "pieceEdge", name: qsTrId("learn.lesson.meet3.edge"),
              line: qsTrId("learn.lesson.meet3.edgeLine") },
            corner
        ];
    }
    // What comes after them.
    function piecesAfter(lesson) {
        return lesson === Learn.Meet3 ? qsTrId("learn.lesson.meet3.next") : "";
    }

    // The white cross is easy to take for the daisy that is already there: the
    // two side by side, what there is now and what to make, each with a few
    // words under it. Then what to remember about them, and the cross that looks
    // right and is not.
    function beforeAndAfter(lesson) {
        if (lesson !== Learn.WhiteCross)
            return [];
        return [
            { drawing: "daisy", words: qsTrId("learn.lesson.whiteCross.before") },
            { drawing: "crossUnder", words: qsTrId("learn.lesson.whiteCross.after") }
        ];
    }
    function beforeAndAfterNote(lesson) {
        return lesson === Learn.WhiteCross ? qsTrId("learn.lesson.whiteCross.yellowStays") : "";
    }
    function notThis(lesson) {
        return lesson === Learn.WhiteCross
            ? { drawing: "crossWrong", words: qsTrId("learn.lesson.whiteCross.noMatch") } : null;
    }

    // The numbered instructions, in order.
    function steps(lesson) {
        switch (lesson) {
        case Learn.Daisy: return [qsTrId("learn.lesson.daisy.step1"), qsTrId("learn.lesson.daisy.step2"),
                                  qsTrId("learn.lesson.daisy.step3"), qsTrId("learn.lesson.daisy.step4")];
        case Learn.WhiteCross: return [qsTrId("learn.lesson.whiteCross.step1"), qsTrId("learn.lesson.whiteCross.step2"),
                                       qsTrId("learn.lesson.whiteCross.step3"), qsTrId("learn.lesson.whiteCross.step4"),
                                       qsTrId("learn.lesson.whiteCross.step5"), qsTrId("learn.lesson.whiteCross.step6")];
        case Learn.WhiteCorners: return [qsTrId("learn.lesson.whiteCorners.step1"),
                                         qsTrId("learn.lesson.whiteCorners.step2"),
                                         qsTrId("learn.lesson.whiteCorners.step3"),
                                         qsTrId("learn.lesson.whiteCorners.step4"),
                                         qsTrId("learn.lesson.whiteCorners.step5"),
                                         qsTrId("learn.lesson.whiteCorners.step6"),
                                         qsTrId("learn.lesson.whiteCorners.step7")];
        case Learn.MiddleLayer: return [qsTrId("learn.lesson.middleLayer.step1"),
                                        qsTrId("learn.lesson.middleLayer.step2"),
                                        qsTrId("learn.lesson.middleLayer.step3"),
                                        qsTrId("learn.lesson.middleLayer.step4"),
                                        qsTrId("learn.lesson.middleLayer.step5"),
                                        qsTrId("learn.lesson.middleLayer.step6")];
        case Learn.MatchEdges: return [qsTrId("learn.lesson.matchEdges.step1"), qsTrId("learn.lesson.matchEdges.step2"),
                                       qsTrId("learn.lesson.matchEdges.step3"), qsTrId("learn.lesson.matchEdges.step4")];
        case Learn.PlaceCorners3: return [qsTrId("learn.lesson.placeCorners3.step1"),
                                          qsTrId("learn.lesson.placeCorners3.step2"),
                                          qsTrId("learn.lesson.placeCorners3.step3"),
                                          qsTrId("learn.lesson.placeCorners3.step4")];
        case Learn.Meet2: return [qsTrId("learn.lesson.meet2.step1"), qsTrId("learn.lesson.meet2.step2"),
                                  qsTrId("learn.lesson.meet2.step3")];
        case Learn.WhiteSide2: return [qsTrId("learn.lesson.whiteSide2.step1"), qsTrId("learn.lesson.whiteSide2.step2"),
                                       qsTrId("learn.lesson.whiteSide2.step3"), qsTrId("learn.lesson.whiteSide2.step4"),
                                       qsTrId("learn.lesson.whiteSide2.step5"), qsTrId("learn.lesson.whiteSide2.step6"),
                                       qsTrId("learn.lesson.whiteSide2.step7")];
        case Learn.PlaceCorners2: return [qsTrId("learn.lesson.placeCorners2.step1"),
                                          qsTrId("learn.lesson.placeCorners2.step2"),
                                          qsTrId("learn.lesson.placeCorners2.step3"),
                                          qsTrId("learn.lesson.placeCorners2.step4")];
        case Learn.TwistCorners3:
        case Learn.TwistCorners2:
            return [qsTrId("learn.lesson.twistCorners3.step1"), qsTrId("learn.lesson.twistCorners3.step2"),
                    qsTrId("learn.lesson.twistCorners3.step3"), qsTrId("learn.lesson.twistCorners3.step4"),
                    qsTrId("learn.lesson.twistCorners3.step5"), qsTrId("learn.lesson.twistCorners3.step6")];
        }
        return [];
    }
    // The drawing under a step (counted from 0) that is hard to picture.
    function stepDrawing(lesson, index) {
        if (lesson === Learn.WhiteCross)
            return index === 2 ? "lineUp" : index === 3 ? "turnTwice" : "";
        return "";
    }

    // Some lessons are done by what the learner sees: the daisy by where the
    // white is, the yellow cross by the shape on top. Each case, with its
    // drawing and what to do, under a heading and what to know first, and what
    // comes after.
    function shapesTitle(lesson) {
        if (lesson === Learn.Daisy)
            return qsTrId("learn.lesson.daisy.casesTitle");
        return lesson === Learn.YellowCross ? qsTrId("learn.lesson.haveAGo") : "";
    }
    function shapesIntro(lesson) {
        if (lesson === Learn.Daisy)
            return qsTrId("learn.lesson.daisy.makeRoom");
        return lesson === Learn.YellowCross ? qsTrId("learn.lesson.yellowCross.look") : "";
    }
    function shapes(lesson) {
        if (lesson === Learn.Daisy) {
            return [
                { drawing: "whiteOnRight", name: qsTrId("learn.lesson.daisy.caseRight"),
                  todo: qsTrId("learn.lesson.daisy.caseRightDo") },
                { drawing: "whiteOnLeft", name: qsTrId("learn.lesson.daisy.caseLeft"),
                  todo: qsTrId("learn.lesson.daisy.caseLeftDo") },
                { drawing: "whiteAtTop", name: qsTrId("learn.lesson.daisy.caseTop"),
                  todo: qsTrId("learn.lesson.daisy.caseTopDo") },
                { drawing: "whiteAtBottom", name: qsTrId("learn.lesson.daisy.caseBottom"),
                  todo: qsTrId("learn.lesson.daisy.caseBottomDo") },
                { drawing: "whiteUnder", name: qsTrId("learn.lesson.daisy.caseUnder"),
                  todo: qsTrId("learn.lesson.daisy.caseUnderDo") }
            ];
        }
        if (lesson !== Learn.YellowCross)
            return [];
        return [
            { drawing: "yellowDot", name: qsTrId("learn.lesson.yellowCross.dot"),
              todo: qsTrId("learn.lesson.yellowCross.dotDo") },
            { drawing: "yellowL", name: qsTrId("learn.lesson.yellowCross.bent"),
              todo: qsTrId("learn.lesson.yellowCross.bentDo") },
            { drawing: "yellowLine", name: qsTrId("learn.lesson.yellowCross.line"),
              todo: qsTrId("learn.lesson.yellowCross.lineDo") },
            { drawing: "yellowPlus", name: qsTrId("learn.lesson.yellowCross.plus"),
              todo: qsTrId("learn.lesson.yellowCross.plusDo") }
        ];
    }
    function shapesOutro(lesson) {
        if (lesson === Learn.Daisy)
            return qsTrId("learn.lesson.daisy.again");
        return lesson === Learn.YellowCross ? qsTrId("learn.lesson.yellowCross.atMost") : "";
    }

    // The move patterns the lesson uses, by name ("lift", "slideRight"...): the
    // name is also the drawing of it (LessonArt).
    function patterns(lesson) {
        switch (lesson) {
        case Learn.WhiteCorners:
        case Learn.WhiteSide2:
            return ["lift"];
        case Learn.MiddleLayer: return ["slideRight", "slideLeft"];
        case Learn.YellowCross: return ["door"];
        case Learn.MatchEdges: return ["fish"];
        case Learn.PlaceCorners3:
        case Learn.PlaceCorners2:
            return ["chase"];
        case Learn.TwistCorners3:
        case Learn.TwistCorners2:
            return ["twist"];
        }
        return [];
    }
    function patternName(pattern) {
        switch (pattern) {
        case "lift": return qsTrId("learn.pattern.lift.name");
        case "slideRight": return qsTrId("learn.pattern.slideRight.name");
        case "slideLeft": return qsTrId("learn.pattern.slideLeft.name");
        case "door": return qsTrId("learn.pattern.door.name");
        case "fish": return qsTrId("learn.pattern.fish.name");
        case "chase": return qsTrId("learn.pattern.chase.name");
        case "twist": return qsTrId("learn.pattern.twist.name");
        }
        return "";
    }
    // What a move is for, which its name does not say.
    function patternUse(pattern) {
        switch (pattern) {
        case "lift": return qsTrId("learn.pattern.lift.use");
        case "slideRight": return qsTrId("learn.pattern.slideRight.use");
        case "slideLeft": return qsTrId("learn.pattern.slideLeft.use");
        case "door": return qsTrId("learn.pattern.door.use");
        case "fish": return qsTrId("learn.pattern.fish.use");
        case "chase": return qsTrId("learn.pattern.chase.use");
        case "twist": return qsTrId("learn.pattern.twist.use");
        }
        return "";
    }
    // Whether a step (counted from 0) is where the lesson first asks for its
    // move by name: "Show this move" goes under it. The yellow cross asks
    // for the Door in its cases, and has the button after them.
    function stepNamesMove(lesson, index) {
        switch (lesson) {
        case Learn.WhiteCorners:
        case Learn.WhiteSide2:
            return index === 5;
        case Learn.MiddleLayer: return index === 4;
        case Learn.MatchEdges:
        case Learn.PlaceCorners3:
        case Learn.TwistCorners3:
        case Learn.TwistCorners2:
            return index === 2;
        case Learn.PlaceCorners2: return index === 3;
        }
        return false;
    }

    // ---- Cube words ---------------------------------------------------------
    // The moves whose names a lesson uses. The Door has the Lift inside it.
    function lessonMoves(lesson) {
        return lesson === Learn.YellowCross ? ["door", "lift"] : patterns(lesson);
    }
    // The rest of the moves of the course on show, in the order it teaches them.
    function otherMoves(lesson) {
        const all = Learn.cubeSize === 2 ? ["lift", "chase", "twist"]
            : ["lift", "slideRight", "slideLeft", "door", "fish", "chase", "twist"];
        const here = lessonMoves(lesson);
        return all.filter((move) => here.indexOf(move) < 0);
    }
    // The other words the course on show uses, with a drawing where there is
    // one. A 2x2 has only corners, and no layer in the middle.
    function words() {
        const corner = { key: "corner", drawing: "pieceCorner", name: qsTrId("learn.lesson.meet3.corner"),
                         line: qsTrId("learn.lesson.meet3.cornerLine") };
        const side = { key: "side", drawing: "", name: qsTrId("learn.words.side"),
                       line: qsTrId("learn.words.sideLine") };
        const layer = { key: "layer", drawing: "", name: qsTrId("learn.words.layer"),
                        line: Learn.cubeSize === 2 ? qsTrId("learn.words.layerLine2")
                                                   : qsTrId("learn.words.layerLine") };
        if (Learn.cubeSize === 2)
            return [corner, side, layer];
        return [
            { key: "centre", drawing: "pieceCentre", name: qsTrId("learn.lesson.meet3.centre"),
              line: qsTrId("learn.lesson.meet3.centreLine") },
            { key: "edge", drawing: "pieceEdge", name: qsTrId("learn.lesson.meet3.edge"),
              line: qsTrId("learn.lesson.meet3.edgeLine") },
            corner, side, layer,
            { key: "petal", drawing: "daisy", name: qsTrId("learn.words.petal"),
              line: qsTrId("learn.words.petalLine") }
        ];
    }
    // What read aloud says of it: the lesson's own moves, which it was most
    // likely opened for, or, where there are none, the parts of the cube.
    function wordsSpeech(lesson) {
        var parts = [];
        const here = lessonMoves(lesson);
        if (here.length > 0) {
            parts.push(qsTrId("learn.words.moveLine"));
            for (const move of here)
                parts.push(patternName(move), patternUse(move), patternMoves(move), patternTrick(move));
        } else {
            for (const word of words())
                parts.push(word.name, word.line);
        }
        return sentences(parts);
    }

    // A turn as it is said everywhere in teaching mode, a whole instruction
    // ("Turn the right side up"): in a lesson, on the turn buttons and in Help.
    // `code` is the side as held and its quarter turns clockwise seen from
    // outside it, "R1". The back is said as it is seen from the front.
    function turnWords(code) {
        switch (code) {
        case "U1": return qsTrId("learn.say.topLeft");
        case "U2": return qsTrId("learn.say.topTwice");
        case "U3": return qsTrId("learn.say.topRight");
        case "R1": return qsTrId("learn.say.rightUp");
        case "R2": return qsTrId("learn.say.rightTwice");
        case "R3": return qsTrId("learn.say.rightDown");
        case "L1": return qsTrId("learn.say.leftDown");
        case "L2": return qsTrId("learn.say.leftTwice");
        case "L3": return qsTrId("learn.say.leftUp");
        case "D1": return qsTrId("learn.say.bottomRight");
        case "D2": return qsTrId("learn.say.bottomTwice");
        case "D3": return qsTrId("learn.say.bottomLeft");
        case "F1": return qsTrId("learn.say.frontClockwise");
        case "F2": return qsTrId("learn.say.frontTwice");
        case "F3": return qsTrId("learn.say.frontAnticlockwise");
        case "B1": return qsTrId("learn.say.backAnticlockwise");
        case "B2": return qsTrId("learn.say.backTwice");
        case "B3": return qsTrId("learn.say.backClockwise");
        }
        return "";
    }

    // A pattern's turns one by one, in the same words, from the notation its
    // drawing is made from. The Door has the Lift in the middle of it, which is
    // said by its name.
    function patternTurns(pattern) {
        if (pattern === "door")
            return [turnWords("F1"), qsTrId("learn.pattern.door.doLift"), turnWords("F3")];
        const notation = Scenes.PATTERNS[pattern];
        return notation ? Cube.parse(notation).map((move) => turnWords(move.face + move.turns)) : [];
    }
    // The same as one run of words.
    function patternMoves(pattern) {
        return sentences(patternTurns(pattern));
    }
    function patternTrick(pattern) {
        switch (pattern) {
        case "lift": return qsTrId("learn.pattern.lift.trick");
        case "slideRight": return qsTrId("learn.pattern.slideRight.trick");
        case "slideLeft": return qsTrId("learn.pattern.slideLeft.trick");
        case "door": return qsTrId("learn.pattern.door.trick");
        case "fish": return qsTrId("learn.pattern.fish.trick");
        case "chase": return qsTrId("learn.pattern.chase.trick");
        case "twist": return qsTrId("learn.pattern.twist.trick");
        }
        return "";
    }

    // The question a stuck learner asks, and the answer.
    function stuckTitle(lesson) {
        switch (lesson) {
        case Learn.WhiteCorners: return qsTrId("learn.lesson.whiteCorners.stuckTitle");
        case Learn.MiddleLayer: return qsTrId("learn.lesson.middleLayer.stuckTitle");
        case Learn.PlaceCorners3: return qsTrId("learn.lesson.placeCorners3.stuckTitle");
        case Learn.PlaceCorners2: return qsTrId("learn.lesson.placeCorners2.stuckTitle");
        }
        return "";
    }
    function stuck(lesson) {
        switch (lesson) {
        case Learn.WhiteCorners: return qsTrId("learn.lesson.whiteCorners.stuck");
        case Learn.MiddleLayer: return qsTrId("learn.lesson.middleLayer.stuck");
        case Learn.PlaceCorners3: return qsTrId("learn.lesson.placeCorners3.stuck");
        case Learn.PlaceCorners2: return qsTrId("learn.lesson.placeCorners2.stuck");
        }
        return "";
    }

    // A mistake people often make.
    function slip(lesson) {
        switch (lesson) {
        case Learn.Daisy: return qsTrId("learn.lesson.daisy.slip");
        case Learn.WhiteCross: return qsTrId("learn.lesson.whiteCross.slip");
        case Learn.TwistCorners3:
        case Learn.TwistCorners2:
            return qsTrId("learn.lesson.twistCorners3.slip");
        }
        return "";
    }

    // The drawing of when to use a pattern, which goes beside its name: the
    // upside-down T that goes right, or left. A drawing says nothing to a screen
    // reader, so each is where the words say which it is.
    function patternDrawing(pattern) {
        switch (pattern) {
        case "slideRight": return "tGoesRight";
        case "slideLeft": return "tGoesLeft";
        }
        return "";
    }

    // The lesson's own drawings, by LessonArt's names. A pattern's are drawn
    // with the pattern, a case with the case, and the pieces and the before and
    // after with their words.
    function drawings(lesson) {
        switch (lesson) {
        case Learn.Daisy: return ["daisy"];
        case Learn.WhiteCorners:
        case Learn.WhiteSide2:
            return ["cornerAbove"];
        case Learn.MatchEdges: return ["matchingPair"];
        case Learn.PlaceCorners3:
        case Learn.TwistCorners3:
        case Learn.PlaceCorners2:
        case Learn.TwistCorners2:
            return ["twistedCorner"];
        }
        return [];
    }
    // What is said under a drawing.
    function drawingWords(drawing) {
        return drawing === "daisy" ? qsTrId("learn.lesson.daisy.goal") : "";
    }

    // The whole lesson as one run of words, in the order it is on screen: what
    // read aloud says.
    function speech(lesson) {
        var parts = [title(lesson)];
        // The lesson on the screen's cube says so where it is turned.
        if (!onScreen(lesson))
            parts.push(cubeTitle(lesson), cubeLine(lesson));
        parts.push(make(lesson));
        var kinds = pieces(lesson);
        for (var p = 0; p < kinds.length; ++p)
            parts.push(kinds[p].name, kinds[p].line);
        parts.push(piecesAfter(lesson));
        var both = beforeAndAfter(lesson);
        for (var b = 0; b < both.length; ++b)
            parts.push(both[b].words);
        parts.push(beforeAndAfterNote(lesson));
        if (notThis(lesson))
            parts.push(notThis(lesson).words);
        var drawn = drawings(lesson);
        for (var d = 0; d < drawn.length; ++d)
            parts.push(drawingWords(drawn[d]));
        parts.push(why(lesson));
        var moves = patterns(lesson);
        for (var m = 0; m < moves.length; ++m)
            parts.push(patternName(moves[m]), patternUse(moves[m]), patternMoves(moves[m]), patternTrick(moves[m]));
        parts.push(warning(lesson));
        parts = parts.concat(steps(lesson));
        // The yellow cross's heading is only "Do these steps".
        if (lesson === Learn.Daisy)
            parts.push(shapesTitle(lesson));
        parts.push(shapesIntro(lesson));
        var all = shapes(lesson);
        for (var s = 0; s < all.length; ++s)
            parts.push(all[s].name, all[s].todo);
        parts.push(shapesOutro(lesson), stuckTitle(lesson), stuck(lesson));
        if (slip(lesson) !== "")
            parts.push(qsTrId("learn.lesson.slip"), slip(lesson));
        return sentences(parts);
    }

    // Pieces of text as one run for a voice.
    function sentences(parts) {
        var said = [];
        for (var i = 0; i < parts.length; ++i) {
            var part = parts[i];
            if (part === "")
                continue;
            // A title or a name ends without a full stop; a voice needs one to
            // pause on.
            said.push(/[.?!:。？！：]$/.test(part) ? part : part + ".");
        }
        return said.join(" ");
    }
}
