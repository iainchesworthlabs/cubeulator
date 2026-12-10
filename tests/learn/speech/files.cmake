# SPDX-FileCopyrightText: 2026 Iain Chesworth
# SPDX-License-Identifier: GPL-3.0-or-later
# Teaching mode: read aloud. Package P5's
# (docs/design/teaching/plan.md). Included by tests/CMakeLists.txt, so that a new
# test file is listed here: controller tests on cube_qt_controller_tests, tests
# that load QML on cube_qml_tests, and system tests, with the screens and states
# they must reach, on cube_system_tests.
#
# silent_voice.cpp goes into every one of them: it gives each ReadAloud in the
# program a voice that makes no sound.
target_sources(cube_qt_controller_tests PRIVATE
    "${CMAKE_CURRENT_LIST_DIR}/silent_voice.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/read_aloud_test.cpp")

target_sources(cube_qml_tests PRIVATE
    "${CMAKE_CURRENT_LIST_DIR}/silent_voice.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/speak_button_test.cpp")
target_include_directories(cube_qml_tests PRIVATE "${CMAKE_CURRENT_LIST_DIR}")

target_sources(cube_system_tests PRIVATE
    "${CMAKE_CURRENT_LIST_DIR}/silent_voice.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/speech_system_test.cpp")

# The device's own voice, turned all the way down, where the app speaks through
# Qt (src/app/qt/learn/speech/files.cmake).
if(NOT CUBEULATOR_PLATFORM_SPEECH_SOURCES)
    find_package(Qt6 6.5 QUIET OPTIONAL_COMPONENTS TextToSpeech Multimedia)
    if(TARGET Qt6::TextToSpeech)
        target_sources(cube_qt_controller_tests PRIVATE
            "${CMAKE_CURRENT_LIST_DIR}/device_voice_test.cpp")
        target_link_libraries(cube_qt_controller_tests
            PRIVATE Qt6::TextToSpeech Qt6::Multimedia)
    endif()
endif()
