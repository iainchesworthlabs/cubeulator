# Complete

> [!NOTE]
> **Status in 0.2.0-beta.4:** Partly built, as `CompleteScreen.qml`, reached
> from the solve screen's **Finish**: the bobbing solved cube, "Solved" with its
> underline, the turns and the time (the eyebrow and the method too, on the wide
> layout, headed `complete.method`), **Look at the solution again** (which opens the solution) and **Scan another
> cube**. Opening it marks the solve finished in History. Not built: **Done**,
> **The cube is not solved** and its sheet, the sound and the haptic pattern, and
> the `objectName`s of the table below (the app has `complete.stats`,
> `complete.review` and `complete.scanAnother`). Where it differs from this
> page: **Look at the solution again** is the primary button and **Scan a different cube**
> the secondary one; the cube is a fixed solved picture with white on top, not
> yellow on top as it was held; it still bobs, and the underline sweeps again
> and again, where the spec stills both; and the time shown is the clock that
> has run since the scan began (carried on from the time kept, for a solve
> carried on from History), not the first-to-last-turn time the spec asks for.

Lane: **solve** reaches it; the chrome is experience. Replaces
`CompleteScreen.qml`.

The end of a solve. It says so in one word, shows what it took, and
offers what people do next. When this was written nothing navigated here
and one of its two buttons did nothing; the last turn now does, and **Review
the solution** now opens the solution.

Entered from: the last turn of a solve, by itself.

## Layout

**Compact.** One column, 24 margin:

1. The cube, solved, in the height that is left (at least 120). Still:
   the bobbing of the current screen is removed for everyone.
2. The eyebrow, the word, and a 5 px `accent` underline 120 wide that
   sweeps in once over 900 ms (drawn at once with reduced motion).
3. Two figures side by side in a 2 px ruled box: turns, and time.
4. **Scan a different cube** (primary, full width), **Look at the solution again**
   (secondary, full width), **Done** (ghost).
5. **The cube is not solved** (ghost), on a line of its own.

**Short.** Two columns: the cube leading, the rest trailing with smaller
figures.

**Expanded.** Two panes, 5:7. Leading: `surface`, the cube centred, a rule
on its trailing edge. Trailing: the column, centred vertically, at most
620 wide, with the word at 4 rem and the three actions in a row.

## Parts

| part | component | string | objectName |
|---|---|---|---|
| Cube | The solve lane's cube view, solved, yellow on top as it was held. Decorative | - | `complete.cube` |
| Eyebrow | eyebrow | `complete.eyebrow` | `complete.eyebrow` |
| The word | `display`, heading level 1 | `complete.title` | `complete.title` |
| Turns | A label in eyebrow style (`inkSecondary`) over a `numeralLarge` figure | `complete.turns` | `complete.turns` |
| Time | The same. Minutes and seconds, formatted by the locale; always left to right | `complete.time` | `complete.time` |
| Method | The same, wide layout only: the name of the method the cube was solved by. The design drops it; the app has it | `complete.method`, `solve.method.beginner`, `solve.method.intermediate`, `solve.method.advanced` | - |
| Scan a different cube | button, primary, thumb, block, trailing chevron | `complete.scanAnother` | `complete.scanAnother` |
| Look at the solution again | button, secondary, block, trailing chevron | `complete.review` | `complete.review` |
| Done | button, ghost | `common.done` | `complete.done` |
| The cube is not solved | button, ghost | `complete.notSolved` | `complete.notSolved` |
| Not-solved sheet | sheet | `complete.notSolved.title`, `complete.notSolved.body`, `solve.lost.rescan`, `common.close` | `complete.notSolvedSheet` |

"Method: Beginner" is dropped from here. The method is named once, in
**Look at the solution again**, for the people who want to know.

**Time** is from the first turn to the last, not counting time spent
paused, in the background or in the menu. It is how long the person spent
turning, which is the figure they would guess.

A screen reader hears, on entry: the word, then "62 turns", then the time
as a duration ("12 minutes 40 seconds").

Sound and haptics: three rising notes; a success pattern.

The solve is added to History, marked finished, when this screen opens.

## States

### `complete.default`

- **Scan a different cube**: to `permission.ask` or `scan.starting`.
- **Look at the solution again**: to `solution.overview`.
- **Done**, and back: to Home. Back never returns into the finished solve.
- **The cube is not solved**: to `complete.not-solved`.

The app cannot see the real cube, so it cannot know the cube is solved;
it knows only that every turn was advanced. "Solved" describes the
picture. The last button is there for when the cube in the hand
disagrees.

### `complete.not-solved`

A sheet: `complete.notSolved.title`, `complete.notSolved.body`.

- **Scan the cube again** (primary): to the scan. The new solve starts
  from wherever the cube now is.
- **Close**: back to `complete.default`.

It blames a turn, not the person, and it does not ask them to work out
which.
