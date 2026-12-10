# SPDX-FileCopyrightText: 2026 Iain Chesworth
# SPDX-License-Identifier: GPL-3.0-or-later
# Tests of teaching mode's learner records. Package P2's
# (docs/design/teaching/plan.md). Included by tests/CMakeLists.txt, so that a new
# test file is listed here.
target_sources(cube_unit_tests
    PRIVATE
        "${CMAKE_CURRENT_LIST_DIR}/learner_test.cpp")
