# Settings and shortcuts

Open **Settings** from the start screen. You can also press <kbd>Ctrl</kbd>+<kbd>,</kbd>
(<kbd>⌘</kbd>+<kbd>,</kbd> on a Mac) on all screens. **Back** goes back to the
previous screen. A solution keeps its position. A scan starts again from the
first side, because Cubeulator closes the camera when Settings opens.

<figure markdown="span">
  ![The Settings screen with a 3D cube adjacent to the list. The list has Camera, Solving, Appearance, Language, History, Cube style and Cube motion. The Motion row is in Appearance. Clear history and the three speeds of Cube motion are grey.](img/settings-wide-light.webp#only-light){ loading=lazy }
  ![The Settings screen with a 3D cube adjacent to the list. The list has Camera, Solving, Appearance, Language, History, Cube style and Cube motion. The Motion row is in Appearance. Clear history and the three speeds of Cube motion are grey.](img/settings-wide-dark.webp#only-dark){ loading=lazy }
  <figcaption>The top of Settings in a desktop window. The list continues below
  with Rendering, About and the Developer rows. You can scroll the list.</figcaption>
</figure>

## The settings { #what-is-there }

| Section | Function | Does the app keep it? |
| --- | --- | --- |
| **Camera** | Shows a list of the cameras that Cubeulator found. Cubeulator uses the camera that you select. **Look again** looks for cameras again. Press it after you connect a camera. | No |
| **Solving** | Sets the method: *Beginner*, *Intermediate* or *Advanced*. The solve screen has the same buttons. See [The solve screen](solve.md#three-ways-to-solve-it). | Yes |
| **Appearance** | Select *Same as this device*, *Light* or *Dark*. The change occurs immediately. | Yes |
| **Language** | Select *Same as this device* or one of 9 languages. The change occurs immediately. See below. | Yes |
| **History** | *Keep a history of solves* is on by default. **Clear history** is the other control. See [History](history.md). | Yes |
| **Cube style** | Sets the shading of the 3D cube. The default is *Physically-Based Realism*. The other styles are *Instructional Glow* and *Comic Cel-Shading*. The style is for the cube on the start, solve and solution screens, for all sizes of cube. | No |
| **Cube motion** | Sets if the cube on the start and settings screens turns automatically when you do not touch it. Also sets the speed of the turn. | No |
| **Motion** | The default is *Same as this device*. *Decreased* stops the automatic turns of the cube and removes most of the animations. Each turn occurs immediately. The layer to turn does not move. The solved screen does not move up and down. *Full* shows all the animations. *Same as this device* uses the motion setting of the device, if the app can read it. The change occurs immediately. See [Accessibility](../accessibility.md). | Yes |
| **Rendering** | Selects the graphics system that draws the window: Automatic, Direct3D 11 or 12, Vulkan or OpenGL. The list shows only the systems that your computer has. Use Automatic, but select a different system if the cube does not show. If the first system cannot start, Automatic uses a different one. See [how it selects](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/graphics-api.md). A change starts when you start Cubeulator again. | Yes |
| **Help** | Opens [Help](#help). | |
| **About Cubeulator** | Shows the name, the version, the author, the licence and the address of the source code. It also has a row for the [licences](#about-and-licences). On a Mac, it is in the Help menu. | |
| **Show frame rate** | Shows a small counter on the 3D cube. It is for persons who measure performance. | No |
| **Write diagnostics to a file**, **Also keep camera frames**, **Snapshot now** | These are for persons who find faults in a scan. They write the results of the scan to a file on your device. They are off each time the app starts. See [Privacy](../privacy.md#developer-recording-and-diagnostics). | No |

A wide window also has a **Test turn** button below the cube. The button turns
one of the layers. Use it to see the cube style.

## Help { #help }

Help has short answers to usual problems. It operates without the internet. It is in
version 1.1.0 and later. To open it, press **Help** on the start screen or in Settings.
You can also press <kbd>F1</kbd> (<kbd>⌘</kbd>+<kbd>?</kbd> on a Mac) on all screens.

Press a topic to read it. The topics tell you how to scan the cube, how to enter
colours by hand and how to hold the cube. They also tell you the words for the turns,
the cubes that you can use, the cube notation and the keyboard. The keyboard topic
does not show on a phone or a tablet.

The scan, colours and solve screens have a **?** button. The button opens the topic for
that screen. **Back** or <kbd>Esc</kbd> closes the topic. The scan, the colours and the
position in the solution stay the same.

## About and licences

**About Cubeulator** is at the end of the list in Settings. On a Mac, it is also
in the Help menu. It shows the name of the app, its version and its author. It
tells you that the app is free software with the GNU General Public License. It
gives the address of the source code. When you press the address, it opens in your
browser.

Below the version is the build line. It shows the type of computer that the build is
for, and the revision of the source code. This line and the 2 functions below are in
version 1.1.0 and later. **Copy** copies the version and the build line.

**Copy data for a fault report** copies text that helps us to find a fault. Paste the
text into your [report](../support.md). It contains this information:

- the version and the build
- the system, the type of processor and the graphics system
- whether the app found a camera
- the language, the theme, the text size and the motion setting
- the size of the window

It contains no picture, no data about your cube and no name of a camera. The app does
not send it. Only you can paste it.

**Back** or <kbd>Esc</kbd> goes back to the previous screen. You cannot open About
during a scan or a solve. This prevents an accidental stop of the scan or solve.

<figure markdown="span">
  ![The About screen shows Cubeulator, Version 1.1.0 and the name of the author, with the build and a Copy button. Below are the GNU General Public License notice, a Licences row and the address of the source code.](img/about-wide-light.webp#only-light){ loading=lazy }
  ![The About screen shows Cubeulator, Version 1.1.0 and the name of the author, with the build and a Copy button. Below are the GNU General Public License notice, a Licences row and the address of the source code.](img/about-wide-dark.webp#only-dark){ loading=lazy }
  <figcaption>The About screen. Your screen shows your version. This picture shows 1.1.0.</figcaption>
</figure>

**Licences** shows a list of Cubeulator and all the third-party components in this
build. Each row has the name of the component and its licence. The components are
the libraries, the parts of Qt, and the typefaces Archivo and IBM Plex Mono. Press
a row to read its full copyright notice and licence. The same notices are in the
installed package, in `THIRD-PARTY-NOTICES.txt`.

These are legal texts, in the words of their authors. There is no translation of
them, and they go from left to right in all languages.

You can scroll them with the arrow keys and the page keys. You can also select and
copy them.
<kbd>Esc</kbd> goes back one step at a time: from the text to the list, and from
the list to About.

<figure markdown="span">
  ![The Licences screen shows a list of Cubeulator and its components with the licence of each, for example aglfn, Archivo and blake2.](img/licences-wide-light.webp#only-light){ loading=lazy }
  ![The Licences screen shows a list of Cubeulator and its components with the licence of each, for example aglfn, Archivo and blake2.](img/licences-wide-dark.webp#only-dark){ loading=lazy }
  <figcaption>The Licences screen shows all the components in your build. Press a row to read the notice.</figcaption>
</figure>

### Developer

This screen is for persons who measure the speed of the app. To see it, open **About
Cubeulator** and press the version number 5 times. You can also press it with
<kbd>Space</kbd>, <kbd>Enter</kbd> or a screen reader. Then a **Developer** row shows.
The row goes away when you close the app.

| Switch | Function | Does the app keep it? |
| --- | --- | --- |
| **Profile with Tracy** | Starts a profiler immediately, and then each time you open the app. The screen shows the address for the Tracy program. After you turn off the switch, the profiler stops when you close the app. | Yes |
| **Wait for Tracy** | When you open the app again, it starts the profiler and waits a maximum of 10 seconds for Tracy. Use this to measure the start of the app. | One time |

On a computer, only a program on the same computer can connect. On an iPhone or an
iPad, all computers on the same network can connect while the profiler is on. The
Android and browser versions have no profiler. See
[Privacy](../privacy.md#developer-recording-and-diagnostics).

## Language

Cubeulator has 9 languages. The list shows the name of each language in that
language. Thus, you can find your language when the screen is in a different one:

English, Deutsch, Français, Español, 日本語, 简体中文, עברית, العربية, ייִדיש

When you select a language, the words and the numbers change immediately. The
direction of the layout also changes. Hebrew, Arabic and Yiddish go from right to
left. For these languages, the screen is a mirror image. **Same as this device**
uses the language of the system.

About the languages:

- **English** is the source of all the other languages.
- **The other 8** are Deutsch, Français, Español, Japanese, Simplified
  Chinese, Hebrew, Arabic and Yiddish. Machine translation helped to make them.
  All the screens are in these languages, but the screens of Learn are only in
  English.

    Some words can be unusual to a person who speaks the language. This is most
    possible for the words for the colours, the sides and the directions. If you
    find an unusual word, [tell us](../support.md).

- **Some items stay the same in all languages.** These are the name
  *Cubeulator*, the notation letters (R U R') and key names such as Space. The
  names of graphics systems and cameras also stay the same. Your computer gives
  these names.

The app draws Japanese and Chinese with the fonts of your system. The browser
version includes its fonts. On Linux, install a CJK font such as Noto Sans CJK.

## Keyboard

| | Windows, Linux | macOS | Where |
| --- | --- | --- | --- |
| Settings | <kbd>Ctrl</kbd>+<kbd>,</kbd> | <kbd>⌘</kbd>+<kbd>,</kbd> | All screens other than Settings |
| Help | <kbd>F1</kbd> | <kbd>⌘</kbd>+<kbd>?</kbd> | All screens. On the scan, colours and solve screens it opens the topic for that screen |
| New scan | <kbd>Ctrl</kbd>+<kbd>N</kbd> | <kbd>⌘</kbd>+<kbd>N</kbd> | The start screen and the solved screen. It does not operate during a scan or a solve, to prevent an accidental stop |
| Full screen | <kbd>F11</kbd> | <kbd>Ctrl</kbd>+<kbd>⌘</kbd>+<kbd>F</kbd> | All screens |
| Quit | <kbd>Ctrl</kbd>+<kbd>Q</kbd> | <kbd>⌘</kbd>+<kbd>Q</kbd> | All screens |
| Close window, Minimise | | <kbd>⌘</kbd>+<kbd>W</kbd>, <kbd>⌘</kbd>+<kbd>M</kbd> | All screens |
| Next turn | <kbd>→</kbd>, <kbd>Space</kbd>, <kbd>Enter</kbd> | the same | The solve screen |
| Previous move | <kbd>←</kbd> | the same | The solve screen |
| Play or pause, first turn, solved cube | <kbd>Space</kbd>, <kbd>Home</kbd>, <kbd>End</kbd> | the same | The solution screen. See [The solve screen](solve.md#reviewing-the-solution) |
| Move between controls, and press one | <kbd>Tab</kbd> to go forward, <kbd>Shift</kbd>+<kbd>Tab</kbd> to go back, <kbd>Enter</kbd> or <kbd>Space</kbd> to press | the same | All screens. A ring shows your position |
| Back | <kbd>Esc</kbd> | the same | The Settings, Help, history, solution, About, Licences, *Different size of cube* and colours screens. Also a question before the app deletes: <kbd>Esc</kbd> gives the safe answer |
| Close the solve and keep your position | <kbd>Esc</kbd> | the same | The solve screen |
| Cancel the scan, or do not give access | <kbd>Esc</kbd> | the same | **Cancel** on the scan screen. **Not at this time** on the camera permission screen |
| Paint the stickers of a side | arrow keys, <kbd>Space</kbd>, <kbd>Backspace</kbd>, <kbd>1</kbd> to <kbd>6</kbd>, <kbd>Page&nbsp;Up</kbd> and <kbd>Page&nbsp;Down</kbd> | the same | The colours screen. Tab goes to the stickers as one item. The arrow keys move between them. Space paints and Backspace clears. Keys 1 to 6 select the colour. Page Up and Page Down change the side |
| Move between the rows of Help, About and Licences, and open one | <kbd>Tab</kbd>, <kbd>↑</kbd> and <kbd>↓</kbd> to move, <kbd>Enter</kbd> or <kbd>Space</kbd> to open | the same | Help, About and Licences |
| Diagnostics on or off, snapshot | <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>D</kbd>, <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>S</kbd> | <kbd>⌘</kbd> as an alternative to <kbd>Ctrl</kbd> | All screens. See [Privacy](../privacy.md#developer-recording-and-diagnostics) |

*Esc* goes back on Settings and on the screens in the table. It has no function on
the start and solved screens. On those screens, use the buttons. A click or a tap does not move the keyboard
focus. After a click on a button, the keys of the solve screen continue to
operate.

In Hebrew, Arabic and Yiddish the layout is a mirror image. On the solution
screen, the arrow keys agree with the buttons. <kbd>←</kbd> goes forward and
<kbd>→</kbd> goes back.

On a Mac, the same functions are in the menu bar. The menu bar has the menus File,
View, Window and Help.

## The window

The window opens at 960 by 680 pixels. The app keeps its size, its position and
its maximised condition. If you disconnect a monitor, a position can be off all
screens. Cubeulator does not use that position. The minimum size of the window is
360 by 560 pixels.

If the window is less than 720 pixels wide, the screens use the phone layout. This
layout has one column, with the same controls one above the other. A browser on a
phone also shows this layout.

## Location of the settings { #where-the-settings-are-kept }

Cubeulator keeps the settings in the usual location of the system for each user:

- On Windows, the registry key `HKEY_CURRENT_USER\Software\Cubeulator\Cubeulator`.
- On macOS, a preferences file.
- On Linux, `~/.config/Cubeulator/Cubeulator.conf`.
- In a browser, the local storage of the browser for the site.

The settings stay on your device. See [Privacy](../privacy.md). If you uninstall
the app, the settings stay.

## Next

[Privacy](../privacy.md), or [Troubleshooting](troubleshooting.md).
