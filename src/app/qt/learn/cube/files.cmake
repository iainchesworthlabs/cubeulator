# SPDX-FileCopyrightText: 2026 Iain Chesworth
# SPDX-License-Identifier: GPL-3.0-or-later
# Teaching mode: the on-screen cube the learner can turn. Package P6's
# (docs/design/teaching/plan.md). Included by src/app/CMakeLists.txt, so that a
# new file is listed here; paths are relative to src/app. C++ for it goes in
# target_sources(cube_app_controllers PRIVATE qt/learn/cube/...).
qt_target_qml_sources(cube_app_qml QML_FILES
    qt/learn/cube/TurnableCube.qml
    qt/learn/cube/TurnButtons.qml)
