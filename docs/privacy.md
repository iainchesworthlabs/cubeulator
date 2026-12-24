---
template: marketing.html
layout: prose
title: Privacy
title_tag: "Privacy: how Cubeulator uses the camera picture"
description: "The app reads the camera picture only on your device. It does not save or upload the picture. There is no account, no telemetry and no update check."
---
# Privacy

Cubeulator uses your camera to read the colours on a cube. This page tells you how Cubeulator uses the picture, and which
data it keeps.

## Primary data { #the-short-version }

- The app uses the camera picture **only on your device**.
- **Cubeulator does not save the picture.** It does not upload or share it.
- There is **no account, no telemetry, no crash upload and no update check.**
  The app does not use the internet.
- A tool for developers can send measurements to a computer near you. It is **off
  until you turn it on**. See [Profiling](#developer-recording-and-diagnostics).
- The app keeps some settings, the list of cubes that you solved and your position
  in Learn. It keeps them on your device.

## When the camera is on

The camera is on only in these parts of the app:

- **The scan screen**, to read the 6 sides.
- **The solve screen**, to see how you hold the cube and to see the move that
  you make. The camera picture is the small picture in the corner.
- **Learn**, when the app examines your cube, or looks at your turns in Help or in
  a drill.

The camera is off on the start screen, in Settings and on the solved screen.
You can use the camera light of your computer to make sure of this. While
Cubeulator uses the camera, the light is on.

The app makes each camera frame smaller, to a width of 640 pixels. It finds the
colours of 9 stickers in the frame, in memory. Then it discards the frame. The
next frame replaces it. The app holds the colours of the cube in memory for the
solve. It discards the colours when you scan a different cube or close the app.

## Data that the app keeps { #what-is-kept }

The app keeps these items on your device, in the settings location of the system:

- The solve method, the appearance and the language that you selected.
- The graphics system that you selected, if you changed it.
- The size and position of the window, and its maximised condition.

[Settings and shortcuts](guide/settings.md#where-the-settings-are-kept) gives
the location for each system. If you uninstall Cubeulator, the items stay.

The app also keeps the history of your solves. The history is a different file, in
the data folder of the app. For each solve, the file has the start time and the
colours of the cube. It also has the last turn, the number of turns and the time of
the solve. The file has no pictures.

The file is `%APPDATA%\Cubeulator\solve-history.json` on Windows,
`~/Library/Application Support/Cubeulator/solve-history.json` on macOS and
`~/.config/cubeulator/solve-history.json` on Linux. The file keeps the newest
100 solves. In a browser, the storage of the page has the history. Use
**Settings > History** to turn the history off and to clear it. See
[History](guide/history.md).

Learn keeps your position in the lessons. On an iPad or a computer, more than one
person can use Learn. For each person, the app keeps the picture that the person
selected, the lessons that are done and the last lesson. It also keeps the setting
of the voice, and a name if the person typed one. A name is not necessary. There
are no accounts.

The app keeps this in a file in its data folder, or in the
storage of the browser. To delete it, remove the card of the person, or start
the lessons again.

## Developer recording and diagnostics

Three functions are for persons who make and test Cubeulator. Two of them can write
more data to disk than the items above. The third measures the speed of the app. All
three are off until a person turns them on. Only the third can send data to a different
device, and only from an iPhone or an iPad.

**Record a scan.** Set `CUBE_SCAN_RECORD_DIR` in the environment
to a folder before the app starts. The app then saves the frames of each scan in
that folder. The frames are 640 pixels wide. The format is in
[Recording format](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/recording-format.md).

While the recording is on, the scan screen shows a red dot, the words
*The app records this scan to* and the folder. Thus, you always know that a
recording is on. The app records only the scan. It does not record the camera of the
solve screen.

**Diagnostics.** **Settings > Write diagnostics to a file** turns on the
diagnostics. <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>D</kbd> and
`CUBE_DIAGNOSTICS=1` do the same. The diagnostics write the results of the scan to a
file, as lines of text. The file is in the folder of the user on your
device. The lines show the colours of each side, the names that the app gave to the
colours, and how the app assembled the cube.

The diagnostics are off each time the app starts. While they are on, each
screen shows a message. The message tells you that the diagnostics are on and gives
the location of the file.

The file has numbers and names and no picture. But there is a second switch,
**Also keep camera frames**. If you turn on that switch, the diagnostics
keep camera frames. See
[Live diagnostics](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/diagnostics.md).

Frames can show the person who holds the cube. Do not share a recording.

**Profiling.** Cubeulator includes Tracy, a profiler that measures the speed of the
app. It is off by default. While it is off, the app opens no network port and sends no
data. To find the switch, open **Settings > About Cubeulator**. Press the version
number 5 times. Then open **Developer**.

**Profile with Tracy** starts the profiler immediately. Then the profiler starts each
time you open the app, until you turn off the switch. **Wait for Tracy** starts it one
time, when you open the app again. The screen shows the address of the profiler.

- **On Windows, macOS and Linux**, only a program on the same computer can connect.
- **On an iPhone or an iPad**, all computers on the same network can connect while the
  profiler is on. There is no password. Turn it on only on a network that is safe. Turn
  it off after you measure.

The program that connects gets times, counts and the names of the tasks of the app. It
also gets data about the device: the processor, the memory, the version of the system,
and the names that the system gives for the device and the user. It gets no picture.

The profiler does not send data to us or to the internet. The Android and browser
versions do not have a profiler. See
[Profiling](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/profiling.md).

## In a browser

[The browser version](guide/web.md) is a set of files with no server program. The
browser shows a question before the page can use the camera. The browser also shows an
indicator while the camera is on. You can remove the permission at all times. The
browser keeps the settings in its local storage for that site.

## Permissions

The app must have permission to use the camera. The permission prompt of macOS and iOS
shows:
*Cubeulator uses the camera to read the colours on your cube. Pictures stay on
this device.* You can remove the permission at all times in the privacy
settings of your system. The scan screen will then show *Camera not available*.

An iPhone or an iPad can also ask for permission to use the local network. This occurs
only after you turn on **Profile with Tracy**. The section above tells you about this
switch. All the other functions of the app operate without this permission.

## Third-party code

Cubeulator includes open-source components. Their credits are in the
installed package, in the app and in
[Licensing](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/licensing.md).
In the app, see **Settings > About Cubeulator > Licences**. Each release file
has a GPG signature and a build attestation. You can [make sure](guide/verify.md)
that this project made the file that you downloaded.

## This site

These pages set no cookies, use no analytics and load no data from other sites.
The privacy policy of the company for all of iainchesworthlabs.com is at
[Privacy](/privacy/). Send questions about this page to
[GitHub issues](https://github.com/iainchesworthlabs/cubeulator/issues). For a
security problem, use the
[private form](https://github.com/iainchesworthlabs/cubeulator/security/advisories/new).
