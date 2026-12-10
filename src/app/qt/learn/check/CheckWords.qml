// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
pragma Singleton
import QtQuick
import Cubeulator

// What Check my cube says: LessonCheck's answer, and the camera while it looks,
// in words. Every id is written out, as an id must be. The words themselves are
// written once, in docs/design/strings.json.
QtObject {
    id: words

    function colour(name) {
        switch (name) {
        case "White": case "white": return qsTrId("colour.word.white");
        case "Yellow": case "yellow": return qsTrId("colour.word.yellow");
        case "Green": case "green": return qsTrId("colour.word.green");
        case "Blue": case "blue": return qsTrId("colour.word.blue");
        case "Orange": case "orange": return qsTrId("colour.word.orange");
        case "Red": case "red": return qsTrId("colour.word.red");
        }
        return "";
    }

    // A number in the reader's own digits.
    function digits(n) { return Qt.locale(Qt.uiLanguage).toString(n); }

    // ---- while the camera looks -----------------------------------------
    readonly property string looking: {
        if (!DirectScan.running)
            return qsTrId("learn.check.looking.starting");
        if (DirectScan.settingUp)
            return qsTrId("learn.check.looking.settling");
        if (DirectScan.ambiguous) {
            const corner = DirectScan.settlingCorner;
            if (corner.length === 3)
                return qsTrId("learn.check.looking.corner")
                    .arg(colour(corner[0])).arg(colour(corner[1])).arg(colour(corner[2]));
            return qsTrId("learn.check.looking.twoSides");
        }
        if (DirectScan.conflicted)
            return qsTrId("learn.check.looking.mismatch");
        // A side in view that is not part way to counting has been read
        // already: holding it longer gets nowhere.
        const have = DirectScan.captureProgress === 0 && DirectScan.sides.some(side => side.inView);
        if (!have && (DirectScan.reading || DirectScan.stickerPoints.length > 0))
            return qsTrId("learn.check.looking.hold");
        if (DirectScan.sidesRead === 0)
            return qsTrId("learn.check.looking.first");
        return qsTrId("learn.check.looking.next");
    }

    // ---- the answer -------------------------------------------------------
    // A heading, a sentence, and sometimes a second.
    readonly property string heading: {
        switch (LessonCheck.answer) {
        case LessonCheck.Done: return qsTrId("learn.check.done.title");
        case LessonCheck.Nearly: return qsTrId("learn.check.nearly.title");
        case LessonCheck.EarlierBroke:
            return LessonCheck.cameLoose ? qsTrId("learn.check.broke.title")
                                         : qsTrId("learn.check.notReady.title");
        case LessonCheck.Unseen: return qsTrId("learn.check.unseen.title");
        }
        return "";
    }

    readonly property string message: {
        switch (LessonCheck.answer) {
        case LessonCheck.Done: return done(LessonCheck.lesson);
        case LessonCheck.Nearly:
            if (LessonCheck.turnedWholeCube)
                return qsTrId("learn.check.nearly.turned");
            return LessonCheck.misplaced
                ? wrongPlace(LessonCheck.lesson)
                : left(LessonCheck.lesson, LessonCheck.piecesLeft, LessonCheck.spinOnly);
        case LessonCheck.EarlierBroke:
            if (!LessonCheck.cameLoose)
                return qsTrId("learn.check.notReady.body");
            return broke(LessonCheck.shortOf, LessonCheck.piecesLeft);
        case LessonCheck.Unseen: return unseen(LessonCheck.why);
        }
        return "";
    }

    readonly property string more: {
        const picture = LessonCheck.picture;
        switch (LessonCheck.answer) {
        case LessonCheck.Nearly:
            if (LessonCheck.turnedWholeCube)
                return qsTrId("learn.check.nearly.turnedFix");
            // Nothing is lit when there is no one cube to show.
            if (LessonCheck.misplaced || LessonCheck.spinOnly || picture.goal)
                return "";
            return lit(LessonCheck.lesson, picture.marked);
        case LessonCheck.EarlierBroke:
            if (LessonCheck.cameLoose)
                return LessonCheck.shortOf < 0 ? "" : qsTrId("learn.check.broke.ask");
            return LessonCheck.shortOf < 0 ? ""
                : qsTrId("learn.check.notReady.first").arg(LessonText.title(LessonCheck.shortOf));
        case LessonCheck.Unseen:
            return qsTrId("learn.check.unseen.orTell").arg(qsTrId("learn.lesson.iveDoneIt"));
        }
        return "";
    }

    // All of it, for a voice to read.
    readonly property string answer: [heading, message, more].filter(part => part !== "").join(" ")

    // ---- under the picture of the cube -----------------------------------
    // Which piece is lit, by its colours.
    readonly property string piece: {
        const colours = LessonCheck.picture.piece ?? [];
        if (LessonCheck.answer === LessonCheck.Done)
            return "";
        if (colours.length === 2)
            return qsTrId("learn.check.cube.edge").arg(colour(colours[0])).arg(colour(colours[1]));
        if (colours.length === 3)
            return qsTrId("learn.check.cube.corner")
                .arg(colour(colours[0])).arg(colour(colours[1])).arg(colour(colours[2]));
        return "";
    }
    // How to hold the real one to match.
    readonly property string hold: {
        const picture = LessonCheck.picture;
        if (picture.goal)
            return picture.pitch < 0 ? qsTrId("learn.lesson.goalUnderneath") : qsTrId("learn.lesson.goal");
        if (LessonCheck.answer === LessonCheck.Done)
            return "";
        if (picture.pitch < 0)
            return qsTrId("learn.check.cube.below");
        return picture.front ? qsTrId("learn.check.cube.hold").arg(colour(picture.front)) : "";
    }

    // ---- by lesson ----------------------------------------------------------
    function done(lesson) {
        switch (lesson) {
        case Learn.Daisy: return qsTrId("learn.check.done.daisy");
        case Learn.WhiteCross: return qsTrId("learn.check.done.whiteCross");
        case Learn.WhiteCorners: return qsTrId("learn.check.done.whiteCorners");
        case Learn.MiddleLayer: return qsTrId("learn.check.done.middleLayer");
        case Learn.YellowCross: return qsTrId("learn.check.done.yellowCross");
        case Learn.MatchEdges: return qsTrId("learn.check.done.matchEdges");
        case Learn.PlaceCorners3:
        case Learn.PlaceCorners2: return qsTrId("learn.check.done.placeCorners");
        case Learn.TwistCorners3: return qsTrId("learn.check.done.solved3");
        case Learn.WhiteSide2: return qsTrId("learn.check.done.whiteSide");
        case Learn.TwistCorners2: return qsTrId("learn.check.done.solved2");
        }
        return "";
    }

    // What is left of the lesson being learned: `n` pieces, 0 if not known.
    function left(lesson, n, spinOnly) {
        const some = qsTrId("learn.check.nearly.some");
        const count = (one, many) => n === 1 ? one : n > 1 ? many.arg(digits(n)) : some;
        switch (lesson) {
        case Learn.Daisy:
            return count(qsTrId("learn.check.nearly.petalOne"), qsTrId("learn.check.nearly.petalMany"));
        case Learn.WhiteCross:
            return count(qsTrId("learn.check.nearly.edgeOne"), qsTrId("learn.check.nearly.edgeMany"));
        case Learn.WhiteCorners:
        case Learn.WhiteSide2:
            return count(qsTrId("learn.check.nearly.corners"), qsTrId("learn.check.nearly.cornersMany"));
        case Learn.MiddleLayer:
            return count(qsTrId("learn.check.nearly.middleOne"), qsTrId("learn.check.nearly.middleMany"));
        case Learn.YellowCross: return qsTrId("learn.check.nearly.yellowCross");
        case Learn.MatchEdges: return qsTrId("learn.check.nearly.matchEdges");
        case Learn.PlaceCorners3:
        case Learn.PlaceCorners2: return qsTrId("learn.check.nearly.placeCorners");
        case Learn.TwistCorners3:
        case Learn.TwistCorners2:
            if (spinOnly)
                return qsTrId("learn.check.nearly.spin");
            return count(qsTrId("learn.check.nearly.twistOne"), qsTrId("learn.check.nearly.twistMany"));
        }
        return some;
    }

    // What to make of what is lit. `marked` is whether any one thing is.
    function lit(lesson, marked) {
        switch (lesson) {
        case Learn.Daisy: return marked ? qsTrId("learn.check.lit.daisy") : "";
        case Learn.WhiteCross:
        case Learn.WhiteCorners:
        case Learn.MiddleLayer:
        case Learn.WhiteSide2: return marked ? qsTrId("learn.check.lit.next") : "";
        case Learn.YellowCross: return marked ? qsTrId("learn.check.lit.shape") : "";
        case Learn.MatchEdges: return marked ? qsTrId("learn.check.lit.match") : "";
        case Learn.PlaceCorners3:
        case Learn.PlaceCorners2:
            return marked ? qsTrId("learn.check.lit.home") : qsTrId("learn.check.lit.noHome");
        case Learn.TwistCorners3:
        case Learn.TwistCorners2: return marked ? qsTrId("learn.check.lit.twist") : "";
        }
        return "";
    }

    function wrongPlace(lesson) {
        switch (lesson) {
        case Learn.Daisy:
        case Learn.WhiteCross: return qsTrId("learn.check.nearly.wrongPlace");
        case Learn.MiddleLayer: return qsTrId("learn.check.nearly.wrongEdge");
        }
        return qsTrId("learn.check.nearly.wrongCorner");
    }

    // What came loose: `lesson` is the one that came undone, -1 if not known.
    function broke(lesson, n) {
        switch (lesson) {
        case Learn.Daisy: return qsTrId("learn.check.broke.daisy");
        case Learn.WhiteCross: return qsTrId("learn.check.broke.whiteCross");
        case Learn.WhiteCorners:
        case Learn.WhiteSide2:
            return n === 1 ? qsTrId("learn.check.broke.cornerOne") : qsTrId("learn.check.broke.cornerMany");
        case Learn.MiddleLayer:
            return n === 1 ? qsTrId("learn.check.broke.middleOne") : qsTrId("learn.check.broke.middleMany");
        case Learn.YellowCross: return qsTrId("learn.check.broke.yellowCross");
        case Learn.MatchEdges: return qsTrId("learn.check.broke.matchEdges");
        case Learn.PlaceCorners3:
        case Learn.PlaceCorners2: return qsTrId("learn.check.broke.topCorners");
        }
        return qsTrId("learn.check.earlierBroken");
    }

    function unseen(why) {
        switch (why) {
        case LessonCheck.NothingSeen: return qsTrId("learn.check.unseen.nothing");
        case LessonCheck.NotAllSides: return qsTrId("learn.check.unseen");
        case LessonCheck.DoesNotAddUp: return qsTrId("learn.check.unseen.mismatch");
        case LessonCheck.CannotTell: return qsTrId("learn.check.unseen.cannotTell");
        case LessonCheck.ColoursAlike: return qsTrId("learn.check.unseen.colours");
        case LessonCheck.NoCamera: return qsTrId("learn.check.unseen.noCamera");
        case LessonCheck.CameraFailed: return qsTrId("learn.check.unseen.cameraFailed");
        case LessonCheck.NotAllowed:
            return qsTrId("learn.check.unseen.notAllowed").arg(qsTrId("common.tryAgain"));
        }
        return "";
    }
}
