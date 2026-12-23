---
template: marketing.html
layout: prose
title: Privacy
title_tag: "Privacy: what Cubeulator does with the camera picture"
description: "The app reads the camera picture on your device and nowhere else. It saves no picture and uploads nothing. There is no account, no telemetry and no update check."
---
# Privacy

Cubeulator uses your camera to read the colours on a cube. This page says what
Cubeulator does with the picture and what it keeps.

## The short version

- The app uses the camera picture **on your device, and nowhere else**.
- **Cubeulator saves no picture.** It uploads and shares nothing.
- There is **no account, no telemetry, no crash upload and no update check.**
  The code that this project wrote for the app has no network calls at all.
- The app remembers a few settings and the list of cubes you solved. It keeps
  them on your device.

## When the camera is on

The camera is on two screens only:

- **The scan screen**, to read the six sides.
- **The solve screen**, to see how you hold the cube and to see the move that
  you make. The camera picture is the small picture in the corner.

The camera is off on the start screen, in Settings and on the solved screen.
The camera light of your computer is the proof. If the light is on, Cubeulator
uses the camera.

The app shrinks each camera frame to 640 pixels across. It analyses the frame
in memory for the colours of nine stickers. Then it discards the frame. The
next frame replaces it. The app holds the cube, as its colours, in memory for
the solve. The colours are gone when you scan another cube or close the app.

## What is kept

The app keeps these items on your device, in the settings store of the system:

- The solve method, the appearance and the language you chose.
- The graphics system you chose, if you changed it.
- The size and position of the window, and if you maximised the window.

[Settings and shortcuts](guide/settings.md#where-the-settings-are-kept) says
where the store is on each system. If you uninstall Cubeulator, the items stay.

The app also keeps the history of your solves. It keeps the history in a file
of its own, in the data folder of the app. For each solve, the file holds when
the solve started and the colours of the cube. It also holds the turn reached,
how many turns and how long the solve took. The file never holds a picture.

The file is `%APPDATA%\Cubeulator\solve-history.json` on Windows,
`~/Library/Application Support/Cubeulator/solve-history.json` on macOS and
`~/.config/cubeulator/solve-history.json` on Linux. The file keeps the newest
100 solves. In a browser, the storage of the page holds the history. Use
**Settings > History** to turn the history off and to clear it. See
[Past solves](guide/history.md).

## Developer recording and diagnostics

Two things can write more to disk than the items above, and one can share how
fast the app runs with another program on the same computer. All three are for
people who build and test Cubeulator. They are off unless someone turns them on.
None of them sends anything to another device.

**Recording a scan.** If you set the environment variable `CUBE_SCAN_RECORD_DIR`
to a folder before the app starts, the app saves the frames of each scan under
that folder. The frames are at the 640-pixel working size. The format is in
[Recording format](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/recording-format.md).

While the recording is on, the scan screen shows a red dot, the words
*Recording this scan to* and the folder. So a recording is never silent. The
app records a scan only. It never records the camera of the solve screen.

**Diagnostics.** **Settings > Write diagnostics to a file** turns on the
diagnostics. <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>D</kbd> and
`CUBE_DIAGNOSTICS=1` do the same. The diagnostics write what the scan reads and
decides to a file, as lines of text. The file is in a per-user folder on your
device. The lines show the colours of each side, how the app named the colours
and how the app put the cube together.

The diagnostics are off every time the app starts. While they are on, every
screen shows a strip. The strip says that the diagnostics are on and where the
file is.

The file holds numbers and names and no picture. The exception is the second
switch, **Also keep camera frames**. If that switch is also on, the diagnostics
keep camera frames. See
[Live diagnostics](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/diagnostics.md).

Frames can show the person who holds the cube. Keep each recording private.

**Profiling.** **Settings > Profile with Tracy** starts a profiler with the app,
from the next start until you turn it off. This switch is in the Windows, macOS
and Linux versions only. A program on the same computer can connect to the
profiler and read how long each part of the app takes. No other device can
connect to it. The profiler gives times, counts and names, and no picture. See
[Profiling](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/profiling.md).

## In a browser

[The browser version](guide/web.md) is a set of static files. No server is
behind it. The page asks your browser for the camera. The browser shows its own
indicator. You can withdraw the permission at any time. The browser keeps the
settings in its local storage for that site.

## Permissions

The only permission is the camera. The macOS permission prompt says:
*Cubeulator uses the camera to read the colours on your cube. Pictures stay on
this device.* You can withdraw the permission at any time in the privacy
settings of your system. The scan screen will then say *Camera unavailable*.

## Third-party code

Cubeulator includes open-source components. The components have credits in the
installed package, in the app and in
[Licensing](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/licensing.md).
In the app, see **Settings > About Cubeulator > Licences**. Each release file
has a GPG signature and a build attestation. You can [check](guide/verify.md)
that a download is the one that this project built.

## This site

These pages set no cookies, run no analytics and load nothing from other sites.
The policy of the company for iainchesworthlabs.com as a whole is at
[Privacy](/privacy/). Send questions about this page to
[GitHub issues](https://github.com/iainchesworthlabs/cubeulator/issues). Send a
security matter through the
[private route](https://github.com/iainchesworthlabs/cubeulator/security/advisories/new).
