---
template: marketing.html
layout: prose
title: What's new
title_tag: "What's new in Cubeulator"
description: "What each Cubeulator version changed. The latest is 1.0.0-rc.3, a release candidate for 1.0."
---
# What's new

The latest version is **1.0.0-rc.3** of 17 December 2026. It is a release candidate for 1.0. Download it from the
[Releases page](https://github.com/iainchesworthlabs/cubeulator/releases). The
[changelog](https://github.com/iainchesworthlabs/cubeulator/blob/main/CHANGELOG.md) is the full record, with every change.

## 1.0.0-rc.3 (17 December 2026)

This is the third release candidate for 1.0. It mends Learn, and the cube on the start screen.

- **Learn follows the settings of your iPhone or iPad.** Its words grow with the text size you set. Red words are darker. Every button is at least 44 points across. VoiceOver does not reach the path under an open menu. With *Differentiate Without Colour* on, the drawings of the cube show a shape on each colour.
- **Learn reads properly in Hebrew, Arabic and Yiddish.** The words beside a drawing no longer draw over each other.
- **The cube on the start screen and in Settings is seen from above.** It showed the dark underside before.

## 1.0.0-rc.2 (11 December 2026)

This is the second release candidate for 1.0. It adds Learn.

- **Learn to solve the cube yourself.** The new **Learn** button on the start screen teaches the 3x3 and the 2x2, one
  step at a time. Each lesson shows you the goal, and the camera checks your cube. If you cannot find the next turn, the
  app gives you help a little at a time. The app can read the lessons aloud. On an iPad or a computer, each person can
  have a picture card. Learn is in English for now.
- **Cubeulator runs on the iPad,** upright or sideways.
- **The words follow the text size of your iPhone or iPad.** The screens of Learn do not do this yet.
- **VoiceOver works as it does in other iPhone apps.** A two-finger scrub goes back. A two-finger double tap makes the
  next turn of a solve.
- **You can leave a solve before the end.** Press the cross at the top of the solve screen. If you made a turn and
  history is on, **History** continues the solve later.
- **The scan reads a partly solved cube better.** It tells apart two sides that look almost the same. A change of light
  no longer makes it count one side two times.
- **More 2x2 scans finish after the six sides.**
- **Text and buttons are easier to read.** This includes the buttons over the camera picture and the buttons that are
  switched off.
- **In a browser, the Back button goes back one screen.**
- **The app icon has a blue side and a green side.**

## 1.0.0-rc.1 (25 November 2026)

This is the release candidate for 1.0. If nobody finds a fault to fix, 1.0 will have these same changes.

- **The whole app works from the keyboard.** <kbd>Tab</kbd> moves between the buttons, choices and switches. <kbd>Enter</kbd> or <kbd>Space</kbd> presses the control that you are on, and a ring shows where you are. <kbd>Esc</kbd> goes back on Settings and cancels a scan. On the camera permission screen, <kbd>Esc</kbd> chooses *Not now*.
- **Screen readers get a name and a heading for every screen and control.** Screen readers also say when the guidance of the scan changes. They say the same for a turn of the solve and for a mistake in a typed scramble.
- **The app moves less when you ask it to.** Settings has a **Motion** row with three choices: the same as this device, reduced or full. By default the app follows the request of the device.
- **Every word of the scan and solve screens is in the language you chose,** in all nine languages. The stages of the solve screen have the names *Yellow top* and *Top layer in order*. The solution screen has the same names.
- **You can open About and Licences on the iPhone.** The About screen no longer says that Cubeulator is for the 3x3 only.
- **If you cancel a scan as the camera opens, the app now releases the camera.** The scan size row marks only Auto while the app finds the size.
- **If you allow the camera on the iPhone, the app takes you to the scan.** Before, the app continued to say that the camera was off after you allowed it.
- **Borderlands Cel-Shading no longer draws a pale square behind the cube.** The app draws the cube on the page again. The halftone dots and the dark edges stay.
- **Every download has a signature that you can check.** Every file has a GPG signature. Each release has build attestations and bills of materials. The project publishes the signing key with the source. The guide page [Verifying a download](guide/verify.md) says how.

## 0.2.0-beta.2 (31 October 2026)

- **The colours screen finds a side that you held the wrong way up and turns the side back for you.** The screen also
  offers the fewest turns that make a cube.
- **The scan screen marks a corner** when it sees two or three sides at the same time. It puts a coloured dot on each
  sticker.
- **The camera stays on a cube when you correct its colours.**
- **A noisy camera frame no longer stops the scan.**
- **The Linux package starts on Ubuntu 24.04 and Debian 13** again.
- **The iPhone app no longer closes when it opens.** The app goes to TestFlight for the invited testers of the author.
- **The About screen says version 3 of the GPL**, because the program includes a part that Qt offers only under version 3.

## 0.2.0-beta.1 (22 October 2026)

- **Another size of cube.** You can scan a cube from a 2×2 to a 5×5. You can also type it in, as a scramble or one colour
  at a time. Then you follow the solution turn by turn on a 3D cube that has the same size. The camera follows the turns
  of a bigger cube as it does for a 3×3.
- **Correct what the camera misread.** *Check the colours* opens the colours that the app read, side by side. You can
  open it from the scan screen or from the solve screen. You do not have to scan again.
- **About and Licences are real screens in all nine languages.** The app includes its own fonts.
- **Screens with the 3D cube open about a third faster.** The scan finds the sides of a bigger cube in more frames.
- **The browser version opens the back camera of a phone** and can switch cameras.
- **A first iPhone build**, for the registered devices of the author.

## 0.1.0-beta.1 (15 October 2026)

This is the first release. It runs on Windows, macOS and Linux, and in a browser. Hold each side of a scrambled cube up
to the camera. The app works out the cube, solves it and shows you the solution turn by turn on a 3D cube. To tell red
and orange apart under warm light, the app uses the rules of the cube. Only one way to name the colours makes a cube that
can exist.
