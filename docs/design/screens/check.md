# Learn: check my cube

> [!NOTE]
> **Teaching mode, being built:** not built (`CheckPanel.qml` is empty). The design is in
> [the teaching mode design](../teaching/README.md), and the packages that build
> it in [its plan](../teaching/plan.md).

Lane: scan. The learner shows the camera their cube and the app says how they got on
([the design](../teaching/README.md#check-my-cube)). Narrow: the camera takes over the screen. Wide: it
sits beside the cube.

Entered from: **Check my cube** on a lesson.

## Parts

| part | component | string | objectName |
|---|---|---|---|
| Check my cube | button on the lesson, and this panel's title | `learn.check.*` | - |
| Answer | what the app says, with a speaker button | `learn.check.*` | - |

## States

### `check.looking`

The camera is on and reading.

### `check.done`

Ticks the lesson and offers the next.

### `check.nearly`

Says what is left, and lights up that piece.

### `check.earlier-broke`

Names what came loose, and offers to help put it back.

### `check.unseen`

Says what to change, and offers to take the learner's word for it.
