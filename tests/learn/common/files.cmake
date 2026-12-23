# SPDX-FileCopyrightText: 2026 Iain Chesworth
# SPDX-License-Identifier: GPL-3.0-or-later
# Teaching mode: how the app is wired for it. The coordinator's
# (docs/design/teaching/plan.md, "Who owns what"). Included by
# tests/CMakeLists.txt.
target_sources(cube_qml_tests PRIVATE
    "${CMAKE_CURRENT_LIST_DIR}/camera_dot_test.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/wiring_test.cpp")
# drawn_cube.hpp, which the camera's tests draw their frames with.
target_include_directories(cube_qml_tests PRIVATE "${PROJECT_SOURCE_DIR}/tests/unit")

target_sources(cube_system_tests PRIVATE
    "${CMAKE_CURRENT_LIST_DIR}/wiring_system_test.cpp")
