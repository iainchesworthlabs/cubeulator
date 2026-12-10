// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
pragma Singleton
import QtQuick
import Cubeulator

// The words of each lesson, by its number (Learn.Lesson), and which drawings go
// with them. Every id is written out, as an id must be. The path, the cards and
// the lesson screen all read them from this one place. The words themselves are
// docs/design/teaching/lessons.md's, written once in docs/design/strings.json.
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

    // The numbered instructions, in order.
    function steps(lesson) {
        switch (lesson) {
        case Learn.Meet3: return [qsTrId("learn.lesson.meet3.step1"), qsTrId("learn.lesson.meet3.step2"),
                                  qsTrId("learn.lesson.meet3.step3"), qsTrId("learn.lesson.meet3.step4"),
                                  qsTrId("learn.lesson.meet3.step5")];
        case Learn.Daisy: return [qsTrId("learn.lesson.daisy.step1"), qsTrId("learn.lesson.daisy.step2"),
                                  qsTrId("learn.lesson.daisy.step3"), qsTrId("learn.lesson.daisy.step4"),
                                  qsTrId("learn.lesson.daisy.step5")];
        case Learn.WhiteCross: return [qsTrId("learn.lesson.whiteCross.step1"), qsTrId("learn.lesson.whiteCross.step2"),
                                       qsTrId("learn.lesson.whiteCross.step3"), qsTrId("learn.lesson.whiteCross.step4")];
        case Learn.WhiteCorners: return [qsTrId("learn.lesson.whiteCorners.step1"),
                                         qsTrId("learn.lesson.whiteCorners.step2"),
                                         qsTrId("learn.lesson.whiteCorners.step3"),
                                         qsTrId("learn.lesson.whiteCorners.step4"),
                                         qsTrId("learn.lesson.whiteCorners.step5")];
        case Learn.MiddleLayer: return [qsTrId("learn.lesson.middleLayer.step1"),
                                        qsTrId("learn.lesson.middleLayer.step2"),
                                        qsTrId("learn.lesson.middleLayer.step3"),
                                        qsTrId("learn.lesson.middleLayer.step4"),
                                        qsTrId("learn.lesson.middleLayer.step5")];
        case Learn.MatchEdges: return [qsTrId("learn.lesson.matchEdges.step1"), qsTrId("learn.lesson.matchEdges.step2"),
                                       qsTrId("learn.lesson.matchEdges.step3"), qsTrId("learn.lesson.matchEdges.step4")];
        case Learn.PlaceCorners3: return [qsTrId("learn.lesson.placeCorners3.step1"),
                                          qsTrId("learn.lesson.placeCorners3.step2"),
                                          qsTrId("learn.lesson.placeCorners3.step3"),
                                          qsTrId("learn.lesson.placeCorners3.step4")];
        case Learn.Meet2: return [qsTrId("learn.lesson.meet2.step1")];
        case Learn.WhiteSide2: return [qsTrId("learn.lesson.whiteSide2.step1"), qsTrId("learn.lesson.whiteSide2.step2"),
                                       qsTrId("learn.lesson.whiteSide2.step3"), qsTrId("learn.lesson.whiteSide2.step4"),
                                       qsTrId("learn.lesson.whiteSide2.step5")];
        case Learn.PlaceCorners2: return [qsTrId("learn.lesson.placeCorners2.step1"),
                                          qsTrId("learn.lesson.placeCorners2.step2")];
        case Learn.TwistCorners3:
        case Learn.TwistCorners2:
            return [qsTrId("learn.lesson.twistCorners3.step1"), qsTrId("learn.lesson.twistCorners3.step2"),
                    qsTrId("learn.lesson.twistCorners3.step3"), qsTrId("learn.lesson.twistCorners3.step4"),
                    qsTrId("learn.lesson.twistCorners3.step5")];
        }
        return [];
    }

    // The yellow cross is done by the shape on top, not by numbered steps.
    // What comes before the shapes, each shape and what to do with it (and the
    // drawing of it), and what comes after.
    function shapesIntro(lesson) {
        return lesson === Learn.YellowCross ? qsTrId("learn.lesson.yellowCross.look") : "";
    }
    function shapes(lesson) {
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
    function patternMoves(pattern) {
        switch (pattern) {
        case "lift": return qsTrId("learn.pattern.lift.moves");
        case "slideRight": return qsTrId("learn.pattern.slideRight.moves");
        case "slideLeft": return qsTrId("learn.pattern.slideLeft.moves");
        case "door": return qsTrId("learn.pattern.door.moves");
        case "fish": return qsTrId("learn.pattern.fish.moves");
        case "chase": return qsTrId("learn.pattern.chase.moves");
        case "twist": return qsTrId("learn.pattern.twist.moves");
        }
        return "";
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
    // with the pattern, and a shape with the shape.
    function drawings(lesson) {
        switch (lesson) {
        case Learn.Meet3: return ["pieces"];
        case Learn.Daisy: return ["daisy"];
        case Learn.WhiteCross: return ["whiteCross"];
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

    // The whole lesson as one run of words, in the order it is on screen: what
    // read aloud says.
    function speech(lesson) {
        var parts = [title(lesson), make(lesson), why(lesson)];
        var moves = patterns(lesson);
        for (var m = 0; m < moves.length; ++m)
            parts.push(patternName(moves[m]), patternMoves(moves[m]), patternTrick(moves[m]));
        parts.push(warning(lesson));
        parts = parts.concat(steps(lesson));
        parts.push(shapesIntro(lesson));
        var all = shapes(lesson);
        for (var s = 0; s < all.length; ++s)
            parts.push(all[s].name, all[s].todo);
        parts.push(shapesOutro(lesson), stuckTitle(lesson), stuck(lesson));
        if (slip(lesson) !== "")
            parts.push(qsTrId("learn.lesson.slip"), slip(lesson));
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
