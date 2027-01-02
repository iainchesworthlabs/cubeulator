---
template: marketing.html
layout: prose
title: What's new
title_tag: "What's new in Cubeulator"
description: "The changes in each Cubeulator version. The newest is 1.1.0. There is also a beta for 1.2, 1.2.0-beta.1."
---
# What's new

The newest version is **1.1.0** of 30 December 2026. Download it from the
[Releases page](https://github.com/iainchesworthlabs/cubeulator/releases/latest). The version in the App Store can be older.

There is also a beta for 1.2, **1.2.0-beta.1** of 1 January 2027. It is for developers. All the versions are in the
[list of releases](https://github.com/iainchesworthlabs/cubeulator/releases). The
[changelog](https://github.com/iainchesworthlabs/cubeulator/blob/main/CHANGELOG.md) is the full record of all the changes.

## 1.2.0-beta.1 (1 January 2027)

This is the first beta for 1.2. It is for developers. If you do not use the profiler, use 1.1.0.

- **The profiler is Tracy 0.15.1.** To connect to the app, use version 0.15.1 of the Tracy profiler. Version 0.14 cannot connect.

The profiler in this version is not tested on an iPhone, an iPad or a Mac.

## 1.1.0 (30 December 2026)

This version adds Help to the app.

- **Help is in the app.** Short topics tell you how to scan, hold and turn the cube, and what to do if the cube and the picture are different. Open Help from the start screen, from Settings, or with the **?** button on the scan, colours and solve screens. Your scan or solve does not change while Help is open. See [Help](guide/settings.md#help).
- **You can copy the data for a fault report.** In [About](guide/settings.md#about-and-licences), push **Copy data for a fault report**. The text has no picture, no cube colours and no camera name. The app does not send it.
- **About shows the build of the app,** with a **Copy** button.

Machine translation helped to make the 8 languages other than English, and some words can be unusual.

## 1.0.0 (25 December 2026)

This is version 1.0. The app is the same as in 1.0.0-rc.4. These are the primary changes after the last beta, 0.2.0-beta.4.

- **You can learn to solve the cube without the app.** [Learn](guide/learn.md) has lessons for the 3x3 and the 2x2. Learn is only in English.
- **You can stop a solve and continue it later.** The start screen shows an unfinished solve.
- **Cubeulator runs on the iPad,** in a vertical or horizontal position.
- **You can use the app with a keyboard, a screen reader, larger text and less motion.** See [Accessibility](accessibility.md).
- **The words of the app are simpler.**
- **The scan is better** when a part of the cube is solved, and when the light changes.

The app for iPhone and iPad is free in the [App Store](https://apps.apple.com/app/id6828325172). Machine
translation helped to make the 8 languages other than English, and some words can be unusual.

## 1.0.0-rc.4 (24 December 2026)

This is the fourth release candidate for 1.0. It adds an easy way back to an unfinished solve, and the words of the app are simpler.

- **Continue from the start screen.** If you stop during a solve, the start screen shows an **Unfinished solve** card. Push **Continue** to go back to the same turn. First, the app asks if your cube agrees with the picture.
- **Learn explains its words.** Push **Cube words** to see each move and each part of the cube. If a step gives the name of a move, push **Show this move** to see the move.
- **The screen stays on** while you scan, solve or do a lesson.
- **The words of the app are simpler.** Some buttons have new names. For example, **Carry on** is now **Continue**.
- **You can read the camera marks in Learn without colour.** With *Differentiate Without Colour* on, the marks are rings, and then full dots.
- **The third cube style has a new name,** Comic Cel-Shading. It looks the same.
- **About tells you that there is no warranty.**
- **There is a profiler for developers.** It is off until you set it to on. The [Settings page](guide/settings.md) tells you how it uses the network.

These changes are not tested on an iPhone or an iPad.

## 1.0.0-rc.3 (17 December 2026)

This is the third release candidate for 1.0. It corrects faults in Learn, and in the cube on the start screen.

- **Learn uses the settings of your iPhone or iPad.** The size of its words changes with your text size. Red words have more contrast. Each button is a minimum of 44 points wide. VoiceOver does not go to the path below an open menu. With *Differentiate Without Colour* on, the drawings of the cube show a shape on each colour.
- **Learn shows Hebrew, Arabic and Yiddish correctly.** The words adjacent to a drawing do not touch each other.
- **You see the cube on the start screen and in Settings from above.** Before, you saw its dark bottom.

## 1.0.0-rc.2 (11 December 2026)

This is the second release candidate for 1.0. It adds Learn.

- **Learn to solve the cube without the app.** The new **Learn** button on the start screen has lessons for the 3x3 and the
  2x2. Each lesson shows you the goal, and the camera examines your cube. If you cannot find the next
  turn, the app gives you help in small steps. The app can read the lessons to you. On an iPad or a computer, each person can
  have a picture card. Learn is only in English.
- **Cubeulator runs on the iPad,** in a vertical or horizontal position.
- **The words change with the text size of your iPhone or iPad.** In this version, the screens of Learn do not do this.
- **VoiceOver has the usual iPhone gestures.** Move 2 fingers in the shape of a Z to go back. Double-tap with 2 fingers to
  make the next turn of a solve.
- **You can stop a solve before the end.** Press the cross at the top of the solve screen. If you made a turn and
  history is on, you can continue the solve from **History**.
- **The scan is better for a cube that is almost solved.** It can identify two sides that look almost the same. If the light
  changes, it does not count one side two times.
- **More 2x2 scans are complete after the 6 sides.**
- **Text and buttons are easier to read.** This includes the buttons on the camera picture and the buttons that are
  not available.
- **In a browser, the Back button goes back one screen.**
- **The app icon has a blue side and a green side.**

## 1.0.0-rc.1 (25 November 2026)

This is the first release candidate for 1.0.

- **You can use the full app with the keyboard.** <kbd>Tab</kbd> moves between the controls. <kbd>Enter</kbd> or <kbd>Space</kbd> presses the control, and a ring shows your position. <kbd>Esc</kbd> goes back on Settings and cancels a scan. On the camera permission screen, <kbd>Esc</kbd> does not give access.
- **Screen readers get a name and a heading for each screen and control.** Screen readers also tell you when the guidance of the scan changes. They do the same for a turn of the solve and for an error in a typed scramble.
- **The app moves less if you select this.** Settings has a **Motion** row with three settings: the same as this device, decreased or full. By default the app uses the setting of the device.
- **All the words of the scan and solve screens are in your language,** in all nine languages. The solve screen and the solution screen use the same names for the stages.
- **You can open About and Licences on the iPhone.** The About screen does not tell you that Cubeulator is only for the 3x3.
- **If you cancel a scan while the camera opens, the app releases the camera.** The scan size row marks only the automatic setting while the app finds the size.
- **If you give camera access on the iPhone, the app goes to the scan.** Before, the app continued to show that the camera was off.
- **Borderlands Cel-Shading does not draw a light square behind the cube.** The app draws the cube on the page again. The halftone dots and the dark edges stay.
- **Each download has a signature.** Each file has a GPG signature. Each release has build attestations and bills of materials. The project publishes the signing key with the source. See [Verify a download](guide/verify.md).

## 0.2.0-beta.2 (31 October 2026)

- **The colours screen finds a side that you held in the incorrect direction, and turns the side back for you.** The screen
  also shows the smallest number of turns that make a cube.
- **The scan screen marks a corner** when it sees two or three sides at the same time. It puts a coloured dot on each
  sticker.
- **The camera stays on a cube when you correct its colours.**
- **A camera frame that is not clear does not stop the scan.**
- **The Linux package starts on Ubuntu 24.04 and Debian 13** again.
- **The iPhone app does not close when it opens.** The app goes to TestFlight for the invited testers of the author.
- **The About screen shows version 3 of the GPL**, because the program includes a part of Qt that is only available with version 3.

## 0.2.0-beta.1 (22 October 2026)

- **Different size of cube.** You can scan a cube from a 2×2 to a 5×5. You can also type it, as a scramble or one colour
  at a time. Then you do the solution one turn at a time on a 3D cube of the same size. The camera sees the turns
  of a larger cube as it does for a 3×3.
- **Correct the errors of the camera.** *Examine the colours* opens the colours that the app read, one adjacent to the other.
  You can open it from the scan screen or from the solve screen. It is not necessary to scan again.
- **About and Licences are screens in all nine languages.** The app includes its fonts.
- **Screens with the 3D cube open approximately one third faster.** The scan finds the sides of a larger cube in more frames.
- **The browser version opens the back camera of a phone** and can change cameras.
- **A first iPhone build**, for the devices that the author registered.

## 0.1.0-beta.1 (15 October 2026)

This is the first release. It runs on Windows, macOS and Linux, and in a browser. Hold each side of a scrambled cube in
front of the camera. The app reads the cube, solves it and shows you the solution one turn at a time on a 3D cube. To
identify red and orange in warm light, the app uses the rules of the cube. Only one set of names for the colours makes a
correct cube.
