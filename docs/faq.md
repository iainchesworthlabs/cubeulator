---
template: marketing.html
layout: prose
title: FAQ
title_tag: "FAQ: Cubeulator questions and answers"
description: "Frequent questions about Cubeulator: the cubes that it reads, the necessary items, privacy, the number of turns in a solution, and the cause of its free software licence."
---
# FAQ

Is there a problem? [Troubleshooting](guide/troubleshooting.md) has a list of the messages on the screen, and the correct step for each one.

Does Cubeulator solve cubes?
:   Yes, on Windows, macOS and Linux, and in a browser. Hold each side of a cube in front of the camera. Cubeulator solves the cube and shows you the turns. The [user guide](guide/index.md) shows each step, and [What's new](whats-new.md) gives the changes in each version.

Does the app upload data?
:   No. Your device reads the camera picture and does not save it. There is no account, no telemetry, no crash upload and no update check. See [Privacy](privacy.md).

Can I learn to solve the cube?
:   Yes. Press *Learn to solve it* on the start screen. Short lessons show you how to solve the 3×3 and the 2×2 without the app, one step at a time. The lessons are only in English. See [Learn to solve it](guide/learn.md).

Which cubes does it read?
:   A standard 3×3 with black plastic between the stickers. Cubeulator cannot read a cube with white or light plastic, or a cube with no clearance between the tiles. You can also scan a 2×2 to a 5×5. The design of the scan is for a 3×3. For the other sizes, examine the colours screen after the scan, or type the scramble or the colours. See [Different size of cube](guide/other-sizes.md).

Which items are necessary?
:   A cube, a camera and stable light on the side that you hold. The webcam of a laptop is sufficient. The app runs on Windows 10 or newer (64-bit), or on a Mac with Apple silicon and macOS 14.4 or newer. It also runs on Debian 13 or newer, Ubuntu 24.04 or newer, or Fedora. In a new version of a browser, no installation is necessary. See [the user guide](guide/index.md#what-you-need).

Can I use it on a phone?
:   Yes, in the browser of the phone. [Open it](guide/web.md) and use the rear camera. There is an app for iPhone and iPad on TestFlight for invited testers. The app will be free in the App Store, but it is not there at this time. See [the iPhone and iPad build](guide/iphone.md). There is no Android app.

Can I enter the colours by hand?
:   Yes. If the camera reads a sticker incorrectly, press *Examine the colours* after the scan. Then paint the sticker, or type a full side as letters. If you have no scan of the cube, select *Different size of cube*, then *Enter colours by hand*. See [When the camera reads a colour incorrectly](guide/troubleshooting.md#when-the-camera-misreads-a-colour).

Windows shows "Windows protected your PC", or macOS does not open the app. Is this a problem?
:   No. The installers do not have a certificate from Microsoft or Apple. On Windows, select *More info*, then *Run anyway*. On macOS, right-click the app and select *Open*. As an alternative, use *Open Anyway* in System Settings, Privacy & Security. To make sure that a file came from this project, use the attestation and the GPG signature. See [Verify a download](guide/verify.md).

The app does not read my cube. Which conditions cause this?
:   The app reads one side at a time, square to the camera. Three conditions cause the most problems. The first is bright light behind the cube, for example from a window. The second is a cube with white or light plastic and no clearance between the tiles. The third is a side that you show at an angle. See [Scan a cube](guide/scan.md) and [Troubleshooting](guide/troubleshooting.md#it-will-not-read-a-side).

How many turns does a solution have?
:   The number is different for each method. *Beginner* solves one layer after the other, in approximately 100 turns. *Intermediate* uses CFOP, the method of fast solvers, in approximately 50 turns. *Advanced* uses the smallest number of turns, approximately 20. You can change the method at all times, and the solution continues from the position of the cube. See [The solve screen](guide/solve.md#three-ways-to-solve-it).

Is there an update check?
:   No. Cubeulator does not use the internet. To update, download the newer package. Then install it. It replaces the previous version. The app keeps your settings.

Which languages does it use?
:   It uses 9 languages: English, Deutsch, Français, Español, Japanese, Simplified Chinese, Hebrew, Arabic and Yiddish. All the screens have all 9 languages, but the screens of Learn are only in English.

    Machine translation helped to make the 8 languages other than English. Thus, some words can be unusual to a person who speaks the language. If you find unusual words, [tell us](support.md). See [Settings](guide/settings.md#language).

How do I tell you about a problem?
:   Open an [issue on GitHub](https://github.com/iainchesworthlabs/cubeulator/issues). [Support](support.md) has a list of the information to include.

<span id="why-gpl"></span>Can an app in the App Store use the GPL?
:   The source is GPL-3.0-or-later. The binaries are GPL-3.0-only, because they include Qt Quick 3D. Qt supplies this part only with GPL-3.0-only or a paid licence. [LICENSE-NOTE.md](https://github.com/iainchesworthlabs/cubeulator/blob/main/LICENSE-NOTE.md) tells you about the questions that this causes with the conditions of Apple. The author examined these questions. The decision was to put version 1.0 for iPhone and iPad in the App Store. The app will be free, and the full source stays public.
