# User guide

Cubeulator solves a Rubik's Cube from a picture of it. Hold each side of a
scrambled cube in front of the camera. Cubeulator reads the whole cube, finds a
solution and shows you the turns one at a time on a 3D cube. It can also teach
you to solve the cube yourself.

<figure markdown="span">
  ![The start screen shows a headline, a Scan a cube button and a 3D cube.](img/launch-wide-light.webp#only-light){ loading=lazy }
  ![The start screen shows a headline, a Scan a cube button and a 3D cube.](img/launch-wide-dark.webp#only-dark){ loading=lazy }
  <figcaption>The start screen on a desktop.</figcaption>
</figure>

## What you need

- **A cube.** The camera reads a 3x3. The best cube has dark (black) plastic
  between the stickers, and most cubes have this. Cubeulator does not read a
  cube with white or light plastic, or a cube with no stickers, yet.
- **A camera.** A laptop webcam or a USB webcam is enough. In a browser on a
  phone, Cubeulator uses the rear camera.
- **Steady, even light.** Put a lamp or daylight on the side you hold. Do not
  put a window behind the cube. Where the camera allows it, Cubeulator locks the
  exposure and colour balance of the camera for the scan. If the light changes
  during the scan, red and orange are still hard to tell apart.
- **A computer to run it on:** Windows 10 or later (64-bit), macOS 14.4 or later
  on a Mac with Apple silicon, or Linux. For Linux, use Debian 13 or later,
  Ubuntu 24.04 or later or Fedora. You can also use [a browser](web.md), which needs no
  install. An app for iPhone and iPad is available for invited testers.
  See [the iPhone and iPad build](iphone.md). There is no Android app yet.

## The short version

1. **[Install it](install.md)**, or [open it in your browser](web.md).
2. **Choose Scan a cube.** Hold the 6 sides of the cube square to the camera,
   one after the other, in any order. You can hold a side either way up. Each
   side fills a chip along the bottom of the screen. See
   [Scanning a cube](scan.md).
3. **Follow the 3D cube.** The layer to turn moves slightly in the direction of
   the turn. Make that turn on your cube. Do one of 2 things: press *Next turn*, or let
   the camera see the turn. When the camera sees the turn, the solution goes to
   the next turn. See
   [Following the solution](solve.md).
4. **Finish.** The screen says *Solved* and shows the number of turns and the
   time. It offers a scan of another cube or a review of the whole solution.
   Cubeulator keeps the solve in [your history](history.md).

## In this guide

| | |
| --- | --- |
| [Installing](install.md) | The package for each system, the first-run prompts and how to remove the app |
| [Scanning a cube](scan.md) | How to hold the cube, what the screen says and what to do when the screen asks again |
| [Following the solution](solve.md) | The solve screen, the 3 methods and how the camera follows your turns |
| [Learn to solve it](learn.md) | Short lessons that teach you to solve the 3x3 and the 2x2 yourself |
| [Another size of cube](other-sizes.md) | A 2x2, 4x4 or 5x5. Type the scramble or the colours of the cube, and follow the solution |
| [Past solves](history.md) | The list of cubes you solved, and how to continue a solve you left |
| [Settings and shortcuts](settings.md) | Camera, method, appearance, language and the keyboard |
| [Privacy](../privacy.md) | What Cubeulator does with the camera picture, and what it keeps |
| [Troubleshooting](troubleshooting.md) | What to do if the app does not start, does not read a side or does not agree with your cube |

## Good to know

- **Your cube and your light.** The scan is best with a cube that has dark plastic between the stickers, in steady,
  even light. You can also scan a 2x2 to a 5x5. For these cubes, check the colours screen after the scan, or type in the
  scramble. See [Another size of cube](other-sizes.md).
- **Other languages.** A machine helped to translate the 8 languages other than English, so some wording can sound
  strange. Learn is in English for now. See [Settings and shortcuts](settings.md#language).
- **The first run.** Windows and macOS ask you to confirm the first time you open the app. Cubeulator does not sign the
  installers with a certificate from Microsoft or Apple yet. [Installing](install.md) says where to click.

If something is wrong, or a cube does not read, [open an issue](https://github.com/iainchesworthlabs/cubeulator/issues).
Tell us what the cube looks like, what light it was in and what the screen said.
