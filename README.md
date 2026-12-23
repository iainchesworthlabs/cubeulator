# Cubeulator

[![CI](https://github.com/iainchesworthlabs/cubeulator/actions/workflows/ci.yml/badge.svg)](https://github.com/iainchesworthlabs/cubeulator/actions/workflows/ci.yml)
[![CodeQL](https://github.com/iainchesworthlabs/cubeulator/actions/workflows/codeql.yml/badge.svg)](https://github.com/iainchesworthlabs/cubeulator/actions/workflows/codeql.yml)
[![OSV-Scanner](https://github.com/iainchesworthlabs/cubeulator/actions/workflows/osv-scanner.yml/badge.svg)](https://github.com/iainchesworthlabs/cubeulator/actions/workflows/osv-scanner.yml)
[![Zizmor](https://github.com/iainchesworthlabs/cubeulator/actions/workflows/zizmor.yml/badge.svg)](https://github.com/iainchesworthlabs/cubeulator/actions/workflows/zizmor.yml)
[![OpenSSF Scorecard](https://api.scorecard.dev/projects/github.com/iainchesworthlabs/cubeulator/badge)](https://scorecard.dev/viewer/?uri=github.com/iainchesworthlabs/cubeulator)
[![Docs](https://img.shields.io/badge/docs-published-2f7d7b)](https://iainchesworthlabs.com/cubeulator/)
[![C++23](https://img.shields.io/badge/C%2B%2B-23-blue)](docs/architecture.md)
[![License: GPL v3+](https://img.shields.io/badge/license-GPL--3.0--or--later-blue)](LICENSE)

A Rubik's Cube solver that uses a camera and operates on your device. Hold
each side of a scrambled cube in front of the camera. Cubeulator reads the cube,
solves it, and shows you the solution one turn at a time on a 3D cube.

> **Status: pre-release.** Cubeulator runs on Windows, macOS and Linux, and in a browser. An app for
> iPhone and iPad is on TestFlight for invited testers. We did tests of the scan with recorded sessions
> and one webcam, but not with many cameras, rooms and cubes. You can correct a sticker by hand on the
> colours screen.
> [CHANGELOG.md](CHANGELOG.md) gives the changes in each release and the parts that have no tests.

The pages, with a [user guide](https://iainchesworthlabs.com/cubeulator/guide/) that has pictures of every screen, are at
**[iainchesworthlabs.com/cubeulator](https://iainchesworthlabs.com/cubeulator/)**.

<p align="center">
  <img src="docs/guide/img/solve-middle-wide-light.webp" alt="The solve screen: a 3D cube with the layer to turn nudged, the stage list, and Next turn." width="720">
</p>

## Install

Download the package for your system from the
[Releases page](https://github.com/iainchesworthlabs/cubeulator/releases).
The newest release is the first on the list. All the releases are pre-releases
at this time. A camera is necessary, and a webcam is sufficient.

| Platform | Package | The first start |
| --- | --- | --- |
| Windows 10 and newer, 64-bit | `Cubeulator-<version>-windows-x64.exe` | If SmartScreen shows "Windows protected your PC", select *More info*, then *Run anyway* |
| macOS 14.4 and newer, Apple silicon | `Cubeulator-<version>-macos-arm64.dmg` | Drag it to Applications. Right-click it and select *Open*. It has no notarisation |
| Debian, Ubuntu | `Cubeulator-<version>-linux-x64.deb` | `sudo apt install ./Cubeulator-<version>-linux-x64.deb` |
| Fedora | `Cubeulator-<version>-linux-x64.rpm` | `sudo dnf install ./Cubeulator-<version>-linux-x64.rpm` |
| A new version of a browser | No installation. [Open it online](https://iainchesworthlabs.com/cubeulator/app/), or host `Cubeulator-<version>-web.zip` on your server | The page must use https (or localhost) for the camera. See [the browser version](https://iainchesworthlabs.com/cubeulator/guide/web/) |
| iPhone and iPad, iOS or iPadOS 18 and newer | TestFlight, for testers that the author invited. There is no public link | See [the iPhone and iPad build](https://iainchesworthlabs.com/cubeulator/guide/iphone/) |

The packages in this release have **no Windows (Authenticode) or Apple
(Developer ID) certificate**. Thus, Windows (SmartScreen) and macOS (Gatekeeper)
show a warning for the first start. You can make sure that the file is safe. Each
release has a SHA-512 manifest with GPG signatures from the key of the project.
It also has SPDX and CycloneDX bills of materials, and a build-provenance
attestation for each file. The attestation gives the repository, the workflow and
the commit that made the file.
[Verify a download](https://iainchesworthlabs.com/cubeulator/guide/verify/) and the
[security policy](docs/SECURITY.md#verifying-build-authenticity) have the
commands and the fingerprint of the key.

## Use the app

1. Open Cubeulator and select **Scan a cube**. The first time, your system
   shows a question about the camera. Give camera access.
2. Hold each side of the cube square to the camera, one after the other. All
   sequences are correct. Wait until the chip of each side fills.
3. After 6 sides, Cubeulator solves the cube. The default method is *Beginner*
   (one layer after the other, approximately 100 turns). You can change to
   *Intermediate* (CFOP, approximately 50) or *Advanced* (the smallest number,
   approximately 20) on the solve screen at all times.
4. Do the turns on the 3D cube one at a time. The camera stays on. When it sees
   your turn, the solution goes to the next turn automatically. If the camera
   cannot see the turn, press **Next turn** or the right arrow.

If the camera reads a sticker incorrectly, correct it on **Examine the colours**.
It is not necessary to scan again. For a 2×2 to a 5×5, select **Different size of
cube** on the start screen. Then scan the cube, or type the scramble or the colours.
The camera is most accurate with a 3×3. We did fewer tests with the other sizes.

The [user guide](https://iainchesworthlabs.com/cubeulator/guide/) shows each screen. It also helps you if the camera
does not read a side.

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
| [User guide](https://iainchesworthlabs.com/cubeulator/guide/) | Installation, the scan, the solve screen, settings, privacy, troubleshooting |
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
distribution and the decision to put version 1.0 in the Apple App Store.
