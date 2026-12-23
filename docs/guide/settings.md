# Settings and shortcuts

Open **Settings** from the start screen. Or press <kbd>Ctrl</kbd>+<kbd>,</kbd>
(<kbd>⌘</kbd>+<kbd>,</kbd> on a Mac) on any screen. **Back** returns you to the
screen you came from. A solution stays where you left it. A scan that was in
progress starts again from the first side, because Cubeulator closes the camera
when Settings opens.

<figure markdown="span">
  ![The Settings screen with a 3D cube beside the list. The list has Camera, Solving, Appearance, Language, History, Cube style and Cube motion. The Motion row is in Appearance. Clear history and the three speeds of Cube motion are greyed out.](img/settings-wide-light.webp#only-light){ loading=lazy }
  ![The Settings screen with a 3D cube beside the list. The list has Camera, Solving, Appearance, Language, History, Cube style and Cube motion. The Motion row is in Appearance. Clear history and the three speeds of Cube motion are greyed out.](img/settings-wide-dark.webp#only-dark){ loading=lazy }
  <figcaption>The top of Settings in a desktop window. The list continues below
  with Rendering, About and the rows for developers. You can scroll the list.</figcaption>
</figure>

## What is there

| Section | What it does | Kept for next time? |
| --- | --- | --- |
| **Camera** | Lists the cameras that Cubeulator found. Cubeulator uses the camera that you pick. **Look again** searches again. Press it after you plug in a camera. | No |
| **Solving** | Sets the method: *Beginner*, *Intermediate* or *Advanced*. The solve screen has the same buttons. See [Following the solution](solve.md#three-ways-to-solve-it). | Yes |
| **Appearance** | Choose *Same as this device*, *Light* or *Dark*. The choice applies immediately. | Yes |
| **Language** | Choose *Same as this device* or one of 9 languages. The choice applies immediately. See below. | Yes |
| **History** | *Keep a history of solves* is on by default. **Clear history** is the other control. [Past solves](history.md) describes both. | Yes |
| **Cube style** | Sets the shading of the 3D cube. The default is *Physically-Based Realism*. The other styles are *Instructional Glow* and *Borderlands Cel-Shading*. The style applies to the cube on the start, solve and review screens, at every size of cube. | No |
| **Cube motion** | Sets if the cube on the start and settings screens turns automatically when nobody touches it. Also sets how fast it turns. | No |
| **Motion** | Choose *Same as this device* (the default), *Reduced* or *Full*. *Reduced* stops the automatic turns of the cube and reduces the animations. Turns are instant. The layer to turn does not swing. The finished screen does not move up and down. The fades are short. *Same as this device* follows the request of the device for less motion, if the app can read the request. This row always works. The choice applies immediately. See [Accessibility](../accessibility.md). | Yes |
| **Rendering** | Chooses the graphics system that draws the window. The choices are Automatic, Direct3D 11 or 12, Vulkan and OpenGL. Your system decides which of them you see. Use Automatic unless the cube does not draw. If the first choice cannot start on your computer, Automatic uses another system. See [how it chooses](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/graphics-api.md). A change applies the next time Cubeulator starts. | Yes |
| **About Cubeulator** | Shows the name, the version, the maker, the licence and the address of the source code. It also has a row for the [licences](#about-and-licences). On a Mac, it is in the Help menu. | |
| **Show frame rate** | Shows a small counter over the 3D cube. It is for people who measure performance. | No |
| **Write diagnostics to a file**, **Also keep camera frames**, **Snapshot now** | These are for people who find faults in a scan. They write what the scan reads and decides to a file on your device. They are off each time the app starts. See [Privacy](../privacy.md#developer-recording-and-diagnostics). | No |

A wide window also has a **Test turn** button under the cube. The button turns
a random layer. Use it to see the cube style.

## About and licences

**About Cubeulator** is at the end of the list in Settings. On a Mac, it is also
in the Help menu. It shows the name of the app and its version, and who made it.
It says that the app is free software under the GNU General Public License. It
gives the address of the source code. The address opens in your browser when you
press it.

**Back** or <kbd>Esc</kbd> returns to where you opened About. Cubeulator does not
show About during a scan or a solve, because you lose your place if you leave.

<figure markdown="span">
  ![The About screen shows Cubeulator, Version 1.0.0-rc.1, the name of the maker, the GNU General Public License notice, a Licences row and the address of the source code.](img/about-wide-light.webp#only-light){ loading=lazy }
  ![The About screen shows Cubeulator, Version 1.0.0-rc.1, the name of the maker, the GNU General Public License notice, a Licences row and the address of the source code.](img/about-wide-dark.webp#only-dark){ loading=lazy }
  <figcaption>The About screen. Your screen shows your version. This picture shows 1.0.0-rc.1.</figcaption>
</figure>

**Licences** lists Cubeulator and every third-party component in this build.
Each row has the name of the component and the licence that the component uses.
The components are the libraries, the parts of Qt, and the typefaces Archivo and
IBM Plex Mono. Press a row to read its copyright notice and licence in full.
The same notices are in the installed package, in `THIRD-PARTY-NOTICES.txt`.

### Developer

This screen is for people who measure how fast the app runs. To see it, open
**About Cubeulator** and press the version number 5 times. You can also press it
with <kbd>Space</kbd>, <kbd>Enter</kbd> or a screen reader. A **Developer** row
then appears. It goes away when you close the app.

| Switch | What it does | Kept for next time? |
| --- | --- | --- |
| **Profile with Tracy** | Starts a profiler immediately, and each time you open the app. The screen shows the address that the Tracy program must connect to. After you turn the switch off, the profiler stops when you close the app. | Yes |
| **Wait for Tracy** | The next time you open the app, it starts the profiler and waits up to 10 seconds for Tracy. Use it to record how the app starts. | One time |

On a computer, only a program on the same computer can connect. On an iPhone or
an iPad, any computer on the same network can connect while the profiler is on.
The Android and browser versions have no profiler. See
[Privacy](../privacy.md#developer-recording-and-diagnostics).

These texts are legal texts. They are in the words of their authors. They are not
translated, and they run left to right in every language. You can scroll them
with the arrow keys and the page keys. You can also select and copy them.
<kbd>Esc</kbd> goes back one step at a time: from the text to the list, and from
the list to About.

<figure markdown="span">
  ![The Licences screen lists Cubeulator and its components with the licence of each, for example aglfn, Archivo and blake2.](img/licences-wide-light.webp#only-light){ loading=lazy }
  ![The Licences screen lists Cubeulator and its components with the licence of each, for example aglfn, Archivo and blake2.](img/licences-wide-dark.webp#only-dark){ loading=lazy }
  <figcaption>The Licences screen lists every component in your build with its licence. Press a row to read the notice.</figcaption>
</figure>

## Language

Cubeulator has 9 languages. Each language shows its name in that language, so
you can find yours when the screen is in a different language:

English, Deutsch, Français, Español, 日本語, 简体中文, עברית, العربية, ייִדיש

When you choose a language, the words, the numbers and the plurals change
immediately. The direction of the layout changes too. Hebrew, Arabic and Yiddish
read from right to left, so the screen mirrors. **Same as this device** follows
the language of the system.

About the languages:

- **English** came first and is the source of every other language.
- **The other 8** are Deutsch, Français, Español, Japanese, Simplified
  Chinese, Hebrew, Arabic and Yiddish. Machine translation helped to make them.
  Every screen is in these languages, the scan screen and the solve screen too.
  Some of the wording can look strange to a native speaker. The words for the
  colours, the sides and the directions are the most likely to look strange. If
  you find a word like this, [tell us](../support.md).
- **What stays the same in every language** is not wording. It is the name
  *Cubeulator*, the notation letters (R U R'), key names such as Space, and the
  names of graphics systems and cameras. These names are the ones that your
  computer gives.

The app draws Japanese and Chinese in the fonts of your system. The browser
version has its own fonts. On Linux, install a CJK font such as Noto Sans CJK.

## Keyboard

| | Windows, Linux | macOS | Where |
| --- | --- | --- | --- |
| Settings | <kbd>Ctrl</kbd>+<kbd>,</kbd> | <kbd>⌘</kbd>+<kbd>,</kbd> | Anywhere but Settings |
| New scan | <kbd>Ctrl</kbd>+<kbd>N</kbd> | <kbd>⌘</kbd>+<kbd>N</kbd> | The start screen and the solved screen. It does not work during a scan or a solve, because you lose your place |
| Full screen | <kbd>F11</kbd> | <kbd>Ctrl</kbd>+<kbd>⌘</kbd>+<kbd>F</kbd> | Anywhere |
| Quit | <kbd>Ctrl</kbd>+<kbd>Q</kbd> | <kbd>⌘</kbd>+<kbd>Q</kbd> | Anywhere |
| Close window, Minimise | | <kbd>⌘</kbd>+<kbd>W</kbd>, <kbd>⌘</kbd>+<kbd>M</kbd> | Anywhere |
| Next turn | <kbd>→</kbd>, <kbd>Space</kbd>, <kbd>Enter</kbd> | the same | The solve screen |
| Previous move | <kbd>←</kbd> | the same | The solve screen |
| Play or pause, first turn, solved cube | <kbd>Space</kbd>, <kbd>Home</kbd>, <kbd>End</kbd> | the same | The solution screen. See [Following the solution](solve.md#reviewing-the-solution) |
| Move between buttons, choices and switches, and press one | <kbd>Tab</kbd> to move on, <kbd>Shift</kbd>+<kbd>Tab</kbd> to go back, <kbd>Enter</kbd> or <kbd>Space</kbd> to press | the same | Every screen. A ring shows where you are |
| Back | <kbd>Esc</kbd> | the same | The Settings, history, solution, About, Licences, *Another size of cube* and colours screens. Also a question that asks before it deletes: <kbd>Esc</kbd> gives the safe choice |
| Cancel the scan, or not now | <kbd>Esc</kbd> | the same | **Cancel** on the scan screen. **Not now** on the camera permission screen |
| Paint the stickers of a side | arrow keys, <kbd>Space</kbd>, <kbd>Backspace</kbd>, <kbd>1</kbd> to <kbd>6</kbd>, <kbd>Page&nbsp;Up</kbd> and <kbd>Page&nbsp;Down</kbd> | the same | The colours screen. The stickers are one stop for Tab. The arrow keys move over them. Space paints and Backspace clears. Keys 1 to 6 pick the colour. Page Up and Page Down change the side |
| Move between the rows of About and Licences, and open one | <kbd>Tab</kbd>, <kbd>↑</kbd> and <kbd>↓</kbd> to move, <kbd>Enter</kbd> or <kbd>Space</kbd> to open | the same | About and Licences |
| Diagnostics on or off, snapshot | <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>D</kbd>, <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>S</kbd> | <kbd>⌘</kbd> instead of <kbd>Ctrl</kbd> | Anywhere. See [Privacy](../privacy.md#developer-recording-and-diagnostics) |

*Esc* goes back on Settings and on the screens in the table. It does nothing on
the start, solve and solved screens. On those screens, use the **Back**,
**Cancel** and **Finish** buttons. A click or a tap does not move the keyboard
focus. The keys of the solve screen work after a click on any button.

In Hebrew, Arabic and Yiddish the layout mirrors. On the solution screen the
arrow keys mirror too. <kbd>←</kbd> goes forward and <kbd>→</kbd> goes
back. This is the same as the layout of the buttons.

On a Mac, the same actions are in the menu bar. The menu bar has the menus File,
View, Window and Help. The Help item is not available, because this release
has no help screen.

## The window

The window opens at 960 by 680 pixels. It remembers its size, its position and
if you maximised it. A position can be off every screen after you unplug a
monitor. Cubeulator ignores that position. You can make the window as small as
360 by 560 pixels.

If the window is less than 720 pixels wide, the screens use the narrow layout.
This layout has one column, as on a phone, with the same controls one above the
other. A browser on a phone shows this layout too.

## Where the settings are kept

Cubeulator keeps the settings in the usual store of the system for each user:

- On Windows, the registry key `HKEY_CURRENT_USER\Software\Cubeulator\Cubeulator`.
- On macOS, a preferences file.
- On Linux, `~/.config/Cubeulator/Cubeulator.conf`.
- In a browser, the local storage of the browser for the site.

The settings stay on your device. See [Privacy](../privacy.md). Uninstalling
does not remove the settings.

## Next

[Privacy](../privacy.md), or [Troubleshooting](troubleshooting.md).
