# Learn: a lesson

> [!NOTE]
> **Teaching mode, being built:** the lesson is built (`LessonScreen.qml`). What
> it leans on is not all there yet: Check, Help and Practise open empty panels.
> The design is in [the teaching mode design](../teaching/README.md), and the
> packages that build it in [its plan](../teaching/plan.md).

Lane: experience. One screen with which cube to use, what the lesson makes, shown
on the 3D cube, and its words ([the design](../teaching/README.md#inside-a-lesson)).
The words are in [the lessons](../teaching/lessons.md), written to
[the rules for a beginner](../teaching/lessons.md#how-we-write-for-a-beginner).

Entered from: a step of the path, **Start** or **Continue** beside it, and the
lesson before it once that is done. Check, Help, Practise and coming back open
over it ([check](check.md), [hint](hint.md), [drill](drill.md),
[comeback](comeback.md)).

At every moment it must be plain: which cube to use, what to do now, which way to
turn, whether it was done, and what the cube should look like at the end.

## Which cube

A band of colour across the top of the lesson, under the title, with a picture:

| the lesson is done on | colour | picture | says |
|---|---|---|---|
| The learner's own cube (every lesson but the first) | `accent` | a cube in a hand | **Use the cube in your hand** (**Use the 2x2 in your hand** in that course) |
| The cube on the screen (the turning in Look at your cube) | `detected` | a cube on a screen | **Use the cube on the screen** |

The picture jumps twice as the lesson opens (not with reduced motion). The
celebration after Look at your cube also says that a real cube is needed next.

## Layout

The same parts at every size, moved. Turning an iPad keeps the cube, the place
in the words and whatever is open.

**Narrow** (under 720 wide). Top to bottom: the band; the cube, about a quarter
of the height (120 to 320), with its caption; a line; the words, which scroll;
and the buttons, which do not. In a window under 600 tall the band keeps only its
first line. **Practice** and **It is done**, and under
them, at the very bottom and under the thumbs, **Help** and **Cube check**.
The trailing one of each pair is the wider.

**Wide, with room across** (the space beside the path is at least 560 wide and
wider than it is tall: an iPad on its side, a computer window). The path down
the leading side; the band across the rest; then the words, in the larger share
(58%, 380 to 640 wide), with the buttons at its foot; then the cube on
`surface`. The words have the most room because the cube is only looked at: the
turning is done on the one in the learner's hands.

**Wide, held upright.** The path down the leading side; beside it the band, the
cube and then the words, with the buttons at the foot.

## Look at your cube

Two pages, so that there is one thing to do at a time. Neither makes anything, so
neither has a caption, Check, Help or Practise.

1. **The pieces.** No band and no cube: centre, edge and corner, each with a
   drawing of one lifted out and a line about it, and **Try some turns**.
2. **The turning** (`TurnPractice.qml`), one column: what to do; the cube; the
   buttons for the top and the right side, which are always on show: two by two,
   or in one row in a short window with room across (a computer's at its opening
   size). Under 400 tall the card keeps only the turn.

The turning asks for one turn at a time: "Turn the top layer to the left", then
"Turn the right side up". The sentence is on the card and on its button, which is
red, and the layer leans the way it goes with a red arrow along it. Every turn in
teaching mode is said that way
([How we say a turn](../teaching/lessons.md#how-we-say-a-turn)).

Any other turn is said to be wrong ("That is the incorrect direction.", or "That is the wrong side. You turned the
left side."), with **Undo**, and the arrow and the leaning layer now show the way
back. Nothing else counts until the cube is back where it was, whether by Undo or
by turning it back. So taking back a wrong turn is never mistaken for making a
right one. When both are made, the card says so for a moment before the
celebration.

The first lesson of the 2x2 is one page: its corner, drawn, and three lines.

## The words

In this order, each only where the lesson has it: read aloud; that the lesson is
done; what will be made; the pieces; before and after (the white cross); a
drawing; why; the move to remember (its name, what it is for, for each Slide the upside-down T
that calls for it, a drawing of its turns, the turns in words and the memory
trick, with the turns listed one to a line); a warning; the numbered steps, one
action each, some with a drawing; the cases to look for; what to do when stuck; and what to watch out for. The 2x2's
last lesson has the 3x3's words under its own title. The arrow keys scroll them.

**The daisy** is taught by where the white is. After four steps come five cards,
each a drawing of one place the white sticker of an edge can be (facing the
learner on the right, on the left, at the top, at the bottom, or underneath) with
an arrow and what to turn, under the one rule that goes with all five: move a
petal out of the way first.

**The white cross** opens with the daisy the learner has beside the cross they
are to make, since the one is easy to take for the other; says that yellow stays
on top; and shows a cross whose side colours do not match, crossed out. Its two
hardest steps are drawn.

The drawings (`LessonArt`) say nothing to a screen reader, so each is beside the
words that say what it shows. In the 2x2 course they are drawn on a 2x2. Read
aloud says the same words in the same order, with which cube to pick up after the
title.

## Cube words

What the words in the lessons mean (`CubeWords.qml`). The names of the moves
(the Lift, the Slide) are this course's own, so a learner cannot look them up
anywhere else, and one who scrolled past a move's card meets only its name in the
steps and in Practise.

**Cube words** is in the top bar, and so over Check, Help and Practise as well.
**Show this move** is under the step that first names a move. The path has
**Cube words** under the course switch. All of them open one page over the whole
window, 640 wide at most, and closing it leaves everything beneath as it was.

In order: the moves the lesson uses (the Door with the Lift, which is inside it);
the parts of the cube; and the other moves of the course on show. The first
lessons, and the path, have the parts first and then all the moves. A move has the
card the lesson gives it (`MoveCard.qml`): its name, what it is for, its turns and
its trick. The 2x2 course leaves out what a 2x2 does not have. Up and Down scroll
it, and Tab stays in it.

## The cube

The cube as the lesson leaves it, with the stickers that do not matter grey. It
is seen from where that shows: from underneath for the white cross, the white
corners and the 2x2's white side, and the caption says so. Drag it to look
round; let go and it comes back. Once Tab has reached it, the arrow keys turn it.

In the turning it is a cube the learner turns (`TurnableCube`: by dragging, with
the buttons under it, or by the keys U D L R F B, which work from anywhere on the
lesson, Shift for the other way).

## Back

Back in the top bar, Esc, Android's back and the browser's back all do the same,
and nothing is a dead end: a panel closes; from the turning they go to the
pieces; otherwise they go to the path. The top bar is above whatever a panel
draws, and if what had the keyboard inside a panel goes away, the screen takes it
so that Esc still works.

## Parts

| part | component | string | objectName |
|---|---|---|---|
| Back | icon button. Closes a panel that is open over the lesson first | `common.back` | `lesson.back` |
| Title | top bar title | `learn.lesson.*` | `lesson.title` |
| The path (wide) | as on [the path](learn.md), with the open lesson marked | `learn.course.cube3`, `learn.course.cube2`, `learn.path.*` | `lesson.path`; each `lesson.row1` and so on |
| Which cube | the band | `learn.lesson.useScreen`, `learn.lesson.useScreenLine`, `learn.lesson.useOwn`, `learn.lesson.useOwn2`, `learn.lesson.useOwnLine` | `lesson.whichCube` |
| Cube | the 3D cube | `learn.lesson.cubeName` | `lesson.cube` |
| Caption | under the cube | `learn.lesson.goal`, `learn.lesson.goalUnderneath` | `lesson.caption` |
| Read aloud | speaker button, only where the device has a voice | `learn.speak.*` | `lesson.speak` |
| Done already | tick and a line | `learn.lesson.ticked` | `lesson.ticked` |
| Headings | eyebrow | `learn.lesson.why`, `learn.lesson.move`, `learn.lesson.haveAGo`, `learn.lesson.slip` | - |
| The move | a card for each: name, what it is for, drawings, turns and trick | `learn.pattern.*` | `lesson.pattern.lift` and so on |
| Cube words | button, ghost, in the top bar | `learn.words.title` | `lesson.cubeWords` |
| Show this move | button, secondary, under the first step that names a move | `learn.words.whatMove` | `lesson.whatMove` |
| The page of words | a panel over the window: headings, the moves and the parts | `learn.words.*`, `learn.pattern.*`, `learn.lesson.meet3.*` | `words.sheet`, `words.page`; `words.pattern.lift`, `words.word.edge` and so on |
| Its buttons | Close; read aloud | `common.close`, `learn.speak.*` | `words.close`, `words.speak` |
| Drawings | 180 square; a case 104 to 144; the turns as many across as can be seen, four at most | - | `lesson.art.daisy` and so on |
| Try some turns | button, primary, under the pieces | `learn.lesson.meet3.tryIt` | `lesson.try` |
| The three pieces | button, ghost, on the turning page | `learn.lesson.meet3.pieces` | `lesson.pieces` |
| What to turn | a card: which turn of how many, what has just happened, the turn, how to make it | `learn.lesson.try.*`, `learn.say.*` | `lesson.practice.card`, `lesson.practice.head` |
| Its speaker | reads the card | `learn.speak.*` | `lesson.practice.speak` |
| Undo | button, primary, after a turn that was not asked for | `learn.lesson.try.undo` | `lesson.undo` |
| The cube to turn | `TurnableCube`, with an arrow for the turn | `learn.cube.*` | `lesson.turnable` |
| Its turns | buttons for the top and the right side | `learn.say.*` | `learn.cube.turn.U1` and so on |
| Practice | button, ghost | `learn.drill.title` | `lesson.drill` |
| It is done | button, secondary (primary in the 2x2's first lesson). Ticks the lesson | `learn.lesson.iveDoneIt` | `lesson.done` |
| Next lesson | button, where It is done was, once the lesson is done | `learn.lesson.next` | `lesson.next` |
| Help | button, secondary | `common.help` | `lesson.help` |
| Cube check | button, primary | `learn.check.title` | `lesson.check` |
| Celebration | drawing, heading and a line | `learn.lesson.wellDone`, `learn.lesson.finished`, `learn.lesson.nextOwnCube`, `learn.course.*` | `lesson.celebration` |
| On to the next | button, primary, naming it | `learn.lesson.nextNamed` | `lesson.celebrate.next` |
| The other course | button, primary, when a course is finished | `learn.course.tryCube2`, `learn.course.tryCube3` | `lesson.celebrate.otherCourse` |
| All lessons | button | `learn.lesson.toPath` | `lesson.celebrate.path` |

## States

### `lesson.default`

Which cube, the goal, the words and the buttons, for a lesson not yet done.
**Cube check**, **Help** and **Practice** open their panel over the
lesson, under the top bar and beside the path; the lesson underneath cannot be
pressed until it is closed. Back: closes a panel, and otherwise goes to the path.

### `lesson.words`

[Cube words](#cube-words) is open over the lesson. Back, Esc, **Close** and a
press outside close it, and only it: a panel that was up is still up.

### `lesson.meet`

The first lesson of a course: its pieces. In the 3x3's, **Try some turns**; in
the 2x2's, **It is done**.

### `lesson.turning`

The turning in the 3x3's first lesson: one turn asked for, the cube and its
buttons. Both turns, or **It is done**, tick the lesson. A turn that was not
asked for puts up **Undo** until it is taken back. Back: to the pieces.

### `lesson.ticked`

A lesson already done says so, and **Next lesson** is where **It is done**
was: it goes to the next lesson of the course that is not done, going round to
the start. It is not there when every one is done.

### `lesson.celebrating`

A lesson has just been ticked for the first time, by **It is done**, by the
two turns, or by a check (which calls `Learn.tick`: the celebration comes up
once its panel is closed). Its drawing bursts open once; with reduced motion it
is a still picture. A screen reader is told. **Next:**
and the lesson's name goes on; **All lessons** and Back go to the path.

### `lesson.course-done`

The tick that finishes a course gets a bigger one, with the course's own heading
and **Try the 2x2** (or the 3x3), unless that is done too.
