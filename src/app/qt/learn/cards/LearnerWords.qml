// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
pragma Singleton
import QtQuick
import Cubeulator

// The words for a person's card: the names of the twelve pictures, by number
// (docs/design/teaching/plan.md, "Who owns what"), what a card calls its
// person, and how far they have got. A learner here is a map as
// LearnerStore.learners lists them.
QtObject {
    function picture(number) {
        switch (number) {
        case 0: return qsTrId("learn.cards.picture.fox");
        case 1: return qsTrId("learn.cards.picture.frog");
        case 2: return qsTrId("learn.cards.picture.owl");
        case 3: return qsTrId("learn.cards.picture.cat");
        case 4: return qsTrId("learn.cards.picture.dog");
        case 5: return qsTrId("learn.cards.picture.rabbit");
        case 6: return qsTrId("learn.cards.picture.lion");
        case 7: return qsTrId("learn.cards.picture.penguin");
        case 8: return qsTrId("learn.cards.picture.turtle");
        case 9: return qsTrId("learn.cards.picture.whale");
        case 10: return qsTrId("learn.cards.picture.bee");
        case 11: return qsTrId("learn.cards.picture.octopus");
        }
        return "";
    }

    // The name they gave, or their picture's.
    function name(learner) {
        return learner.name !== "" ? learner.name : picture(learner.picture);
    }

    // The lesson they are up to, or that they have done them all.
    function progress(learner) {
        return learner.finished ? qsTrId("learn.cards.allDone") : LessonText.title(learner.upTo);
    }

    // The course their path should show: the one the lesson they are up to is in.
    function course(learner) {
        return learner.upTo >= Learn.Meet2 ? Learn.Cube2 : Learn.Cube3;
    }
}
