# Learn: the path

> [!NOTE]
> **Teaching mode, being built:** the path is built (`LearnScreen.qml`,
> `PathList.qml`), with the learners' menu in its top bar. The design is in
> [the teaching mode design](../teaching/README.md), and the packages that build
> it in [its plan](../teaching/plan.md).

Lane: experience. The course as a line of steps, from meeting the cube to a solved one
([the design](../teaching/README.md#the-path)). A switch at the top chooses the 3x3 or the 2x2.

Entered from: **Learn** on Home (`learn.home`), back from a lesson, and Who wants to learn?.
It shows the course of the lesson the learner last had open.

## Layout

**Narrow** (under 720 wide). One column, at most 640 wide: the course switch,
which stays put with **Cube words** under it, and then the path, which scrolls. Above the first step,
what there is to know about the course: how to hold the cube, and for the 2x2
what it is. With the course done, that line says so instead.

**Wide** (720 or more: an iPad either way up, a computer, a wide browser). The
path stays down the leading side, 26% of the width (240 to 320), with the switch
at its head. Beside it, on `surface`, the lesson the learner is up to: its title,
what it makes, the cube it makes, and **Start** or **Continue** under that. With
the course done, a drawing for it and the way to the other course.

## The steps

Told apart by shape and by words, never by colour alone.

| step | mark | under its title |
|---|---|---|
| Done | A tick in a heavy edge | `learn.path.done` |
| The one the learner is up to | A filled box with its number; the row tinted, with a bar at its leading edge | `learn.path.here` |
| Still to do | An outlined box with its number | `learn.path.toDo` |

The one the learner is up to is the lesson they last had open, or, once that is
done, the first that is not. After the last step the line ends in nine squares
and **Solved**, filled in once every step is done. That end is not a button.

## Parts

| part | component | string | objectName |
|---|---|---|---|
| Back | icon button | `common.back` | `learn.back` |
| Title | top bar title | `learn.path.title` | `learn.title` |
| The learners' menu | at the trailing end of the bar ([learners](learners.md)) | - | - |
| Course switch | choice of two | `learn.course.cube3`, `learn.course.cube2` | `learn.course3`, `learn.course2` |
| Cube words | button, ghost, under the switch. Opens the [dictionary](lesson.md#cube-words) | `learn.words.title` | `learn.cubeWords` |
| About the course | text | `learn.course.hold`, `learn.course.cube2.intro` | - |
| Steps | list; a button for each. Up and Down move along it | `learn.path.list`, `learn.path.step`, `learn.lesson.*` | `learn.path`; each `learn.row1` and so on |
| End of the line | text | `learn.path.solved` | - |
| Up next (wide) | eyebrow, heading and a line | `learn.path.upNext`, `learn.lesson.*` | `learn.upNext` |
| Its cube (wide) | the cube as the lesson leaves it; not turned by hand | `learn.lesson.cubeName` | `learn.upNextCube` |
| Start or Continue (wide) | button, primary | `learn.path.start`, `common.carryOn` | `learn.start` |
| The other course (wide, course done) | button, primary | `learn.course.tryCube2`, `learn.course.tryCube3` | `learn.otherCourse` |

## States

### `learn.path`

The lessons of the course in order. Pressing any step opens it: no lesson is
locked. The switch shows the other course's path. Back (the button, Esc or the
back key): to Home.

### `learn.course-done`

Every lesson of the course on show is ticked. The heading
`learn.course.cube3.done` or `learn.course.cube2.done` says so, over the path
when narrow and beside it when wide, where `learn.course.allDone` and a way to
the other course go with it. That way is not offered when both are done. The
steps still open.
