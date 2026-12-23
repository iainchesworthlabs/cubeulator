# Different size of cube

Cubeulator solves a 2x2, 4x4 or 5x5. It also solves a 3x3 that you type and do
not scan. Type the scramble of the cube, or paint its colours.

Cubeulator calculates the solution and shows it as it does for a 3x3. The screen
shows a 3D cube of the correct size, the layer to turn, and one move at a time.
The layer to turn moves a small distance. The camera can also read these sizes.
See *Scan it as an alternative* below. The camera gives the most satisfactory
results with a 3x3.

<figure markdown="span">
  ![The screen for a different size of cube shows the sizes 2x2 to 5x5 with 5x5 selected, and a scramble in the box.](img/entry-wide-light.webp#only-light){ loading=lazy }
  ![The screen for a different size of cube shows the sizes 2x2 to 5x5 with 5x5 selected, and a scramble in the box.](img/entry-wide-dark.webp#only-dark){ loading=lazy }
  <figcaption>Select a size. Then type the scramble.</figcaption>
</figure>

## Two procedures { #two-ways-to-give-it-the-cube }

Select **Different size of cube** on the start screen. Then select a size from 2x2
to 5x5. Then do one of these:

- **Type the scramble.** Use this procedure if you scrambled a solved cube, or
  if a timer or a puzzle site gave you the scramble. Paste the scramble
  in the box. Press **Solve it** (or <kbd>Ctrl</kbd>+<kbd>Enter</kbd>).

    Write the moves in the same notation as those sites. Use `R U R' F2` for the
    sides. Put a number first for a layer in the middle of the cube. `2R` is the
    second layer from the right. `3L'` is the third layer from the left. `2-3R` is
    the second and third layers together.
    Use `w` for a wide turn (`Rw`, `3Rw`). Use `x y z` to turn the full cube.

    If a part of the scramble is not a move, the screen shows a message and selects
    that part. It does the same if a part names a layer that the cube does not have.
    If the box is empty, the screen shows *Type the scramble first.* Cubeulator does
    not accept a scramble that gives a solved cube. For that scramble, the screen
    shows *These moves do not change the cube.*

- **Enter the colours.** Use this procedure for a cube that has no scramble. Select
  **Enter colours by hand**. Paint one side at a time, as you see it from the
  front. The screen gives the position of each side on the cube. It counts the
  colours while you paint. It tells you which colour has too many or not
  sufficient stickers.

    If a cube cannot have the colours, the screen tells you the type of fault. It
    also puts a line around a sticker of the piece with the fault. The faults are a
    twisted corner, a flipped edge and 2 stickers in each other's position. When
    Cubeulator can solve the cube, the **Solve** button becomes available.

<figure markdown="span">
  ![The screen for a different size of cube with 5x5 selected. The scramble box marks the letter Q in red, and the message tells you that it is not a move.](img/entry-error-wide-light.webp#only-light){ loading=lazy }
  ![The screen for a different size of cube with 5x5 selected. The scramble box marks the letter Q in red, and the message tells you that it is not a move.](img/entry-error-wide-dark.webp#only-dark){ loading=lazy }
  <figcaption>A scramble with a part that is not a move. The screen marks the
  part and shows a message.</figcaption>
</figure>

<figure markdown="span">
  ![The colours screen shows the top and front sides of a painted 4x4 and a drawing of the cube. It shows the number of stickers that have no colour. The buttons Redo and Solve are grey.](img/colours-wide-light.webp){ loading=lazy }
  <figcaption>The colours screen for a 4x4. The cube adjacent to the sides shows the
  colours that you painted.</figcaption>
</figure>

The button **Scan it as an alternative** is there for each size. We did tests of
the camera with larger cubes only on cubes that a program drew on a screen. We did no
tests with a larger cube in a hand. If the camera reads your cube incorrectly,
press **Examine the colours** to correct the errors.

## Do the solution { #following-it }

The solve screen is the same as for a 3x3, but it shows more data for a larger cube:

<figure markdown="span">
  ![The solve screen for a 5x5. A layer in the middle of the cube moves a small distance, and the move line names it: layer 2, quarter turn.](img/solve-big-middle-wide-light.webp#only-light){ loading=lazy }
  ![The solve screen for a 5x5. A layer in the middle of the cube moves a small distance, and the move line names it: layer 2, quarter turn.](img/solve-big-middle-wide-dark.webp#only-dark){ loading=lazy }
  <figcaption>A layer in the middle of a 5x5. The move line counts the layer from the
  side.</figcaption>
</figure>

- **The layer.** For a layer in the middle of the cube, the screen gives the
  layer in words. It counts from the side that gives the move its name: *Right ·
  layer 2 · quarter turn*. When 2 layers turn together, it shows *layers 1 to 2*.
  The layer that moves a small distance on the 3D cube is the layer to turn.
- **The stages.** Cubeulator first changes a cube that is larger than a 3x3 until
  you can solve it as a 3x3. It moves the centres into groups. Then it puts the
  edges together in pairs. Then it solves the cube as a 3x3, with the method that
  you selected.

    The list shows the stages that are necessary for this cube. For a 4x4 or a 6x6,
    one more short stage can be necessary first. This stage prevents a fault in the
    pairs.

- **Skip to the 3x3.** If you can do the centres and the edges without the app,
  press **Skip to the 3x3 stage**. The cube on the screen then changes to the 3x3
  that you get after those stages. Turn your cube until it agrees with that 3x3,
  or compare your cube with it.
- **The method** that you select (Beginner, Intermediate, Advanced) is for the
  last 3x3 stages. Thus, the screen shows it as **Method for the last stages**.
- **A long solution.** A 5x5 has more than 100 turns. You can do some turns,
  stop, and continue at a different time. [History](history.md) keeps your
  position.

The camera also looks at your turns here, if it can see them. See
[Limits](#what-is-not-here-yet). If your cube and the screen are different, press
**Is it different? Scan again**. The button scans the cube again at this size and
solves it from that position. The clock does not stop.

## Look at the solution again { #reviewing-it }

Press **Look at the solution again** on the solved screen, or on a completed row in
History. The screen opens the full solution for all sizes of cube. It shows the
turns in groups, with one group for each stage. Adjacent to the turns, a cube shows
the position at the turn that you select.

<figure markdown="span">
  ![The solution of a 5x5 shows the stages and each turn in a list on the right. A 3D cube shows the selected turn.](img/solution-big-middle-wide-light.webp#only-light){ loading=lazy }
  ![The solution of a 5x5 shows the stages and each turn in a list on the right. A 3D cube shows the selected turn.](img/solution-big-middle-wide-dark.webp#only-dark){ loading=lazy }
  <figcaption>The middle of the solution of a 5x5.</figcaption>
</figure>

## Limits { #what-is-not-here-yet }

- **The camera is less accurate with a larger cube.** Hold a side square to the
  camera, and the cube on the screen turns to agree with it. The camera identifies
  a turn that you make in view and goes to the next turn, as for a 3x3.

    But the camera cannot see some turns. One example is a layer that is not on the
    side that you show, such as a layer behind the front layer. A different example
    is a turn that makes almost no change on that side. For these turns, the screen
    tells you to press **Next turn**.

    The camera reads a 4x4 as accurately as a 3x3. It is less accurate with a 5x5
    and a 2x2. For those cubes, it is also necessary to press **Next turn**.

- **Sizes larger than 5.** The library solves larger cubes, but you cannot select
  them on the screen.
- **The words.** Machine translation helped to make the languages other than
  English. See [Settings](settings.md#language).

## Next

[The solve screen](solve.md), or back to [Scan a cube](scan.md).
