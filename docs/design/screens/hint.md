# Learn: help

> [!NOTE]
> **Teaching mode, being built:** help is built (`HelpPanel.qml`). The design is
> in [the teaching mode design](../teaching/README.md), and the packages that
> build it in [its plan](../teaching/plan.md).

Lane: experience. Help in layers, each press one step further, so that the
learner still does the thinking ([the design](../teaching/README.md#help-in-layers)).
The id is `hint` because `help` is the app's own Help screen.

Entered from: **Help** on a lesson.

## The words

For someone of about eight who has never solved a cube: short sentences, one
thing to do in each, everyday words. A turn is a whole instruction, "Turn the
right side up". When something goes wrong the words say what to do about it.
Help always says **which cube** it means: the one in the learner's hand, or the
one on the screen.

## Layout

Along the top, in every state: which cube is meant ("Use the cube in your hand"
or "Use the cube on the screen", each with its own tint), and **Back to the
lesson**. Esc and the system's back do the same.

Under it, **narrow**: the cube above, the words below, and the buttons at the
bottom under the thumbs. **Wide, with room across:** the words and buttons beside
a large cube.

In Show me with the learner's own cube the camera follows. On a phone it takes
over, with the picture of the cube in its corner, labelled "Copy this turn", and
the camera labelled "Your cube". Elsewhere the two are side by side, or one
above the other, so that both are in view. With the cube on screen, that cube is
the one to turn, by swiping, its buttons or the keys U D L R F B.

## The cube

Help needs to know what the learner's cube looks like. It uses the cube a lesson
last read, by Help or by Check my cube, kept up to date as the turns are made, so
one scan is enough to go from lesson to lesson. Without one it asks: the camera,
or a cube on screen set up for the lesson. A 2x2 whose six sides fit more than
one cube is helped once all it could be comes to the same, but never where the
camera is unsure which colour is which: then the cube in the hand may be one
with two colours the other way round, and Help asks to see it again.

## The camera

What a sticker measures drifts from one opening of the camera to the next
([the trial](../../investigations/2026-12-10-teach-partial-check.md)), so the
camera follows turns only from the scan it is still on. After a scan it stays on,
saying so, until the turns are made or Help is closed. With a cube read earlier
(after Check my cube, say, or a visit to Settings) the turns are counted by
**Next turn** alone, and Help offers to look at the cube again so that the camera
can watch.

The cube is drawn as the learner is to hold it: yellow on top on a 3x3, and on a
2x2 with the white side it has underneath.

## Parts

| part | component | string | objectName |
|---|---|---|---|
| Which cube | bar along the top | `learn.help.cube.*`, `common.help` | `help.which` |
| Back to the lesson | button, in the bar | `learn.help.close` | `help.close` |
| Which cube to use | heading and a line | `learn.help.need.*`, `learn.help.unreadable`, `learn.check.unseen.colours` | `help.heading`, `help.body` |
| Show my cube to the camera | button, primary. It says **Try again** where the colours looked the same | `learn.help.need.scan`, `common.tryAgain` | `help.scan` |
| Use a cube on the screen | button | `learn.help.need.screen` | `help.screen` |
| Camera | the picture, with a dot on each sticker found | - | `help.camera` |
| What to do for the camera | a line, and the sides read | `learn.help.scan.*`, `colour.word.*` | `help.guidance`, `help.sides` |
| Try again | button, when the camera would not start | `common.tryAgain` | `help.tryAgain` |
| Not ready | heading and a line | `learn.help.notReady.*` | `help.heading`, `help.body` |
| Yes, help me | button, primary | `learn.help.notReady.fromHere` | `help.fromHere` |
| Other ways to get ready | button: opens [coming back](comeback.md) | `learn.drill.comeBack.otherWays` | `help.getReady` |
| The three layers | which this is, by weight and a heavier line | `learn.help.whichPiece`, `learn.help.idea`, `learn.help.showMe`, `learn.help.showMe.body` | - |
| The cube | the 3D cube, or the one to turn | `learn.lesson.cubeName`, `learn.cube.*` | `help.cube`, `help.turnable` |
| Labels on the pictures | small tags | `learn.help.picture`, `learn.help.copyThis`, `learn.help.yourCube` | `help.pictureTag`, `help.yourCube` |
| Which piece | the lesson's hint, or words for a step that is not the usual one | `learn.lesson.*`, `learn.help.takeOut.*`, `learn.help.opposite`, `learn.help.allMatch`, `learn.help.noneHome`, `learn.help.allHome`, `learn.help.nextTwisted`, `learn.help.finish` | `help.hint` |
| Where to look | a line | `learn.help.find.*`, `learn.help.notLikeThis` | `help.find`, `help.notLikeThis` |
| How to hold it | a line, for the learner's own cube | `learn.help.hold`, `learn.help.holdPicture` | `help.hold` |
| The camera is still on | a line, after a scan | `learn.help.camera.staysOn` | `help.cameraOn` |
| Something came undone | notice | `learn.help.earlier` | `help.earlier` |
| The whole cube was turned | the hint, where to look and what to do, and a notice in Show me | `learn.help.wholeCube`, `learn.help.wholeCube.find`, `learn.help.wholeCube.idea` | `help.wholeCube` |
| How to do it | a sentence, a drawing, and the move to remember | `learn.help.takeOut.*`, `learn.help.opposite.idea`, `learn.help.allMatch.idea`, `learn.help.noneHome.idea`, `learn.help.allHome.idea`, `learn.help.nextTwisted.idea`, `learn.help.finish.idea`, `learn.pattern.*` | `help.hint`, `help.art`, `help.pattern` |
| How to do it, Show me | button, primary: one layer further | `learn.help.idea`, `learn.help.showMe` | `help.idea`, `help.showMe` |
| On which cube | small heading over the turn | `learn.help.onYourCube`, `learn.help.onTheScreen` | `help.where` |
| The turn | arrow and the instruction, in the words every turn is said in | `learn.say.*` | `help.turn` |
| How far | which turn, and which go at a pattern | `learn.help.turnOf`, `learn.help.patternRound` | `help.progress` |
| Turn the whole cube | notice, between two steps | `learn.help.turnRound`, `learn.help.turnRoundPicture`, `learn.help.screenTurned` | `help.turnRound` |
| The next piece | a line | `learn.help.nextPiece` | `help.nextPiece` |
| What the camera sees, or what to do | a line; a notice when something has gone wrong | `learn.help.camera.*`, `learn.help.screenTurn`, `learn.help.strayed`, `learn.help.onceMore`, `solve.mistake.place.*` | `help.status`, `help.problem` |
| Half way through the Twist | a line | `learn.lesson.*` | `help.warning` |
| Next turn | button, primary, large | `learn.help.next` | `help.next` |
| Go back one | button | `learn.help.back` | `help.back` |
| Show my cube again | button, ghost | `learn.help.scanAgain` | `help.rescan` |
| Done | tick, heading and a line | `learn.help.done.title`, `learn.help.done.body` | `help.heading`, `help.body` |
| I've done it | button, primary: ticks the lesson. **Carry on** if it is ticked already | `learn.lesson.iveDoneIt`, `common.carryOn` | `help.done` |
| Try another one | button, after the cube on screen | `learn.help.done.another` | `help.another` |
| Read aloud | speaker button, only where the device has a voice | `learn.speak.*` | `help.speak` |

## The whole cube turned round

The last lesson's common slip is turning the whole cube to reach the next corner,
instead of only its top layer. The engine spots it, and Help says so: "You turned
your whole cube round. Only the top layer should turn." It then says how to hold
the cube,
and gives the Twist as many times as undoes it, in three such steps at most,
before the lesson carries on.

## States

### `hint.need-cube`

The app does not know the learner's cube: **Show my cube to the camera**, or
**Use a cube on the screen**. Said again, with why, if the camera was refused. A
cube that was read but makes no sense is asked for again here.

So is a 2x2 whose colours the camera could not be sure of: "Some colours looked
the same. Go somewhere bright. Then try again.", with **Try again**. Help gets
here after 45 seconds with all six sides seen, as Check my cube gives up.

### `hint.scanning`

The camera reads the six sides, with what to do next and the sides seen so far.
**Use a cube on the screen** is always there, and **Try again** if the camera
would not start.

### `hint.not-ready`

Three or more pieces of an earlier lesson are still to do. It says which lesson
comes first and shows what it makes: **Yes, help me** takes the learner there a
step at a time, or they can use a cube on the screen, or show their cube again.
**Other ways to get ready** opens [coming back](comeback.md), with the cube help
has. (One or two pieces out is something that came loose: help just puts them
back, and says so.)

### `hint.which-piece`

The piece to work on, lit on the 3D cube, with the colours it is to be matched
with, the rest greyed. The lesson's first hint, where to look, and how to hold
the cube.

### `hint.idea`

The lesson's second hint, a drawing of what to do, and the move to remember: its
name, its turns and its memory trick.

### `hint.show-me`

The exact turns, one at a time, the layer leaning the way it goes. **Next turn**
is always there. With the learner's own cube the camera moves on when it sees
the turn made, says when it sees a different one, and says when it cannot see
this one (about one turn in five). With the cube on screen the learner turns it;
a different turn is said, and the cube shows how to turn it back. When a piece
is done the next starts straight away.

### `hint.done`

The cube has what the lesson makes. **I've done it** ticks the lesson and the
celebration follows.
