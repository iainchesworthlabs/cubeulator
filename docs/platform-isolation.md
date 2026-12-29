# Platform isolation

> **Principle.** The operating system is a CMake decision, not a source-code
> one. Everything that differs between platforms lives in
> `src/app/platform/<name>/`, behind a header in `src/app/interfaces/`, and the
> platform's own `platform.cmake` says which of those files are compiled and
> what they link against. Shared code - everything else - does not know which
> platforms exist: no `#ifdef`, no OS header, no runtime "which OS am I on".

Adding a platform is therefore two edits: a new `src/app/platform/<name>/`
directory, and one branch in the selector, `cmake/Platform.cmake`. Nothing in
`src/lib`, the Qt shell, the QML, the tests or any other CMake file needs to
learn the platform's name.

This is a rule for human contributors and for AI agents alike, and it is
enforced by CI (see [Enforcement](#enforcement)): a new `#ifdef` in shared code
turns the `platform-isolation` check red.

## The layout

```
src/app/
  interfaces/        what the shell needs from a platform: one header each
    camera.hpp  paths.hpp  platform_info.hpp
    crash_handler.hpp  desktop_shell.hpp  graphics_probe.hpp  system_name.hpp
  platform/
    windows/ macos/ linux/ android/ ios/ web/
                     one implementation per interface, plus platform.cmake
    posix/           implementations shared by several platforms (the crash
                     handler and capture scope of every non-Windows one; the
                     do-nothing desktop shell of Android, iOS and web; the
                     graphics probe and Tracy Direct3D stub of where there is
                     nothing to ask)
    detail/          helpers every platform links (an OpenCV capture loop, the
                     photometry lock, the Vulkan probe, ...), and the system's name,
                     which Qt gives the same way on each
tests/platform/<name>/   test cases only that platform can run
```

`posix/` is not a platform: it holds an implementation that more than one
platform would otherwise copy (a handler that has nothing to install, for
instance), and each platform's `platform.cmake` names the file. Reach for a
platform's own directory when the implementations genuinely differ.

## How CMake selects

`cmake/Platform.cmake` is the **only** file that tests `WIN32`, `APPLE`,
`ANDROID`, `IOS`, `EMSCRIPTEN` or `UNIX`. It maps them to a platform name and includes that
platform's fragment. Every other CMake file reads what the fragment declared:

| What | Where it is declared | Who reads it |
|---|---|---|
| Source files compiled into `cube_platform` | `CUBEULATOR_PLATFORM_SOURCES` | `src/app/CMakeLists.txt` |
| The platform's own way of reading aloud, for the Qt app: the browser's speech (`web/speech_web.cpp`, with `web/speech_web.js` for the page's half). Empty elsewhere, where Qt TextToSpeech speaks, or `voice_none.cpp` where the Qt kit has no speech module | `CUBEULATOR_PLATFORM_SPEECH_SOURCES` | `src/app/qt/learn/speech/files.cmake` |
| The Direct3D 11 Tracy GPU backend, compiled into `cube::lib` when Tracy is on (`windows/tracy_gpu_d3d11_windows.cpp`, or `posix/tracy_gpu_direct3d_none.cpp`) | `CUBEULATOR_PLATFORM_PROFILING_GPU_SOURCES` | `src/lib/CMakeLists.txt` |
| Whether the platform has OpenGL for Tracy's OpenGL GPU backend (`src/lib/src/profile/tracy_gpu.cpp`, or the `tracy_gpu_opengl_none.cpp` stub; not on Apple, where Tracy's header refuses to compile) | `CUBEULATOR_PLATFORM_PROFILING_OPENGL` | `src/lib/CMakeLists.txt` |
| Whether the platform has Vulkan for Tracy's Vulkan GPU backend (`src/lib/src/profile/tracy_gpu_vulkan.cpp`, with the Vulkan headers, and the app's `qt/render_profiler_vulkan.cpp`), or gets the `*_none.cpp` stubs | `CUBEULATOR_PLATFORM_PROFILING_VULKAN` | `src/lib/CMakeLists.txt`, `src/app/CMakeLists.txt` |
| Whether the platform's Qt can list the device's network interfaces, for the address the Developer screen gives (`src/app/qt/controllers/device_addresses.cpp`), or gets `device_addresses_none.cpp` (the browser) | `CUBEULATOR_PLATFORM_NETWORK_INTERFACES` | `src/app/CMakeLists.txt` |
| Whether a graphics backend can start here, asked before Qt creates the window (`interfaces/graphics_probe.hpp`: Vulkan, Direct3D 12 and 11 on Windows, Vulkan on Linux, `posix/graphics_probe_none.cpp` elsewhere; `detail/vulkan_probe.cpp` is the loader-agnostic Vulkan part) | the file named in `CUBEULATOR_PLATFORM_SOURCES` | `src/app/qt/main.cpp` (through `desktop/graphics_backend.cpp`) |
| Which 128-bit vector kernels `cube::lib` is built with: `auto` (from the target architecture: x86-64 and arm64) or `vector128` (the browser, whose `-msimd128` the architecture check cannot see) | `CUBEULATOR_PLATFORM_SIMD` | `cmake/Simd.cmake` |
| System libraries (`strmiids`, `dbghelp`, ...) | `CUBEULATOR_PLATFORM_LINK_LIBRARIES` | `src/app/CMakeLists.txt` |
| Qt libraries a platform file needs | `CUBEULATOR_PLATFORM_QT_LINK_LIBRARIES` | `src/app/CMakeLists.txt` |
| C-runtime defines (`_CRT_SECURE_NO_WARNINGS`) | `CUBEULATOR_PLATFORM_COMPILE_DEFINITIONS` | `cube_platform`, every test target |
| `cube_app` target properties (Android's manifest) | `CUBEULATOR_PLATFORM_APP_PROPERTIES` | `cube_app` |
| Is this a desktop (dev tools, CPack, installed notices; OFF on phones and in the browser) | `CUBEULATOR_PLATFORM_DESKTOP` | `tools`, packaging, third-party notices |
| Where an installed Qt lives | `CUBEULATOR_PLATFORM_QT_SEARCH_ROOTS` / `_QT_ARCH_DIRS` | `cmake/FindQt6.cmake` |
| The name in the version block | `CUBEULATOR_PLATFORM_DISPLAY_NAME` | `src/lib` (`build_target`) |
| Default Qt plugin for the test binaries | `CUBEULATOR_PLATFORM_TEST_QPA_PLATFORM` | `tests/` |
| Whether the system tests' window is made invisible (transparent, click-through, never activated) | `CUBEULATOR_PLATFORM_TEST_HIDE_WINDOW` | `tests/system/app.cpp`, through `cube_test_platform_facts.hpp` |
| What a test binary has to be told at link time (the browser: threads, stack, memory, Node) | `CUBEULATOR_PLATFORM_TEST_LINK_OPTIONS` | `tests/` (`cube_test_platform`) |
| Whether the camera is a native device the test program can open from its own thread (the camera cases under `tests/integration`) | `CUBEULATOR_PLATFORM_TEST_NATIVE_CAMERA` | `tests/CMakeLists.txt` |
| Whether the app carries Archivo and IBM Plex Mono and registers them at start-up (every platform but the browser) | `CUBEULATOR_PLATFORM_BUNDLE_LATIN_FONTS` | `src/app/CMakeLists.txt` |
| Whether the platform has the protections of `cmake/Hardening.cmake` to ask for (every platform but the browser) | `CUBEULATOR_PLATFORM_HARDENING` | `cmake/Hardening.cmake` |
| Which session variables a test that draws the real app needs (`DISPLAY WAYLAND_DISPLAY` on Linux), and the advice when none is set | `CUBEULATOR_PLATFORM_TEST_DISPLAY_VARIABLES` / `_TEST_DISPLAY_HELP` | `tests/`, through `cube_test_platform_facts.hpp` |
| Work before packages are found | `cube_platform_prepare_dependencies()` | `cmake/MobileDependencies.cmake` |
| Qt runtime next to the app (windeployqt) | `cube_platform_deploy_qt_runtime()` | `src/app/CMakeLists.txt` |
| One more Qt library next to a binary (QtTest, for the system tests) | `cube_platform_deploy_qt_library()` | `tests/system/CMakeLists.txt` |
| Installers (NSIS, DragNDrop, TGZ/DEB/RPM) | `cube_platform_configure_packaging()` | `cmake/Packaging.cmake` |
| Keep awake, process identity, window traits (desktop shell) | `cube_platform_configure_desktop_shell()` adds `platform/<name>/desktop_shell_<name>.cpp` (`posix/desktop_shell_mobile.cpp` on Android and in the browser), behind `interfaces/desktop_shell.hpp` | `src/app/CMakeLists.txt` (`cube_app_desktop`), `src/app/desktop/` |
| The app as an installable program (file name, version resource or bundle, install rules, Qt deployment) | `cube_platform_configure_desktop_app()`, which includes `packaging/<name>/ConfigureApp.cmake` | `cmake/DesktopPackaging.cmake` |
| Where the licence and notices install | `CUBEULATOR_PLATFORM_NOTICES_DIR` | `cmake/ThirdPartyNotices.cmake` |
| What the device asks for so the app can be used, where Qt does not say, and the screen reader's gestures (`interfaces/accessibility.hpp`: `ios/accessibility_ios.mm`, `detail/accessibility_none.cpp` elsewhere) | the file named in `CUBEULATOR_PLATFORM_SOURCES` | `src/app/qt/SystemTheme.cpp`, `src/app/qt/ScreenReader.cpp` |

The full contract is the header comment of `cmake/Platform.cmake`, and
`cmake/PlatformContract.cmake` lists its variables and hooks; a fragment that
forgets part of it fails configure by name, not three files away.

Compiler concerns (`/W4` versus `-Wall`, sanitizer flags) are a separate
axis and stay in `cmake/CompilerWarnings.cmake`, `Sanitizers.cmake`,
`Hardening.cmake` and `Coverage.cmake`, keyed on the compiler, not the OS.

## Adding a platform

1. Create `src/app/platform/<name>/` with one implementation of each
   interface (`camera_<name>.cpp`,
   `paths_<name>.cpp`, `platform_info_<name>.cpp`, a crash handler, the
   capture-thread scope and a graphics probe, which the `posix/` files give
   where nothing is needed; the desktop shell comes through
   `cube_platform_configure_desktop_shell()`)
   and `platform.cmake`. Copy the closest existing platform's and change what
   differs; use `posix/` files where the implementation is the same.
2. Add a branch for it in `cmake/Platform.cmake`.
3. If it can run the test suites, add `tests/platform/<name>/` for any test
   case only it can run (optional: a platform with none simply has no
   directory).

That is the source tree. Four things outside it still carry platform names,
because their formats cannot read a CMake variable: the `platform` expressions
in `vcpkg.json` (which OpenCV camera backends are built: DirectShow and Media
Foundation on Windows, V4L on Linux; no image codecs on iOS; and a reduced
OpenCV for `emscripten`),
the configure/build/test presets in `CMakePresets.json`, the vcpkg triplets in
`cmake/triplets/` (a triplet *is* a platform's name and flags; only a platform
that needs one of its own has one: today the browser's) and the CI legs in
`.github/workflows/ci.yml` (and the release's, in `release.yml`). Add the
platform to those as a build target would.

`tools/checks/check_platform_isolation.ps1` will tell you if a file in the
directory is not named by a `platform.cmake`, and the
`platform_fragments_satisfy_contract` test will tell you if the fragment is
incomplete.

## What to do instead of an `#ifdef`

Ask *"could a source file per platform, or a value CMake passes in, express
this?"* The cases already in the tree:

| Used to be | Is now |
|---|---|
| `#ifdef _WIN32` minidump filter in `main.cpp` | `interfaces/crash_handler.hpp`; `windows/crash_handler_windows.cpp` installs it, `posix/crash_handler_posix.cpp` has nothing to install |
| `#if defined(_WIN32)` COM guard in the capture loop | `platform/detail/capture_thread_scope.hpp`; one definition per platform |
| `#ifdef _WIN32` / `__APPLE__` / `__linux__` and compiler/arch macros building the version line | CMake works the line out (`cube_describe_build_target`) and stamps it into `version.hpp` |
| `Qt.platform.os` ladders in QML | `interfaces/platform_info.hpp`, exposed to QML as the `PlatformFacts` singleton |
| `Qt.platform.os === "osx"` for the menu bar and full-screen chord | `Traits::native_menu_bar` in `interfaces/desktop_shell.hpp`, read as `AppInfo.nativeMenuBar` |
| `#ifdef _WIN32` AppUserModelID, `#ifndef Q_OS_MACOS` window icon, `#ifdef Q_OS_MACOS` full-screen hint | `apply_process_identity()` and `Traits` in `interfaces/desktop_shell.hpp`, one definition per platform |
| `#ifdef CUBE_DESKTOP_SHELL` around the desktop shell in `main()` and `AppRuntime` | the shell is built everywhere; a phone's `Traits` leave the geometry alone and its identity step does nothing |
| `if(WIN32)` / `if(APPLE)` / `if(UNIX AND NOT APPLE)` in the packaging CMake | `packaging/<name>/ConfigureApp.cmake` and `Packaging.cmake`, reached from the fragment's hooks |
| `#if defined(Q_OS_WIN)` around an assertion in a shared test | the assertion in `tests/platform/<name>/desktop/` |
| `#ifndef Q_OS_WIN` choosing the test display | a value the fragment supplies, generated into `cube_test_platform_facts.hpp` (`tests/platform_facts.hpp.in`) |
| `#if defined(Q_OS_LINUX)` "needs a display" check in the system tests | the same header: which session variables the platform uses, and the advice when none is set |
| `#ifdef __linux__` XDG test cases | `tests/platform/linux/` |
| `#if defined(_WIN32)` backend choice in the hardware probes | the probes ask the app which backend it opens (`detail::capture_backend()`) |
| `#pragma warning(disable : 4996)` behind `_MSC_VER` | `_CRT_SECURE_NO_WARNINGS` from the fragment, on every test target |

## Rules

**Do**

- Declare what the shell needs from the OS in `src/app/interfaces/`, in
  `namespace cube::platform::<interface>` (`cube::platform::camera`,
  `cube::platform::paths`, ...), with a comment saying that there is one
  definition per platform.
- Implement it once per platform, and list each file in the `platform.cmake`
  of every platform that compiles it.
- Put OS-tied defines and link libraries in the fragment, never in a shared
  `CMakeLists.txt`.
- Pass a value in with `target_compile_definitions` when all that differs is a
  constant, rather than testing for the platform.

**Don't**

- Add `#if`, `#ifdef`, `#ifndef`, `#elif`, `#else` or `#endif` anywhere in
  first-party source - `src/`, `tests/` and `tools/`, platform directories
  included. They are already selected by CMake.
- Include an OS header (`<windows.h>`, `<unistd.h>`, `<sys/...>`, Android or
  Apple frameworks, `<emscripten.h>`) outside `src/app/platform/` and
  `tests/platform/`.
- Ask the OS what it is at run time (`QSysInfo`, `QOperatingSystemVersion`,
  `Q_OS_*`, `Qt.platform.os`) outside the platform section.
- Test `WIN32`/`APPLE`/`ANDROID`/`IOS`/`EMSCRIPTEN`/`UNIX` in any CMake file but
  `cmake/Platform.cmake`.

## Enforcement

`tools/checks/check_platform_isolation.ps1` runs as the `platform-isolation`
job in `ci.yml` (fast, ungated by the build legs, so a violation is reported
even while a porting leg is red). It fails on:

1. any preprocessor conditional in `src/`, `tests/` or `tools/`;
2. an OS header, or an OS-querying API (`QSysInfo`, `Q_OS_*`, `platformName()`,
   `Qt.platform`, ...), outside the platform section;
3. a platform directory without a `platform.cmake`, or a translation unit in
   one that no `platform.cmake` names (outside a comment);
4. a test of the OS (`WIN32`, `APPLE`, `ANDROID`, `IOS`, `EMSCRIPTEN`, `UNIX`,
   `CMAKE_SYSTEM_NAME`, `$<PLATFORM_ID:...>`) in any CMake file but
   `cmake/Platform.cmake`, the fragments and the triplets.

Run it locally from the repository root:

```bash
pwsh ./tools/checks/check_platform_isolation.ps1
```

It exits 0 when clean, 1 with `file:line` for each finding, and prints GitHub
annotations so a finding lands on the line in the pull request.

The CMake side has its own check, the `platform_fragments_satisfy_contract`
test (`tests/platform/check_fragments.cmake`). A build only includes the one
`platform.cmake` for the platform it targets, so the other five would otherwise
be exercised only by their own CI legs. This test includes every fragment it
finds, each in a process of its own, and holds it to the contract
(`cmake/PlatformContract.cmake`): every variable and hook defined, every file it
compiles present, and a branch in the selector for it (and the other way: a
branch with no fragment behind it). It runs on every leg that runs the tests
(Linux, macOS and Windows), so a typo in the macOS fragment fails the Linux
build in seconds rather than the macOS one in an hour.

Deliberately not scanned: `third_party/` and `deps/` (vendored code with its
own conventions), `cmake/icl/` (the CMake modules of icl-common-infra, which
choose per operating system themselves and are held to their source by
`tools/ci/sync_cmake.py --check`), anything git ignores, and shader sources
(GLSL has no operating system to branch on). The same rule is held by ICL Forge
(`tools/checks/check_platform_macros.ps1`) and, for OS macros, by Aqualink
Automate (`scripts/check-os-macros.ps1`).

## The preprocessor check

`check_no_preprocessor.py` from icl-common-infra runs beside the isolation check, as
part of the `Policy` job of `ci.yml` (`python3 tools/ci/precheck.py` runs the same checks
locally, and `python3 <infra>/scripts/check_no_preprocessor.py --root .` this one alone).
It has two levels:

- A conditional that tests a platform, operating system, architecture, compiler or
  standard-library version fails, wherever it is. There is no exemption.
- Every other `#if`, `#ifdef`, `#ifndef`, `#elif`, `#else`, `#endif`, `#define` and
  `#undef` is counted per file. `tools/preprocessor-baseline.json` records the count each
  file may have (a file with no entry may have none), and a change may lower a number
  but not raise it: `--update-baseline` writes the lower ones and refuses to raise any.
  `#include`, `#pragma` and `#error` are free.

`tools/preprocessor-allowlist.txt` exempts a path from the second level only, with a reason
on the same line. Today it holds three entries, all Tracy profiling code: the zone-macro
headers (`src/lib/variants/profiling-*/cube/profiling.hpp`) and the two GPU files
(`tracy_gpu.cpp`, `tracy_gpu_vulkan.cpp`), where a macro is the only way to capture the
source location of a zone or to stand in for a function the Tracy header calls by name.
The one remaining count in the baseline is the `CUBE_SKIP_WITHOUT_JPEG_CODEC` macro in
`tests/unit/jpeg_codec.hpp`.
