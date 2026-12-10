# SPDX-FileCopyrightText: 2026 Iain Chesworth
# SPDX-License-Identifier: GPL-3.0-or-later
# Teaching mode: the drawings and the learner card pictures
# (docs/design/teaching/README.md, "Pictures"). Package P4's
# (docs/design/teaching/plan.md). Included by src/app/CMakeLists.txt: every art
# file is listed here, and nowhere else. Paths are relative to src/app.
#
# A drawing that imports a QML module the app does not use yet (QtQuick.Shapes,
# say) also needs that module's notice: the third_party_notices_complete test
# says which (docs/licensing.md).

# QML drawings.
qt_target_qml_sources(cube_app_qml QML_FILES
    qt/learn/art/LessonArt.qml
    qt/learn/art/LearnerPicture.qml)

# Image files, built in beside the QML above: a drawing here reaches one as
# Qt.resolvedUrl("<name>").
set(cube_learn_art_images
    # qt/learn/art/daisy.svg
)
if(cube_learn_art_images)
    qt_target_qml_sources(cube_app_qml RESOURCES ${cube_learn_art_images})
endif()
