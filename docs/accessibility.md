---
template: marketing.html
layout: prose
title: Accessibility
title_tag: "Accessibility: the functions that Cubeulator has, and its limits"
description: "Cubeulator and the keyboard, screen readers, motion, colour, text size and language. This page also gives the limits, and how to tell us about a barrier."
---
# Accessibility

You can use Cubeulator with only the keyboard. The app gives a screen reader the contents of each screen. The app moves less
if you select this. This page gives the functions that are available, the limits, and how to tell us about a barrier.

The design of the app is for a person who can see the cube and hold it. To use the camera scan, you must see the cube. The
target is WCAG 2.2 level AA. The app does not agree with all of that target, and this page does not claim that it does.

The app has names, roles and announcements for a screen reader. Automatic tests examine them for each change.
We do not know if the app is easy to use with NVDA, Narrator, VoiceOver or a different screen reader. If you use a
screen reader, [tell us](#tell-me-about-a-barrier) about the results.

## Available functions { #what-is-there }

- **Keyboard.** You can go to each control with <kbd>Tab</kbd>. You can also go to the rows of
  History, About and Licences. <kbd>Shift</kbd>+<kbd>Tab</kbd> goes back. <kbd>Enter</kbd> or <kbd>Space</kbd> presses
  the control. A ring of 2 bands shows your position.

    You can use the full app with only the keyboard. You can start a scan, go through the solve, look at the solution
    again and start a new scan.

- **Keyboard: Esc.** <kbd>Esc</kbd> goes back on Settings, history, the solution, About, Licences, *Different size of cube*
  and the colours screen. On the camera permission screen, <kbd>Esc</kbd> is **Not at this time**. On the scan screen,
  <kbd>Esc</kbd> is **Cancel**. In a question before the app deletes, <kbd>Esc</kbd> selects the safe answer.
- **Keyboard: the solve screen.** A click or a tap does not move the keyboard focus. After you click a button, the keys of
  the solve screen continue to operate. Use <kbd>→</kbd>, <kbd>Space</kbd> or <kbd>Enter</kbd> for the next move.
  Use <kbd>←</kbd> for the previous move.
- **Keyboard: the colours screen.** <kbd>Tab</kbd> goes to the stickers of a side as one item. The arrow keys move between
  the stickers. <kbd>Space</kbd> paints. <kbd>Backspace</kbd> clears.

    <kbd>1</kbd> to <kbd>6</kbd> select the colour.
    <kbd>Page&nbsp;Up</kbd> and <kbd>Page&nbsp;Down</kbd> change the side. The [full list](guide/settings.md#keyboard) is in
    the guide.

- **Names, roles and headings for a screen reader.** Each screen has a name and a heading. Each button has the role of a
  button. The name of a button is the text on the screen. Thus, a screen reader reads the words in the correct language.
- **Conditions for a screen reader.** In a set of buttons, such as themes, sizes, methods or sides, the reader tells you
  which one is on. The reader also tells you if a switch is on, and if a button is not available.
- **The cube, the camera and icons.** The description of the cube on the solve screen is the move to make. The camera
  picture, the 6 side chips and the colour palette have names. A screen reader does not read icons.
- **Announcements on the scan and solve screens.** On the scan screen, a screen reader speaks the headline and the
  guidance when they change. If the camera does not start, the reader tells you immediately. On the solve screen, a screen
  reader speaks each move with its number. It also speaks the stage when the stage changes.
- **Announcements on other screens.** The solution screen gives your position when you go through it. If there is an error
  in a typed scramble, the reader tells you immediately. The history screen tells you when you delete a solve. The voice
  is different for each reader and system.
- **Less motion.** The app uses the motion setting of your device. Settings also has a **Motion** row. The row has 3
  settings: the same as the device (the default), decreased or full.
- **The effect of decreased motion.** The cube on the start screen does not turn automatically. The layer to turn on the
  solve screen shows at an angle and does not move. A turn occurs immediately.

    The cube does not turn to show its back. The solved screen does not move up and down. The app removes most of the
    other animations.

- **Light and dark.** In *Settings*, use *Appearance*. Select the same as the device, light or dark.
- **Text size on iPhone and iPad.** The text of the app changes with the text size of your device. The largest size is
  approximately one third larger than usual. The larger accessibility sizes give the same result.
- **Increase Contrast.** If this setting of your device is on, the app draws grey text and lines with more contrast.
- **Colours without colour vision, on iPhone and iPad.** Turn on *Differentiate Without Colour* in the accessibility
  settings of your device. Each colour then has a shape on the colours screen and adjacent to a move. Yellow has a ring,
  orange a slash, red a plus, green a dot and blue a bar. White has no shape. In the scan and in *Learn*, the camera
  marks on your cube are rings at first. When the app accepts the side, they become full dots.
- **VoiceOver gestures.** Move 2 fingers in the shape of a Z to go back. Double-tap with 2 fingers for the next move.
- **Smart Invert.** The app does not invert its colours. Thus, the cube on the screen agrees with your cube.
- **Touch targets.** The area of each button is a minimum of 44 points. Some buttons look smaller than that area.
- **Moves in words.** The app shows each move in notation. It also gives each move in words, with the colour of the
  centre of the side. Examples are *Top · quarter turn* and *Right · layer 2 · quarter turn*. Each stage gives its
  function.
- **Messages in words.** On the solve screen, a coloured frame and also a sentence show the result of the camera. The
  guidance of the scan is a sentence.
- **Nine languages.** The app mirrors the layout for Hebrew, Arabic and Yiddish. See [Settings](guide/settings.md#language).
- **Text entry.** You can correct a side that the camera read incorrectly. Type its colours as letters (`WWW/WRW/WWW`), or
  use the keyboard on the colours screen. You can also paste a scramble as text.
- **Colour contrast.** We measure the colours of the app for WCAG 2.2 AA contrast. Some lines do not have sufficient
  contrast. See below.

## Limits { #what-is-not-there }

- **A scan without vision.** To use the camera scan, you must see the cube and hold it in view of the camera. The app does
  not tell you in which direction to tilt the cube. As an alternative, you can type a cube. Use *Different
  size of cube*, or type the colours by hand. But if you cannot see the colours of your cube, you cannot read them for
  the app.
- **Shapes on each cube.** The 3D cube, the camera scan and the history show colours with no shape. The app gives the
  moves in words. Thus, it is not necessary to identify the colours when you do the moves. To scan a cube, you must see its
  colours. We did no tests of the app with persons who have a colour-vision difference.
- **Very large text.** The text cannot be two times its usual size. Windows, macOS, Linux, Android and the web
  version do not use the text-size setting of the system. The app has no text-size setting.
- **Esc on each screen.** <kbd>Esc</kbd> has no function on the start screen, the solve screen or the solved screen. The
  app does not have these keys: <kbd>R</kbd>, <kbd>M</kbd> and <kbd>H</kbd> on the scan screen,
  <kbd>Alt</kbd>+<kbd>←</kbd> and the back button of the mouse.
- **Times and directions in speech.** A screen reader reads a time as the app writes it (*12:40*). The app gives a
  quarter turn as clockwise or anticlockwise, as you look at that side. It does not use left or right.
- **Contrast of all items.** Text and buttons have a contrast of 4.5:1. Some thin lines around controls have a
  contrast of less than 3:1, but *Increase Contrast* corrects this.
- **Voice Control and Switch Control.** We did no tests with them.

## Work to do { #still-to-do }

We did no tests of Cubeulator with a screen reader, a switch device, voice control or a magnifier. There was no external
accessibility audit. Thus, this page does not claim that the app agrees with a standard. The iPhone and web builds have the
same names and roles. We did no tests of them with a screen reader. The automatic tests for each change examine the
keyboard, and the data that the app gives to a screen reader.

## Tell us about a barrier { #tell-me-about-a-barrier }

If there is a barrier that prevents your use of Cubeulator,
[open an issue](https://github.com/iainchesworthlabs/cubeulator/issues/new/choose).
Tell us your goal, the problem and the tools that you use. The design notes for this work are in
[docs/design/accessibility.md](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/design/accessibility.md) on
GitHub.
