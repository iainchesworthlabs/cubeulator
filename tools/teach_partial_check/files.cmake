# SPDX-FileCopyrightText: 2026 Iain Chesworth
# SPDX-License-Identifier: GPL-3.0-or-later
# Teaching mode's trial of checking a cube from only some of its sides. Package
# P7's (docs/design/teaching/plan.md). Included by tools/CMakeLists.txt on a
# desktop, so that the spike gets a program of its own without editing that file:
#
#   add_executable(cube_teach_partial_check
#       "${CMAKE_CURRENT_LIST_DIR}/main.cpp")
#   target_link_libraries(cube_teach_partial_check
#       PRIVATE cube::lib cube::warnings cube::sanitizers cube::coverage)
