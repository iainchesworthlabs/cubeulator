# SPDX-FileCopyrightText: 2026 Iain Chesworth
# SPDX-License-Identifier: GPL-3.0-or-later
# Teaching mode: the learners and the ways in. Package P2's
# (docs/design/teaching/plan.md). Included by src/app/CMakeLists.txt, so that a
# new file is listed here; paths are relative to src/app.
target_sources(cube_app_controllers PRIVATE
    qt/learn/cards/learner_store.hpp
    qt/learn/cards/learner_store.cpp)

set_source_files_properties(qt/learn/cards/LearnerWords.qml PROPERTIES
    QT_QML_SINGLETON_TYPE TRUE)

qt_target_qml_sources(cube_app_qml QML_FILES
    qt/learn/cards/LearnersScreen.qml
    qt/learn/cards/LearnMenu.qml
    qt/learn/cards/LearnerCard.qml
    qt/learn/cards/PictureChooser.qml
    qt/learn/cards/LearnerWords.qml)
