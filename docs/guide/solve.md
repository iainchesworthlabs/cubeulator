# Following the solution

When the scan finishes, the solve screen shows your cube in 3D, exactly as it
is. It then guides you through the turns that solve the cube. You do not need to
read cube notation. The layer to turn moves on the picture, and the screen says
the turn in words too.

<figure markdown="span">
  ![The solve screen at the start. The top layer of the 3D cube moves a small way round. The screen shows Stage 1 of 5, a grey Previous button and a Next turn button.](img/solve-start-wide-light.webp#only-light){ loading=lazy }
  ![The solve screen at the start. The top layer of the 3D cube moves a small way round. The screen shows Stage 1 of 5, a grey Previous button and a Next turn button.](img/solve-start-wide-dark.webp#only-dark){ loading=lazy }
  <figcaption>The first move. The top layer moves a small way in the direction
  that it must go.</figcaption>
</figure>

## Hold the cube the way the screen says

Every move uses the name of a side as you hold the cube. So first hold the cube
like the picture. The line along the top says how:

> Hold yellow on top, green facing you

The colours are the centres of the sides, which never move. Turn your cube so
that the side with the first centre is on top. Turn it so that the side with the
second centre is towards you. The 3D cube on the screen is then the cube in your
hands.

You do not have to hold the cube exactly right. After the camera sees the cube,
the line changes to *Holding yellow on top, green facing you*. The 3D cube turns
to match the way that you hold your cube. See
[the camera](#the-camera-follows-you) below.

## One move at a time

For each move, the top left of the screen shows:

- **The stage** that you are in, for example *Stage 3 of 5*.
- **The move** in notation (`U'`, `B`, `R2`). Under it, the screen shows the move
  in words with the centre colour of the side: *Top · quarter turn*,
  *Right · half turn*. A letter alone is a clockwise quarter turn when you look
  straight at that side. A prime (`'`) is an anticlockwise turn. `2` is a half
  turn.
- **The layer on the cube** moves a small way in the direction that it must go,
  and then back. For a half turn, it does this twice.

Make that turn on your cube. Then press **Next turn**. The cube on the screen
turns the layer the whole way, so you can see the turn finish. The screen then
shows the next move. **Previous** reverses the last move on the screen. Turn
your cube back too.

You can also use keys. Press **Right arrow**, **Space** or **Enter** for the
next move. Press **Left arrow** for the previous move.

<figure markdown="span">
  ![The solve screen in the middle of a solution. It shows Stage 3 of 5, the move B, and a note that only the view has turned.](img/solve-middle-wide-light.webp#only-light){ loading=lazy }
  ![The solve screen in the middle of a solution. It shows Stage 3 of 5, the move B, and a note that only the view has turned.](img/solve-middle-wide-dark.webp#only-dark){ loading=lazy }
  <figcaption>The middle of the solution. The stages are in a list on the right,
  and the finished stages have a tick. The move is on the back, so the view
  moves round to the back of the cube.</figcaption>
</figure>

### Moves on the back

A move on the side that faces away from you turns out of sight. For those moves,
the view moves round to the back of the cube. A note says **Only the view has
turned. Keep your cube as it is.**

The picture moves. The note is not an instruction to turn your cube over. The
view then returns to its first position.

You can also move the view yourself. Drag the cube with the mouse or a finger.
Let go, and the view returns.

## Stages

A solution has stages, each with a plain description. For the Beginner method,
the stages are:

| Stage | What it does |
| --- | --- |
| White cross | Puts the 4 white edge pieces on the bottom. Each piece lines up with the colour of its side. |
| White corners | Puts the 4 white corners in place to finish the bottom layer. |
| Middle layer | Puts the 4 edge pieces of the middle layer in place. |
| Yellow top | Turns the pieces of the top layer over until the whole top is yellow. |
| Top layer in order | Moves the pieces of the top layer round to their correct places. |

On a wide window, the screen lists every stage on the right. The finished stages
have a tick, and the current stage is open. On a narrow window, the screen shows
only the current stage.

<figure markdown="span">
  ![The solve screen in the narrow layout. It shows the cube, the method buttons, the current stage, and the buttons Previous and Next turn.](img/solve-middle-narrow-light.webp){ loading=lazy width="320" }
  <figcaption>The narrow layout. A phone browser also shows this layout.</figcaption>
</figure>

## Three ways to solve it

The row of buttons at the top of the right-hand panel sets the method:

| Method | In short | Number of turns, about |
| --- | --- | --- |
| **Beginner** | Layer by layer, in steps that you can learn. | 100 |
| **Intermediate** | The way that fast solvers do it (CFOP), in four stages. | 50 |
| **Advanced** | The fewest turns, with no stages to learn. | 20 |

Beginner is the default. You can change the method at any time, also in the
middle of a solution. Cubeulator solves the cube *from where it stands now*, and
keeps what you already did.

Cubeulator remembers the method for the next cube.
You can also set the method in [Settings](settings.md). Each method works out
its answer in about a second or less. The page [How it
works](how-it-works.md#three-methods) explains how the methods work.

## The camera follows you

The camera stays on while you solve. The small picture in the top right corner
is what the camera sees. The camera does 2 things:

- **It turns the 3D cube to match the way that you hold yours.** Show it any
  side, square on. The cube on the screen turns to the same position.
- **It moves to the next turn when you make the move.** The camera checks the
  side in view against the cube *after* the move that the screen asked for. If
  the side fits, the solution goes to the next turn automatically. The camera cannot see a move on the side that
  faces you. For those moves, the screen says to press **Next turn**.

The frame round the picture shows what the camera decides:

| Frame | It means |
| --- | --- |
| Green | The side in view is the side that the screen expects: *Matched to your cube*. Make the move, and the solution goes to the next turn automatically. |
| Amber | *That side looks the same turned. Show another to tell which way up.* |
| Red | The side is not what the solution has. The screen says what the camera saw. |

If you turn the wrong side, a note says so. Two examples are *The red side was
turned, but not the way shown. Turn it back and try again* and *The blue side
(right side) was turned instead. Turn it back, then make the move shown.* The
buttons still work. The solution never goes to the next turn automatically while the cube and
the solution disagree.

Sometimes it is simplest to start again from the cube that you have. Press
**Out of step? Rescan**. The button is at the top of the screen on a wide window,
and above the buttons on a narrow window. It reads the cube again as the cube is
now, and solves it from there. Cubeulator keeps what you already did.

If the cube that you scanned is not the cube that you have, press **Check the
colours**. This happens when the camera read a sticker as the wrong colour, but
the colours still made a real cube. The button is at the bottom of the screen,
above the other buttons. It shows what the camera read, so you can correct it by
hand. See [When the camera misreads a
colour](troubleshooting.md#when-the-camera-misreads-a-colour). On that screen,
**Solve** starts a new solution from the first turn, and **Back** returns to
this solution.

## Leaving a solve

You can stop before the cube is solved. Press the cross at the top left of the
screen. You can also press <kbd>Esc</kbd>, or **Back** on Android. Cubeulator
returns to the start screen and does not ask you first.

To continue later, look at the start screen. It shows an **Unfinished solve**
card with the turn that you reached, for example *Turn 24 of 62*. Press
**Carry on**. You can also open [History](history.md) and select the solve.

Cubeulator first shows how to hold the cube, and a picture of the cube at that
turn. Compare your cube with the picture. Drag the picture to see the other
sides.

- If they are the same, press **It matches**. The solve continues from that turn.
- If they are different, press **It does not match**. You can then go back one
  turn and compare again, scan the cube again, or continue anyway.

The camera is off for a solve that you continue.

To delete the solve, press **Discard** on the card. Cubeulator asks you first.

Cubeulator keeps the solve only if you made at least one move, and
**Keep a history of solves** is on.

## Finishing

On the last move, the **Next turn** button changes to **Finish**. Press
**Finish**. The screen says **Solved**, with the number of turns and the time
that it took.

<figure markdown="span">
  ![The Solved screen shows a solved cube, 98 turns, 8 seconds and 2 buttons.](img/complete-wide-light.webp){ loading=lazy }
  <figcaption>The solved screen. The numbers here are from a test run.</figcaption>
</figure>

**Scan another cube** goes straight back to the scan. **Review the solution**
opens [the whole solution](#reviewing-the-solution). Either way, Cubeulator keeps
the solve in your [history](history.md).

## Reviewing the solution

Press **Review the solution** on the solved screen, or on a finished solve in
your [history](history.md). The screen lists every turn in groups for each
stage, with what each stage does and why. Beside the list, a cube shows the
position *before* the turn that you select.

<figure markdown="span">
  ![The solution screen shows the stages and every turn in a list, with a 3D cube and the buttons Previous, Play and Next.](img/solution-middle-wide-light.webp#only-light){ loading=lazy }
  ![The solution screen shows the stages and every turn in a list, with a 3D cube and the buttons Previous, Play and Next.](img/solution-middle-wide-dark.webp#only-dark){ loading=lazy }
  <figcaption>The solution in the middle.</figcaption>
</figure>

- **Previous** and **Next** go back or forward one turn, and the cube turns the
  layer so you can see it. **Play** runs the turns one after another. It then
  changes to **Pause**. At the end it changes to **Start again**.
- **Tap a row** to jump to that turn.
- The keys do the same. Use the arrow keys to step, <kbd>Space</kbd> to play and
  pause, and <kbd>Home</kbd> and <kbd>End</kbd> to go to the first turn and the
  solved cube.
- **Back** (or <kbd>Esc</kbd>) returns to the place that you came from.

The review screen keeps its own place. When you look at a past solve, the solve
that you are in the middle of does not move.

## Next

[Past solves](history.md), then [Settings and shortcuts](settings.md).
