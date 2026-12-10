# SPDX-FileCopyrightText: 2026 Iain Chesworth
# SPDX-License-Identifier: GPL-3.0-or-later
# Teaching mode's trial of checking a cube from only some of its sides. Package
# P7's (docs/design/teaching/plan.md). Included by tools/CMakeLists.txt on a
# desktop, so that the spike gets a program of its own without editing that file.
#
# cube_teach_partial_check: which sides a lesson's check has to see
# (made-up cubes, judged by the teaching engine), and how well one side reads
# once the cube's colours are known (recorded scans of a real cube). What it
# found is in docs/investigations/2026-12-10-teach-partial-check.md.
find_package(fmt CONFIG REQUIRED)

add_executable(cube_teach_partial_check
    "${CMAKE_CURRENT_LIST_DIR}/main.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/pieces.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/learner_cubes.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/sides_study.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/footage_study.cpp")
target_link_libraries(cube_teach_partial_check
    PRIVATE
        cube::lib
        cube::warnings
        cube::sanitizers
        cube::coverage
        fmt::fmt)

cube_deploy_sanitizer_runtime(cube_teach_partial_check)
