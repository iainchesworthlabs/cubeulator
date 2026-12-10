# SPDX-FileCopyrightText: 2026 Iain Chesworth
# SPDX-License-Identifier: GPL-3.0-or-later
# Teaching mode: the learners and the ways in. Package P2's
# (docs/design/teaching/plan.md). Included by tests/CMakeLists.txt, so that a new
# test file is listed here: controller tests on cube_qt_controller_tests, tests
# that load QML on cube_qml_tests, and system tests, with the screens and states
# they must reach, on cube_system_tests.
target_sources(cube_qt_controller_tests PRIVATE
    "${CMAKE_CURRENT_LIST_DIR}/learner_store_test.cpp")

target_sources(cube_qml_tests PRIVATE
    "${CMAKE_CURRENT_LIST_DIR}/ways_in_test.cpp")

target_sources(cube_system_tests PRIVATE
    "${CMAKE_CURRENT_LIST_DIR}/cards_system_test.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/cards_reach.cpp")
