# SPDX-FileCopyrightText: 2026 Iain Chesworth
# SPDX-License-Identifier: GPL-3.0-or-later
# Teaching mode: Practise this, and coming back. Package P10's
# (docs/design/teaching/plan.md). Included by src/app/CMakeLists.txt, so that a
# new file is listed here; paths are relative to src/app.
target_sources(cube_app_controllers PRIVATE
    qt/learn/drill/drill_turns.hpp
    qt/learn/drill/drill_turns.cpp
    qt/learn/drill/lesson_drill.hpp
    qt/learn/drill/lesson_drill.cpp)

set_source_files_properties(qt/learn/drill/DrillWords.qml PROPERTIES
    QT_QML_SINGLETON_TYPE TRUE)

qt_target_qml_sources(cube_app_qml QML_FILES
    qt/learn/drill/ComeBackPanel.qml
    qt/learn/drill/DrillCamera.qml
    qt/learn/drill/DrillChoose.qml
    qt/learn/drill/DrillFrame.qml
    qt/learn/drill/DrillGetReady.qml
    qt/learn/drill/DrillGoal.qml
    qt/learn/drill/DrillNotice.qml
    qt/learn/drill/DrillOffer.qml
    qt/learn/drill/DrillPage.qml
    qt/learn/drill/DrillPanel.qml
    qt/learn/drill/DrillPicture.qml
    qt/learn/drill/DrillReady.qml
    qt/learn/drill/DrillScan.qml
    qt/learn/drill/DrillSolved.qml
    qt/learn/drill/DrillText.qml
    qt/learn/drill/DrillTry.qml
    qt/learn/drill/DrillTurnable.qml
    qt/learn/drill/DrillTurnsView.qml
    qt/learn/drill/DrillWarmUp.qml
    qt/learn/drill/DrillWords.qml)
