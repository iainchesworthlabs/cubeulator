// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "controllers/about_info.hpp"
#include "controllers/camera_controller.hpp"
#include "controllers/colour_entry.hpp"
#include "controllers/diagnostics.hpp"
#include "controllers/direct_scan.hpp"
#include "controllers/held_cube.hpp"
#include "controllers/platform_facts.hpp"
#include "controllers/profiler_switch.hpp"
#include "controllers/solve_history.hpp"
#include "learn/cards/learner_store.hpp"
#include "learn/check/lesson_check.hpp"
#include "learn/common/lesson_camera.hpp"
#include "learn/common/lesson_parts.hpp"
#include "learn/drill/lesson_drill.hpp"
#include "learn/help/lesson_help.hpp"
#include "learn/path/learn_controller.hpp"
#include "learn/speech/read_aloud.hpp"
#include "solve_controller.hpp"

#include <filesystem>

class QQmlEngine;

namespace cube::app {

// Every controller the QML side talks to, wired to one another the way the
// app runs them. main.cpp makes one of these; so do the tests that load the
// app's own screens, which is how they come to exercise the real wiring
// rather than a copy of it.
struct AppControllers {
    // The diagnostics channel writes to the per-user place the platform
    // names and starts in the state CUBE_DIAGNOSTICS asks for.
    AppControllers();
    // The same, with the diagnostics channel writing to `diagnostics_dir` and
    // nothing read from the environment: for the tests, which must not write
    // into the user's own.
    explicit AppControllers(std::filesystem::path diagnostics_dir);
    AppControllers(const AppControllers&) = delete;
    AppControllers& operator=(const AppControllers&) = delete;

    // Registers each controller as the "Cubeulator" singleton QML knows it
    // by. Imperative rather than QML_ELEMENT because these are made here,
    // with real references to one another, not by the QML engine.
    void registerWithQml();
    // Gives `engine` the camera preview ("image://scanFrame/..."). The
    // controllers must outlive the engine.
    void addImageProviders(QQmlEngine& engine);

    // The developer diagnostics channel (docs/diagnostics.md). Declared first
    // so that it outlives the controllers that write to it.
    Diagnostics diagnostics;
    CameraController camera;
    // The scan screen's controller.
    DirectScan directScan;
    // What the About and Licences screens show: the name, the version, the
    // publisher, and the third-party notices the build generated.
    AboutInfo about;
    // What the platform says about itself; QML binds to it instead of
    // testing Qt.platform.os.
    PlatformFacts platform;
    // About > Developer: starts Tracy, now and with later launches.
    ProfilerSwitch profiler;
    SolveController solve;
    // How the cube is held while it is solved: the solve screen turns its
    // cube to match and words each move from it. It watches the camera's
    // frames against the solver's cube, hence the two it is made from.
    HeldCube held{directScan, solve};
    // The solves kept on this device: it writes them as the solve controller
    // steps through one, and puts the unfinished one back on request. Its file
    // is in the app's own data folder (SolveHistory::defaultFile).
    SolveHistory history{solve};
    // A cube typed in colour by colour, of any size (the screen for a cube the
    // camera does not read, and the screen where a misread scan is put right); it
    // hands a valid one to the solve controller.
    ColourEntry colours{solve, &directScan};

    // ---- teaching mode (docs/design/teaching) ----------------------------
    // The people learning on this device, and what the Learn screens are about.
    LearnerStore learners;
    LearnController learn{learners};
    // The camera while a lesson has it.
    LessonCamera lessonCamera{directScan};
    // The lessons' own solve and hold, for showing turns and following them.
    // Not the two above: a lesson would replace the person's solve with its own
    // and write it into their history.
    SolveController lessonSolve;
    HeldCube lessonHeld{directScan, lessonSolve};
    // Whether to read aloud is kept with the learner.
    ReadAloud readAloud{learners};
    // Behind the lesson's panels.
    LessonCheck lessonCheck{lessonParts()};
    LessonHelp lessonHelp{lessonParts()};
    LessonDrill lessonDrill{lessonParts()};

private:
    [[nodiscard]] LessonParts lessonParts() {
        return {learn, lessonCamera, directScan, lessonSolve, lessonHeld};
    }
    // What both constructors do once the members are there.
    void wire();
    // Keeps the lessons' use of the camera apart from the solve screen's.
    void wireLessons();
    // Connects the diagnostics channel to the controllers that write to it
    // and gathers their state for a snapshot.
    void wireDiagnostics();

    // What CUBE_SCAN_RECORD_DIR asked for, kept so that switching the
    // diagnostics' frames off puts it back.
    QString environment_recording_root_;
};

}  // namespace cube::app
