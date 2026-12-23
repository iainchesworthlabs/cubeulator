# Another size of cube

Cubeulator solves a 2x2, 4x4 or 5x5. It also solves a 3x3 that you type in and
do not scan. You tell Cubeulator the cube. You type its scramble or paint its
colours.

Cubeulator works out the solution and guides you through it in the same way as
for a 3x3. The screen shows a 3D cube at the right size, the layer to turn, and
one move at a time. The layer to turn moves a small way. The camera can also
read these sizes. See *Scan it instead* below. The best size to try the camera
on is a 3x3.

<figure markdown="span">
  ![The screen for another size of cube shows the sizes 2x2 to 5x5 with 5x5 chosen, and a scramble that you typed in the box.](img/entry-wide-light.webp#only-light){ loading=lazy }
  ![The screen for another size of cube shows the sizes 2x2 to 5x5 with 5x5 chosen, and a scramble that you typed in the box.](img/entry-wide-dark.webp#only-dark){ loading=lazy }
  <figcaption>Choose a size. Then type the scramble.</figcaption>
</figure>

## Two ways to give it the cube

Choose **Another size of cube** on the start screen. Then choose a size from 2x2
to 5x5. Then do one of these:

- **Type the scramble.** Use this way if you scrambled the cube from a solved
  cube, or if a timer or a puzzle site gave you the scramble. Paste the scramble
  in the box. Press **Solve it** (or <kbd>Ctrl</kbd>+<kbd>Enter</kbd>). Write
  the moves in the way that those sites write them. Use `R U R' F2` for the
  sides. Put a number first for a layer inside the cube. `2R` is the second
  layer from the right. `3L'` is the third layer from the left. `2-3R` is the
  second and third layers together. Use `w` for a wide turn (`Rw`, `3Rw`). Use
  `x y z` to turn the whole cube. If a part of the scramble is not a
  move, the screen says so and selects that part. The screen does the same if a
  part names a layer that the cube does not have. If the box is empty, the screen says *Type the scramble first.*
  Cubeulator does not accept a scramble that leaves the cube solved. For that
  scramble, the screen says *Those moves leave the cube as it was.*
- **Enter the colours.** Use this way for a cube that you have no scramble for.
  Choose **Enter colours by hand**. You paint one side at a time, as you see it
  when you look straight at it. The screen names the 6 sides by where they are
  on the cube. It counts the colours as you paint. It tells you which colour has
  too many or too few. If the colours cannot be a real cube, the screen says
  which kind of fault it is. It also outlines a sticker of the piece with the
  fault. The faults are a twisted corner, a flipped edge and 2 stickers swapped. When
  the cube is one that Cubeulator can solve, the **Solve** button becomes active.

<figure markdown="span">
  ![The screen for another size of cube with 5x5 chosen. The scramble box marks the move Q in red, and the message says 'Q' is not a move.](img/entry-error-wide-light.webp#only-light){ loading=lazy }
  ![The screen for another size of cube with 5x5 chosen. The scramble box marks the move Q in red, and the message says 'Q' is not a move.](img/entry-error-wide-dark.webp#only-dark){ loading=lazy }
  <figcaption>A scramble with a part that is not a move. The screen marks the
  part and says so.</figcaption>
</figure>

<figure markdown="span">
  ![The colours screen shows the top and front sides of a 4x4 painted, the cube drawn beside them, and a count of the stickers that remain to paint. The buttons Redo and Solve are grey.](img/colours-wide-light.webp){ loading=lazy }
  <figcaption>The colours screen for a 4x4. The cube beside the sides shows the
  colours that you painted so far.</figcaption>
</figure>

The button **Scan it instead** is there at every size. Until now, we tested the
camera only on bigger cubes that a program drew on a screen, and not on cubes in a
hand. If the camera misreads your cube, press **Check the colours** to correct
what it got wrong.

## Following it

The solve screen is the one that you know, with what a bigger cube needs:

<figure markdown="span">
  ![The solve screen for a 5x5. A layer inside the cube moves a small way, and the move line names it: layer 2, quarter turn.](img/solve-big-middle-wide-light.webp#only-light){ loading=lazy }
  ![The solve screen for a 5x5. A layer inside the cube moves a small way, and the move line names it: layer 2, quarter turn.](img/solve-big-middle-wide-dark.webp#only-dark){ loading=lazy }
  <figcaption>A layer inside a 5x5. The move line counts the layer from the
  side.</figcaption>
</figure>

- **Which layer.** For a move of a layer inside the cube, the screen says the
  layer in words. It counts the layer from the side that gives the move its
  name: *Right · layer 2 · quarter turn*. When 2 layers turn together, it says
  *layers 1 to 2*. The layer that moves a small way on the 3D cube is the layer
  to turn.
- **The stages.** Cubeulator first changes a cube that is bigger than a 3x3 to
  look like a 3x3. It gathers the centres into blocks. Then it pairs up the
  edges. Then it solves the rest as a 3x3, with the method that you chose.
  The list shows the stages that this cube needs. A 4x4 and a 6x6 can need an
  extra short stage first. This stage prevents a fault in the pairing.
- **Skip to the 3x3.** If you can already gather the centres and pair the edges,
  press **Skip to the 3x3 stage**. The cube on the screen then jumps to the 3x3
  that it becomes after those stages. Either turn your own cube to match the
  3x3 first, or use the 3x3 as a check.
- **The method** that you choose (Beginner, Intermediate, Advanced) is how
  Cubeulator finishes that final 3x3. So the picker says **Finish with**.
- **A long solution.** A 5x5 takes several hundred turns. You can do a few
  turns, put the cube down, and pick it up again later. [History](history.md)
  is for this, and it keeps your place.

The camera follows your turns here when it can see them. See [what is not here
yet](#what-is-not-here-yet). If your cube and the screen are different, press
**No match? Scan again**. The button scans the cube again at this size, as the
cube is now, and solves it from there. The clock does not stop.

## Reviewing it

Press **Review the solution** on the solved screen, or on a finished row in
History. The screen opens the whole solution for a cube of any size. It groups
the turns by stage. Beside the turns, a cube shows the position at the turn that
you select.

<figure markdown="span">
  ![The review of a 5x5 solution shows the stages in a list on the right, each turn with its layer, and the cube drawn at the selected turn.](img/solution-big-middle-wide-light.webp#only-light){ loading=lazy }
  ![The review of a 5x5 solution shows the stages in a list on the right, each turn with its layer, and the cube drawn at the selected turn.](img/solution-big-middle-wide-dark.webp#only-dark){ loading=lazy }
  <figcaption>A review of a 5x5 in the middle of the solution.</figcaption>
</figure>

## What is not here yet

- **The camera follows a bigger cube less reliably.** Hold a side square to the
  camera, and the cube on the screen turns to match. The camera recognises a turn
  that you make in view and goes to the next turn, as for a 3x3. But the camera cannot see
  some turns. One is a layer that the side you show does not touch, for example
  a layer behind the front layer. Another is a turn that changes almost nothing
  on that side. For these turns, the screen says so, and you press **Next
  turn**. The camera reads a 4x4 as well as a 3x3. It reads a 5x5 and a 2x2 less
  often. Then you also press **Next turn**.
- **Sizes above 5.** The library solves bigger cubes, but the screen does not
  offer them yet.
- **The words.** Machine translation helped with the languages other than
  English. See [Settings](settings.md#language).

## Next

[Following the solution](solve.md), or back to [Scanning a cube](scan.md).
