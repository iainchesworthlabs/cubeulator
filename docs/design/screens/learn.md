# Learn: the path

> [!NOTE]
> **Teaching mode, being built:** a placeholder (`LearnScreen.qml`) with the title and **Back** over an empty path. The design is in
> [the teaching mode design](../teaching/README.md), and the packages that build
> it in [its plan](../teaching/plan.md).

Lane: experience. The course as a line of steps, from meeting the cube to a solved one
([the design](../teaching/README.md#the-path)). A switch at the top chooses the 3x3 or the 2x2.
Ticked, current and not yet done are told apart by shape and words, not colour alone.

Entered from: **Learn** on Home (`learn.home`), back from a lesson, and Who's learning?.
When wide, the path stays down the leading side while a lesson is open.

## Parts

| part | component | string | objectName |
|---|---|---|---|
| Back | icon button | `common.back` | `learn.back` |
| Title | top bar title | `learn.path.title` | `learn.title` |
| Course switch | chips | `learn.course.*` | - |
| Lessons | list; a row for each | `learn.lesson.*` | `learn.path` |

## States

### `learn.path`

Tapping any step opens it: no lesson is locked. Back: to Home.
