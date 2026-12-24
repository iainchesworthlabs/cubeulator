# SPDX-FileCopyrightText: 2026 Iain Chesworth
# SPDX-License-Identifier: GPL-3.0-or-later
# macOS. Included by cmake/Platform.cmake; the contract it fills in is
# described at the top of that file.

set(CUBEULATOR_PLATFORM_DISPLAY_NAME "macOS")
set(CUBEULATOR_PLATFORM_DESKTOP ON)
# A native camera device, opened from the calling thread? (cmake/Platform.cmake)
# Archivo and IBM Plex Mono are compiled in and registered at start-up
# (src/app/CMakeLists.txt).
set(CUBEULATOR_PLATFORM_BUNDLE_LATIN_FONTS ON)
set(CUBEULATOR_PLATFORM_TEST_NATIVE_CAMERA ON)

# No display is needed for the test binaries' items that are never shown.
set(CUBEULATOR_PLATFORM_TEST_QPA_PLATFORM "offscreen")

# A macOS session is always there.
set(CUBEULATOR_PLATFORM_TEST_DISPLAY_VARIABLES "")
set(CUBEULATOR_PLATFORM_TEST_DISPLAY_HELP "")

# Not hidden: whether a transparent, click-through window is exposed and
# rendered under AppKit has not been measured.
set(CUBEULATOR_PLATFORM_TEST_HIDE_WINDOW OFF)
set(CUBEULATOR_PLATFORM_TEST_LINK_OPTIONS "")

set(CUBEULATOR_PLATFORM_QT_SEARCH_ROOTS
    "$ENV{HOME}/Qt" "/opt/Qt" "/usr/local/opt/qt6" "/opt/homebrew/opt/qt6")
set(CUBEULATOR_PLATFORM_QT_ARCH_DIRS macos clang_64)

# The root of the disk image: the licence and the notices sit beside the .app.
set(CUBEULATOR_PLATFORM_NOTICES_DIR ".")

set(CUBEULATOR_PLATFORM_SOURCES
    platform/detail/accessibility_none.cpp
    platform/macos/camera_macos.cpp
    platform/macos/paths_macos.cpp
    platform/macos/platform_info_macos.cpp
    platform/posix/capture_thread_scope_posix.cpp
    platform/posix/crash_handler_posix.cpp
    platform/posix/graphics_probe_none.cpp)

# Read aloud speaks through Qt TextToSpeech (qt/learn/speech/files.cmake), so
# the platform has no speech code of its own.
set(CUBEULATOR_PLATFORM_SPEECH_SOURCES "")

# The Direct3D 11 Tracy GPU backend, built into cube::lib when Tracy is on.
set(CUBEULATOR_PLATFORM_PROFILING_GPU_SOURCES platform/posix/tracy_gpu_direct3d_none.cpp)

# No Vulkan backend for Tracy here (macOS and iOS render with Metal; Android and
# the browser have not been exercised).
set(CUBEULATOR_PLATFORM_PROFILING_VULKAN OFF)
set(CUBEULATOR_PLATFORM_PROFILING_OPENGL OFF)

# Qt can list the device's network interfaces (qt/controllers/device_addresses.cpp).
set(CUBEULATOR_PLATFORM_NETWORK_INTERFACES ON)

# The vector kernels follow the architecture (cmake/Simd.cmake).
set(CUBEULATOR_PLATFORM_SIMD auto)

# The compiler and linker protections of cmake/Hardening.cmake.
set(CUBEULATOR_PLATFORM_HARDENING ON)

set(CUBEULATOR_PLATFORM_LINK_LIBRARIES "")
set(CUBEULATOR_PLATFORM_QT_LINK_LIBRARIES "")
set(CUBEULATOR_PLATFORM_COMPILE_DEFINITIONS "")

set(CUBEULATOR_PLATFORM_APP_PROPERTIES "")

function(cube_platform_prepare_dependencies)
endfunction()

# macdeployqt is the equivalent of Windows' windeployqt and is not wired here:
# there was no Mac available to verify it against.
function(cube_platform_deploy_qt_runtime target qml_dir)
endfunction()

# Qt is found through RPATH, so a binary that links a Qt library finds it
# without a copy.
function(cube_platform_deploy_qt_library target qt_target)
endfunction()

# The .dmg holding Cubeulator.app. packaging/macos/Packaging.cmake.
macro(cube_platform_configure_packaging)
    include("${PROJECT_SOURCE_DIR}/packaging/macos/Packaging.cmake")
endmacro()

# The shell's macOS implementation: a no-display-sleep power assertion, and
# the window traits macOS has (its icon is the bundle's, a menu bar, a full
# screen button). IOKit has the power assertion.
function(cube_platform_configure_desktop_shell target)
    target_sources(${target} PRIVATE
        "${PROJECT_SOURCE_DIR}/src/app/platform/macos/desktop_shell_macos.cpp")
    target_link_libraries(${target} PRIVATE "-framework IOKit" "-framework CoreFoundation")
endfunction()

# The bundle, its Info.plist and icon, install rules and Qt deployment into
# it, and the code signature. packaging/macos/ConfigureApp.cmake.
function(cube_platform_configure_desktop_app target)
    include("${PROJECT_SOURCE_DIR}/packaging/macos/ConfigureApp.cmake")
endfunction()
