# SPDX-FileCopyrightText: 2026 Iain Chesworth
# SPDX-License-Identifier: GPL-3.0-or-later
# Desktop-only developer instruments (docs/recovery-plan.md). Not part of
# any shipping artefact and meaningless on mobile targets, so the whole
# tree is skipped there.
if(CUBEULATOR_PLATFORM_DESKTOP)
    add_subdirectory(scan)
    add_subdirectory(cfop_tables)
    add_subdirectory(solve_bench)
    add_subdirectory(nxn_bench)
    # Teaching mode's trial (docs/design/teaching/plan.md, P7).
    include("${CMAKE_CURRENT_SOURCE_DIR}/teach_partial_check/files.cmake")
endif()
