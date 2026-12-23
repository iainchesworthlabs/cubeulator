# Learn: practise this

> [!NOTE]
> **Teaching mode, being built:** practice is built (`DrillPanel.qml`). The design
> is in [the teaching mode design](../teaching/README.md), and the packages that
> build it in [its plan](../teaching/plan.md).

Lane: experience. About a minute on one skill, optional, and it can be left at any
moment ([the design](../teaching/README.md#practise-this)). Nothing is counted,
ticked or asked for.

Entered from: **Practice** on a lesson, and **Use the cube on the screen**
when [coming back](comeback.md).

## The words

For someone of about eight who has never solved a cube: short sentences, one
thing to do in each, everyday words, and the same words as
[Cube check](check.md) for the same things. A turn is a whole instruction,
"Turn the right side up", with its arrow. Which cube is meant is always said: the one on
the screen, or the one in the learner's hand.

## Layout

Along the top, in every state: which cube is meant ("The cube on this screen" or
"Your own cube", each with its own tint and bar), and **Back to the lesson**.
Esc, the system's back and the Back in the lesson's bar do the same.

Under it, **narrow**: the cube above, the words below, and the buttons at the
bottom under the thumbs. **Wide, with room across:** the words and buttons beside
a large cube.

## The two cubes

**On the screen** the cube turns by a swipe, by its own turn buttons, or by the
keys U D L R F B (Shift for the other way). The app sees every turn, so it says
**You did it** by itself.

**On their own cube** the practice starts from a solved one: a few turns make the
situation. The cube on screen is then a picture, labelled as one, that shows the
layer to turn leaning the way it goes. There is always **Next**. The camera
follows the turns only from a scan to the last turn, kept on in between: after
**Help me solve it**, say. What a sticker measures drifts from one opening of the
camera to the next. The two Twist lessons are practised on screen only (L15 of the
design).

## Turns, one at a time

Setting a practice up, being shown how, and getting a cube solved all give one
turn at a time: the arrow, "Turn the right side up", "Turn 2 of 5", and which
cube. The sentence is the one every screen of teaching mode uses
([How we say a turn](../teaching/lessons.md#how-we-say-a-turn)), and on the cube
on screen the arrow is drawn on the cube, as in the first lesson. A different turn is said ("That was a different turn. Turn it back."), and
the next instruction undoes it. When a 2x2, or the next piece of a 3x3, has to be
held another way round, the words say so first.

## Parts

| part | component | string | objectName |
|---|---|---|---|
| Which cube | bar along the top | `learn.drill.cube.*`, `learn.drill.title` | `drill.which` |
| Back to the lesson | button, in the bar | `learn.drill.close` | `drill.close` |
| Which cube to use | heading, and two buttons with a line under each | `learn.drill.choose.*` | `drill.screen`, `drill.own` |
| Is it solved? | heading, a picture of a solved cube and how to hold it | `learn.drill.solvedFirst.*`, `learn.drill.hold`, `learn.drill.holdPicture`, `colour.word.*` | `drill.heading`, `drill.hold` |
| Yes, it's solved | button, primary | `learn.drill.solvedFirst.yes`, `learn.drill.solved.yes` | `drill.isSolved` |
| Help me solve it | button: the camera reads the cube, then the turns | `learn.drill.solvedFirst.no`, `learn.drill.solved.no` | `drill.helpSolve` |
| The cube on screen | `TurnableCube` | `learn.cube.*` | `drill.cube` |
| The picture of their cube | not to be turned, and labelled | `learn.drill.picture`, `learn.drill.picture.*` | `drill.pictureCube`, `drill.pictureTag` |
| What to do | heading, the goal in a sentence and the move to use | `learn.drill.try.*`, `learn.drill.goal.*`, `learn.drill.use.*`, `learn.drill.screenOnly` | `drill.goal`, `drill.how`, `drill.move` |
| Show the turns | button | `learn.drill.showHow` | `drill.showHow` |
| It is done! | button, on their own cube | `learn.drill.didIt` | `drill.didIt` |
| Undo | button, on screen | `learn.drill.undo` | `drill.undo` |
| A new one | button, on screen | `learn.drill.different` | `drill.another` |
| Use my own cube / the cube on the screen | buttons to switch | `learn.drill.useOwn`, `learn.drill.useScreen` | `drill.useOwn`, `drill.useScreen` |
| The turn | arrow, which cube, the instruction and which turn it is | `learn.say.*`, `learn.drill.onScreen`, `learn.drill.onYours`, `learn.drill.turnOf` | `drill.turn`, `drill.where`, `drill.progress` |
| What the turns are for | small heading and a line | `learn.drill.turns.*` | `drill.heading`, `drill.about`, `drill.status` |
| Something to put right | tinted note | `learn.drill.turns.different`, `learn.drill.camera.*`, `learn.drill.turnRound`, `learn.drill.turnedRound` | `drill.problem`, `drill.turnRound` |
| Next / Do it automatically | button, primary | `learn.drill.next`, `learn.drill.doItForMe` | `drill.next` |
| Back one | button | `learn.drill.back` | `drill.back` |
| The camera | the picture, with a dot on each sticker found; where the device asks for no colour alone, a ring until the side counts | `learn.drill.yourCube` | `drill.camera` |
| What to do for the camera | heading, a line and the sides seen | `learn.drill.scan.*` | `drill.body`, `drill.progress` |
| The cube is different / Try again | button: read the cube afresh | `learn.drill.looksDifferent`, `common.tryAgain` | `drill.lookAgain` |
| You did it | tick, heading and a line | `learn.drill.solved.*` | `drill.heading`, `drill.body` |
| Another one | button, primary | `learn.drill.solved.again` | `drill.another` |
| Back to the lesson | button, under You did it | `learn.drill.close` | `drill.finish` |

## States

### `drill.choose`

**Practice**, except for a Twist lesson, which goes straight to
`drill.on-screen`. Two buttons: the cube on this screen, or my own cube.

### `drill.on-screen`

A cube on screen, set up with one thing to do. The learner turns it. **Show me
how** puts it back as it started and gives the turns. **Undo** takes back a turn;
**A new one** swaps it for another.

### `drill.show-me`

The turns, one at a time, on the cube on screen. **Do it automatically** makes the turn;
**Back one** takes it back.

### `drill.solved-first`

The learner's own cube: is it solved? Yes goes to `drill.set-up`; **No, help me
solve it** goes to `drill.camera` and then gives the turns until it is solved.

### `drill.set-up`

A few turns from a solved cube make the practice, one at a time, with **Next**.
The camera follows where it can. The same view shows how to do it, and how to
solve the cube.

### `drill.camera`

The camera reads the cube, all six sides. If it cannot, or there is no camera, it
says so, with **Try again** and the cube on the screen instead.

### `drill.real-cube`

The same situation in the hand: **It is done!** or **Show the turns**.

### `drill.solved`

**You did it!** On screen, and after being shown on their own cube: **Another
one**. After doing it their own way on their own cube, whether it is solved again
is asked first, since the next one starts from a solved cube.
