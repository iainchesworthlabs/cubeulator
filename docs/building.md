# Building & packaging

Toolchain requirements are in [Getting started](getting-started.md#requirements);
the exact versions CI builds with, and why, are in
[CI & dependencies](ci.md#toolchain-versions).

## Presets

Naming convention: `<os>-<compiler>-<config>`. A preset configures into
`build/<preset>/` and puts its executables in `build/<preset>/bin`.

| Preset | Notes |
| --- | --- |
| `windows-msvc-{debug,release}` | CI builds+tests `release` only |
| `linux-gcc-{debug,release}` | CI builds+tests `release` only |
| `linux-gcc-coverage` | Debug + gcov instrumentation, 80% line/branch gate |
| `linux-clang-fuzz` | Clang 23 with libFuzzer, ASan and UBSan, over the library only (`CUBEULATOR_BUILD_APP=OFF`, `CUBEULATOR_BUILD_TESTS=OFF`, `CUBEULATOR_BUILD_FUZZERS=ON`); built by `fuzz.yml`. See [Fuzz tests](testing.md#fuzz-tests) |
| `{windows-msvc,linux-gcc,macos-clang}-fastdebug` | RelWithDebInfo, so optimised with no sanitizers: the quick build for local iteration (see [Testing](testing.md#debug-is-slow---use-fastdebug-for-local-iteration)); not built by the pull-request legs (the nightly ThreadSanitizer leg builds `linux-gcc-fastdebug`) |
| `{windows-msvc,linux-gcc,macos-clang}-profiling` | RelWithDebInfo + [Tracy](profiling.md) (the client's command-line tools built, profiling on at launch, sanitizers off); not built by CI |
| `macos-clang-{debug,release}` | CI builds+tests `release` only |
| `android-clang-{debug,release}` | CI builds `release` only; builds the Qt/QML app via Qt for Android (arm64-v8a, API 28) |
| `ios-clang-{debug,release}` | Xcode generator, so macOS only; CI (`ios-build`) builds `release` only; unsigned, `CUBEULATOR_BUILD_APP=OFF` (no Qt): the library and the platform layer for an iPhone (iOS 18 deployment target), which proves they compile and link there |
| `ios-device-release` | Xcode generator, macOS only: the Qt app as an iPhone application, against Qt's iOS kit (`QT_ROOT_DIR`) and a desktop Qt of the same version for its host tools (`QT_HOST_PATH`). Unsigned unless `CUBEULATOR_IOS_SIGNING_TEAM` and `CUBEULATOR_IOS_SIGNING_PROFILE` are given. Built by `ios-device.yml`, which the Release workflow calls; see [iPhone build, signing and releasing](ios-signing.md) |
| `ios-device-profiling` | The same app as RelWithDebInfo with [Tracy](profiling.md#on-an-iphone-or-ipad) in it, started at launch: for measuring on your own device, never for the App Store. Built, unsigned, by `ios-device.yml` run by hand with `profiling` ticked |
| `web-emscripten-{debug,release}` | CI builds `release` only; the Qt/QML app as WebAssembly for a browser — see [WebAssembly (browser)](#webassembly-browser) |
| `web-emscripten-diagnostics` | Release + the in-process recorder + the browser tests' read-only driver (`window.cubeulatorProfile`, `window.cubeulatorDriver`); built by the `web-test` and `web-perf` legs. For measuring and for `tests/web`, not for publishing |
| `web-emscripten-tests` | The library and its unit, integration and performance binaries as WebAssembly, run under Node by `ctest` (`CUBEULATOR_BUILD_APP=OFF`); built by the `web-test` leg |

The test presets have the build presets' names: `ctest --preset <preset>` runs
everything but the system tests and `<preset>-system` only those. The wall-time
half of the performance tests has presets of its own, `windows-msvc-perf`,
`linux-gcc-perf` and `macos-clang-perf`, which run against the `release` build
([Performance tests](testing.md#performance-tests)).

**CI's per-platform build legs only build the `release` preset** — that's what
would actually ship, and vcpkg builds both debug/release variants of every
dependency together in one pass regardless of which config our own project
targets, so a routine Debug CI leg would mostly just re-verify the same
dependency build under a different `CMAKE_BUILD_TYPE`. `debug` presets stay
fully defined and buildable locally (`cmake --preset linux-gcc-debug`) for
whenever you actually need an unoptimized/more-debuggable build, or define
your own combination in a personal `CMakeUserPresets.json` — CI just doesn't
babysit them on every push. The exceptions are `linux-gcc-debug` (the
`clang-tidy` job configures it with Clang 23 and no app, and the nightly
sanitizer legs build it with ASan and UBSan; see [CI & dependencies](ci.md)),
`linux-gcc-coverage` (the coverage and system-test jobs) and `linux-clang-fuzz`.

On Linux, CI compiles with GCC 16 (`-DCMAKE_CXX_COMPILER=g++-16`; the presets
say plain `g++`, so pass it if yours is older) and installs the X11 and OpenGL
development packages before the vcpkg build: `libx11-dev libgl1-mesa-dev
libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libxext-dev`. Where it
builds the app it also installs `libpulse0 libspeechd2`, which Qt Multimedia
and Qt Speech load.

Android and iOS (`ios-device-release`) build the Qt/QML shell like every other
platform (see [Architecture](architecture.md)); `ios-clang-*` is the cheaper,
library-only build for the same triplet. vcpkg builds opencv4 on the mobile
triplets too, the same way as desktop — see
[Dependency strategy](dependency-strategy.md).

`android-clang-{debug,release}` (and the web presets) set `CMAKE_CXX_SCAN_FOR_MODULES=OFF`: CMake's
Ninja generator auto-enables C++20 modules dependency scanning (needs
`clang-scan-deps`), which the Android NDK's bundled LLVM toolchain doesn't
expose in a way CMake can locate when chainloaded under vcpkg's toolchain
file — confirmed in CI (`CMAKE_CXX_COMPILER_CLANG_SCAN_DEPS-NOTFOUND`). The
project doesn't use C++ modules, so disabling the scan avoids the missing
tool entirely rather than chasing its exact path per NDK version.

Configuring `android-clang-*` locally (outside `ci.yml`, which passes these
via `jurplel/install-qt-action`'s env vars) needs four extra cache variables
that a plain desktop configure doesn't:

```
cmake --preset android-clang-debug \
  -DCMAKE_PREFIX_PATH=<path-to-Qt>/6.12.0/android_arm64_v8a \
  -DQT_HOST_PATH=<path-to-Qt>/6.12.0/<desktop-kit> \
  -DQT_HOST_PATH_CMAKE_DIR=<path-to-Qt>/6.12.0/<desktop-kit>/lib/cmake \
  -DCMAKE_FIND_ROOT_PATH_MODE_PACKAGE=BOTH \
  -DANDROID_SDK_ROOT=<path-to-Android-SDK>
```

`QT_HOST_PATH`/`QT_HOST_PATH_CMAKE_DIR` are normally supplied by Qt's own
`qt-cmake` wrapper, which this project doesn't use (it configures through
vcpkg's toolchain directly); without them, `qt_standard_project_setup()` and
other host-tool-dependent macros are simply undefined ("Unknown CMake
command"). `CMAKE_FIND_ROOT_PATH_MODE_PACKAGE` defaults to `ONLY` under the
NDK toolchain, which hides both Qt kits from `find_package()` since neither
lives under `CMAKE_FIND_ROOT_PATH` (vcpkg's own install tree is unaffected —
its toolchain file adds itself to `CMAKE_FIND_ROOT_PATH` already). All four
were confirmed necessary against a real local Android build, not just CI.

The preset also chainloads the NDK's own toolchain file from
`$ANDROID_NDK_HOME`, so that environment variable has to point at an NDK (CI
uses r28c, 28.2.13676358, with JDK 21 and Android platform 36; the versions
and why are in [Toolchain versions](ci.md#toolchain-versions)).

## Read aloud

Learn reads its words with the device's own voice
([teaching mode](design/teaching/README.md#read-aloud)). Which code speaks is
CMake's choice (`src/app/qt/learn/speech/files.cmake`), with no option to set:

| build | speaks with | needs |
|---|---|---|
| Windows, macOS, Linux, iOS, Android | Qt TextToSpeech, and so the system's voices | Qt's `qtspeech` module, and `qtmultimedia`, which it links (`ci/install-qt.*` install both) |
| Browser | the page's `speechSynthesis`, using only voices on the device | nothing: Qt's WebAssembly kit has no speech module |

A Qt without `qtspeech` still builds the app, with a configure warning and no
speaker buttons. On Linux the voice is speech-dispatcher's
(`speech-dispatcher`, with one of its synthesisers); without it there is no
voice and the buttons stay hidden.

No test talks out loud: the test programs replace the voice with a silent one
(`tests/learn/speech/silent_voice.hpp`). One test speaks with the device's own
voice at volume zero, and is skipped where there is no voice or no audio output.

## WebAssembly (browser)

`web-emscripten-*` builds the same Qt/QML app as WebAssembly, which is what
[the web build](web.md) is, and what the site serves under `app/`. The output is a directory of static
files - `index.html`, `cube_app.js`, `cube_app.wasm`, `qtloader.js`, the
isolation worker and the icon - and nothing else: there is no installer.

What it needs, all of it fixed by the Qt version:

| | |
| --- | --- |
| Qt | The `wasm_multithread` kit of the same version as the desktop one (6.12.0), plus a desktop kit of that version for its host tools (`moc`, `rcc`, `qsb`, `lrelease`) |
| Emscripten | **Exactly** the version Qt names for its release - 5.0.5 for Qt 6.12.0 (see [Qt for WebAssembly](https://doc.qt.io/qt-6/wasm.html)). Qt's toolchain file stops the configure on any other |
| Threads | The build is threaded throughout: Qt's kit, this project and every vcpkg port are built with `-pthread` (the triplet `cmake/triplets/wasm32-emscripten-threads.cmake`). The single-threaded kit cannot run the app, which uses `QtConcurrent` and `std::thread` |

```sh
# once: aqtinstall at the commit CI pins (the last release, 3.3.0, cannot read
# Qt 6.11+'s WebAssembly kits; see .github/actions/web-build/action.yml), the
# SDK, and both kits
python -m pip install "git+https://github.com/miurahr/aqtinstall.git@076e1659807d0b362a3ed684d54c2e9c775eb9c7"
git clone https://github.com/emscripten-core/emsdk ~/emsdk
~/emsdk/emsdk install 5.0.5 && ~/emsdk/emsdk activate 5.0.5 && source ~/emsdk/emsdk_env.sh
python -m aqt install-qt all_os wasm 6.12.0 wasm_multithread -m qtquick3d qtshadertools --outputdir ~/Qt
python -m aqt install-qt linux desktop 6.12.0 linux_gcc_64 -m qtquick3d qtshadertools --outputdir ~/Qt

# configure and build, from the Cubeulator checkout (EMSDK comes from
# emsdk_env; QT_ROOT_DIR is the wasm kit)
export QT_ROOT_DIR=$HOME/Qt/6.12.0/wasm_multithread
cmake --preset web-emscripten-release   -DQT_HOST_PATH=$HOME/Qt/6.12.0/gcc_64   -DQT_HOST_PATH_CMAKE_DIR=$HOME/Qt/6.12.0/gcc_64/lib/cmake
cmake --build --preset web-emscripten-release
```

`QT_ROOT_DIR` is the variable `jurplel/install-qt-action` exports, which is
what the preset reads to chainload the kit's `qt.toolchain.cmake` (which in
turn chainloads Emscripten's). The app presets do not build the test binaries
(`CUBEULATOR_BUILD_TESTS=OFF`): a Catch2 program has no page to run in. They
are the `web-emscripten-tests` preset's, run under Node, and the app itself is
tested in a browser by `tests/web`; both are described in
[Browser tests](testing.md#browser-tests).

Two properties of the whole build, because every object in it has to agree:

- **Threads** (`-pthread`): atomics and bulk memory on every object, or
  `wasm-ld` refuses the shared memory.
- **Exceptions** (`-fexceptions`): on for this project's code, the vcpkg ports
  and the link line, as they are in Qt's kit. Emscripten's default is to compile
  a `throw` to an abort and a `catch` to nothing, which would silently disable
  the handlers the app has (and fail every Catch2 check). It has to be the
  kit's mode: an object built with `-fwasm-exceptions` does not link against it.

Both are set in the triplet and in `src/app/platform/web/platform.cmake`; a
change to either rebuilds every port.

Serve the output directory with any static server - a `file://` URL will not
do, since the page needs `https://` or `localhost`:

```sh
python -m http.server 8000 --directory build/web-emscripten-release/bin
# then open http://localhost:8000/
```

The page needs cross-origin isolation for threads. A server that sends
`Cross-Origin-Opener-Policy: same-origin` and `Cross-Origin-Embedder-Policy:
require-corp` gives it; one that does not (`python -m http.server`, GitHub
Pages) is covered by `cubeulator-isolation.js`, which registers a service
worker that adds the two headers and reloads the page once.

## Options

- `CUBEULATOR_BUILD_APP` (default `ON`) — builds the Qt6 GUI shell. `OFF`
  needs no Qt at all; the library, the platform layer and the tests that need
  no Qt are still built. The `ios-clang-*`, `linux-clang-fuzz` and
  `web-emscripten-tests` presets set it `OFF`.
- `CUBEULATOR_BUILD_TESTS` (default `ON`) — builds the unit/integration test
  suites. The Android, iOS, fuzz and web app presets set it `OFF`;
  `web-emscripten-tests` sets it `ON`.
- `CUBEULATOR_BUILD_FUZZERS` (default: whatever `CUBEULATOR_BUILD_TESTS` is) —
  builds the fuzz harnesses of `src/lib/fuzz`. Their seeds and regressions are
  replayed by `ctest` (label `fuzz`), so they are built wherever the tests are.
  `CUBEULATOR_FUZZ_LIBFUZZER` (which `linux-clang-fuzz` sets) links them with
  libFuzzer instead. See [Fuzz tests](testing.md#fuzz-tests).
- `CUBEULATOR_ENABLE_SANITIZERS` (default `ON`) — ASan+UBSan (GCC/Clang Debug)
  or ASan (real MSVC Debug); disabled automatically under clang-cl.
- `CUBEULATOR_ENABLE_COVERAGE` (default `OFF`) — gcov instrumentation; only
  the `linux-gcc-coverage` preset turns this on.
- `CUBEULATOR_ENABLE_TRACY` (default `ON`; the web, Android, iOS and fuzz presets
  set it `OFF`, all but `ios-device-profiling`, it defaults to `OFF` in coverage and recorder builds, and a
  Windows-on-ARM configure has to set it `OFF`) — the Tracy profiler
  client and its instrumentation (`cmake/Tracy.cmake`). Adds the `profiling`
  vcpkg manifest feature (the `tracy` overlay port in
  `vcpkg-overlay-ports/`, and the Vulkan headers where Qt can render with
  Vulkan). ON links a client that is **dormant** until the application is
  started with `--profile` or `CUBEULATOR_PROFILE=1`, or with the switch in
  Settings > Developer on (or is a Debug build);
  `-DCUBEULATOR_ENABLE_TRACY=OFF` compiles it all out and needs none of it.
  See [Profiling](profiling.md).
- `CUBEULATOR_TRACY_AUTOSTART` (default `AUTO`) — whether a process given no
  switch starts the profiler: `AUTO` is Debug builds only, `ON` / `OFF` force
  it. The `*-profiling` presets set `ON`.
- `CUBEULATOR_TRACY_TOOLS` (default `OFF`) — also build Tracy's command-line
  tools (`tracy-capture`, `tracy-csvexport`) for the host (the
  `profiling-tools` vcpkg feature). The desktop `*-profiling` presets set `ON`.
- `CUBEULATOR_ENABLE_PROFILE_RECORDER` (default `OFF`) — the same zone macros
  recorded in-process (`cmake/ProfileRecorder.cmake`) and exported as a Chrome
  trace, a CSV and a summary, for where Tracy's client cannot run: a browser.
  Exclusive with `CUBEULATOR_ENABLE_TRACY`. The `web-emscripten-diagnostics`
  and `web-emscripten-tests` presets turn it on. See
  [Profiling](profiling.md#in-the-browser).
- `CUBEULATOR_SIMD` (default `auto`) — which implementation of the reader's
  per-pixel channel kernels is built (`cmake/Simd.cmake`): `vector128`, the
  OpenCV universal intrinsics at 128 bits (SSE2 on x86-64, NEON on arm64,
  simd128 in a browser), or `generic`, the scalar loops. `auto` picks
  `vector128` on x86-64 and arm64 and in the browser, `generic` on anything
  else. It is a choice of directory (`src/lib/variants/simd-<name>`), not an
  `#ifdef`. The 128-bit units are part of those architectures, so a
  `vector128` build needs no CPU probe; at run time it still answers to
  `cv::setUseOptimized(false)`, OpenCV's own switch, which sends it down the
  scalar loops. The configure summary prints the one chosen. `generic` is what
  to build when two machines disagree on a read.
- `CUBEULATOR_WEB_TEST_DRIVER` (default `OFF`, web only) — links the read-only
  driver (`window.cubeulatorDriver`) that `tests/web` reads the app through.
  The `web-emscripten-diagnostics` preset turns it on; the published build has
  none of it.
- `CUBEULATOR_IOS_SIGNING_TEAM` and `CUBEULATOR_IOS_SIGNING_PROFILE` (default
  empty, which is an unsigned build; give both or neither) and
  `CUBEULATOR_IOS_BUILD_NUMBER` (default `1`, the `CFBundleVersion`) — the
  iPhone app of `ios-device-release`. `ios-device.yml` passes them; see
  [iPhone build, signing and releasing](ios-signing.md).
- `CUBEULATOR_MACOS_CODESIGN_IDENTITY` (default `-`, an ad-hoc signature) — the
  `codesign` identity of `Cubeulator.app`; see [Signing](packaging.md#signing).

## Hardening

The library, the platform layer and the app link `cube::hardening` (`cmake/Hardening.cmake`),
which is the shared `IclHardening` module of icl-common-infra: the stack protector,
`_FORTIFY_SOURCE=3` in optimised builds, control-flow protection on x86, `relro` and `now`
on Linux, and position-independent code; `/GS /guard:cf /sdl` and the matching link flags
on MSVC. WebAssembly has none of these to ask for, so the target is empty there. Tests and
tools are not hardened. To see what a build got:
`readelf -dW build/linux-gcc-release/bin/cubeulator | grep -E 'BIND_NOW|PIE'`.

## Packaging

`cmake --build --preset <preset> --target package` (desktop only) produces a
ZIP everywhere (and a `.tar.gz` on Linux), plus a platform-native format when
its packaging tool is available: NSIS (Windows), DragNDrop (macOS), DEB/RPM
(Linux). What goes in each, and what the tools need, is
[Packaging the desktop app](packaging.md). On Android the APK is made by
`androiddeployqt`, which the build runs itself (CI uploads the debug-signed
one); the iPhone app is archived and exported by Xcode in `ios-device.yml`, not
by CPack ([iPhone build, signing and releasing](ios-signing.md)); the web build's
output is the directory above (a release zips it as
`Cubeulator-<version>-web.zip`, see [Packaging the desktop app](packaging.md)).
