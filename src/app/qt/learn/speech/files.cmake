# SPDX-FileCopyrightText: 2026 Iain Chesworth
# SPDX-License-Identifier: GPL-3.0-or-later
# Teaching mode: read aloud. Package P5's (docs/design/teaching/plan.md).
# Included by src/app/CMakeLists.txt after cube_app_controllers is made, so that
# the speech engine is added here and nowhere else. Paths are relative to
# src/app.
#
# For the Qt TextToSpeech module, which not every Qt kit has: look for it without
# REQUIRED, and choose by what was found - for example
#
#   find_package(Qt6 6.5 QUIET COMPONENTS TextToSpeech)
#   if(TARGET Qt6::TextToSpeech)
#       target_sources(cube_app_controllers PRIVATE qt/learn/speech/<speaks>.cpp)
#       target_link_libraries(cube_app_controllers PRIVATE Qt6::TextToSpeech)
#   else()
#       target_sources(cube_app_controllers PRIVATE qt/learn/speech/<silent>.cpp)
#   endif()
#
# A platform's own version (the browser's speech) is named by that platform's
# platform.cmake in a variable read here. Nothing here may ask which operating
# system this is (docs/platform-isolation.md).
target_sources(cube_app_controllers PRIVATE
    qt/learn/speech/read_aloud.hpp
    qt/learn/speech/read_aloud.cpp)

qt_target_qml_sources(cube_app_qml QML_FILES
    qt/learn/speech/SpeakButton.qml)
