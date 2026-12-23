---
template: marketing.html
layout: prose
title: Accessibility
title_tag: "Accessibility: what Cubeulator supports today, and what it does not"
description: "What Cubeulator supports for the keyboard, screen readers, motion, colour, text size and language, what it does not support yet, and how to tell us about a barrier."
---
# Accessibility

You can use Cubeulator from the keyboard alone. The app tells a screen reader what is on each screen. The app moves less
when you ask it to. This page says what works, what does not work yet, and how to tell us about a barrier.

The design of the app is for a person who can see the cube and hold it. The camera scan still needs sight. The target is
WCAG 2.2 level AA. The app does not meet the target yet. Nothing here claims that it does.

The app has built-in names, roles and announcements for a screen reader. Automatic checks test them on every change.
We do not know how the app sounds to a person who uses NVDA, Narrator, VoiceOver or another screen reader. If you use a
screen reader, [tell us](#tell-me-about-a-barrier) what you find.

## What is there

- **Keyboard.** You can reach every button, choice and switch with <kbd>Tab</kbd>. You can also reach the rows of
  History, About and Licences. <kbd>Shift</kbd>+<kbd>Tab</kbd> goes back. <kbd>Enter</kbd> or <kbd>Space</kbd> presses
  the control that you are on. A ring of two bands shows where you are. The whole journey works with the keyboard alone.
  You can start a scan, step through the solve, finish, review the solution and scan again.
- **Keyboard: Esc.** <kbd>Esc</kbd> goes back on Settings, history, the solution, About, Licences, *Another size of cube*
  and the colours screen. On the camera permission screen, <kbd>Esc</kbd> is **Not now**. On the scan screen,
  <kbd>Esc</kbd> is **Cancel**. In a question that asks before the app deletes, <kbd>Esc</kbd> chooses the safe answer.
- **Keyboard: the solve screen.** A click or a tap does not move keyboard focus. The keys of the solve screen work after
  you click any button. Use <kbd>→</kbd>, <kbd>Space</kbd> or <kbd>Enter</kbd> for the next move.
  Use <kbd>←</kbd> for the move before.
- **Keyboard: the colours screen.** The stickers of a side are one stop for <kbd>Tab</kbd>. The arrow keys move over the
  stickers. <kbd>Space</kbd> paints. <kbd>Backspace</kbd> clears. <kbd>1</kbd> to <kbd>6</kbd> choose the colour.
  <kbd>Page&nbsp;Up</kbd> and <kbd>Page&nbsp;Down</kbd> change the side. The [full list](guide/settings.md#keyboard) is in
  the guide.
- **Names, roles and headings for a screen reader.** Each screen has a name and a heading. Each button says that it is a
  button. The name of a button is the text on the screen, so a screen reader reads a translation in its own language.
- **States for a screen reader.** A choice says if it is the one that is on. A choice can be a theme, a size of cube, a
  method or a side. A switch says if it is on. A button that you cannot press now says so.
- **The cube, the camera and icons.** The description of the cube on the solve screen is the move to make. The camera
  picture, the six side chips and the colour palette have names. A screen reader does not read out icons.
- **Announcements on the scan and solve screens.** On the scan screen, a screen reader speaks the headline and the
  guidance when they change. The announcement of a camera that will not start interrupts the speech. On the solve screen,
  a screen reader speaks each move with its place in the solve. It also speaks the stage when the stage changes.
- **Announcements on other screens.** The solution says where you are when you step through it. A mistake in a typed
  scramble interrupts the speech. The history screen says when you delete a solve. How a reader speaks these announcements
  depends on the reader and your system.
- **Less motion.** The app follows the request of your device for less motion. Settings has a **Motion** row that always
  works. The row has three choices: the same as the device (the default), reduced or full.
- **What reduced motion changes.** The cube on the start screen does not turn automatically. The layer to turn on the
  solve screen is still and leans. It does not swing. A turn takes place at once. The cube does not swing to show its
  back. The finished screen does not move up and down. The app removes or shortens the pulses and fades.
- **Light and dark.** In *Settings*, use *Appearance*. The choices are the same as the device, light or dark.
- **Text size on iPhone and iPad.** The text of the app follows the text size of your device. It grows to about a third
  larger than usual. The larger accessibility sizes give the same result.
- **Increase Contrast.** When your device asks for more contrast, the app draws grey text and lines darker.
- **Colours without colour vision, on iPhone and iPad.** Turn on *Differentiate Without Colour* in the accessibility
  settings of your device. Each colour then has a shape on the colours screen and next to a move. Yellow has a ring,
  orange a slash, red a plus, green a dot and blue a bar. White has no shape. The marks that the camera puts on your cube,
  in the scan and in *Learn*, are rings until the side counts. Then they are full dots.
- **VoiceOver gestures.** Scrub with two fingers to go back. Double-tap with two fingers for the next move.
- **Smart Invert.** The app keeps its own colours, so the cube on screen agrees with your cube.
- **Touch targets.** A button accepts a tap in an area of at least 44 points. Some buttons look smaller than that area.
- **Moves in words.** The app shows every move in notation. The app also says every move in words, with the colour of the
  centre of the side. Examples are *Top · quarter turn* and *Right · layer 2 · quarter turn*. Each stage says what it
  does.
- **Messages in words.** On the solve screen, the state of the camera is a coloured frame and also a sentence. The states
  are matched, ambiguous and not the side expected. The guidance of the scan is a sentence.
- **Nine languages.** The app mirrors the layout for Hebrew, Arabic and Yiddish. See [Settings](guide/settings.md#language).
- **A typed way in.** You can correct a side that the camera misread. Type its colours as letters (`WWW/WRW/WWW`). Or use
  the keyboard on the colours screen. You can also paste in a scramble as text.
- **Checked colours.** We check the colours of the app against WCAG 2.2 AA contrast. Some lines do not reach this
  contrast yet. See below.

## What is not there

- **A scan without sight.** The camera scan needs you to see the cube. It also needs you to hold the cube so that the
  camera can see it. Nothing says which way to tilt the cube. You can type in a cube instead. Use *Another
  size of cube*, or type the colours by hand. However, a person who cannot see the colours of their cube cannot read them for
  the app.
- **Shapes on every cube.** The 3D cube, the camera scan and the history show colours with no shape. The app gives the
  moves in words, so you do not have to tell colours apart to follow them. To scan a cube, you must see its colours. No
  test of the app with colour-vision differences exists.
- **Very large text.** The text does not grow to twice its usual size. Windows, macOS, Linux, Android and the web
  version do not follow the text-size setting of the system. The app has no setting of its own for text size.
- **Esc on every screen.** <kbd>Esc</kbd> does nothing on the start screen, the solve screen or the solved screen. The
  app does not have these keys: <kbd>R</kbd>, <kbd>M</kbd> and <kbd>H</kbd> on the scan screen,
  <kbd>Alt</kbd>+<kbd>←</kbd> and the back button of the mouse.
- **Spoken durations and directions.** A screen reader reads a time as the app writes it (*12:40*). The app says a
  quarter turn as clockwise or anticlockwise, as you look at that side. It does not say left or right.
- **Contrast everywhere.** Text and buttons use colours that give 4.5:1 contrast. Some thin lines around controls have
  less than 3:1 contrast unless your device asks for more contrast.
- **Voice Control and Switch Control.** No one tried them.

## Still to do

No one used Cubeulator with a screen reader, a switch device, voice control or a magnifier. The app has no outside
accessibility audit. So none of the statements above is a conformance claim. The iPhone and web builds have the
same names and roles. No one tried them with a screen reader either. The checks on every change cover the information
that the app gives to such tools, and the keyboard.

## Tell me about a barrier

If something stops you from using Cubeulator, [open an issue](https://github.com/iainchesworthlabs/cubeulator/issues/new/choose).
Say what you tried to do, what stopped you and what you use. The design notes for this work are in
[docs/design/accessibility.md](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/design/accessibility.md) on
GitHub.
