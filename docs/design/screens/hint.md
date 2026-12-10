# Learn: help

> [!NOTE]
> **Teaching mode, being built:** not built (`HelpPanel.qml` is empty). The design is in
> [the teaching mode design](../teaching/README.md), and the packages that build
> it in [its plan](../teaching/plan.md).

Lane: experience. Help in layers, each press one step further, so that the learner still does the
thinking ([the design](../teaching/README.md#help-in-layers)). The id is `hint` because `help` is the
app's own Help screen.

Entered from: **Help** on a lesson.

## Parts

| part | component | string | objectName |
|---|---|---|---|
| Which piece, The idea | the lesson's two hints | `learn.lesson.*` | - |
| Show me | third press | `learn.help.*` | - |

## States

### `hint.which-piece`

The piece to work on, lit on the 3D cube.

### `hint.idea`

A sentence and a drawing of what to do with it.

### `hint.show-me`

The exact turns, one at a time; the camera follows. **Next** is always there.
