# User guide

Cubeulator solves a Rubik's Cube from a picture of it. Hold each side of a
scrambled cube in front of the camera. Cubeulator reads the full cube, finds a
solution and shows you the turns one at a time on a 3D cube. You can also learn
to solve the cube without the app.

<figure markdown="span">
  ![The start screen shows a headline, a Scan a cube button and a 3D cube.](img/launch-wide-light.webp#only-light){ loading=lazy }
  ![The start screen shows a headline, a Scan a cube button and a 3D cube.](img/launch-wide-dark.webp#only-dark){ loading=lazy }
  <figcaption>The start screen on a desktop.</figcaption>
</figure>

## Necessary items { #what-you-need }

- **A cube.** The camera reads a 3x3. Use a cube with dark (black) plastic
  between the stickers. Most cubes have this. Cubeulator cannot read a cube with
  white or light plastic, or a cube with no stickers.
- **A camera.** A laptop webcam or a USB webcam is sufficient. In a browser on a
  phone, Cubeulator uses the rear camera.
- **Stable light.** Put a lamp or daylight on the side that you hold. Do not
  put a window behind the cube. If the camera lets it, Cubeulator locks the
  exposure and colour balance of the camera for the scan. If the light changes
  during the scan, it is not easy to identify red and orange.
- **A computer:** Windows 10 or newer (64-bit), macOS 14.4 or newer on a Mac with
  Apple silicon, or Linux. For Linux, use Debian 13 or newer, Ubuntu 24.04 or
  newer, or Fedora. You can also use [a browser](web.md), and then no
  installation is necessary.
- **An iPhone or an iPad:** iOS 18 or newer, or iPadOS 18 or newer. See
  [the iPhone and iPad app](iphone.md). There is no Android app.

## Short procedure { #the-short-version }

1. **[Install it](install.md)**, or [open it in your browser](web.md).
2. **Select Scan a cube.** Hold the 6 sides of the cube square to the camera,
   one after the other. All sequences and all directions are correct. Each side
   fills a chip along the bottom of the screen. See
   [Scan a cube](scan.md).
3. **Look at the 3D cube.** The layer to turn moves a small distance in the
   direction of the turn. Make that turn on your cube. Then press *Next turn*,
   or let the camera see the turn. When the camera sees the turn, the solution
   goes to the next turn. See
   [The solve screen](solve.md).
4. **Complete the solve.** The screen shows *Solved*, the number of turns and the
   time. From there, you can scan a different cube or look at the full solution
   again. Cubeulator keeps the solve in [your history](history.md).

## In this guide

| | |
| --- | --- |
| [Install the app](install.md) | The package for each system, the prompts when you first start the app, and how to remove the app |
| [Scan a cube](scan.md) | How to hold the cube, the messages on the screen, and the correct step for each message |
| [The solve screen](solve.md) | The solve screen, the 3 methods, and how the camera sees your turns |
| [Learn to solve it](learn.md) | Short lessons that show you how to solve the 3x3 and the 2x2 without the app |
| [Different size of cube](other-sizes.md) | A 2x2, 4x4 or 5x5. Type the scramble or the colours of the cube, and do the solution |
| [History](history.md) | The list of cubes that you solved, and how to continue a solve that is not complete |
| [Settings and shortcuts](settings.md) | Camera, method, appearance, language and the keyboard |
| [Privacy](../privacy.md) | How Cubeulator uses the camera picture, and the data that it keeps |
| [Troubleshooting](troubleshooting.md) | The correct step if the app does not start, does not read a side, or does not agree with your cube |

## Before you start { #good-to-know }

- **Your cube and your light.** Use a cube that has dark plastic between the stickers and use stable
  light. You can also scan a 2x2 to a 5x5. For these cubes, examine the colours screen after the scan, or type the
  scramble. See [Different size of cube](other-sizes.md).
- **Other languages.** Machine translation helped to make the 8 languages other than English. Thus, some words can be
  unusual. Learn is only in English. See [Settings and shortcuts](settings.md#language).
- **When you first start the app.** Windows and macOS show a warning when you first open the app. The installers do not
  have a certificate from Microsoft or Apple. [Install the app](install.md) shows you where to click.

If there is a fault, or the app cannot read a cube, [open an issue](https://github.com/iainchesworthlabs/cubeulator/issues).
Tell us about the cube, the light and the message on the screen.
