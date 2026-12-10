# Learn: practise this

> [!NOTE]
> **Teaching mode, being built:** not built (`DrillPanel.qml` is empty). The design is in
> [the teaching mode design](../teaching/README.md), and the packages that build
> it in [its plan](../teaching/plan.md).

Lane: experience. About a minute on one skill, optional, and it can be left at any moment
([the design](../teaching/README.md#practise-this)).

Entered from: **Practise this** on a lesson.

## Parts

| part | component | string | objectName |
|---|---|---|---|
| Practise this | button on the lesson, and this panel's title | `learn.drill.*` | - |

## States

### `drill.on-screen`

A cube on screen, turned by swiping a layer, with buttons and keys.

### `drill.real-cube`

A few set-up turns from a solved cube, then the same situation in the hand.
