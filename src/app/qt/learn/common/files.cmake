# SPDX-FileCopyrightText: 2026 Iain Chesworth
# SPDX-License-Identifier: GPL-3.0-or-later
# Teaching mode: what the lessons share - the camera while a lesson has it, and
# its picture. The coordinator's (docs/design/teaching/plan.md, "Who owns
# what"). Included by src/app/CMakeLists.txt; paths are relative to src/app.
target_sources(cube_app_controllers PRIVATE
    qt/learn/common/lesson_camera.hpp
    qt/learn/common/lesson_camera.cpp
    qt/learn/common/lesson_parts.hpp)

qt_target_qml_sources(cube_app_qml QML_FILES
    qt/learn/common/CameraDot.qml
    qt/learn/common/LessonCameraView.qml)
