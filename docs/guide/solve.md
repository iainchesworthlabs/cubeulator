# The solve screen

When the scan is complete, the solve screen shows your cube in 3D. It then shows
you the turns that solve the cube. It is not necessary to know cube notation. The
layer to turn moves on the picture, and the screen also gives the turn in words.

<figure markdown="span">
  ![The solve screen at the start. The top layer of the 3D cube moves a small distance. The screen shows Stage 1 of 5, a grey Previous button and a Next turn button.](img/solve-start-wide-light.webp#only-light){ loading=lazy }
  ![The solve screen at the start. The top layer of the 3D cube moves a small distance. The screen shows Stage 1 of 5, a grey Previous button and a Next turn button.](img/solve-start-wide-dark.webp#only-dark){ loading=lazy }
  <figcaption>The first move. The top layer moves a small
  distance in the direction of the turn.</figcaption>
</figure>

## Hold the cube as shown { #hold-the-cube-the-way-the-screen-says }

Each move uses the name of a side as you hold the cube. Thus, hold the cube as
shown in the picture first. The line along the top gives the position:

> Hold yellow on top, green in front

The colours are the centres of the sides. The centres do not move. Turn your cube
until the side with the first centre is on top. Then turn it until the side with
the second centre is at the front. Your cube then agrees with the 3D cube on the
screen.

A different position is not a problem. After the camera sees the cube, the line
changes to *Cube: yellow on top, green in front*. The 3D cube turns until
it agrees with the position of your cube. See
[the camera](#the-camera-follows-you) below.

## One move at a time

For each move, the top left of the screen shows:

- **The stage**, for example *Stage 3 of 5*.
- **The move** in notation (`U'`, `B`, `R2`). Below it, the screen shows the move
  in words with the centre colour of the side: *Top · quarter turn*,
  *Right · half turn*. A letter with no mark is a clockwise quarter turn when you
  look at that side from the front. An apostrophe (`'`) is an anticlockwise turn.
  `2` is a half turn.
- **The layer on the cube** moves a small distance in the direction of the turn,
  and then back. For a half turn, it does this two times.

Make that turn on your cube. Then press **Next turn**. The cube on the screen
turns the layer fully. The screen then shows the next move. **Previous** turns
the last move on the screen back. Turn your cube back also.

You can also use keys. Press **Right arrow**, **Space** or **Enter** for the
next move. Press **Left arrow** for the previous move.

<figure markdown="span">
  ![The solve screen in the middle of a solution. It shows Stage 3 of 5, the move B, and a note about the view.](img/solve-middle-wide-light.webp#only-light){ loading=lazy }
  ![The solve screen in the middle of a solution. It shows Stage 3 of 5, the move B, and a note about the view.](img/solve-middle-wide-dark.webp#only-dark){ loading=lazy }
  <figcaption>The middle of the solution. The stages are in a list on
  the right, and the completed stages have a check mark. The move is on the back.
  Thus, the view moves around to the back of the cube.</figcaption>
</figure>

### Moves on the back

You cannot see a move on the back of the cube. For those moves, the view moves
around to the back. A note tells you: **Only the view turned. Do not turn your
cube.**

Only the picture moves. The view then goes back to its first position.

You can also move the view by hand. Drag the cube with the mouse or a finger.
When you release it, the view goes back.

## Stages

A solution has stages. Each stage has a short description. For the Beginner
method, these are the stages:

| Stage | Function |
| --- | --- |
| White cross | Puts the 4 white edge pieces on the bottom. The side colour of each piece is the same as its centre. |
| White corners | Puts the 4 white corners in position to complete the bottom layer. |
| Middle layer | Puts the 4 edge pieces of the middle layer in position. |
| Yellow top | Turns the pieces of the top layer until all of the top is yellow. |
| Top layer in sequence | Moves the pieces of the top layer to their correct positions. |

On a wide window, the screen shows a list of all the stages on the right. The
completed stages have a check mark, and the stage in progress is open. On a small
window, the screen shows only the stage in progress.

<figure markdown="span">
  ![The solve screen in the phone layout. It shows the cube, the method buttons, the stage in progress, and the buttons Previous and Next turn.](img/solve-middle-narrow-light.webp){ loading=lazy width="320" }
  <figcaption>The phone layout. A phone browser also shows this layout.</figcaption>
</figure>

## Three methods { #three-ways-to-solve-it }

The row of buttons at the top of the right panel sets the method:

| Method | Description | Approximate number of turns |
| --- | --- | --- |
| **Beginner** | One layer after the other, in steps that you can learn. | 100 |
| **Intermediate** | The method of fast solvers (CFOP), in 4 stages. | 50 |
| **Advanced** | The smallest number of turns, with no stages to learn. | 20 |

Beginner is the default. You can change the method at all times, also in the
middle of a solution. Cubeulator then solves the cube *from its position at that
time*, and keeps the turns that you did.

Cubeulator uses the same method for the next cube. You can also set the method in
[Settings](settings.md). Each method finds its solution in approximately one
second or less. For the function of each method, see [How the app
operates](how-it-works.md#three-methods).

## How the camera sees your turns { #the-camera-follows-you }

The camera stays on while you solve. The small picture in the top right corner
is the view of the camera. The camera has 2 functions:

- **It turns the 3D cube to agree with your cube.** Hold one side square to the
  camera. The cube on the screen turns to the same position.
- **It goes to the next turn when you make the move.** The camera compares the
  side in view with the solution *after* that move. If the two agree,
  the solution goes to the next turn automatically. The camera cannot see a move
  on the front side. For those moves, the screen tells you to press **Next
  turn**.

The frame around the picture shows the result:

| Frame | Result |
| --- | --- |
| Green | The side in view is the correct side: *The screen agrees with your cube*. Make the move, and the solution goes to the next turn automatically. |
| Amber | *That side is the same in all directions. Show a different side.* |
| Red | The side does not agree with the solution. The screen tells you which side the camera saw. |

If you turn the incorrect side, a message shows. Two examples are *The red side
turned in the incorrect direction. Turn it back and try again* and *The blue side
(right side) turned. That is the incorrect side.* The buttons continue to
operate. The solution does not go to the next turn automatically while the cube
and the solution do not agree.

You can also start again from the position of your cube. Press
**Is it different? Scan again**. The button is at the top of the screen on a wide
window, and above the buttons on a small window. It reads the cube again and
solves it from that position. Cubeulator keeps the turns that you did.

If the cube on the screen is not your cube, press **Examine the colours**. This
occurs when the camera read an incorrect colour, but the colours made a correct
cube. The button is at the bottom of the screen, above the other buttons. It
shows the colours that the camera read, and you can correct them by hand. See
[When the camera reads a colour
incorrectly](troubleshooting.md#when-the-camera-misreads-a-colour). On that
screen, **Solve** starts a new solution from the first turn. **Back** goes back
to this solution.

## Stop a solve { #leaving-a-solve }

You can stop before the cube is solved. Press the cross at the top left of the
screen. You can also press <kbd>Esc</kbd>, or **Back** on Android. Cubeulator
goes back to the start screen. It does not show a question first.

To continue the solve, look at the start screen. It shows an **Unfinished solve**
card with the number of the turn, for example *Turn 24 of 62*. Press
**Continue**. You can also open [History](history.md) and select the solve.

Cubeulator first shows how to hold the cube, and a picture of the cube at that
turn. Compare your cube with the picture. Drag the picture to see the other
sides.

- If they are the same, press **It is the same**. The solve continues from that
  turn.
- If they are different, press **It is different**. You can then go back one
  turn and compare again, scan the cube again, or continue.

The camera is off for a solve that you continue.

To delete the solve, press **Discard** on the card. Cubeulator shows a question
first.

Cubeulator keeps the solve only if you made one or more moves, and
**Keep a history of solves** is on.

## Complete a solve { #finishing }

On the last move, the **Next turn** button changes to **Complete**. Press
**Complete**. The screen shows **Solved**, the number of turns and the time.

<figure markdown="span">
  ![The Solved screen shows a solved cube, 98 turns, 9 seconds and 2 buttons.](img/complete-wide-light.webp){ loading=lazy }
  <figcaption>The solved screen. The numbers here are from a test.</figcaption>
</figure>

**Scan a different cube** goes to the scan. **Look at the solution again** opens
[the full solution](#reviewing-the-solution). Cubeulator keeps the solve in your
[history](history.md).

## Look at the solution again { #reviewing-the-solution }

Press **Look at the solution again** on the solved screen, or on a completed
solve in your [history](history.md). The screen shows a list of all the turns in
groups. There is one group for each stage, with the function of the stage.
Adjacent to the list, a cube shows its position *before* the turn that you
select.

<figure markdown="span">
  ![The solution screen shows the stages and all the turns in a list, with a 3D cube and the buttons Previous, Play and Next.](img/solution-middle-wide-light.webp#only-light){ loading=lazy }
  ![The solution screen shows the stages and all the turns in a list, with a 3D cube and the buttons Previous, Play and Next.](img/solution-middle-wide-dark.webp#only-dark){ loading=lazy }
  <figcaption>The middle of the solution.</figcaption>
</figure>

- **Previous** and **Next** go back or forward one turn, and the cube turns the
  layer. **Play** shows the turns one after the other. It then changes to
  **Pause**. At the end it changes to **Start again**.
- **Tap a row** to go directly to that turn.
- The keys do the same. Use the arrow keys to go one turn at a time. Use
  <kbd>Space</kbd> to play and pause. Use <kbd>Home</kbd> and <kbd>End</kbd> to go
  to the first turn and the solved cube.
- **Back** (or <kbd>Esc</kbd>) goes back to the previous screen.

This screen keeps its position. If you look at the solution of a different solve,
the solve in progress does not change.

## Next

[History](history.md), then [Settings and shortcuts](settings.md).
