# SPDX-FileCopyrightText: 2026 Iain Chesworth
# SPDX-License-Identifier: GPL-3.0-or-later
# Teaching mode: the path, the lesson screen and the Learn controller. Package
# P3's (docs/design/teaching/plan.md). Included by src/app/CMakeLists.txt, so
# that a new file is listed here; paths are relative to src/app.
target_sources(cube_app_controllers PRIVATE
    qt/learn/path/learn_controller.hpp
    qt/learn/path/learn_controller.cpp)

set_source_files_properties(qt/learn/path/LessonText.qml PROPERTIES
    QT_QML_SINGLETON_TYPE TRUE)

qt_target_qml_sources(cube_app_qml QML_FILES
    qt/learn/path/Celebration.qml
    qt/learn/path/CubeWords.qml
    qt/learn/path/GoalCube.qml
    qt/learn/path/LearnScreen.qml
    qt/learn/path/LessonScreen.qml
    qt/learn/path/LessonText.qml
    qt/learn/path/LessonWords.qml
    qt/learn/path/MoveCard.qml
    qt/learn/path/PathList.qml
    qt/learn/path/TurnPractice.qml
    qt/learn/path/WhichCube.qml)
