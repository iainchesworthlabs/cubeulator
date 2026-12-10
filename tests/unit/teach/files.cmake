# SPDX-FileCopyrightText: 2026 Iain Chesworth
# SPDX-License-Identifier: GPL-3.0-or-later
# Tests of teaching mode's engine. Package P1's (docs/design/teaching/plan.md).
# Included by tests/CMakeLists.txt, so that a new test file is listed here.
target_sources(cube_unit_tests
    PRIVATE
        "${CMAKE_CURRENT_LIST_DIR}/teach_test.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/course_test.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/cases_test.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/words_test.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/slip_test.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/drill_test.cpp")
