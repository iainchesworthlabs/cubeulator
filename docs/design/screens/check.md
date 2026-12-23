# Learn: check my cube

> [!NOTE]
> **Teaching mode, being built:** the check is built (`CheckPanel.qml`). Its
> offers of help open panels that are still empty, and the speaker button shows
> only once read aloud has a voice. The design is in
> [the teaching mode design](../teaching/README.md), and the packages that build
> it in [its plan](../teaching/plan.md).

Lane: scan. The learner shows the camera their cube and the app says how they got
on ([the design](../teaching/README.md#check-my-cube)).

Entered from: **Cube check** on a lesson. It is a panel over the lesson, under
the top bar.

## There is always a way back

Whatever the camera is doing, **Back to the lesson** is on the screen (when the
lesson is done, **Continue** is that button). Back in the top bar, Esc and the
system's back do the same. Nobody is held here by a camera that cannot see their
cube.

## The words

For someone of about eight who has never solved a cube: short sentences, one
thing to do in each, everyday words. "Your cube" is the one in their hand; "the
picture" is the one on the screen. Anything that goes wrong says what to do
about it.

## Layout

**While the camera looks.** Narrow: the camera takes over, with what to do and
what to do if nothing happens written on it, and under it how many of the six
sides have been seen, **It is done** and **Back to the lesson**. Wide, with room
across: the camera, and beside it the same words, what the lesson makes on a 3D
cube, and the buttons. Wide, held upright: the camera above, the rest below it.

**With an answer.** The camera goes off. Narrow: the 3D cube above, the words
below it, the buttons at the bottom under the thumbs. Wide: the words and buttons
in a column, with a large cube beside them. **Couldn't see** has no cube.

**The dots on the camera.** Yellow while a side is only seen, green while it
counts. Where the device asks for no colour alone, a ring and then a full dot.

## What it looks for

Every check is a full six-side scan, which needs no taps. Some 2x2 cubes show six
sides that fit more than one cube, so their scan does not finish on its own. The
check answers as soon as every cube the sides could be gets the same verdict.
Where those cubes differ by more than which way they are held, there is no one
cube to show: the answer stands, and the picture is of what the lesson makes.

Where the light leaves the camera unsure which colour is which (a 2x2's red and
orange under a lamp, say), the cube in the hand may be one with those two the
other way round, so the check judges nothing. It goes on asking for two sides at
once, which can settle it, and then says that some colours looked the same.

The check says it could not see after half a minute without a side read, or 45
seconds without getting any further. Pieces of what it says are asked for by
corner and colour ("Show the camera the corner that is white, red and green").

## The cube in an answer

The learner's own cube, with yellow on top, turned so that what matters is in
view (from underneath, if that is where it is). What matters is in full colour
and the rest grey, but for a 3x3's centres, in soft colour to find one's way by
(a 2x2, with none, keeps a trace of colour all over). Under it, in words, which piece is lit ("The bright piece is
white and red.") and how to hold the cube in the hand to match, so that nothing
rests on colour alone. Drag it to look round.

## What it says

By lesson, and in the words of `learn.check.*`:

| answer | heading | then |
|---|---|---|
| Done | You did it! | What they made: "You made the white cross. Good work!" |
| Nearly | Almost done! | How much is left ("One more white corner is necessary."), and where to look. Or that a piece is in the wrong place: "Move it out. Then put it in again." |
| Nearly, but the whole cube was turned (last lesson) | Almost done! | "You turned your full cube. Turn only the top layer." and "This is not a problem. Do you want to see how to correct it?" No count of corners: the lower layers look broken too |
| Something earlier broke, one or two pieces | A part came apart | What came undone, and "This is not a problem. Do you want to see how to correct it?" |
| Something earlier broke, more than that | Do a different step first | That the cube needs some other steps first, and which lesson to start with |
| Couldn't see | The camera did not see your cube | What to change ("Go to a bright area."), and "Did you do it? Press It is done." |

## Parts

| part | component | string | objectName |
|---|---|---|---|
| Cube check | button on the lesson | `learn.check.title` | `lesson.check` |
| Camera | the picture, with a dot on each sticker found | `scan.a11y.preview` | `check.camera` |
| What to do | under the heading while it looks, with what to do if nothing happens | `learn.check.looking.*` | `check.guidance` |
| Sides seen | a count, and six places filled as sides are read | `learn.check.looking.sides`, `scan.a11y.chipEmpty`, `scan.a11y.chipRead` | `check.sides` |
| What the lesson makes (wide) | 3D cube, as on the lesson, with its caption | `learn.lesson.goal`, `learn.lesson.goalUnderneath` | `check.goal` |
| The cube | 3D cube, with the answer | `learn.check.cube.*` | `check.cube` |
| Which piece, and how to hold it | under the cube | `learn.check.cube.*` | `check.piece`, `check.hold` |
| Heading | - | `learn.check.done.title`, `learn.check.nearly.title`, `learn.check.broke.title`, `learn.check.notReady.title`, `learn.check.unseen.title` | `check.heading` |
| Answer | what the app says | `learn.check.*` | `check.message`, `check.more` |
| Read aloud | speaker button, only where the device has a voice | `learn.speak.*` | `check.speak` |
| It is done | button, while looking and when it couldn't see. Ticks the lesson | `learn.lesson.iveDoneIt` | `check.iveDoneIt` |
| Continue | button, primary, when done | `common.carryOn` | `check.carryOn` |
| Back to the lesson | button, in every state but done. Primary when nearly | `learn.check.back` | `check.back` |
| Help me | button, when nearly. Opens help | `learn.check.helpMe` | `check.help` |
| Show how to correct it | button, primary, when something came undone or the whole cube was turned. Opens help | `learn.check.putItBack` | `check.putItBack` |
| Show how to prepare | button, primary, when not ready. Opens coming back | `learn.check.getReady` | `check.getReady` |
| Check again | button, when nearly or something came undone | `learn.check.again` | `check.again` |
| Try again | button, primary, when it couldn't see | `common.tryAgain` | `check.tryAgain` |

## States

### `check.looking`

The camera is on and reading. It says what to do next, and asks for a corner when
six sides could be more than one cube. **It is done** and **Back to the lesson**
are there all along.

### `check.done`

The lesson is ticked there and then. **Continue** goes back to the lesson, which
celebrates a lesson done for the first time and offers the next.

### `check.nearly`

Says what is left, and lights up that piece. **Back to the lesson** goes back to
it; **Help me** opens help.

In the last lesson, a learner who turned the whole cube round instead of its top
is told so, and **Show how to correct it** is the button to press.

### `check.earlier-broke`

Says what came undone and lights the piece to start with. With one or two pieces
out it offers to help fix it (help); with more, the cube has not got this far,
and it offers to get it ready (coming back).

### `check.unseen`

The camera saw no cube, or only some of its sides, or sides that make no cube, or
sides whose colours it could not be sure of, or would not start, or was not
allowed. Each says what to do about it, and offers **Try again**, **It is done** and **Back to the lesson**.
