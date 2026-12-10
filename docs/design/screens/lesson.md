# Learn: a lesson

> [!NOTE]
> **Teaching mode, being built:** the lesson is built (`LessonScreen.qml`). What
> it leans on is not all there yet: there is no voice for read aloud, and Check,
> Help and Practise open empty panels. The design is in
> [the teaching mode design](../teaching/README.md), and the packages that build
> it in [its plan](../teaching/plan.md).

Lane: experience. One screen with what the lesson makes, shown on the 3D cube,
and its words ([the design](../teaching/README.md#inside-a-lesson)). The words
are in [the lessons](../teaching/lessons.md).

Entered from: a step of the path, **Start** or **Carry on** beside it, and the
lesson before it once that is done. Check, Help, Practise and coming back open
over it ([check](check.md), [hint](hint.md), [drill](drill.md),
[comeback](comeback.md)).

## Layout

The same parts at every size, moved. Turning an iPad keeps the cube, the place
in the words and whatever is open.

**Narrow** (under 720 wide). Top to bottom: the cube, a third of the height
(150 to 360), with its caption; the words, which scroll; and the buttons, which
do not. **Practise this** and **I've done it**, and under them, at the very
bottom and under the thumbs, **Help** and **Check my cube**. The trailing one
of each pair is the wider.

**Wide, with room across** (the space beside the path is at least 560 wide and
wider than it is tall: an iPad on its side, a computer window). The path down
the leading side; then the words in a column 350 to 480 wide, with the buttons
at its foot; then the cube, large, on `surface`.

**Wide, held upright.** The path down the leading side; beside it the cube above
the words, with the buttons at the foot.

## The words

In this order, each only where the lesson has it: read aloud; that the lesson is
done; what will be made; why; the drawing; the move to remember (its name, for
each Slide the upside-down T that calls for it, a drawing of its turns, the turns
in words and the memory trick); a warning; the numbered steps, or for the yellow
cross the four shapes and what to do with each; the two turns of the first
lesson; what to do when stuck; the common slip. The 2x2's last lesson has the
3x3's words under its own title. The arrow keys scroll them.

The drawings (`LessonArt`) say nothing to a screen reader, so each is beside the
words that say what it shows. In the 2x2 course they are drawn on a 2x2.

## The cube

The cube as the lesson leaves it, with the stickers that do not matter grey. It
is seen from where that shows: from underneath for the white cross, the white
corners and the 2x2's white side, and the caption says so. Drag it to look
round; let go and it comes back. Once Tab has reached it, the arrow keys turn it.

In **Meet your cube** it is a cube the learner turns (`TurnableCube`: by
swiping, with its own buttons, or by the keys U D L R F B, which work from
anywhere on the lesson, Shift for the other way), and turning the top left and
the right side up finishes the lesson. It gets more room than a cube that is
only looked at: on a phone the whole width, where the height allows. Neither
first lesson makes anything, so neither has a caption, Check, Help or Practise.

## Parts

| part | component | string | objectName |
|---|---|---|---|
| Back | icon button. Closes a panel that is open over the lesson first | `common.back` | `lesson.back` |
| Title | top bar title | `learn.lesson.*` | `lesson.title` |
| The path (wide) | as on [the path](learn.md), with the open lesson marked | `learn.course.cube3`, `learn.course.cube2`, `learn.path.*` | `lesson.path`; each `lesson.row1` and so on |
| Cube | the 3D cube | `learn.lesson.cubeName`, `learn.cube.*` | `lesson.cube`, or `lesson.turnable` in the first lesson |
| Caption | under the cube | `learn.lesson.goal`, `learn.lesson.goalUnderneath` | `lesson.caption` |
| Read aloud | speaker button, only where the device has a voice | `learn.speak.*` | `lesson.speak` |
| Done already | tick and a line | `learn.lesson.ticked` | `lesson.ticked` |
| Headings | eyebrow | `learn.lesson.why`, `learn.lesson.move`, `learn.lesson.haveAGo`, `learn.lesson.slip` | - |
| The move | a card for each: name, drawings, turns and trick | `learn.pattern.*` | `lesson.pattern.lift` and so on |
| Drawings | 180 square, the three pieces twice as wide; the turns as many across as can be seen, four at most | - | `lesson.art.daisy` and so on |
| A turn, in words | the first lesson's two turns, each ticked once made | `learn.say.*` | `lesson.turns` |
| Practise this | button, ghost | `learn.drill.title` | `lesson.drill` |
| I've done it | button, secondary (primary in a first lesson). Ticks the lesson | `learn.lesson.iveDoneIt` | `lesson.done` |
| Next lesson | button, where I've done it was, once the lesson is done | `learn.lesson.next` | `lesson.next` |
| Help | button, secondary | `common.help` | `lesson.help` |
| Check my cube | button, primary | `learn.check.title` | `lesson.check` |
| Celebration | drawing, heading and a line | `learn.lesson.wellDone`, `learn.lesson.finished`, `learn.course.*` | `lesson.celebration` |
| On to the next | button, primary, naming it | `learn.lesson.nextNamed` | `lesson.celebrate.next` |
| The other course | button, primary, when a course is finished | `learn.course.tryCube2`, `learn.course.tryCube3` | `lesson.celebrate.otherCourse` |
| All lessons | button | `learn.lesson.toPath` | `lesson.celebrate.path` |

## States

### `lesson.default`

The goal, the words and the buttons, for a lesson not yet done. **Check my
cube**, **Help** and **Practise this** open their panel over the lesson, under
the top bar and beside the path; the lesson underneath cannot be pressed until
it is closed. Back: closes a panel, and otherwise goes to the path.

### `lesson.meet`

The first lesson of a course: its words, and **I've done it**. In the 3x3's, the
cube is one to turn.

### `lesson.ticked`

A lesson already done says so, and **Next lesson** is where **I've done it**
was: it goes to the next lesson of the course that is not done, going round to
the start. It is not there when every one is done.

### `lesson.celebrating`

A lesson has just been ticked for the first time, by **I've done it**, by the
two turns, or by a check (which calls `Learn.tick`: the celebration comes up
once its panel is closed). Its drawing bursts open once; with reduced motion it
is a still picture. A screen reader is told. **Next:**
and the lesson's name goes on; **All lessons** and Back go to the path.

### `lesson.course-done`

The tick that finishes a course gets a bigger one, with the course's own heading
and **Try the 2x2** (or the 3x3), unless that is done too.
