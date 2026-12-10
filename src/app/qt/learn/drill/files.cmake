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

qt_target_qml_sources(cube_app_qml QML_FILES
    qt/learn/drill/DrillPanel.qml
    qt/learn/drill/ComeBackPanel.qml)
