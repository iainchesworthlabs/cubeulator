// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
pragma Singleton
import QtQuick
import Cubeulator

// How long a check lasts: for as long as the lesson says its panel is up
// (AppState.lessonPanel). A visit to Settings or the permission screen takes
// the panel off the screen and brings it back, and the check is still there.
// Anything that closes the panel, or opens another, ends it, whether or not
// the panel is on screen at the time - so this is not the panel's to notice.
QtObject {
    property var panelWatch: Connections {
        target: AppState
        function onLessonPanelChanged() {
            if (AppState.lessonPanel !== "check")
                LessonCheck.forget();
        }
    }

    // The panel says it is up, which is also what makes this singleton, and so
    // starts the watch, before there is any check to end.
    function begin() {
        if (AppState.lessonPanel !== "check")
            LessonCheck.forget();
    }
}
