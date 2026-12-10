# SPDX-FileCopyrightText: 2026 Iain Chesworth
# SPDX-License-Identifier: GPL-3.0-or-later
# Teaching mode's engine (cube/teach/teach.hpp). Package P1's
# (docs/design/teaching/plan.md). Included by src/lib/CMakeLists.txt, so that a
# new source file is listed here; paths are relative to src/lib.
target_sources(cube_lib
    PRIVATE
        src/teach/lessons.cpp
        src/teach/model.cpp
        src/teach/method.cpp
        src/teach/standing.cpp
        src/teach/check.cpp
        src/teach/next_step.cpp
        src/teach/drill.cpp
        src/teach/goal.cpp)
