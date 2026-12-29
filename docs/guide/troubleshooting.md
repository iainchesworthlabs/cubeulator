# Troubleshooting

Find the message on your screen, or your problem, below. The cause of most
problems is the light or the position of the cube. Hold the cube square to the
camera.

## The camera does not open

The scan screen shows **Camera not available**, with a cause such as *there is no
camera device* or *the camera did not start*.

- **Does a different program use the camera?** If an app or a browser tab uses the
  camera, other programs cannot use it. Close that app or tab. Then press **Try again**.
- **Does the system let Cubeulator use the camera?**
    - *Windows:* Open **Settings > Privacy & security > Camera**. Turn on
      **Camera access** and **Let desktop apps access your camera**.
    - *macOS:* Open **System Settings > Privacy & Security > Camera**. Turn on
      Cubeulator. Then start Cubeulator again.
- **Did you connect the camera after you started Cubeulator?** Open
  **Settings**. Below **Camera**, press **Look again**. Then select the camera.
- **Is there more than one camera?** The list in Settings shows all of them. It
  also shows the virtual cameras of other software. Select the webcam.
- **Linux:** Cubeulator reads the camera through Video4Linux. Run
  `ls -l /dev/video*`. Make sure that it shows a device that you can open. If only
  the `video` group can open the device, add your user to the group with
  `sudo usermod -aG video $USER`. Then sign in again.
- **In a browser:** Give camera access when the browser shows the question. If you
  did not, look at the site settings in the address bar. The address of the page
  must start with `https://`. See [In your browser](web.md).

After you correct the cause, press **Try again** on the scan screen. Cubeulator
tries to open the camera again. It is not necessary to go back to the start
screen.

## The camera does not read a side { #it-will-not-read-a-side }

If there are no dots on the stickers of the cube, the camera cannot find 9
stickers on a side. Do these steps in this sequence:

1. **Hold the cube square.** Point the flat side at the lens. Do not tilt it. The
   camera cannot read a side that is at an angle. This is not a fault. If you hold
   the cube on a corner, Cubeulator uses a different procedure. See
   [Scan a cube](scan.md#holding-a-corner-to-the-camera).
2. **Use good light.** Put the same light on all of the side. Do not hold the cube
   in front of a bright window or lamp. Make sure that there is no glare on the
   stickers. If there is glare, tilt the cube a small quantity.
3. **Show all of the side.** Hold the cube near the camera, until the stickers are
   clear. Do not put your fingers in front of the stickers.
4. **Look at the type of cube.** Cubeulator reads a cube that has dark plastic
   between the stickers. It cannot read a cube with white or light plastic, or a
   cube with no clearance between the tiles.

If there are dots but the chip does not fill, the cube moves. Hold the cube in one
position for a short time.

## "…do not make a correct cube" { #do-not-make-a-valid-cube-yet }

*These six sides do not make a correct cube. Show each side again, square to
the camera.*

Cubeulator makes sure that the 6 sides make a correct cube. It also uses this step
to identify red and orange. If this message shows, the usual cause is one sticker
that Cubeulator read as the incorrect colour. Do these steps:

- **Show each side again.** Hold it square to the camera. Wait until each chip
  fills again.
- **Use better light** and keep it stable. If the light changes between sides,
  Cubeulator can read red as orange, or orange as red.
- **Start again** if the message shows again and again.
- **Some cubes have no solution.** This occurs if a person disassembled the cube
  and assembled it incorrectly, or moved a sticker. The scan cannot be complete,
  although the camera reads the sides correctly.

## When the camera reads a colour incorrectly { #when-the-camera-misreads-a-colour }

Press **Examine the colours** on the scan screen after the scan reads 6 sides. If
the solution does not agree with your cube, use the same button on the solve
screen. It is above the buttons at the bottom. The button shows the colours that
the camera read, one side at a time. It shows each side as you see it on your
cube. The name of each side is the colour of its centre.

**Back** goes back to the solution, if you opened this screen from the solve
screen. **Scan again** starts a new scan.

After you correct the cube, press **Solve**. Cubeulator solves the correct cube
from the first turn, and the camera stays on. The camera picture stays in the
corner. The solution continues to go to the next turn automatically when you make
the move. If you typed the cube, there is no scan and the camera is off.

<figure markdown="span">
  ![The Examine the colours screen with a cube that the camera read. Two stickers have a question mark, because the camera was not sure of their colours.](img/colours-doubt-wide-light.webp){ loading=lazy }
  <figcaption>The camera was not sure of 2 stickers. Each of the 2 stickers has a question mark.</figcaption>
</figure>

- **A "?" on a sticker** shows that the camera was not sure of that sticker.
  Look at that sticker on your cube first. Then paint the sticker with the
  colour that you see. This removes the mark.
- **Select a colour. Then tap or drag across the stickers** that have this colour.
  Below the side are the buttons **Undo**, **Redo** and **Back to the scan**.
  **Back to the scan** changes all the colours back to the colours that the
  camera read.
- **If a full side is incorrect,** press **Type the colours of this side**. Type
  the colours of the side as letters, from left to right, one row at a time. Use W
  for white, Y for yellow, G for green, B for blue, O for orange and R for red. Use
  ? for a sticker that you cannot identify. `WWW/WRW/WWW` and `WWWWRWWWW` are the
  same side.
- **If the camera cannot find the direction of each side,** the screen shows a
  message. The screen shows each side as the camera saw it. Compare each side with
  your cube. Press **Turn this side** for each side that does not agree with your
  cube.
- **Cubeulator tells you if a cube cannot have the colours on the screen.**
  One example is a colour that is on too many stickers. A different example is
  pieces that cannot be together. Cubeulator also shows the piece with the possible
  fault. **Solve** is available only for a correct cube. Thus, you find an error
  before the solve, not after it.

<figure markdown="span">
  ![The Examine the colours screen for a cube that is not possible. The message tells you that two pieces can be in each other's position. Buttons give a half turn of the Yellow, White, Green or Blue side.](img/colours-turn-wide-light.webp){ loading=lazy }
  <figcaption>This cube is not possible. The screen shows the possible fault. It also gives turns of a side that can make the cube correct.</figcaption>
</figure>

### Messages on the colours screen { #what-the-colours-screen-says-about-the-cube }

The line below the colours tells you if the painted cube is possible. It is one of
these:

| Message | Description |
| --- | --- |
| *The number of each colour is incorrect* | There are too many or not sufficient stickers of a colour. The screen gives the colour. Each colour must be on 9 stickers of a 3x3. |
| *A cube cannot have these colours* | The number of each colour is correct, but no turns can make this cube. The screen gives the possible fault and puts a line around a sticker of that piece. The list below this table shows the faults. |
| *The colours make a correct cube* | The **Solve** button is available. |

The screen shows one of these faults:

- *It is possible that a corner is twisted in its position*
- *It is possible that an edge is flipped*
- *It is possible that two pieces are in each other's position*
- *One piece has colours that are not together on a cube*
- *Two pieces show the same colours. Thus a different piece is missing*
- *The number of middle stickers is not the same for each colour*

Look at that piece on your cube first. Usually, the cause is one sticker with the
incorrect colour, or 2 stickers that a person moved. If a person disassembled
the cube and assembled it incorrectly, the cube has no solution.

## "No solution found"

*Cubeulator read the cube but did not find a solution. Examine the colours, or
scan again.*

Press **Examine the colours**. Compare the colours with your cube, one sticker at
a time. A sticker with the incorrect colour can also make a cube that is
possible. If a colour is incorrect, correct it. As an alternative, scan the cube
again.

If the message shows again and the colours are correct,
[open an issue](https://github.com/iainchesworthlabs/cubeulator/issues). Tell us
about the cube.

## "…can go together in more than one arrangement" { #fit-together-in-more-than-one-way }

*Turn the cube slowly to show the corner between Yellow, Green and Red.*
or *These six sides can go together in more than one arrangement. Turn the cube
slowly to show two sides at the same time.*

<figure markdown="span">
  ![The scan screen with all 6 chips full. The message tells you to show the corner between Yellow, Green and Red. Below are the buttons Cancel, Examine the colours and Start again.](img/scan-ambiguous-wide-light.webp){ loading=lazy }
  <figcaption>The camera read all 6 sides. The 6 sides agree with 2 different cubes. The screen names the corner to show.</figcaption>
</figure>

For approximately 1 scrambled cube in 80, the 6 flat sides agree with 2 different
cubes. A correct scan of the 6 sides is then not sufficient. Turn the cube slowly,
with a corner in the direction of the camera. Make sure that 2 sides are in view
at the same time. Cubeulator can then identify your cube.

## The solution on the screen does not agree with my cube { #the-screens-solution-does-not-match-my-cube }

- **Do you hold the cube as shown?** The line at the top, for example
  *Hold yellow on top, green in front*, names the centres. Each move is for
  this position. Hold the cube as the line tells you.
- **Did you turn a side in the incorrect direction?** Press *Previous*. The screen
  turns the last move back. Turn the move back on your cube also. If the camera saw
  the incorrect move, the screen shows *Incorrect move* and names
  the side.
- **Did you turn the full cube, or make more than one turn at a time?** Press
  **Is it different? Scan again**. Cubeulator reads the cube and solves it from
  that position. The turns that you made stay on the cube.

## The camera continues to show "This is not the correct side" { #the-camera-keeps-saying-not-the-side-that-was-expected }

The side in front of the camera does not agree with the solution. Show a different
side, or correct the last move. If you cannot correct the last move, press **Scan
the cube again and continue**.

## The solve screen does not go to the next turn { #the-camera-on-the-solve-screen-does-not-step-on-by-itself }

The camera sees a move only on a side that is in its view. A move on the front side
is not in the view of the camera. For these moves, the screen shows *Press Next
turn after this move*. The buttons and the keys always go to the next turn.

## Other problems { #other-things }

**The words are in English.** Look at **Settings > Language**. *Same as this
device* uses the language of your system. It shows English if the language of
your system is not one of the 9 languages.

Machine translation helped to make the other 8 languages. All the screens have
them, but Learn is only in English. See [Settings and shortcuts](settings.md#language).

**Japanese or Chinese shows boxes.** The system has no font for those
characters. On Linux, install Noto Sans CJK (`fonts-noto-cjk`). The browser
version includes its fonts.

**The cube does not show, or the window is slow.** In **Settings > Rendering**,
select a different graphics system. Then start Cubeulator again.

If Cubeulator does not
open, start it one time with `--graphics-api=software`. Use the *Target* box of
a shortcut, or a terminal. Then select a graphics system in Settings. See
[Graphics API](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/graphics-api.md).

**You cannot see all of some buttons.** The minimum size of the window is 360 by
560 pixels. If the window is less than 720 pixels wide, it uses the phone layout.
You can scroll the phone layout. Make the window larger, or press <kbd>F11</kbd> for
full screen.

**Windows shows "Windows protected your PC", or macOS does not open Cubeulator.**
See [Install the app](install.md#first-run).

## If the problem continues { #still-stuck }

[Open an issue](https://github.com/iainchesworthlabs/cubeulator/issues). Put
this information in the issue:

- The version of Cubeulator and your system. The version is in **Settings >
  About Cubeulator**, or in the application menu on a Mac. In version 1.1.0 and
  later, press **Copy data for a fault report** in About. Then paste the text into
  the issue.
- The camera and the type of light on the cube.
- A copy of the words on the screen.
- A description of the cube: its body colour and its sticker style.

Do not attach a picture that shows a person or the room behind the person.
