# SPDX-FileCopyrightText: 2026 Iain Chesworth
# SPDX-License-Identifier: GPL-3.0-or-later
# Teaching mode's learner records (cube/learner/learner.hpp). Package P2's
# (docs/design/teaching/plan.md). Included by src/lib/CMakeLists.txt, so that a
# new source file is listed here; paths are relative to src/lib.
target_sources(cube_lib
    PRIVATE
        src/learner/learner.cpp)
