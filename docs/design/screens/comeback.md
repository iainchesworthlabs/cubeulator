# Learn: coming back

> [!NOTE]
> **Teaching mode, being built:** coming back is built (`ComeBackPanel.qml`);
> Cube check and Help open it. The design is in
> [the teaching mode design](../teaching/README.md), and the packages that build
> it in [its plan](../teaching/plan.md).

Lane: experience. The app keeps what a person has learned, not where their cube
was, so a lesson may need a cube further along than the one in their hand
([the design](../teaching/README.md#coming-back)).

Entered from: a lesson, when its cube is not far enough along
(`AppState.openLessonPanel("comeBack")`): **Show how to prepare** on
[Cube check](check.md)'s "Do a different step first", and **Other procedures** in
[Help](hint.md). The cube that was read comes with it, so **Show the turns** starts
at once. Its words are `learn.drill.*`, and it is built from the same parts as
[practice](drill.md): the bar along the top says which cube is meant and leads
**Back to the lesson**.

The camera follows the turns if it has been on ever since it read the cube, as it
has coming from Help; Cube check closes it, and then **Next** does the
counting.

Whatever turns are made here, the lessons are left with the cube as it then is,
or with none where the app has lost track of it, so that the next to need it
looks again.

## Parts

| part | component | string | objectName |
|---|---|---|---|
| Heading | bar along the top | `learn.drill.comeBack.heading`, `learn.drill.cube.yours` | `drill.which` |
| Back to the lesson | button, in the bar | `learn.drill.close` | `drill.close` |
| What is wrong | heading and a line, naming what the cube needs when the app knows | `learn.drill.comeBack.title`, `learn.drill.comeBack.first`, `learn.drill.comeBack.body` | `drill.heading`, `drill.body` |
| Where the lesson starts | the cube as the lesson before leaves it | `learn.drill.comeBack.startsLike`, `learn.drill.fromUnderneath` | `comeBack.goal`, `comeBack.goalWords` |
| Show the turns | button, primary, with a line under it | `learn.drill.comeBack.takeMe`, `learn.drill.comeBack.takeMeAbout` | `comeBack.takeMeThere` |
| Warm up | button, with a line under it | `learn.drill.comeBack.warmUp`, `learn.drill.comeBack.warmUpAbout` | `comeBack.warmUp` |
| Use the cube on the screen | button, with a line under it | `learn.drill.useScreen`, `learn.drill.comeBack.screenAbout` | `comeBack.screen` |
| A warm-up step | which of how many, the lesson's title, what it makes, and its picture | `learn.drill.warmUp.*`, `learn.lesson.*` | `drill.about`, `drill.heading`, `drill.goal` |
| It is done! | button, primary | `learn.drill.didIt` | `comeBack.didIt` |
| Show the turns | button | `learn.drill.showHow` | `comeBack.showMe` |
| Your cube is ready | tick, heading and a line | `learn.drill.ready.*` | `drill.heading`, `drill.body` |
| Start the lesson | button, primary | `learn.drill.ready.start` | `comeBack.start` |

## States

### `comeback.offer`

Three ways forward: **Show the turns**, **Warm up**, and **Use the cube on the
screen**, which opens [practice](drill.md) on the cube on screen, already set up.

### `comeback.warm-up`

The earlier skills again, one at a time, from the first the cube needs (from the
beginning when the app does not know the cube). The learner does each on their own
cube and presses **It is done!**, or **Show the turns**, which reads the cube and gives
the turns.

### `comeback.camera`

The camera reads the learner's cube, all six sides. Skipped when a lesson has read
it already.

### `comeback.turns`

One turn at a time until the cube is where the lesson starts (or, warming up,
until that step is made), as in [practice](drill.md#turns-one-at-a-time). The
camera follows where it can; there is always **Next**, and **My cube looks
different** reads the cube again.

### `comeback.ready`

**Your cube is ready!** **Start the lesson** goes back to it.
