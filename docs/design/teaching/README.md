# Teaching mode ("Learn")

> [!NOTE]
> **Scope agreed with the maintainer on 2026-12-10. Not built yet. Part of 1.0.**

- This page: what the person gets.
- [lessons.md](lessons.md): the method and the words of every lesson.
- [plan.md](plan.md): how it gets built, by several agents, without relying on
  GitHub CI.

## What it is

Today Cubeulator solves a cube for you: scan it, copy the turns. That stays as it
is, with its three methods (Beginner, Intermediate, Advanced).

**Learn** sits beside it, for someone who wants to be able to solve the cube
themselves, from memory. It teaches one skill at a time, lets the person try it
on their own, and checks their work with the camera.

## Decisions

The maintainer's, 2026-12-10:

| # | decision |
|---|---|
| L1 | The goal is that the learner can solve the cube **from memory** |
| L2 | It is for **anyone about eight and up**: plain words, big pictures, not babyish |
| L3 | **3x3 and 2x2** in 1.0, each with its own course. 4x4 and 5x5 come later |
| L4 | When the learner tries a skill alone, they turn freely and **ask the app to check**. The app does not try to track free turning |
| L5 | Help comes **in layers**: which piece, then the idea, then the exact turns with the camera following |
| L6 | Practice drills work on a real cube or an on-screen one, and must **not feel like a chore** |
| L7 | **Read aloud**, **memory tricks** and **drawn illustrations** (Claude draws them, the maintainer approves). No printable sheet |
| L8 | Progress is **light touch**: a path that ticks off, a small celebration. No streaks, no reminders |
| L9 | **Several people may share a device, with no accounts.** Each has a picture card |
| L10 | Lessons and read-aloud in **all nine languages** |
| L11 | It is **part of 1.0** |
| L12 | **An iPhone is one person's, an iPad is a family's, the web is anyone's.** How a person gets back to their place follows from that |
| L13 | The **iPad and the web have their own layouts and structure**, not a stretched iPhone screen |
| L14 | If someone turns the whole cube during the last lesson, the app **spots it and helps them carry on**, instead of sending them back to the start |
| L15 | The last lesson is **practised on screen only**: setting it up on a real cube takes nearly twenty turns |
| L16 | On a shared device **anyone can remove any card**, after a confirmation |

This reverses one earlier decision: [the brief](../brief.md) put reading aloud
out of the first release.

Proposed here and not yet confirmed. Any can be changed without redoing the rest:

| # | proposal | why |
|---|---|---|
| P1 | A learner can tick a skill with **I did it**, without the camera | No camera, bad light or a stickerless cube should never stop someone learning |
| P2 | **No lesson is locked** | It is how a person gets back to their place on a new device, and how someone who already knows half a method starts |
| P3 | Read aloud is **off until tapped**, then remembered for that learner | A device that starts talking is a surprise |
| P4 | Drills on a real cube start from a **solved** cube and leave it solved | The set-up is then a few turns, not a second scan |
| P5 | The Windows, Mac and Linux apps behave like the **iPad** | A computer at home is usually shared |
| P6 | On the web, picture cards appear **only once someone adds a person** | A visitor should be in their first lesson without choosing anything |

## The way through

```text
Home ── Learn ──> (find your place) ──> Path ──> Lesson ──> ✓ ──> next lesson
                                                   │
                                                   ├─ Help (three layers)
                                                   ├─ Check my cube
                                                   └─ Practise this (drill)
```

## Finding your place, by device

| device | whose it is | opening Learn |
|---|---|---|
| **iPhone** | one person's | Straight to their path. Nothing to choose, no cards. **Start again** is in the menu |
| **iPad** | a family's | **Who wants to learn?** with picture cards |
| **Web** | anyone's | The first visit goes straight into lesson one. Coming back in the same browser: **Continue** or **Start from the beginning**. **Add a person** in the menu turns on picture cards |
| Windows, Mac, Linux | a family's (P5) | As the iPad |

This follows the device, not the window: a narrow window on a computer still
offers cards, and a phone browser still behaves as the web.

## Layouts

How much room there is decides the layout, using the app's existing size
classes.

| | narrow: iPhone, phone browser | wide: iPad, computer, wide browser |
|---|---|---|
| Structure | One thing at a time, going forward and back | The path stays down the leading side while you work |
| Lesson | Cube above, words below, **Check** and **Help** at the bottom under the thumbs | Words beside a large cube |
| Checking and Show me | The camera takes over the screen | The camera sits beside the cube, so both are in view |
| Who wants to learn? | Two cards across | A row of large cards |
| On-screen cube | Fills the width; turn by swiping | Swipe, or keys and a mouse |

The wide layouts are designed as such, with both an iPad held on its side and
held upright. The app is **iPhone-only today**; iPad support is being added
separately and has to land before this is built for it.

## Who wants to learn?

On a family's device: a picture card per person, kept on the device. It is not
an account: no password, no email, nothing sent anywhere. (An iPhone, and a web
visitor who hasn't added anyone, have one card that is never shown.)

```text
              Who wants to learn?

   ┌───────────┐  ┌───────────┐  ┌───────────┐
   │    Fox    │  │   Frog    │  │     +     │
   │   White   │  │  Middle   │  │  Someone  │
   │  corners  │  │   layer   │  │    new    │
   └───────────┘  └───────────┘  └───────────┘
```

- The first ever visit goes straight to the path. A picture is chosen after the
  first tick, so nothing stands between a new person and their first lesson.
- With one card there is nothing to choose: **Continue**, and **Not me**.
- With several, tap yours. Each card shows the picture, the name if one was
  given, and the lesson it is up to.
- **Someone new**: pick one of twelve pictures. A name is optional, up to twenty
  characters.
- A card can be removed, after a confirmation.
- A card holds: picture, name, which lessons are ticked in each course, the
  lesson last open, and whether read aloud is on. Nothing else.
- It must survive closing the app on every platform, **including the browser**,
  where the app's files do not survive a reload.

## The path

The course as a line of steps, from "Meet your cube" to "Solved". Ticked,
current and not yet done are told apart by shape and words, not colour alone. A
switch at the top chooses 3x3 or 2x2. Tapping any step opens it.

Finishing a lesson gives a short celebration (still picture with reduced motion)
and offers the next one. Finishing a course gets a bigger one.

## Inside a lesson

One screen, with the lesson's words and a picture, and the 3D cube.

1. **See the goal.** The cube shows what "done" looks like, with the pieces that
   matter in colour and the rest greyed. One line says why.
2. **Have a go.** The steps stay on screen. The learner turns their own cube.
3. **Check my cube** (see below), or **I did it**.
4. **Help**, whenever they want it.

### Help, in layers

Each press goes one step further, so the learner still does the thinking.

| press | gives |
|---|---|
| 1. Which piece | The piece to work on, lit up on the 3D cube |
| 2. The idea | A sentence and a drawing of what to do with it |
| 3. Show me | The exact turns, one at a time. The camera follows and says when it sees a different turn |

Help needs to know what the learner's cube looks like. If the app doesn't know,
it asks for a scan first, or offers the on-screen cube.

The camera cannot see every turn (about one in five on a 3x3 is hidden from the
way the cube is held). **Next** is always there.

### Check my cube

The learner shows the camera their cube. The answer is one of:

| answer | the app |
|---|---|
| **Done** | Ticks the lesson |
| **Nearly** | Says what is left, and lights up that piece |
| **Something earlier broke** | Names what came loose, and offers to help put it back |
| **Couldn't see** | Says what to change (light, distance), and offers **I did it** |

Every check is a full six-side scan, which needs no taps: show the cube, any way
round. Asking for only the sides a lesson needs was tried and dropped. It saved
a few seconds, and colours learned at one check often did not hold at the next
([the trial](../../investigations/2026-12-10-teach-partial-check.md)).

Some 2x2 cubes cannot be told apart from what a scan sees. The check answers as
soon as every cube it could be gives the same answer. In poor light, where red
and orange look alike, it cannot be sure of any of them: it asks to see the cube
again somewhere brighter, and so does Help.

## Coming back

We save **what a person has learned**, not where their cube was: someone else may
have had it since. If a lesson needs a cube that is further along than the one in
their hand, the app offers three ways forward:

- **Warm up:** do the earlier skills again, with help if wanted.
- **Take me there:** the app walks them to the start of this lesson, turn by turn.
- **Use the on-screen cube**, which is already set up.

## Practise this

An optional drill, about a minute, for one skill. It sets up one situation (a
corner waiting to go in), the learner solves it, and it sets up another. It can
be left at any moment with nothing lost. Nothing ever asks anyone to practise.

- **On the screen:** a cube turned by swiping a layer, with buttons and keys for
  anyone who can't swipe.
- **On a real cube:** the app gives a few set-up turns from a solved cube. Not
  for the last lesson of either course, which is practised on screen only (L15).

## Read aloud

A speaker button on each lesson, hint and check result reads those words with
the device's own voice, in the app's language. Where the device has no voice for
the language, the button is not shown. Nothing is sent anywhere.

## Pictures

Flat drawings in the app's colours, with no words inside them so they need no
translating. Pictures of the cube never mirror in right-to-left languages.

- The three kinds of piece
- The daisy; the white cross
- A corner waiting above its space
- The upside-down T, with "goes left" and "goes right"
- The four yellow shapes: dot, L, line, plus
- A matching pair at the back and right
- A corner that is home but twisted
- The six patterns, each as a small strip of turns
- A celebration for a lesson and one for a course
- Twelve pictures for learner cards

## Languages, access and privacy

- All nine languages. English is written first and translated once it settles.
- Everything works with a keyboard and a screen reader, follows reduced motion,
  and never carries meaning by colour alone.
- Learner cards stay on the device. The privacy page says so.

## Not in 1.0

4x4 and 5x5 lessons; tracking free turning live; accounts or sync; timers,
scores and leaderboards; streaks and notifications; a printable sheet; teaching
a faster method.

## Risks

| risk | what we do about it |
|---|---|
| A scan of some 2x2 cubes cannot say which cube it is, and now and then never finishes | The check answers when every possible cube agrees; **I did it** is always there |
| Some languages have no device voice (Yiddish above all) | The speaker button hides |
| No ready-made speech for the browser build | The browser's own speech, behind the same interface; tried early |
| The camera misses some turns during "Show me" | **Next** always works |
| Lesson words that are clear to us may not be to an eight-year-old | The maintainer reads them before translation; try them on a real learner if possible |
