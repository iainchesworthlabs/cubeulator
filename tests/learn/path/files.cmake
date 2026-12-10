# SPDX-FileCopyrightText: 2026 Iain Chesworth
# SPDX-License-Identifier: GPL-3.0-or-later
# Teaching mode: the path, the lesson screen and the Learn controller. Package
# P3's (docs/design/teaching/plan.md). Included by tests/CMakeLists.txt, so that
# a new test file is listed here: controller tests on cube_qt_controller_tests,
# tests that load QML on cube_qml_tests, and system tests, with the screens and
# states they must reach, on cube_system_tests.
target_sources(cube_qt_controller_tests PRIVATE
    "${CMAKE_CURRENT_LIST_DIR}/learn_controller_test.cpp")

target_sources(cube_qml_tests PRIVATE
    "${CMAKE_CURRENT_LIST_DIR}/lesson_text_test.cpp")

target_sources(cube_system_tests PRIVATE
    "${CMAKE_CURRENT_LIST_DIR}/path_system_test.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/path_reach.cpp")
