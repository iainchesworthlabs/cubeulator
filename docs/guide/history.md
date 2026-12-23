# Past solves

**History** on the start screen lists the cubes you solved on this device,
newest first. It is also the way back to a solve that you left in the middle.

<figure markdown="span">
  ![The History screen shows 2 rows: one unfinished at turn 3 of 96 and one finished in 98 turns. Each row has a delete button.](img/history-wide-light.webp#only-light){ loading=lazy }
  ![The History screen shows 2 rows: one unfinished at turn 3 of 96 and one finished in 98 turns. Each row has a delete button.](img/history-wide-dark.webp#only-dark){ loading=lazy }
  <figcaption>The list shows 2 solves. One is in the middle and one is finished.</figcaption>
</figure>

Each row shows a small picture of the cube as the scan read it, and when you
started. A finished row shows how many turns the solve took and how long it
took (*98 turns · 00:10*). An unfinished row shows *Unfinished · turn 3 of 96*.

## What a row does

- **The newest unfinished solve** continues from the turn it reached. The
  start screen also offers it, on an **Unfinished solve** card. Cubeulator
  first asks if your cube [matches the picture](solve.md). The
  camera is off for this solve. In this session you did not scan the cube, so
  the camera has no scan to compare with the solution. Use **Next turn** and
  **Previous** to go through the turns. If the cube and the solution do not
  agree, scan the cube again.
- **Any other row** is a finished solve, or an unfinished solve that you left
  when you scanned another cube. It opens the solution. You can look at the
  turns again. See [Reviewing the solution](solve.md#reviewing-the-solution).
- **The cross** on a row deletes that solve. Cubeulator asks you first.
- **Clear history** at the top deletes all the solves. Cubeulator asks you
  first and shows how many solves it will delete.
- **Back** (or <kbd>Esc</kbd>) returns to the start screen.

Cubeulator adds a solve to the list when you make its first move. It marks the
solve as finished when the solved screen opens. If you scan another cube while
a solve is unfinished, the unfinished solve stays in the list and Cubeulator
starts a new solve. You can continue only the newest unfinished solve.

<figure markdown="span">
  ![The History screen with no solves shows the words "No solves yet" and a Scan a cube button.](img/history-empty-wide-light.webp){ loading=lazy }
  <figcaption>The History screen before you solve a cube.</figcaption>
</figure>

## Turning it off

**Settings > History > Keep a history of solves** is on by default. If you turn
it off, Cubeulator does not add new solves to the list. It does not delete the
solves that are there. To delete them, use **Clear history**, here or in
Settings. When the setting is off, the History screen says *History is off* and
shows **Open Settings**.

## What is kept

For each solve, Cubeulator keeps these items:

- when the solve started
- the cube as the scan read it: its colours, 54 for a 3x3 and 6 times the size
  squared for another size
- the turn you reached
- the number of turns
- the time the solve took

**Cubeulator never keeps a picture.** It does not store the solution of a 3x3.
It finds the solution again from the cube, and the answer is the same.

Cubeulator does store the solution of a bigger cube. So a solve that you carry
on later uses the same solution that you followed before. A newer version of
Cubeulator can find a shorter way, and the stored solution stays the same.
Cubeulator keeps the newest 100 solves.

The history is a file on your device, `solve-history.json`, in the data folder
of the app. [Privacy](../privacy.md#what-is-kept) says where this folder is.
Cubeulator does not send anything anywhere.

## Next

[Settings and shortcuts](settings.md).
