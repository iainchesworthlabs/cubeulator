# Scan a cube

Select **Scan a cube** on the start screen. The camera opens. Cubeulator reads
the cube one side at a time. It is not necessary to type or to give the name of
each side. Cubeulator identifies each side by the colour of its centre.

!!! note "About the pictures"
    The test suite of the project makes the screenshots in this guide. It uses
    drawn camera frames. Thus, there are no persons in the pictures. The grey wall
    and the drawn cube show the view of your camera.

## Before you start

- Put the light on the side that you hold. Do not put a bright window or lamp
  behind the cube.
- Hold the cube **square to the camera**. Point the flat side at the lens. Do not
  tilt it. The scan cannot read a side that is at an angle. It can read a cube
  that you hold on a corner. See [the section about
  corners](#holding-a-corner-to-the-camera).
- Keep your fingers off the stickers. You can put a thumb on the edge of the
  cube. If you put a finger on a sticker, the camera can read an incorrect
  colour.
- Hold the cube near the camera. Make sure that the camera sees all of the side
  and that the stickers are clear.

## How to scan the six sides { #reading-the-six-sides }

<figure markdown="span">
  ![The scan screen shows one side with a green dot on each of its 9 stickers. The first of the 6 chips starts to fill.](img/scan-reading-wide-light.webp){ loading=lazy }
  <figcaption>The scan reads the first side. A dot
  shows on each of its 9 stickers. Its chip, at the bottom left, fills.</figcaption>
</figure>

1. **Hold one side up.** The top left of the screen gives the instruction.
   When the camera finds a side, a yellow dot shows on each of the 9 stickers.
2. **Do not move the cube.** The dots become green while the camera reads the
   side. A bar fills along the bottom of the next empty chip. Do not move the
   cube for approximately one third of a second. The chip then shows the 9
   colours as the camera measured them.
3. **Turn to a different side.** All sequences and all directions are correct.
   The scan does not count a side two times. The headline counts from
   *1 of 6 sides read* to *5 of 6 sides read*.
4. **Show all 6 sides.** The chips fill from left to right in the sequence in
   which you show the sides.

<figure markdown="span">
  ![Three chips are filled, and the guidance tells you to turn to a different side.](img/scan-three-sides-wide-light.webp){ loading=lazy }
  <figcaption>The scan read 3 sides. The screen
  tells you to show a side that is not in a chip.</figcaption>
</figure>

When the scan reads the sixth side, it compares the 6 sides. If they make only
one correct cube, the chips become green and the headline shows **Cube read**.
Then the solution shows.

<figure markdown="span">
  ![All 6 chips are full and green, and the headline shows Cube read.](img/scan-cube-read-wide-light.webp){ loading=lazy }
  <figcaption>Cube read. Cubeulator calculates the solution behind
  this screen.</figcaption>
</figure>

## Messages on the screen { #what-the-screen-says }

The words at the top left are your guide. They show in this sequence:

| Message | Necessary step |
| --- | --- |
| *Wait for the camera…* | The camera opens. |
| *Wait. The camera adjusts to the light…* | Cubeulator sets the camera to one exposure and colour balance. Then the colours do not change during the scan. Wait for a short time. |
| *Hold one side of the cube square to the camera* | Show the first side. |
| *Do not move it* | The camera can see a side, but the side moves. Hold the cube in one position. |
| *The camera reads this side. Do not move it* | Hold the cube in one position until the chip fills. |
| *Turn to a side that is not shown as read below. Hold it square to the camera* | The scan has that side. Show a different side. |
| *These six sides do not make a correct cube. Show each side again, square to the camera.* | The scan read one or more stickers incorrectly, or it counted a side two times. Show each side again. If this message stays, press **Start again** and use better light. |
| *Turn the cube slowly to show the corner between Yellow, Green and Red.* | The 6 sides can go together in more than one arrangement. This occurs for approximately 1 scrambled cube in 80, and more frequently for a cube on which you made a regular design. The colours in the message are the centres of the 3 sides at one corner of your cube. Point that corner at the camera, with all 3 sides in view. Do not move the cube. When the camera sees the corner, it can identify your cube. |
| *These six sides can go together in more than one arrangement. Turn the cube slowly to show two sides at the same time.* | One corner is not sufficient to identify your cube. Turn the cube slowly. The camera must see 2 sides at the same time. |
| *All six sides make a correct cube. Wait for the solution…* | The scan is complete. |

## The buttons

- **Cancel** (or <kbd>Esc</kbd>) goes back to the start screen. It does not show
  a question first.
- **Start again** removes the sides that the scan read. Then the scan starts from
  the first side. The button is grey until the scan reads the first side.
- **Try again** replaces *Start again* if the camera did not start. It tries to
  start the camera again. First, remove the cause of the problem. It is not
  necessary to go back to the start screen.
- **Examine the colours** shows when the scan reads all 6 sides. It opens the
  colours that the camera read, one adjacent to the other. You can then correct
  the errors of the camera without a new scan. See [When the camera reads a
  colour incorrectly](troubleshooting.md#when-the-camera-misreads-a-colour).

## If the camera does not open { #if-the-camera-will-not-open }

The screen shows **Camera not available** and gives the cause, for example *there
is no camera device* or *the camera did not start*. Usually, a different program
uses the camera, or the system does not let the app use it. See
[Troubleshooting](troubleshooting.md#the-camera-does-not-open) to correct the
cause. Then press **Try again**.

<figure markdown="span">
  ![The scan screen shows that the camera is not available, because there is no camera device.](img/scan-camera-unavailable-wide-light.webp){ loading=lazy }
  <figcaption>The camera is not available. Press
  <strong>Try again</strong> to start the camera again.</figcaption>
</figure>

## How to show a corner to the camera { #holding-a-corner-to-the-camera }

A cube that you hold on a corner shows 2 or 3 sides in one picture. The scan
uses this. It reads a side in this view if these 3 conditions are correct. The
side does not move. Most of its 9 stickers are in view. The angle to the camera
is not too large.

If you show one corner and then the opposite corner, the scan can read all 6
sides. Cubeulator also uses a corner to identify your cube when 6 flat sides are
not sufficient.

The scan puts a dot on each sticker of the corner. These dots have a different
colour for each side: blue, violet and pink. The dots of a side that you hold
square are yellow and green. If you see blue, violet or pink dots, the scan found
the sides of the corner.

<figure markdown="span">
  ![The scan screen shows a cube on a corner. Each sticker of the 3 sides in view has a blue, violet or pink dot, and 3 of the 6 chips are filled.](img/scan-corner-wide-light.webp){ loading=lazy }
  <figcaption>A cube on a corner. A dot
  shows on each sticker that the scan found. The dot is blue, violet or pink for
  each side.</figcaption>
</figure>

We recommend that you show one side at a time, square to the camera. The
screen also uses the words *this side* for a corner. Thus, look at the chips while
they fill. If the light is not good, the camera frequently does not see the third
side of a corner. The scan then continues with the sides that it read.

## How the scan identifies the sides { #how-it-tells-the-sides-apart }

Cubeulator identifies each side by its colours, not by its position. The centre
sticker does not move on a cube. The 6 centres have 6 different colours, and they
name 6 different sides. The colours around them show how the sides go together.

Cubeulator then tries the 6 sides in all directions. It stops when the sides
make only one correct cube. This step also identifies red and orange in warm
light, where the hue of the 2 colours is almost the same. For more data, see [How
the app operates](how-it-works.md). There is more about this on the [vision
pipeline](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/vision-pipeline.md)
page on GitHub.

## Next

[The solve screen](solve.md).
