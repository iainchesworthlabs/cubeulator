# Should "Check my cube" ask for only the sides a lesson needs?

**Asked:** 2026-12-10. **Closed:** 2026-12-10. **By:** an agent working for the
maintainer, as package P7 of [teaching mode](../design/teaching/plan.md).

## Recommendation: always scan all six sides

Make every check the full six-side scan the app already has. Do not build the
version that asks for only some sides.

- **It would often read the colours wrong.** It relies on colours learned at an
  earlier check still being right. The app closes the camera between checks, and
  on recordings of a real cube, colours learned in one recording read only
  **56%** of another recording's sides without a mistake. Colours learned in the
  same recording read **100%** (214 of 214). A full scan learns the colours
  afresh every time.
- **It would save little.** To be sure a 3x3 lesson is finished, with nothing
  underneath broken, a check has to see **4 of the 6 sides** for the white cross
  and the white corners, and **5 of 6** for every lesson after them. That saves
  about 3 to 4 seconds of a 15 second scan.
- **It would ask more of the learner:** named sides, one after another, instead
  of "show me your cube, any way you like".
- **On a 2x2 the app cannot tell which side it is looking at.** There are no
  centres.

The full scan needs one thing done before it will work in lessons: as it stands
it can **never finish on a solved 2x2**, which is how the 2x2 course ends. See
[What the check should do](#what-the-check-should-do).

## What was tried

`cube_teach_partial_check` (`tools/teach_partial_check/`), against
`feature/teaching-mode` at `170bdbe`.

**Which sides have to be seen** (`sides`). For each of the 11 lessons that make
something, 2,000 made-up learners: a scramble, the engine's own steps up to and
through the lesson, and then the cube as they might hold it up. Finished;
stopped part way or in the middle of a pattern; a turn skipped, reversed,
doubled or made with the wrong layer; a step done with the cube held a side
round, with the other hand or without lining up first; a layer knocked; a
pattern too many; never started. About 28,000 cubes a lesson, judged by
`teach::check`. For each cube and each of the 63 sets of sides, the tool
considers every cube a person could hold that shows those stickers there. If all
of them are finished, those sides **prove** Done. (Its model of the pieces agreed
with the engine on every whole cube.)

**How well one side reads** (`footage`). Eight recorded scans of a real 3x3 from
the private corpus: `s01` to `s04-daylight-backlit` and `live-demo-p6-retry`,
which have a `truth.txt`, and `live-demo-p6`, `20261014-205925-474` and
`20261014-200334-866`, which do not. Every stretch of eight steady reads of a
side (what the scan asks for before it counts one) was read again, each sticker
taken to be whichever of six learned colours it is nearest, as the solve
screen's watch mode does (`stickers_off`).

## What it found

### Sides needed to prove a lesson finished

| lesson | sides needed | a finished cube, on average |
| --- | --- | ---: |
| 3x3 daisy | the top alone for three cubes in four, else up to 5 | 1.8 |
| 3x3 white cross | 4: the bottom and three round it | 4.0 |
| 3x3 white corners | 4: the bottom and three round it | 4.0 |
| 3x3 middle layer | 5 (4 will do for one cube in eight) | 4.9 |
| 3x3 yellow cross | 5 | 5.0 |
| 3x3 match the edges | 5 | 5.0 |
| 3x3 corners in their places | 5 | 5.0 |
| 3x3 twist the corners | 5 | 5.0 |
| 2x2 white side | 3 | 3.0 |
| 2x2 corners in their places | 3 or 4 | 3.7 |
| 2x2 twist the corners | 3 | 3.0 |

The two "Meet" lessons make nothing to check.

A check that looks at less and takes the rest on trust says **Done** to cubes
that are not:

| a check that looks only at | calls this many unfinished cubes Done |
| --- | ---: |
| the bottom, for the white cross | 9.0% |
| the bottom, for the white corners | 2.2% |
| the top, for the yellow cross | 2.1% |
| the top, for twisting the corners | 8.1% (2x2: 6.4%) |
| the best three sides, for matching the edges | 4.0% (a quarter of those who used the wrong hand) |

With the best **four** sides taken on trust, no false Done turned up in any 3x3
lesson after the daisy. So a check content with "nothing I saw was wrong" could
stop at four sides rather than five. That would not change the recommendation:
the colours would still be the problem.

**Nearly** and **Something earlier broke** save less. One or two sides usually
show that a cube is not finished (1.0 to 2.1 on average), but saying which of the
two it is takes up to 4.2, and knowing which piece to light takes 4.0 to 4.9.
Help needs the whole cube as well.

**Which way up.** The camera cannot tell which way up a side was held, and a
check should not assume it. Shown one side turned round, a check that assumed
"yellow on top" turned down most finished cubes short of a solved one, though it
never passed an unfinished one. Allowing for all four ways up, the same sides
still prove 94% to 100% of finished 3x3 cubes, and 80% for the 2x2 white side.

### Reading one side with colours already known

Over the five recordings with a truth:

| colours learned from | reads | sides with every sticker right | centre read wrong |
| --- | ---: | ---: | ---: |
| the same recording | 214 | **100%** | 0% |
| the same recording, frames after its scan had finished only | 110 | 100% | 0% |
| the same recording, one frame at a time | 1,933 | 96.8% | 0.2% |
| another recording | 856 | **56%** | 16% |

A wrong centre means the app takes the side for a different one.

It does not take a different day or a lamp. `s01` to `s04` were recorded in the
same daylight within eight minutes. Three of them read each other perfectly.
`s03` started 23 seconds before `s04`, yet its colours read only 14% of `s04`'s
sides right, and `s04`'s read 43% of `s03`'s: white measured b\* = +10 in one
and -1 in the other. The camera had settled somewhere else when it was started
again. The app locks the exposure each time it opens the camera
(`DirectScan::start`), and closing a lesson's panel closes the camera.

Letting the check adjust the learned colours to the five sides it had been shown
helped, but not enough: all 45 stickers came out right in 53% of tries, up from
35%.

Within one recording the reading is excellent. If the camera stayed open from
one check to the next, this objection might fall away; nothing recorded shows
that either way.

### Seconds saved

In the five recordings with a truth, the whole cube was read after 10.6 to 16.7
seconds (middle value 14.5). Stopping at the fourth side would have saved 3.8 to
5.3 seconds (4.4), at the fifth 1.8 to 3.0 (2.7). That is the maintainer turning
the cube however it came. Finding a named side would be slower.

### The full scan on a lesson's cubes

The app's own `SideScan`, given the six sides of the same kinds of cube, read
without a mistake and never two sides at once (63 to 158 finished cubes a
lesson). It never came back with a cube that had the wrong verdict.

| finished cube of | read from six sides | asks to be shown a corner | never gets six sides |
| --- | ---: | ---: | ---: |
| any 3x3 lesson | 87 to 100% | 0 to 13% | 0% |
| 2x2 white side | 59% | 36% | 5% |
| 2x2 corners in their places | 32% | 47% | 21% |
| 2x2 twist the corners (a solved cube) | **0%** | 100% | 0% |

Two things go wrong on a 2x2:

- **A solved 2x2 is never read.** After every pair of neighbouring sides has
  also been shown at once, 8 cubes still fit every view equally: among them are
  turned copies of one cube, which no view can tell apart. (A scrambled 2x2 that
  six sides left open was settled by the same views.)
- **Two sides that look alike are taken for one**, and the scan waits for a
  sixth that never comes.

Real 2x2s are harder again: with today's code a cube came out of 13 of the 43
recorded 2x2 sessions (`cube_scan board`; they have no truth, and some were
short trials).

## What the check should do

For package P8:

1. Every check is a scan (`useLessonCamera("scan")`), then `teach::check` on
   `LessonCamera`'s cube. A 3x3 needs nothing more.
2. **Answer as soon as every cube the six sides could make has the same
   verdict**, without waiting for the scan to settle on one. On a 2x2 that was
   so for 98 to 100% of the cubes that would have been asked for a corner,
   every solved one among them. (On a 3x3 it helps less: 0 to 47% by lesson.)
   The scan does not hand its candidates over today. `SideScan::diagnose()` has
   the named sides, from which `nxn::assemble_all_scanned_sides` makes them; drop
   the mirror images (those for which `nxn::standard_renamings` does not include
   "no change") and run `teach::check` on the rest. If none is left, the colours
   were named wrongly: leave it to the scan, which repairs that itself. Getting
   at all this through `DirectScan` is a change to the shared scanner, so the
   coordinator's.
3. On a 2x2, expect the scan sometimes not to finish, and have **I've done it**
   in reach.

The design page's "Check my cube" still describes the partial check, with the
full scan as the fallback. The fallback is the thing to build.

### Since: the solve scan leaves mirror images out

*2026-12-10.* The solve scan now drops the mirror images of a 2x2 too, and counts
a cube the sides fit several ways up as one, so a solved 2x2 is read. It does
this only where it is sure of the colour names: the orange measures lighter and
yellower than the red, the yellow yellower than the orange and stronger than the
white, the green yellower than the blue, and no sticker sits near a second
colour. Otherwise it asks, as before.

The test is needed. A 2x2 whose red and orange are named the wrong way round is
a mirror image under those names, and where its sides also make a real cube,
that cube is not the one in the hand. Six sides of made-up reads through
`SideScan`, 4,000 cubes to a row (half scrambled, half 0 to 6 turns from
solved), counting a cube read and a **wrong** cube read:

| light and reads | before | always dropping mirrors | as built |
| --- | ---: | ---: | ---: |
| exact colours, even light | 1,919, none wrong | 2,703, none wrong | 2,703, none wrong |
| exact colours, warm lamp | 1,907, none wrong | 2,722, none wrong | 2,722, none wrong |
| noise on every sticker, warm lamp | 1,908, 8 wrong | 2,579, **25** wrong | 2,135, 8 wrong |
| a lamp that trades red and orange | 2,113, none wrong | 2,707, **45** wrong | 2,408, none wrong |
| one sticker read as another colour | 1,582, 81 wrong | 2,223, **87** wrong | 1,583, 81 wrong |
| two stickers, each read as the other's colour | 411, 376 wrong | 430, 392 wrong | 429, **392** wrong |

The last row is the limit: two stickers that each look exactly like the other's
colour are, to the camera, a good read of another cube. A scan like that mostly
came out wrong before; a few that used to ask now come out wrong too (376 of 411
read before, 392 of 429 now).

On the 43 recorded scans of a real 2x2, which have no truth to score against, a
cube came out of 13 instead of 12, the 12 unchanged, and three more were left
choosing between 2 cubes instead of 5.

### Since: the check asks again when unsure of the colours

*2026-12-11.* Check my cube's list of the cubes six sides could be, which Help
uses too, left the mirror images out whether or not the colour names were sure.
It could then be a list without the cube in the hand: 148 of 4,000 scans under
the lamp that trades red and orange. It now leaves them out only on the solve
scan's test. With one still in it there is nothing to judge, so Check my cube
goes on asking for two sides and then says that some colours looked the same, and
Help does the same. Under that lamp the real cube is now missing from no list.

4,155 checks of a 2x2 in each light, of the cubes a learner holds up
(`tools/teach_partial_check`), answered as the app answers them:

| light and reads | checks answered, before and now | wrong answers, before and now | Help took a wrong cube, before and now |
| --- | ---: | ---: | ---: |
| exact colours, even light | 3,952 and 3,952 | 0 and 0 | 0 and 0 |
| even light, noise on every sticker | 4,051 and 4,029 | 0 and 0 | 0 and 0 |
| warm lamp, noise on every sticker | 3,770 and 2,913 | 15 and 0 | 42 and 8 |
| a lamp that trades red and orange | 3,755 and 3,342 | 41 and 0 | 79 and 0 |
| lamps of any tint | 3,851 and 3,520 | 6 and 1 | 14 and 1 |
| one sticker read as another colour | 3,243 and 2,147 | 43 and 37 | 111 and 105 |

All but one of the wrong answers left, and all but one of Help's wrong cubes,
come from scans that finished on their own with the wrong cube, as the solve
screen's can. Refusing every list while unsure, mirror image in it or not, would
have saved that one and lost 362 answers.

## Not measured

- A check a few minutes after the scan with the camera left open.
- A person following "now show me the green side": whether they show the right
  one, which way up, and how long it takes.
- A child's hands, a stickerless cube, and how accurately a 2x2's side reads (no
  2x2 recording has a truth).
- The learners are made up. What the sides can *prove* does not depend on them;
  the false-Done percentages do.

To open the question again, the recordings needed are of **later checks**: start
the app with `CUBE_SCAN_RECORD_DIR` set ([recording format](../recording-format.md)),
scan a 3x3, leave the scan screen, turn a few layers, and scan it again; five
times over a quarter of an hour in daylight, and five in the evening by a lamp,
with a `truth.txt` in each folder. `footage` on those ten folders prints how well
each one's colours read each other's sides. Anything much under 99% means the
partial check stays unbuilt.

## Decision

Do not build the partial check. Every check is a full six-side scan.

## Where the code is

`tools/teach_partial_check/`, which came in with teaching mode. To repeat the
numbers:

```sh
cube_teach_partial_check sides 2000              # about a minute
cube_teach_partial_check footage <session-dir>...  # about two minutes for these eight
```
