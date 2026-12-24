# History

**History** on the start screen shows a list of the cubes that you solved on this
device. The newest is first. From this list, you can also continue a solve that is
not complete.

<figure markdown="span">
  ![The History screen shows 2 rows: one unfinished at turn 3 of 96 and one completed in 98 turns. Each row has a delete button.](img/history-wide-light.webp#only-light){ loading=lazy }
  ![The History screen shows 2 rows: one unfinished at turn 3 of 96 and one completed in 98 turns. Each row has a delete button.](img/history-wide-dark.webp#only-dark){ loading=lazy }
  <figcaption>The list shows 2 solves. One is in progress and one is complete.</figcaption>
</figure>

Each row shows a small picture of the cube as the scan read it, and the time when
you started. A completed row shows the number of turns and the time of the solve
(*98 turns · 00:10*). A row that is not complete shows *Unfinished · turn 3 of
96*.

## Functions of a row { #what-a-row-does }

- **The newest unfinished solve** continues from its last turn. The start screen
  also shows it, on an **Unfinished solve** card. Cubeulator first asks if your
  cube [agrees with the picture](solve.md#leaving-a-solve). The camera is off for this
  solve, because it has no scan to compare with the solution. Use **Next turn**
  and **Previous** to go through the turns. If the cube and the solution do not
  agree, scan the cube again.
- **All the other rows** open the solution. You can look at the turns again. See
  [Look at the solution again](solve.md#reviewing-the-solution).
- **The cross** on a row deletes that solve. Cubeulator shows a question first.
- **Clear history** at the top deletes all the solves. Cubeulator shows a
  question first, with the number of solves that it will delete.
- **Back** (or <kbd>Esc</kbd>) goes back to the start screen.

Cubeulator adds a solve to the list when you make its first move. The solve is
complete when the solved screen opens. If you scan a different cube before that,
the unfinished solve stays in the list and Cubeulator starts a new solve. You can
continue only the newest unfinished solve.

<figure markdown="span">
  ![The History screen with no solves shows a short message and a Scan a cube button.](img/history-empty-wide-light.webp){ loading=lazy }
  <figcaption>The History screen before you solve a cube.</figcaption>
</figure>

## Turn the history off { #turning-it-off }

**Settings > History > Keep a history of solves** is on by default. If you turn
it off, Cubeulator does not add new solves to the list. It does not delete the
solves that are there. To delete them, use **Clear history**, here or in
Settings. When the setting is off, the History screen shows *History is off* and
**Open Settings**.

## Data that the app keeps { #what-is-kept }

For each solve, Cubeulator keeps these items:

- the start time of the solve
- the colours of the cube as the scan read them: 54 for a 3x3, and 6 times the
  square of the size for a different size
- the number of the last turn that you did
- the total number of turns
- the time of the solve.

**Cubeulator does not keep pictures.** It does not store the solution of a 3x3.
It calculates the solution again from the cube, and the answer is the same.

Cubeulator stores the solution of a larger cube. Thus, when you continue a solve,
it uses the same solution as before. If a newer version of Cubeulator can find a
shorter solution, the stored solution stays the same. Cubeulator keeps the newest
100 solves.

The history is a file on your device, `solve-history.json`, in the data folder
of the app. [Privacy](../privacy.md#what-is-kept) gives the location of this
folder. Cubeulator does not send the history.

## Next

[Settings and shortcuts](settings.md).
