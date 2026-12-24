# SPDX-FileCopyrightText: 2026 Iain Chesworth
# SPDX-License-Identifier: GPL-3.0-or-later
# Android. Included by cmake/Platform.cmake; the contract it fills in is
# described at the top of that file.

set(CUBEULATOR_PLATFORM_DISPLAY_NAME "Android")
set(CUBEULATOR_PLATFORM_DESKTOP OFF)
# A native camera device, opened from the calling thread? (cmake/Platform.cmake)
# Archivo and IBM Plex Mono are compiled in and registered at start-up
# (src/app/CMakeLists.txt).
set(CUBEULATOR_PLATFORM_BUNDLE_LATIN_FONTS ON)
set(CUBEULATOR_PLATFORM_TEST_NATIVE_CAMERA OFF)

# The test suites are not built for Android (CUBEULATOR_BUILD_TESTS is OFF in
# the preset); this is the value they would use if they were.
set(CUBEULATOR_PLATFORM_TEST_QPA_PLATFORM "offscreen")
set(CUBEULATOR_PLATFORM_TEST_DISPLAY_VARIABLES "")
set(CUBEULATOR_PLATFORM_TEST_DISPLAY_HELP "")
set(CUBEULATOR_PLATFORM_TEST_HIDE_WINDOW OFF)
set(CUBEULATOR_PLATFORM_TEST_LINK_OPTIONS "")

# Qt is a cross-compiled kit here and always comes from CMAKE_PREFIX_PATH;
# the host-side install roots the desktop platforms search are meaningless.
set(CUBEULATOR_PLATFORM_QT_SEARCH_ROOTS "")
set(CUBEULATOR_PLATFORM_QT_ARCH_DIRS "")

# Not installed by CPack: see the packaging note below.
set(CUBEULATOR_PLATFORM_NOTICES_DIR ".")

set(CUBEULATOR_PLATFORM_SOURCES
    platform/detail/accessibility_none.cpp
    platform/android/camera_android.cpp
    platform/android/paths_android.cpp
    platform/android/platform_info_android.cpp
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

# camera_android.cpp uses QJniObject/QNativeInterface for the
# ACTION_APPLICATION_DETAILS_SETTINGS permission-settings deep link (see
# interfaces/camera.hpp: open_permission_settings()). cube_platform is
# otherwise deliberately Qt-free - this holds only while Android also always
# builds the Qt app (which is the case for every current preset); a
# genuinely headless CUBEULATOR_BUILD_APP=OFF Android configure would need
# this revisited.
set(CUBEULATOR_PLATFORM_QT_LINK_LIBRARIES Qt6::Core)

set(CUBEULATOR_PLATFORM_COMPILE_DEFINITIONS "")

# Custom AndroidManifest.xml (package/) declaring the CAMERA permission
# androiddeployqt's own auto-detection doesn't know to add for a C++-side
# QCameraPermission request (confirmed: without this, the OS permission
# dialog still appears, but `pm revoke`/real-device permission tracking
# doesn't recognise the app as having requested it at all). A directory of
# its own, because androiddeployqt copies the whole of it into the Gradle
# project and the platform directory also holds sources.
#
# QT_ANDROID_PACKAGE_NAME is the application id and the Gradle namespace.
# androiddeployqt swaps it in for the package="org.qtproject.example" line of
# the manifest, so that line stays as it is. The id is the one on every
# platform (cmake/AppIdentity.cmake) and must not change after the first
# store release.
include("${PROJECT_SOURCE_DIR}/cmake/AppIdentity.cmake")
set(CUBEULATOR_PLATFORM_APP_PROPERTIES
    QT_ANDROID_PACKAGE_SOURCE_DIR "${CUBEULATOR_PLATFORM_DIR}/package"
    QT_ANDROID_PACKAGE_NAME "${CUBEULATOR_APP_ID}")

# CMake's FindThreads (transitively pulled in by abseil, itself pulled in by
# protobuf/opencv4) fails outright under this project's NDK-chainloaded-under-
# vcpkg toolchain: every detection strategy it tries fails in sequence -
# CMAKE_HAVE_LIBC_PTHREAD's try_compile, -lpthreads, -lpthread, and even
# "does the compiler accept -pthread" all report failure (confirmed in CI) -
# which points to try_compile()'s isolated sub-invocation not correctly
# inheriting the chainloaded NDK toolchain, not an actual absence of thread
# support. Android's Bionic libc has bundled pthreads since API 21 (this
# project targets API 28), so pre-seeding CMAKE_HAVE_LIBC_PTHREAD as a cached
# TRUE - the standard workaround for this class of NDK/CMake interaction bug
# - makes FindThreads skip its broken detection and use the (correct) libc
# answer directly, without needing to fix the underlying toolchain plumbing.
function(cube_platform_prepare_dependencies)
    set(CMAKE_HAVE_LIBC_PTHREAD 1 CACHE INTERNAL
        "Pre-seeded: Android's Bionic libc bundles pthreads (API 21+)")
endfunction()

# Real packaging is androiddeployqt's generated APK/AAB, not CMake.
function(cube_platform_deploy_qt_runtime target qml_dir)
endfunction()

function(cube_platform_deploy_qt_library target qt_target)
endfunction()

macro(cube_platform_configure_packaging)
endmacro()

# A phone has no desktop shell of its own: the OS owns the window and the
# process's identity. The shared library still builds, with the implementation
# that does nothing (the screens' keep-awake request is answered "not held"
# until E4b).
function(cube_platform_configure_desktop_shell target)
    target_sources(${target} PRIVATE
        "${PROJECT_SOURCE_DIR}/src/app/platform/posix/desktop_shell_mobile.cpp")
endfunction()

# Nothing to install: Real packaging is androiddeployqt's generated APK/AAB, not CMake.
function(cube_platform_configure_desktop_app target)
endfunction()
