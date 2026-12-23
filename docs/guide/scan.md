# Scanning a cube

Choose **Scan a cube** on the start screen. The camera opens. Cubeulator reads
the cube one side at a time. You do not tell it which side is which, and you do
not type anything. Cubeulator recognises each side by the colour of its centre.

!!! note "About the pictures"
    The test suite of the project makes the screenshots in this guide. It uses
    drawn camera frames, so nobody is in the pictures. The grey wall and the
    drawn cube represent what your camera sees.

## Before you start

- Put the cube where the light falls on the side that you hold. Do not put a
  bright window or lamp behind the cube.
- Hold the cube **square to the camera**. Show the side flat towards the lens,
  not tilted. The scan does not read a side that you show at an angle. The one
  exception is a cube that you hold on a corner. The section on corners below
  explains this.
- Keep your fingers off the stickers. A thumb on the edge of the cube is
  correct. A finger across a sticker makes its colour unreliable.
- Hold the cube close enough to the camera that the stickers are clearly
  visible. Keep the whole side in view.

## Reading the six sides

<figure markdown="span">
  ![The scan screen shows one side with a green dot on each of its 9 stickers, and the first of the 6 chips starts to fill.](img/scan-reading-wide-light.webp){ loading=lazy }
  <figcaption>The scan reads the first side. A dot sits on each of its 9
  stickers. Its chip, at the bottom left, fills.</figcaption>
</figure>

1. **Hold one side up.** The top left of the screen says what Cubeulator needs.
   When it finds a side, a yellow dot appears on each of the 9 stickers.
2. **Hold it still.** The dots turn green while the camera reads the side. A bar
   fills along the bottom of the next empty chip. The cube must stay still for
   about a third of a second. The chip then shows the 9 colours that the
   camera measured. They are not tidy swatches. They are the colours that the
   camera saw.
3. **Turn to another side.** Show any side, in any order, and either way up. The
   scan does not count a side twice. The headline counts up from *1 of 6 sides
   read* to *5 of 6 sides read*.
4. **Show all six sides.** The chips fill from left to right in the order that
   you show the sides.

<figure markdown="span">
  ![Three chips are filled, and the guidance asks for a side that is not filled in.](img/scan-three-sides-wide-light.webp){ loading=lazy }
  <figcaption>The scan reads 3 sides. The screen asks for a side that is not
  in a chip yet.</figcaption>
</figure>

When the scan reads the sixth side, it checks the 6 sides against each other.
If they make exactly one cube that can exist, the chips turn green and the
headline says **Cube read**. A moment later the solution appears.

<figure markdown="span">
  ![All 6 chips are filled with green outlines, and the headline says Cube read.](img/scan-cube-read-wide-light.webp){ loading=lazy }
  <figcaption>Cube read. Cubeulator works out the solution behind this
  screen.</figcaption>
</figure>

## What the screen says

The words at the top left are the guide. You will see them in this order:

| It says | What happens, and what to do |
| --- | --- |
| *Wait for the camera…* | The camera opens. |
| *Setting the camera's exposure and colour balance…* | Cubeulator fixes the camera to one setting, so that the colours do not change during the scan. This takes a moment. |
| *Hold one side of the cube square to the camera* | Cubeulator waits for the first side. |
| *Hold it still* | The camera can see a side, but the side moves. Keep the cube steady. |
| *The camera reads this side. Hold it there* | The camera reads the side. Keep the cube still until the chip fills. |
| *Turn to a side that is not filled in below, square to the camera* | The scan has that side. Show another side. |
| *These six sides do not make a valid cube yet. Show each side again, square to the camera.* | The scan read one or more stickers wrongly, or it counted a side twice. Show each side again. If this message stays, press **Start over** and improve the light. |
| *Turn the cube slowly to show the corner where Yellow, Green and Red meet.* | The 6 sides fit together in more than one way. This is true for about 1 scrambled cube in 80, and more often for a patterned cube. The colours in the message are the centres of the 3 sides that meet at one corner of your cube. Hold that corner towards the camera, with all 3 sides in view. Keep the cube still. When the camera sees the corner, it can tell which cube is yours. |
| *These six sides fit together in more than one way. Turn the cube slowly to show two sides at the same time.* | The 6 sides fit together in more than one way, and no one corner helps more than another. Turn the cube slowly. The camera must see 2 sides at the same time. |
| *All six sides make a valid cube. Wait for the solution…* | The scan is done. |

## The buttons

- **Cancel** (or <kbd>Esc</kbd>) goes back to the start screen. It does not ask
  first.
- **Start over** removes the sides that the scan read so far and begins again.
  The button is grey until the scan reads the first side.
- **Try again** takes the place of *Start over* when the camera could not start.
  It asks for the camera again. You do not have to go back to the start screen
  after you remove the cause of the problem.
- **Check the colours** appears when the scan reads all six sides. It opens the
  colours that the camera read, side by side. You can then correct what the
  camera got wrong, and you do not have to scan again. See [When the camera
  misreads a colour](troubleshooting.md#when-the-camera-misreads-a-colour).

## If the camera will not open

The screen says **Camera unavailable** and gives the reason, for example *no
camera device was found* or *the camera could not be started*. The cause is likely
another program that uses the camera, or the system that blocks it. See
[Troubleshooting](troubleshooting.md#the-camera-does-not-open) to fix the cause.
Then press **Try again**.

<figure markdown="span">
  ![The scan screen shows Camera unavailable: no camera device was found.](img/scan-camera-unavailable-wide-light.webp){ loading=lazy }
  <figcaption>Camera unavailable. Press <strong>Try again</strong> to ask for
  the camera once more.</figcaption>
</figure>

## Holding a corner to the camera

A cube that you hold on a corner shows 2 or 3 sides in one picture. The
scan uses this. A side in such a view counts as a read of that side if it meets
3 conditions. The side does not move. Most of its 9 stickers are in view.
The camera does not see it at too sharp an angle.

Hold one corner and then the opposite corner, and the scan can read all 6
sides. This is also how Cubeulator finds out which cube you have when 6 flat
sides do not decide it.

The scan marks a corner as it marks a side, with a dot on each sticker that it
found. But the dots have a colour for each side (blue, violet and pink). They do
not have the yellow and green of a side that you hold square. If you see these
dots, the scan found the sides of the corner.

<figure markdown="span">
  ![The scan screen shows a cube on a corner. Every sticker of the 3 sides in view has a blue, violet or pink dot, and 3 of the 6 chips are filled.](img/scan-corner-wide-light.webp){ loading=lazy }
  <figcaption>A cube on a corner. A dot marks each sticker that the scan found.
  The dot is blue, violet or pink for each side.</figcaption>
</figure>

The corner is the newer of the 2 ways. Showing one side square to the camera
at a time is still the most reliable. The screen still says *this side* for a
corner, so watch the chips as they fill. In poor light the camera often misses
the third side of a corner. The scan then continues with the sides that it read.

## How it tells the sides apart

Cubeulator identifies each side by what is on it, not by where it is. The centre
sticker never moves on a real cube. The 6 centres differ, and they name 6 different
sides, and the colours around them show how the sides sit.

Cubeulator then tries the 6 sides in every way up. It stops when the sides fit
only one cube that can exist. This check also tells red from orange under a warm
bulb, where the hue of the 2 colours differs by only a few degrees. The page [How it
works](how-it-works.md) has the details. The [vision
pipeline](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/vision-pipeline.md)
page on GitHub has more.

## Next

[Following the solution](solve.md).
