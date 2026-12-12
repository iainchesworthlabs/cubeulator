// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

class SolveController;

namespace cube::app {

class DirectScan;
class HeldCube;
class LearnController;
class LessonCamera;

// What each controller behind a part of a lesson (checking, help, practice) is
// made with. AppControllers makes them, so a controller that needs something
// more asks the coordinator for it here.
//
// `solve` and `held` are the lessons' own (LessonSolve and LessonHeld in QML),
// never the solve screen's: following turns through those would replace the
// person's solve and write it into their history.
struct LessonParts {
    LearnController& learn;
    LessonCamera& camera;
    DirectScan& scan;
    SolveController& solve;
    HeldCube& held;
};

}  // namespace cube::app
