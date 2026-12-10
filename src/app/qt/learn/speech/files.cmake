# SPDX-FileCopyrightText: 2026 Iain Chesworth
# SPDX-License-Identifier: GPL-3.0-or-later
# Teaching mode: read aloud. Package P5's (docs/design/teaching/plan.md).
# Included by src/app/CMakeLists.txt after cube_app_controllers is made, so that
# the speech engine is added here and nowhere else. Paths are relative to
# src/app.
target_sources(cube_app_controllers PRIVATE
    qt/learn/speech/read_aloud.hpp
    qt/learn/speech/read_aloud.cpp
    qt/learn/speech/voice.hpp
    qt/learn/speech/voice.cpp)

# What speaks - one definition of make_device_voice() (voice.hpp):
#   - a platform's own, where its platform.cmake names one (the browser's);
#   - else Qt TextToSpeech, which not every Qt kit has (ci/install-qt.sh);
#   - else nothing, and the speaker buttons stay hidden.
if(CUBEULATOR_PLATFORM_SPEECH_SOURCES)
    target_sources(cube_app_controllers PRIVATE ${CUBEULATOR_PLATFORM_SPEECH_SOURCES})
else()
    find_package(Qt6 6.5 QUIET OPTIONAL_COMPONENTS TextToSpeech)
    if(TARGET Qt6::TextToSpeech)
        target_sources(cube_app_controllers PRIVATE qt/learn/speech/voice_qt.cpp)
        target_link_libraries(cube_app_controllers PRIVATE Qt6::TextToSpeech)
        # Qt TextToSpeech links Qt Multimedia to play the sound it makes, which
        # takes the library and none of its media backends (FFmpeg among
        # them). A static Qt would link its default one in; a shared one's are
        # left out where it is deployed (docs/packaging.md).
        qt_import_plugins(cube_app EXCLUDE_BY_TYPE multimedia)
    else()
        message(WARNING
            "Qt TextToSpeech was not found, so this build cannot read aloud. "
            "It is in the qtspeech module, which needs qtmultimedia "
            "(docs/building.md).")
        target_sources(cube_app_controllers PRIVATE qt/learn/speech/voice_none.cpp)
    endif()
endif()

qt_target_qml_sources(cube_app_qml QML_FILES
    qt/learn/speech/SpeakButton.qml)
