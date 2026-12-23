---
template: marketing.html
layout: prose
title: FAQ
title_tag: "FAQ: Cubeulator questions and answers"
description: "Common questions about Cubeulator: which cubes it reads, what it needs, what it uploads, how many turns a solution has and why it is free software."
---
# FAQ

Does something not work? [Troubleshooting](guide/troubleshooting.md) explains what the screen says and what to do about it.

Does Cubeulator solve cubes?
:   Yes, on Windows, macOS and Linux, and in a browser. Hold each side of a cube up to the camera. Cubeulator solves the cube and shows you the turns. The [user guide](guide/index.md) describes each step, and [What's new](whats-new.md) says what each version changed.

Does the app upload anything?
:   No. Your device reads the camera picture and does not save it. There is no account, no telemetry, no crash upload and no update check. See [Privacy](privacy.md).

Can it teach me to solve the cube?
:   Yes. Press *Learn to solve it* on the start screen. Short lessons teach you to solve the 3×3 and the 2×2 yourself, one step at a time. The lessons are in English for now. See [Learn to solve it](guide/learn.md).

Which cubes does it read?
:   A standard 3×3 with black plastic between the stickers, in even light. Cubeulator does not yet read a cube with white or light plastic, or with flush tiles and no visible gap. You can scan a 2×2 up to a 5×5 too. The design of the scan is for a 3×3. On the other sizes, check the colours screen after the scan, or type in a scramble or the colours. See [Another size of cube](guide/other-sizes.md).

What do I need?
:   You need a cube, a camera and steady, even light on the side that you hold. The webcam of a laptop is enough. The app runs on Windows 10 or later (64-bit), or on a Mac with Apple silicon on macOS 14.4 or later. It also runs on Debian 13 or later, Ubuntu 24.04 or later or Fedora, and in a current browser with nothing to install. See [the user guide](guide/index.md#what-you-need).

Can I use it on a phone?
:   Yes, in the browser of the phone. [Open it](guide/web.md) and use the rear camera. There is an app for iPhone and iPad on TestFlight for invited testers. Version 1.0 will be a free app in the App Store. See [the iPhone and iPad build](guide/iphone.md). There is no Android app yet.

Can I type the colours in by hand?
:   Yes. If the camera misreads a sticker, press *Check the colours* after the scan. Then paint over the sticker, or type a whole side as letters. If you have no scan of the cube, choose *Another size of cube*, then *Enter colours by hand*. See [When the camera misreads a colour](guide/troubleshooting.md#when-the-camera-misreads-a-colour).

What if Windows says "Windows protected your PC" or macOS will not open the app?
:   The installers do not yet have a certificate from Microsoft or Apple. On Windows, choose *More info*, then *Run anyway*. On macOS, right-click the app and choose *Open*. Or use *Open Anyway* in System Settings, Privacy & Security. You can check that a file came from this project with the attestation and the GPG signature. See [Verifying a download](guide/verify.md).

It does not read my cube.
:   The app reads one side at a time, square to the camera, in even light. Three cases are the hardest. The first is strong backlight, for example a window behind the cube. The second is a cube with white or light plastic and flush tiles. The third is a side that you show at an angle. See [Scanning a cube](guide/scan.md) and [Troubleshooting](guide/troubleshooting.md#it-will-not-read-a-side).

How many turns does a solution have?
:   The number depends on the method. *Beginner* solves layer by layer, in steps that you can learn, in about 100 turns. *Intermediate* uses CFOP, the method of fast solvers, in about 50 turns. *Advanced* uses the fewest turns, about 20, with no stages to learn. You can change the method at any time, and the solution continues from the state of the cube. See [Following the solution](guide/solve.md#three-ways-to-solve-it).

Is there an update check?
:   No. Cubeulator never contacts a server. To update, download the newer package and install it over the old one. The app keeps your settings.

Which languages does it use?
:   It uses 9 languages: English, Deutsch, Français, Español, Japanese, Simplified Chinese, Hebrew, Arabic and Yiddish. Every screen has all 9 languages, except the screens of Learn. Learn is in English for now.

    English came first. The translation of the other 8 languages used machine help, so some wording can be strange to a native speaker. If you find strange wording, [tell us](support.md). See [Settings](guide/settings.md#language).

How do I report a problem?
:   Open an [issue on GitHub](https://github.com/iainchesworthlabs/cubeulator/issues). [Support](support.md) says what to put in it.

<span id="why-gpl"></span>Why does an app for the App Store use the GPL?
:   The source is GPL-3.0-or-later. The binaries are GPL-3.0-only, because they include Qt Quick 3D, which Qt offers only under GPL-3.0-only or a commercial licence. [LICENSE-NOTE.md](https://github.com/iainchesworthlabs/cubeulator/blob/main/LICENSE-NOTE.md) describes the questions that this causes with the terms of Apple. The author examined these questions and decided to put version 1.0 for iPhone and iPad in the App Store. The app will be free, and the full source stays public. The Mac App Store is not part of this decision.
