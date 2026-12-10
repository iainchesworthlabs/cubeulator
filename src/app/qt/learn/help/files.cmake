# SPDX-FileCopyrightText: 2026 Iain Chesworth
# SPDX-License-Identifier: GPL-3.0-or-later
# Teaching mode: help in layers, and Show me. Package P9's
# (docs/design/teaching/plan.md). Included by src/app/CMakeLists.txt, so that a
# new file is listed here; paths are relative to src/app.
target_sources(cube_app_controllers PRIVATE
    qt/learn/help/lesson_help.hpp
    qt/learn/help/lesson_help.cpp)

set_source_files_properties(qt/learn/help/HelpWords.qml PROPERTIES
    QT_QML_SINGLETON_TYPE TRUE)

qt_target_qml_sources(cube_app_qml QML_FILES
    qt/learn/help/HelpAsk.qml
    qt/learn/help/HelpCamera.qml
    qt/learn/help/HelpCube.qml
    qt/learn/help/HelpPanel.qml
    qt/learn/help/HelpScan.qml
    qt/learn/help/HelpStep.qml
    qt/learn/help/HelpWords.qml)
