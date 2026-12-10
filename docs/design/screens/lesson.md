# Learn: a lesson

> [!NOTE]
> **Teaching mode, being built:** a placeholder (`LessonScreen.qml`) with the lesson's title and **Back**; no control opens it yet. The design is in
> [the teaching mode design](../teaching/README.md), and the packages that build
> it in [its plan](../teaching/plan.md).

Lane: experience. One screen with the lesson's words and a picture, and the 3D cube
([the design](../teaching/README.md#inside-a-lesson)). The words are in
[the lessons](../teaching/lessons.md). Narrow: cube above, words below, **Check** and **Help** at the
bottom. Wide: the path down the leading side, words beside a large cube.

Entered from: a step of the path. Check, Help, Practise and coming back open over it
([check](check.md), [hint](hint.md), [drill](drill.md), [comeback](comeback.md)).

## Parts

| part | component | string | objectName |
|---|---|---|---|
| Back | icon button. Closes what is open over the lesson first | `common.back` | `lesson.back` |
| Title | top bar title | `learn.lesson.*` | `lesson.title` |
| The move | pattern: name, turns and trick | `learn.pattern.*` | - |
| A turn, in words | inside the steps | `learn.say.*` | - |
| Cube | the 3D cube, which the learner can turn in the first lesson | `learn.cube.*` | - |
| Read aloud | speaker button, only where the device has a voice | `learn.speak.*` | - |

## States

### `lesson.default`

The goal, the steps and the cube. Back: to the path.
