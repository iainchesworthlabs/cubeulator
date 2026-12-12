# SPDX-FileCopyrightText: 2026 Iain Chesworth
# SPDX-License-Identifier: GPL-3.0-or-later
# Teaching mode: Check my cube. Package P8's (docs/design/teaching/plan.md).
# Included by src/app/CMakeLists.txt, so that a new file is listed here; paths
# are relative to src/app.
target_sources(cube_app_controllers PRIVATE
    qt/learn/check/check_finding.hpp
    qt/learn/check/check_finding.cpp
    qt/learn/check/lesson_check.hpp
    qt/learn/check/lesson_check.cpp)

set_source_files_properties(qt/learn/check/CheckVisit.qml qt/learn/check/CheckWords.qml
    PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

qt_target_qml_sources(cube_app_qml QML_FILES
    qt/learn/check/CheckAnswer.qml
    qt/learn/check/CheckCube.qml
    qt/learn/check/CheckLooking.qml
    qt/learn/check/CheckPanel.qml
    qt/learn/check/CheckVisit.qml
    qt/learn/check/CheckWords.qml)
