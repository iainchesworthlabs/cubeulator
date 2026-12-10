// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
pragma Singleton
import QtQuick
import Cubeulator

// The words of each lesson, by its number (Learn.Lesson). Every id is written
// out, as an id must be. Package P3 adds the rest of a lesson's words here; the
// path, the cards and the lesson screen all read them from this one place.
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
}
