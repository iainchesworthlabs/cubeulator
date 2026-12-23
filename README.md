# Cubeulator

[![CI](https://github.com/iainchesworthlabs/cubeulator/actions/workflows/ci.yml/badge.svg)](https://github.com/iainchesworthlabs/cubeulator/actions/workflows/ci.yml)
[![CodeQL](https://github.com/iainchesworthlabs/cubeulator/actions/workflows/codeql.yml/badge.svg)](https://github.com/iainchesworthlabs/cubeulator/actions/workflows/codeql.yml)
[![OSV-Scanner](https://github.com/iainchesworthlabs/cubeulator/actions/workflows/osv-scanner.yml/badge.svg)](https://github.com/iainchesworthlabs/cubeulator/actions/workflows/osv-scanner.yml)
[![Zizmor](https://github.com/iainchesworthlabs/cubeulator/actions/workflows/zizmor.yml/badge.svg)](https://github.com/iainchesworthlabs/cubeulator/actions/workflows/zizmor.yml)
[![OpenSSF Scorecard](https://api.scorecard.dev/projects/github.com/iainchesworthlabs/cubeulator/badge)](https://scorecard.dev/viewer/?uri=github.com/iainchesworthlabs/cubeulator)
[![Docs](https://img.shields.io/badge/docs-published-2f7d7b)](https://iainchesworthlabs.com/cubeulator/)
[![C++23](https://img.shields.io/badge/C%2B%2B-23-blue)](docs/architecture.md)
[![License: GPL v3+](https://img.shields.io/badge/license-GPL--3.0--or--later-blue)](LICENSE)

A camera-driven, on-device Rubik's Cube solver: hold each side of a scrambled
cube up to the camera, and Cubeulator works out the cube, solves it, and shows
you the solution turn by turn on a 3D cube.

> **Status: pre-release.** For Windows, macOS and Linux, and in a browser; an app for iPhone and iPad is
> on TestFlight for invited testers. The scan has been checked on recorded sessions and a webcam, not
> yet across cameras, rooms and cubes; a sticker read wrongly is put right by hand on the colours
> screen.
> [CHANGELOG.md](CHANGELOG.md) says
> what each release does and what is not yet proven.

The pages, with a [user guide](https://iainchesworthlabs.com/cubeulator/guide/) that has pictures of every screen, are at
**[iainchesworthlabs.com/cubeulator](https://iainchesworthlabs.com/cubeulator/)**.

<p align="center">
  <img src="docs/guide/img/solve-middle-wide-light.webp" alt="The solve screen: a 3D cube with the layer to turn nudged, the stage list, and Next turn." width="720">
</p>

## Install

Download the package for your system from the
[Releases page](https://github.com/iainchesworthlabs/cubeulator/releases)
(releases are pre-releases for now, so the newest is the first one listed).
You need a camera; a webcam is enough.

| Platform | Package | The first time |
| --- | --- | --- |
| Windows 10 and later, 64-bit | `Cubeulator-<version>-windows-x64.exe` | SmartScreen may say "Windows protected your PC": *More info*, then *Run anyway* |
| macOS 14.4 and later, Apple Silicon | `Cubeulator-<version>-macos-arm64.dmg` | Drag it to Applications; right-click it and choose *Open* (it is not notarised) |
| Debian, Ubuntu | `Cubeulator-<version>-linux-x64.deb` | `sudo apt install ./Cubeulator-<version>-linux-x64.deb` |
| Fedora | `Cubeulator-<version>-linux-x64.rpm` | `sudo dnf install ./Cubeulator-<version>-linux-x64.rpm` |
| A current browser | nothing to install: [open it online](https://iainchesworthlabs.com/cubeulator/app/), or host `Cubeulator-<version>-web.zip` yourself | needs https (or localhost) for the camera; [what it needs and how it differs](https://iainchesworthlabs.com/cubeulator/guide/web/) |
| iPhone and iPad, iOS or iPadOS 18 and later | TestFlight, for testers the author has invited; there is no public link | [the iPhone and iPad build](https://iainchesworthlabs.com/cubeulator/guide/iphone/) |

The packages are **not signed with a Windows (Authenticode) or Apple
(Developer ID) certificate** in this release, which is why Windows
(SmartScreen) and macOS (Gatekeeper) ask before they run one: *More info*, then
*Run anyway* on Windows; right-click, then *Open* on a Mac. Nothing is wrong
with the file, but you do not have to take that on trust. Every release carries
a SHA-512 manifest with GPG signatures from the project's key, a
build-provenance attestation for every file (which repository, workflow and
commit built it), and SPDX and CycloneDX bills of materials.
[Verifying a download](https://iainchesworthlabs.com/cubeulator/guide/verify/) (and the
[security policy](docs/SECURITY.md#verifying-build-authenticity)) has the
commands to check each, and the key's fingerprint to check it against.

## Using it

1. Open Cubeulator and choose **Scan a cube**. The first time, your system
   asks whether it may use the camera: allow it.
2. Hold each side of the cube square to the camera, one after another, in any
   order, until its chip along the bottom of the screen fills. Six chips, six
   sides.
3. With six sides read, it solves the cube. The method is *Beginner* (layer by
   layer, about 100 moves) unless you changed it; switch to *Intermediate*
   (CFOP, about 50) or *Advanced* (the fewest, about 20) on the solve screen at
   any time.
4. Follow the 3D cube one turn at a time. The camera stays on, so it sees the
   side you turned and steps on by itself; **Next turn** (or the right arrow)
   steps when it cannot.

A sticker the camera got wrong is put right on **Check the colours**, without
scanning again. For a 2×2 up to a 5×5, choose **Another size of cube** on the
start screen and scan it, or type the scramble or the colours in. The camera is proven on a 3×3 and
much less on the other sizes.

The [user guide](https://iainchesworthlabs.com/cubeulator/guide/) goes through each screen, and says what to do when
a side will not read.

## Build from source

```sh
git clone https://github.com/iainchesworthlabs/cubeulator
cd cubeulator
./ci/install-qt.sh   # or ci/install-qt.ps1 on Windows
cmake --preset linux-gcc-debug -DCMAKE_PREFIX_PATH=$HOME/Qt/6.12.0/gcc_64
cmake --build --preset linux-gcc-debug
ctest --preset linux-gcc-debug
```

Just want the core library, no Qt/GUI?

```sh
cmake --preset linux-gcc-debug -DCUBEULATOR_BUILD_APP=OFF
cmake --build --preset linux-gcc-debug
ctest --preset linux-gcc-debug
```

See [Getting started](docs/getting-started.md) for every platform's preset, including
Windows and macOS, the iOS target (the TestFlight build) and the Android one (it builds,
but its camera is not written yet, so it cannot scan) and WebAssembly.

**Try it without building anything:**
[open Cubeulator in your browser](https://iainchesworthlabs.com/cubeulator/app/) - the same app as WebAssembly,
running entirely on your device.

## Documentation

The user documentation is published at [iainchesworthlabs.com/cubeulator](https://iainchesworthlabs.com/cubeulator/). The developer
documentation stays in this repository, where GitHub shows it.

| | |
| --- | --- |
| [User guide](https://iainchesworthlabs.com/cubeulator/guide/) | Installing, scanning, following the solution, settings, privacy, troubleshooting |
| [Try it in your browser](https://iainchesworthlabs.com/cubeulator/guide/web/) | The app as WebAssembly: what it needs, how it differs |
| [Getting started](docs/getting-started.md) | Building from source: requirements, cloning, first build |
| [Building & packaging](docs/building.md) | Every preset, sanitizers, `cpack` |
| [Testing & coverage](docs/testing.md) | TDD, test layers, the 80% coverage gate |
| [Architecture](docs/architecture.md) | C++23 highlights, source layout |
| [How the scan works](docs/vision-pipeline.md), [the solvers](docs/solver-methods.md) | The vision pipeline and the three solve methods |
| [Dependency strategy](docs/dependency-strategy.md) | vcpkg on desktop, mobile and WebAssembly |
| [CI & the site](docs/ci.md) | The workflows, and how the pages are built and published |
| [Contributing](docs/CONTRIBUTING.md) | Branching model, code style, PR process |

## Contributing

Contributions are welcome — see
[CONTRIBUTING.md](docs/CONTRIBUTING.md)
for the branching model (`develop` is the trunk every pull request targets
and `main` holds tagged releases only) and how PRs get reviewed. Please also read the
[Code of Conduct](docs/CODE_OF_CONDUCT.md).

## License

The source is GPL-3.0-or-later; the binaries, which include Qt Quick 3D, are
GPL-3.0-only. See [LICENSE](LICENSE) — and
[LICENSE-NOTE.md](LICENSE-NOTE.md) for the question of app store
distribution: the Apple stores are deferred, and it is settled before any
Apple submission.
