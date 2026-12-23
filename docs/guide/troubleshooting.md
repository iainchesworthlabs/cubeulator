# Troubleshooting

Find the message on your screen, or the problem that you have, below. Most
problems come from the light or from the way you hold the cube. Hold the cube
square to the camera.

## The camera does not open

The scan screen says **Camera unavailable**, with a reason such as *no camera
device was found* or *the camera could not be started*.

- **Does another program use the camera?** A video call, another app or a
  browser tab can hold the camera so that no other program can use it. Close
  that program. Then press **Try again**.
- **Does the system let Cubeulator use the camera?**
    - *Windows:* Open **Settings > Privacy & security > Camera**. Turn on
      **Camera access** and **Let desktop apps access your camera**.
    - *macOS:* Open **System Settings > Privacy & Security > Camera**. Turn on
      Cubeulator. Then start Cubeulator again.
- **Did you plug in the camera after you started Cubeulator?** Open
  **Settings**. Under **Camera**, press **Look again**. Then choose the camera.
- **Are there several cameras?** The list in Settings shows all of them,
  also virtual cameras that other software installed. Choose the camera that
  is the webcam.
- **Linux:** Cubeulator reads the camera through Video4Linux. Run
  `ls -l /dev/video*`. Check that it shows a device that you can open. If only
  the `video` group can open the device, add yourself to the group with
  `sudo usermod -aG video $USER`. Then log in again.
- **In a browser:** Allow the camera when the browser asks. If you said no,
  check the site settings in the address bar. The address of the page must
  start with `https://`. See [In your browser](web.md).

After you fix the cause, press **Try again** on the scan screen. Cubeulator asks
for the camera again. You do not have to go back to the start screen.

## It will not read a side

If no dots show on the stickers of the cube, the camera cannot find 9 stickers
on a side. Do these checks in this order:

1. **Square on.** Hold the side flat towards the lens. Do not tilt it. The
   camera does not read a side that it sees at an angle. This is not a fault. If you
   hold the cube on a corner, Cubeulator reads it in a different way. See
   [Scanning a cube](scan.md#holding-a-corner-to-the-camera).
2. **Light.** Use even light on the side. Do not hold the cube in front of a
   bright window or lamp. Make sure that no hard reflection shows on the
   stickers. Move the cube by a small amount to change the reflection.
3. **The whole side in view.** Hold the cube close enough that you can see the stickers clearly.
   Make sure that nothing covers the stickers.
4. **The cube itself.** Cubeulator reads a cube that has dark plastic between
   the stickers. It does not read a cube with white or light plastic yet. It
   does not read a cube with flush tiles and no visible gap yet.

If dots show but the chip does not fill, the cube moves. Hold the cube still for
a short time.

## "…do not make a valid cube yet"

*These six sides do not make a valid cube yet. Show each side again, square to
the camera.*

Cubeulator checks that the 6 sides make a cube that can exist. The check is also
how Cubeulator tells red from orange. This message means that the 6 sides do not
make a valid cube. The cause is almost always one sticker that Cubeulator read
as the wrong colour. Do these actions:

- **Show each side again.** Hold it square to the camera. Let each chip fill
  again.
- **Improve the light** and keep it steady. A lamp that flickers, or daylight
  that changes between sides, can cause Cubeulator to confuse red and orange.
- **Start over** if the message shows again and again.
- **A cube that is not a real position has no solution.** If someone took the
  cube apart and put it together wrongly, or moved or swapped a sticker, the
  cube has no solution. The scan will never complete, even if the camera reads
  the sides well.

## When the camera misreads a colour

Press **Check the colours** on the scan screen when 6 sides are in. If the scan
finished and the solution does not match your cube, the solve screen has the
same button over the buttons at the bottom. The button shows what the camera
read, one side at a time. It shows each side as you see it on your cube. It
names each side by its middle colour.

**Back** returns to the solution where you left it, if you opened this screen
from the solve screen. **Scan again** starts a new scan.

After you correct the cube, press **Solve**. Cubeulator solves the corrected
cube from the first turn, with the camera still on the cube. The preview stays in the corner. The
solution still goes to the next turn automatically when you make the move. A
cube that you typed in has no scan, so it has no camera.

<figure markdown="span">
  ![The Check the colours screen over a cube that the camera read. Two stickers have a question mark. A note says that the camera was not sure of 2 stickers.](img/colours-doubt-wide-light.webp){ loading=lazy }
  <figcaption>The camera was not sure of 2 stickers. Each of the 2 stickers has a question mark.</figcaption>
</figure>

- **A "?" on a sticker** shows that the camera was not sure of that sticker.
  Look at that sticker on your cube first. Then paint the sticker with the
  colour that you see. This removes the mark.
- **Pick a colour. Then tap or drag over the stickers** that have this colour.
  Under the side are the buttons **Undo**, **Redo** and **Back to the scan**.
  **Back to the scan** puts everything back as the camera read it.
- **If a whole side is wrong,** press **Describe this side**. Type the colours
  of the side as letters, from left to right, one row at a time. Use W for
  white, Y for yellow, G for green, B for blue, O for orange and R for red. Use
  ? for a sticker that you cannot identify. `WWW/WRW/WWW` and `WWWWRWWWW` are the
  same side.
- **If the camera cannot decide which way up each side is,** the screen says
  this. The screen shows each side as the camera saw it. Compare each side with
  your cube. Press **Turn this side** for each side that does not match your cube.
- **Cubeulator tells you when the colours on the screen cannot make a real
  cube.** One example is a colour that is on too many or too few stickers.
  Another example is pieces that cannot go together. Cubeulator also shows which
  piece looks wrong. **Solve** is available only for a cube that can exist. This
  way, you find a mistake before the solve, not after it.

<figure markdown="span">
  ![The Check the colours screen for a cube that cannot be real. The message is 'Two pieces look swapped'. Buttons offer a half turn of the Yellow, White, Green or Blue side.](img/colours-turn-wide-light.webp){ loading=lazy }
  <figcaption>A cube that cannot be real. The screen says what looks wrong. It also offers turns of a side that can make the cube real.</figcaption>
</figure>

### What the colours screen says about the cube

The line under the colours says if the painted cube can be a real cube. The
line is one of these:

| It says | What it means |
| --- | --- |
| *The colours do not add up* | A colour is on too many or too few stickers. The screen says which colour. Each colour must be on exactly 9 stickers of a 3x3. |
| *This cannot be a real cube* | The colours add up, but no turns can make this cube. The screen says what looks wrong and outlines a sticker of that piece. The list below this table shows the faults. |
| *This is a valid cube* | The screen offers **Solve**. |

The screen names one of these faults:

- *A corner looks turned in place*
- *An edge looks flipped*
- *Two pieces look swapped*
- *A piece shows colours that no piece of a cube has*
- *Two pieces show the same colours, so another piece is missing*
- *The middle stickers of a side do not hold each colour equally often*

Look at that piece on your cube first. The cause is nearly always one sticker
that has the wrong colour, or 2 stickers that someone swapped. If someone took
the whole cube apart and put it together wrongly, the cube has no solution.

## "No solution found"

*The cube was read, but Cubeulator could not work out how to solve it. Check the
colours, or scan again.*

Press **Check the colours**. Compare the colours with your cube, one sticker at
a time. A sticker with the wrong colour can still make a cube that looks
possible. If a colour is wrong, correct it. Or scan the cube again.

If the message shows again and the colours are right,
[open an issue](https://github.com/iainchesworthlabs/cubeulator/issues). Say
what the cube looks like.

## "…fit together in more than one way"

*Turn the cube slowly to show the corner where Yellow, Green and Red meet.*
or *These six sides fit together in more than one way. Turn the cube slowly so
that two sides show at once.*

<figure markdown="span">
  ![The scan screen with all 6 chips filled. The message says: Turn the cube slowly to show the corner where Yellow, Green and Red meet. Below are the buttons Cancel, Check the colours and Start over.](img/scan-ambiguous-wide-light.webp){ loading=lazy }
  <figcaption>The camera read all 6 sides. The 6 sides fit 2 different cubes. The screen names the corner to show.</figcaption>
</figure>

About 1 scrambled cube in 80 can look the same from 6 flat sides in 2 different
ways. Even a perfect read cannot choose between the 2 ways. Turn the cube
slowly, with a corner towards the camera. Make sure that 2 sides are in view at
the same time. This lets Cubeulator choose.

## The screen's solution does not match my cube

- **Do you hold the cube as the screen says?** The line at the top, for example
  *Hold yellow on top, green facing you*, names the centres. Every move depends
  on how you hold the cube. Hold the cube as the line says.
- **Did you turn a side the wrong way?** Press *Previous*. The screen takes the
  last move back. Undo the move on your cube too. If the camera saw the wrong
  move, the screen says *That was not the move* and names the side.
- **Did you turn the cube over, or make several turns at once?** Press **Out of
  step? Rescan**. Cubeulator reads the cube as it is now and solves it from that
  position. Cubeulator does not undo the turns that you already made.

## The camera keeps saying "Not the side that was expected"

The side that faces the camera is not the side that the solution has there. Show
another side, or correct the last move. If the last move was wrong and you cannot
correct it, press **Rescan the cube and carry on from there**.

## The camera on the solve screen does not step on by itself

The camera sees a move only on a side that the camera can see. A move
on the side that faces you turns that side out of the view of the camera. For
these moves, the screen says *press Next turn after this move*. The buttons and
the keys always go to the next turn.

## Other things

**The words are in English.** Check **Settings > Language**. *Same as this
device* follows the language of your system. It shows English if the language of
your system is not one of the 9 languages.

Machine translation helped to make the other 8 languages. They cover every
screen except Learn, which is in English for now. See [Settings and shortcuts](settings.md#language).

**Japanese or Chinese shows boxes.** The system has no font for those
characters. On Linux, install Noto Sans CJK (`fonts-noto-cjk`). The browser
version has its own fonts.

**The cube is not drawn, or the window is slow.** In **Settings > Rendering**,
choose another graphics system. Then restart Cubeulator.

If Cubeulator does not
open, start it one time with `--graphics-api=software`. Use the *Target* box of
a shortcut, or a terminal. Then choose a graphics system in Settings. See
[Graphics API](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/graphics-api.md).

**Some buttons are not fully shown.** The window can be as small as 360 by 560
pixels. If the window is less than 720 pixels wide, it uses the narrow layout.
The narrow layout scrolls. Make the window larger, or press <kbd>F11</kbd> for
full screen.

**Windows says "Windows protected your PC", or macOS will not open Cubeulator.**
See [Installing](install.md#first-run).

## Still stuck

[Open an issue](https://github.com/iainchesworthlabs/cubeulator/issues). Put
this information in the issue:

- The version of Cubeulator and your system. The version is in **Settings >
  About Cubeulator**, or in the application menu on a Mac.
- The camera and the type of light on the cube.
- The words that the screen showed, word for word.
- What the cube looks like: its body colour and its sticker style.

Do not attach a picture that shows a person or the room behind the person.
