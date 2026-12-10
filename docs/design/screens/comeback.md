# Learn: coming back

> [!NOTE]
> **Teaching mode, being built:** not built (`ComeBackPanel.qml` is empty). The design is in
> [the teaching mode design](../teaching/README.md), and the packages that build
> it in [its plan](../teaching/plan.md).

Lane: experience. The app keeps what a person has learned, not where their cube was, so a lesson
may need a cube further along than the one in their hand
([the design](../teaching/README.md#coming-back)).

Entered from: a lesson, when its cube is not far enough along. Its words are `learn.drill.*`.

## Parts

| part | component | string | objectName |
|---|---|---|---|
| Three ways forward | warm up; take me there; use the cube on screen | `learn.drill.*` | - |

## States

### `comeback.offer`

The three ways forward.
