# Journey

> [!NOTE]
> **Status in 0.2.0-beta.4:** This is the journey the design describes, not the
> one the app has. The app has the screens of `Main.qml`: launch, entry
> (*Different size of cube*), colours, permission (phones only), scan, solve,
> complete, solution, history, settings, about and licences, joined by
> `AppState.qml`. First run and privacy do not exist, so every arrow into
> them below is unbuilt (Help is built for 1.1.0, over the screen it is opened
> from: `screens/help.md`), as are the back stack, `home.resume`, the hold step
> (`solve.hold`) and the interruption handling (nothing reacts to the app going
> to the background, and a solve is kept only in History). Hand entry has no
> button of its own on Home: it is reached through *Different size of cube*, then
> *Enter the colours*, at any size from 2×2 to 5×5. What the app does have: scan
> goes to solve by itself, or to the colours screen to put right what the camera
> misread; solve goes to complete on **Finish**, to the colours screen on
> **Examine the colours**, or back to scan on **Rescan**; complete goes to the
> solution or to scan again; History opens a finished solve's solution, or
> carries an unfinished one on at its turn. Back goes to a place each screen
> knows (settings, about and the solution return to where they were opened
> from), and Esc does the same on About, Licences, History, the solution, the
> colours screen and *Different size of cube*, and on no other screen.

Every screen, every state of it, how each is entered and left, and what
"back" does. Each state has an id of the form `screen.state`. **The ids are
meant to be the inventory the system tests are checked against** (plan,
"Testing the app from its UI"). They are not yet: `tests/system/reach.cpp`
keeps its own list of the screens and states the app has, under its own
names, and fails when one of those is never visited.

Each state is specified in `screens/<screen>.md` under a heading that is its
id. `docs/design/tools/check_design.py` fails if an id here has no spec, or a
spec has no id here; CI does not run it.

Lanes: screens marked **scan** or **solve** belong to those lanes. What is
written here for them is a proposal for the chrome and the states; reading
the cube and what a move means stay theirs.

## The map

```mermaid
flowchart TD
    start([App starts]) --> fr{First launch?}
    fr -- yes --> firstrun[first-run]
    fr -- no --> home
    firstrun --> home[home]

    home -- Scan a cube --> perm{Camera allowed?}
    perm -- not yet --> permission[permission]
    perm -- yes --> scan
    permission -- allowed --> scan[scan]
    permission -- Enter colours by hand --> review
    home -- Enter colours by hand --> review[review]
    home -- Continue --> solve

    scan -- six sides, valid cube --> solve[solve]
    scan -- Examine the colours / Enter by hand --> review
    review -- Solve --> solve
    review -- Scan the cube --> scan

    solve -- last turn --> complete[complete]
    solve -- It is different: scan again --> scan
    solve -- Examine the colours --> review
    complete -- Scan a different cube --> scan
    complete -- Look at the solution again --> solution[solution]
    complete -- Not solved: scan again --> scan
    complete -- Done --> home

    home --> history[history]
    history --> solution
    history -- Continue --> solve
    home --> settings[settings]
    home --> help[help]
    settings --> about[about]
    about --> licences[licences]
    about --> privacy[privacy]
    help --> firstrun

    home -- Learn --> who{Whose device?}
    who -- shared, several people --> learners[learners]
    who -- otherwise --> learn[learn]
    learners --> learn
    learn --> lesson[lesson]
    lesson -- Cube check --> check[check]
    lesson -- Help --> hint[hint]
    lesson -- Practice --> drill[drill]
    lesson -- cube not far enough --> comeback[comeback]
```

Settings and Help can also be opened from the scan screen's **More** sheet
and the solve screen's menu; back returns to where they were opened, with
the scan or the solve as it was.

## Rules that hold everywhere

1. **A way back and a way on.** Every state has a visible control that goes
   back and at least one that goes on. Platform back gestures and keys do
   the same as the visible back control; they are never the only way.
2. **Back goes where the person came from**, not to a fixed parent. The
   shell keeps a stack. Three exceptions, each to stop someone landing in a
   finished or broken place:
   - back from `complete` goes to `home`, not into the finished solve;
   - back from `solve` goes to `home` and keeps the solve (`home.resume`);
   - back from `scan` after a camera failure goes to `home`.
3. **Nothing is lost without being asked.** Leaving discards work in two
   places only, and both ask first: sides read during a scan
   (`scan.confirm-leave`) and stickers entered by hand
   (`review.confirm-discard`). A solve is kept, not discarded.
4. **A dialog's safe choice is the default**, is first in reading order,
   and is what Esc and back choose.
5. **The app starts without a camera** (lane contract). No state below
   needs one to be reached except the working scan states.

## What "back" does

| platform | back is | on `home` |
|---|---|---|
| Android | System back: the gesture or the button. Predictive back shows the screen beneath. The on-screen back control does the same | Leaves the app, as Android does by default |
| iOS | The on-screen back control at the top leading corner, and a swipe from the leading edge | Nothing; there is no back |
| Windows, Linux | Esc; Alt+Left (Alt+Right in right-to-left); the mouse back button; the on-screen back control | Nothing. Esc never closes the window |
| macOS | Esc; Cmd+[ ; the on-screen back control | Nothing |

When a dialog or sheet is open, back closes it and chooses its safe option.
On the solve screen back opens nothing and asks nothing: it goes home and
the solve is kept.

## Screens and states

### home

Lane: experience. Spec: `screens/home.md`.

| id | when | leaves to |
|---|---|---|
| `home.default` | A camera is available; nothing unfinished | **Scan a cube** > `permission.ask` or `scan.starting`. **Enter colours by hand** > `review.empty`. **History** > `history.*`. **Help** > `help.topics`. **Settings** > `settings.main` |
| `home.finding-camera` | Desktop, at start-up, while cameras are being listed | As `home.default`; becomes `home.default` or `home.no-camera` by itself |
| `home.no-camera` | Desktop; no camera was found | **Look again** > `home.finding-camera`. **Enter colours by hand** (now the primary action) > `review.empty`. Scan is shown disabled, with the reason |
| `home.camera-unsupported` | This build cannot use this device's camera: a phone whose build has no camera backend (an iPhone has one since 0.2.0-beta.1; Android does not yet) | **Enter colours by hand** is the primary action. No scan control is shown, because nothing the person does would enable it |
| `home.resume` | An unfinished solve is stored. Combines with any state above | **Continue** > `solve.hold-resume`. **Discard** > `home.confirm-discard` |
| `home.confirm-discard` | Dialog over `home.resume` | **Keep it** > `home.resume`. **Discard** > the state beneath, without the card |

Entered from: app start (after the first), back from anywhere, **Done** on
`complete`, **Not now** on `permission`.

### first-run

Lane: experience. Spec: `screens/first-run.md`.

| id | when | leaves to |
|---|---|---|
| `first-run.welcome` | First launch, before `home` has ever been shown | **Start** > `home.*` and never shown again. **Language** > `settings.language` and back. Back (Android) leaves the app; the screen shows again next time |
| `first-run.revisit` | Opened from **Help > How it works** | **Done** or back > `help.topics` |

### permission

Lane: experience. Shown only where the operating system asks per app:
Android, iOS, macOS. Spec: `screens/permission.md`.

| id | when | leaves to |
|---|---|---|
| `permission.ask` | Camera access has not been asked for | **Let the app use the camera** > the system's own prompt, then `scan.starting` or `permission.refused`. **Enter colours by hand** > `review.empty`. **Not now** or back > where it was opened from |
| `permission.refused` | Access was refused, or the device does not allow it | **Ask again** > the system prompt if it will still show. **Open device settings** > the system's settings; on return with access, `scan.starting`. **Enter colours by hand** > `review.empty`. **Not now** or back > where it was opened from |

Entered from: **Scan a cube** on `home`, **Scan a different cube** on
`complete`, **Let the app use the camera** in `settings.camera-refused`.

### scan

Lane: **scan** (proposal). Spec: `screens/scan.md`.

| id | when | leaves to |
|---|---|---|
| `scan.starting` | The camera is opening | Becomes `scan.settling`, or a `scan.camera-*` state |
| `scan.settling` | Exposure and colour balance are being fixed. Nothing is read | Becomes `scan.looking` |
| `scan.looking` | Running; no side read; no cube in view | Becomes `scan.in-view` |
| `scan.in-view` | A side is seen but is not steady | Becomes `scan.reading`, or back to `scan.looking` / `scan.next-side` |
| `scan.reading` | The side is steady and counting. The next chip fills | A side is read (see below), then `scan.next-side`, `scan.conflict` or `scan.complete` |
| `scan.next-side` | One to five sides read; none in view | Becomes `scan.in-view` or `scan.seen-before` |
| `scan.seen-before` | The side in view is one already read; its chip is marked | Becomes `scan.next-side` when turned away |
| `scan.stuck` | No new side for 10 seconds. A hint panel is added to whichever state is current | **Enter by hand** > `review.partial` with the sides read so far. **Help** > `help.scanning`. Clears itself when a side is read |
| `scan.conflict` | Six sides are in and do not make a valid cube | Keeps scanning: showing a side again can resolve it. **Examine the colours** > `review.miscount` or `review.impossible`. **Start again** > `scan.confirm-restart` |
| `scan.complete` | Six sides make one valid cube. Held for at least 1.4 s while the solution is worked out | By itself > `solve.hold`, or `scan.solve-failed` |
| `scan.solve-failed` | The cube was read but no solution could be worked out | **Examine the colours** > `review.valid`. **Scan again** > `scan.looking` |
| `scan.resuming` | The app came back to the front, or the lid was opened, mid-scan. The camera restarts; sides already read are kept | Becomes whichever state fits |
| `scan.camera-none` | No camera | **Look again** > `scan.starting`. **Enter by hand** > `review.empty`. Back > `home.*` |
| `scan.camera-busy` | Another program is using the camera | **Try again** > `scan.starting`. **Enter by hand**. Back |
| `scan.camera-blocked` | The operating system refuses access (Windows privacy settings, a Linux portal, macOS after a refusal) | **Open device settings**. **Try again**. **Enter by hand**. Back |
| `scan.camera-lost` | The camera stopped or was unplugged mid-scan. Sides read are kept | **Try again** > `scan.resuming`. **Select a camera** > `scan.camera-picker`. **Enter by hand** > `review.partial`. Back |
| `scan.camera-failed` | Any other camera error. Shows the error code for a bug report | **Try again**. **Enter by hand**. Back |
| `scan.more` | Sheet: **Enter by hand**, **Select a camera** (desktop, more than one), **Change camera** (phone), **Scanning help**, **Settings** | Each item; back closes the sheet |
| `scan.camera-picker` | Sheet listing cameras. Desktop | Choosing one > `scan.starting`. Back closes |
| `scan.confirm-leave` | Dialog. Back or **Cancel** with at least one side read | **Continue the scan** > the state beneath. **Stop** > `home.*` |
| `scan.confirm-restart` | Dialog. **Start again** with at least one side read | **Keep these** > the state beneath. **Start again** > `scan.looking` |

Events inside the screen that tests assert on but that are not states: *a
side is read* (the chip fills, a haptic tick, a screen-reader announcement
"Side 3 of 6 read").

Entered from: `home`, `permission`, `complete`, `solve.lost`,
`review` (**Scan the cube**).

### review

Lane: **scan** (proposal, recovery plan R3). The same screen checks a scan
and takes a cube entered by hand. Spec: `screens/review.md`.

| id | when | leaves to |
|---|---|---|
| `review.empty` | Hand entry; only the six centres are set | Becomes `review.partial` on the first sticker |
| `review.partial` | Some stickers are unset. Shows how many are left | Becomes one of the three below when the last is set |
| `review.miscount` | Every sticker is set but some colour does not appear nine times. Names the colours that are over and under | Fixing it > `review.impossible` or `review.valid` |
| `review.impossible` | Nine of each, but no real cube looks like this | Fixing it > `review.valid` |
| `review.valid` | A valid cube. **Solve** is enabled | **Solve** > `review.working` |
| `review.working` | The solution is being worked out | By itself > `solve.hold`, or `review.solve-failed` |
| `review.solve-failed` | No solution could be worked out | **Try again** > `review.working`. **Scan the cube** > `scan.starting` |
| `review.confirm-discard` | Dialog. Back with stickers entered or changed | **Keep the colours** > the state beneath. **Discard** > where it was opened from |

In every state: **Scan the cube** > `scan.starting` (through
`review.confirm-discard` if there are changes); **Help** > `help.entering`.

Entered from: `home` (hand entry), `scan.conflict`, `scan.stuck`,
`scan.more`, `scan.solve-failed`, any `scan.camera-*`, `solve.hold`
(**Examine the colours**), `permission`.

### solve

Lane: **solve** (proposal for the chrome). Spec: `screens/solve.md`.

| id | when | leaves to |
|---|---|---|
| `solve.working` | The solution is still being worked out when the screen opens. Normally hidden behind `scan.complete` | By itself > `solve.hold`, `solve.already-solved` or `solve.failed` |
| `solve.failed` | No solution. Should not happen for a valid cube; if it does it is said plainly | **Examine the colours** > `review.valid`. **Scan again** > `scan.starting`. **Home** |
| `solve.already-solved` | The cube that was read is solved | **Scan a different cube** > `scan.starting`. **Home** |
| `solve.hold` | Before the first turn: how to hold the cube, with the cube as scanned | **The cube is in this position** > `solve.move`. **Examine the colours** > `review.valid`. Back > `home.resume` |
| `solve.hold-resume` | The same, entered by **Continue**: says which turn it resumes at and to check the cube matches the picture | **It is the same** > `solve.move`. **It is different** > `solve.lost`. Back > `home.resume` |
| `solve.move` | One turn is shown. Waiting for the person to make it and advance | Advance > `solve.turning`. Previous > `solve.turning` (reversed). Menu > `solve.menu`. Back > `home.resume` |
| `solve.move-hint` | `solve.move` for the first turn of a first-ever solve, with a line saying how to advance | As `solve.move` |
| `solve.turning` | The turn plays on screen. About 0.4 s; nothing with reduced motion | By itself > `solve.move`, `solve.stage-done`, `solve.last-move` or `complete.default` |
| `solve.stage-done` | Between stages: the stage just finished, a prompt to check the cube against the picture, and what the next stage does | **Continue** > `solve.move`. **It is different** > `solve.lost` |
| `solve.last-move` | The last turn is shown. The advance control reads **Finish** | Advance > `solve.turning` > `complete.default` |
| `solve.auto` | Timer mode: turns advance at a set pace; a bar counts down | A tap anywhere > `solve.auto-paused`. Stage ends still stop at `solve.stage-done` |
| `solve.auto-paused` | Timer mode, paused. Also where the app returns to after being in the background | **Continue** > `solve.auto`. **Previous**. Menu |
| `solve.menu` | Sheet: **Continue**, **How to hold the cube**, **The cube is different from the picture**, **Settings**, **Close this solve** | Each item. Back closes the sheet |
| `solve.lost` | The cube and the picture disagree. Says what to try, in order | **Go back one turn** > `solve.move`. **Scan the cube again** > `scan.starting` (the new scan replaces this solve). **Continue** > `solve.move` |

Entered from: `scan.complete`, `review.working`, `home.resume`,
`history.list` (an unfinished entry).

If the app is closed or killed mid-solve, the next launch shows
`home.resume`.

### complete

Lane: **solve** (chrome: experience). Spec: `screens/complete.md`.

| id | when | leaves to |
|---|---|---|
| `complete.default` | The last turn has been advanced | **Scan a different cube** > `permission.ask` or `scan.starting`. **Look at the solution again** > `solution.overview`. **Done** or back > `home.*`. **The cube is not solved** > `complete.not-solved` |
| `complete.not-solved` | Sheet: says that a wrong turn somewhere is the usual cause, and that scanning again carries on from where the cube is | **Scan the cube again** > `scan.starting`. **Close** > `complete.default` |

### solution

Lane: experience, drawing the solve lane's cube. "Look at the solution again".
Spec: `screens/solution.md`.

| id | when | leaves to |
|---|---|---|
| `solution.overview` | Opened. The cube as the scan read it; the five stages with their turns | Choosing a turn or **Play** > `solution.stepping` / `solution.playing`. Back > where it was opened from |
| `solution.stepping` | A turn is selected. The cube shows the state before it | **Next**, **Previous**, **Play**. Back |
| `solution.playing` | Turns play by themselves | **Pause** > `solution.stepping`. Reaching the end > `solution.end` |
| `solution.end` | After the last turn. The cube is solved | **Start again** > `solution.overview`. Back |

Entered from: `complete.default`, `history.list`.

### history

Lane: experience. Spec: `screens/history.md`.

| id | when | leaves to |
|---|---|---|
| `history.empty` | Nothing has been solved yet | **Scan a cube** > as on `home`. Back > `home.*` |
| `history.list` | One or more solves, newest first. Unfinished ones are marked | A finished entry > `solution.overview`. An unfinished one > `solve.hold-resume`. **Delete** on an entry > `history.confirm-delete`. **Clear history** > `history.confirm-clear`. Back |
| `history.off` | Keeping history is switched off | **Open settings** > `settings.main`. Back |
| `history.confirm-delete` | Dialog | **Keep it** / **Delete** > `history.list` or `history.empty` |
| `history.confirm-clear` | Dialog | **Keep them** / **Clear** > `history.list` or `history.empty` |

### settings

Lane: experience. Spec: `screens/settings.md`.

| id | when | leaves to |
|---|---|---|
| `settings.main` | Opened | Each row. **About Cubeulator** > `about.default`. **Help** > `help.topics`. Back > where it was opened from |
| `settings.language` | The list of languages. A page on compact, a dialog on expanded | Choosing one applies it at once and returns. Back |
| `settings.camera-finding` | Desktop: cameras are being listed | Becomes `settings.camera-list` or `settings.camera-none` |
| `settings.camera-list` | Desktop: one or more cameras; one is chosen | Choosing; **Look again** |
| `settings.camera-none` | Desktop: none found | **Look again** |
| `settings.camera-allowed` | Android, iOS, macOS: access is allowed | **Open device settings** |
| `settings.camera-refused` | Android, iOS, macOS: access is refused or not yet asked | **Let the app use the camera** > `permission.ask` |
| `settings.camera-unsupported` | This build cannot use this device's camera | Nothing to do; says so |
| `settings.confirm-clear` | Dialog: clear history | **Keep them** / **Clear** |
| `settings.developer` | Developer builds only: graphics backend, cube style, frame-rate display | - |
| `settings.restart-needed` | Developer builds: a backend was chosen that needs a restart | - |

### about, licences, privacy

Lane: experience. Specs: `screens/about.md`, `screens/licences.md`,
`screens/privacy.md`.

| id | when | leaves to |
|---|---|---|
| `about.default` | Opened from Settings, or the macOS application menu | **Licences** > `licences.list`. **Privacy** > `privacy.default`. **Source code** opens the browser. **Copy** and **Copy details** put text on the clipboard and stay here. Back |
| `licences.list` | Cubeulator's own licence and one row per third-party component | A row > `licences.detail`. Back |
| `licences.detail` | One component's notice in full | Back > `licences.list` |
| `licences.unavailable` | The generated notices could not be loaded | Says where the notices are published. Back |
| `privacy.default` | The statement: no picture is saved; history stays on this device; no internet | Back |

### help

Lane: experience. Spec: `screens/help.md`.

| id | when | leaves to |
|---|---|---|
| `help.topics` | The list of topics | A topic. **How it works** > `first-run.revisit`. Back |
| `help.scanning` | How to hold the cube for the camera; light; glare | Back |
| `help.entering` | Entering the colours by hand | Back |
| `help.holding` | How to hold the cube for the solve: yellow on top, green facing you | Back |
| `help.turns` | Words for the turns: side, layer, turn; the six directions; quarter and half | Back |
| `help.lost` | When the cube does not match the picture | Back |
| `help.cubes` | Cubes that you can use and which do not | Back |
| `help.notation` | The letters, for anyone who has switched them on | Back |
| `help.keys` | Keyboard keys. Desktop only | Back |

### learners

Teaching mode (`teaching/README.md`). Lane: experience. Spec: `screens/learners.md`.

| id | when | leaves to |
|---|---|---|
| `learners.cards` | **Learn** on a device several people share, with more than one card | A card > `learn.path`. **New person** > `learners.picking`. Back > `home.*` |
| `learners.one` | The same, with one card | The card or **Continue** > `learn.path`. **Not me** > `learners.picking`. Back > `home.*` |
| `learners.welcome-back` | **Learn** on the web, coming back, before anyone has added a person | **Continue** > `lesson.default`. **Start from lesson 1** > `learners.start-fresh`. Back > `home.*` |
| `learners.picking` | **Select a picture** on the path after the first tick, **Add a person** or **Change the picture** in its menu, **New person** or **Not me** | **Done** > `learn.path`. **Cancel** or Back > where it was asked for |
| `learners.remove` | **Remove** under a card | **Keep it** > the cards. **Remove** > the cards, or `learn.path` after the last |
| `learners.start-fresh` | **Start from lesson 1** | **Keep them** > `learners.welcome-back`. **Start from lesson 1** > `lesson.default` |
| `learners.menu` | The button in the path's top bar | An item > its screen. **Close**, a press outside, Esc or Back > `learn.path` |
| `learners.start-again` | **Start again** in the menu | **Keep my ticks** or **Start again** > `learn.path` |

### learn

Teaching mode. Lane: experience. Spec: `screens/learn.md`.

| id | when | leaves to |
|---|---|---|
| `learn.path` | The lessons of a course in order: done, the one the learner is up to, and still to do | A step, or **Start** or **Continue** beside the path when wide > `lesson.default`. The course switch > the other course's path. Back > `home.*` |
| `learn.course-done` | Every lesson of the course on show is ticked | A step > `lesson.ticked`. **Try the 2x2** (or the 3x3) > `learn.path`. Back > `home.*` |

### lesson

Teaching mode. Lane: experience. Spec: `screens/lesson.md`.

| id | when | leaves to |
|---|---|---|
| `lesson.default` | A lesson not yet done is open: its words, a picture and the cube | **It is done** > `lesson.celebrating`. **Cube check** > `check.looking`. **Help** > `hint.which-piece`. **Practice** > `drill.choose` (a Twist lesson: `drill.on-screen`). A cube that is not far enough along > `comeback.offer`. Another step of the path (wide) > that lesson. Back > `learn.path` |
| `lesson.meet` | The first lesson of a course: its pieces | **Try some turns** (3x3) > `lesson.turning`. **It is done** (2x2) > `lesson.celebrating`. Back > `learn.path` |
| `lesson.turning` | The 3x3's first lesson: one turn at a time on the cube on screen | The two turns, or **It is done** > `lesson.celebrating`. A different turn: **Undo**, or turn it back. Back or **The three pieces** > `lesson.meet` |
| `lesson.ticked` | A lesson already done is open | **Next lesson** > the next that is not done. Otherwise as `lesson.default` |
| `lesson.words` | **Cube words** in the bar, over the lesson or any panel on it; **Show this move** under a step; or **Cube words** on the path | **Close**, a press outside, Esc or Back > where it was opened from |
| `lesson.celebrating` | A lesson has just been ticked off | **Next** > `lesson.default`. **All lessons** or Back > `learn.path` |
| `lesson.course-done` | The tick that finished a course | **Try the 2x2** (or the 3x3) > `learn.path`. **All lessons** or Back > `learn.course-done` |

### check

Teaching mode, over a lesson. Lane: scan. Spec: `screens/check.md`.

| id | when | leaves to |
|---|---|---|
| `check.looking` | The camera is reading the learner's cube | Becomes one of the four answers below. **It is done** ticks the lesson > `lesson.default`. **Back to the lesson** or Back > `lesson.default` |
| `check.done` | The cube has what the lesson makes, which is ticked | **Continue** > `lesson.default`, which celebrates it and offers the next. Back > `lesson.default` |
| `check.nearly` | Something of this lesson is still to do; that piece is lit | **Back to the lesson** or Back > `lesson.default`. **Help me** (**Show how to correct it** where the whole cube was turned) > `hint.which-piece`. **Check again** > `check.looking` |
| `check.earlier-broke` | Something from an earlier lesson came undone, and is named | **Show how to correct it** > `hint.which-piece`, or with much undone **Show how to prepare** > `comeback.offer`. **Back to the lesson** or Back > `lesson.default`. **Check again** > `check.looking` |
| `check.unseen` | The camera could not read the cube | **Try again** > `check.looking`. **It is done** ticks the lesson > `lesson.default`. **Back to the lesson** or Back > `lesson.default` |

### hint

Teaching mode, over a lesson. Lane: experience. Spec: `screens/hint.md`.

| id | when | leaves to |
|---|---|---|
| `hint.need-cube` | **Help**, and the app does not know the learner's cube | **Show the cube to the camera** > `hint.scanning`. **Use a cube on the screen** > `hint.which-piece`. Back > `lesson.default` |
| `hint.scanning` | **Show the cube to the camera**, or **Show the cube again** | The cube read > `hint.which-piece`, `hint.not-ready` or `hint.done`. **Use a cube on the screen** > `hint.which-piece`. Back > `lesson.default` |
| `hint.not-ready` | Much of an earlier lesson is still to do | **Yes, help me** or **Use a cube on the screen** > `hint.which-piece`. **Other procedures** > `comeback.offer`. **Show the cube again** > `hint.scanning`. Back > `lesson.default` |
| `hint.which-piece` | **Help**, when the cube is known: the piece to work on is lit | **How to do it** > `hint.idea`. **Show the cube again** > `hint.scanning`. Back > `lesson.default` |
| `hint.idea` | **How to do it**: a sentence and a drawing | **Show me** > `hint.show-me`. **Show the cube again** > `hint.scanning`. Back > `lesson.default` |
| `hint.show-me` | **Show me**: the exact turns, one at a time, with the camera following or on the cube on screen | **Next turn**, or the turn seen or made > the next one, and after a piece's last the next piece's first. The lesson made > `hint.done`. **Show the cube again** > `hint.scanning`. Back > `lesson.default` |
| `hint.done` | The cube has what the lesson makes | **It is done** > `lesson.celebrating`. **Try another one** > `hint.which-piece`. **Show the cube again** > `hint.scanning`. Back > `lesson.default` |

### drill

Teaching mode, over a lesson. Lane: experience. Spec: `screens/drill.md`.

| id | when | leaves to |
|---|---|---|
| `drill.choose` | **Practice**: on which cube? | **The cube on this screen** > `drill.on-screen`. **My own cube** > `drill.solved-first`. Back > `lesson.default` |
| `drill.on-screen` | Practising one skill on the cube on screen | Solving it > `drill.solved`. **Show the turns** > `drill.show-me`. **Use my own cube** > `drill.solved-first`. Back > `lesson.default`, nothing lost |
| `drill.show-me` | The turns that do it, one at a time, on the cube on screen | The last turn > `drill.solved`. Back > `lesson.default` |
| `drill.solved-first` | Practising on their own cube: is it solved? | **Yes** > `drill.set-up`. **No, help to solve it** > `drill.camera`. **Use the cube on the screen** > `drill.on-screen`. Back > `lesson.default` |
| `drill.set-up` | A few turns from a solved cube make the practice, one at a time; the same view shows how to do it, and how to solve the cube | The last turn > `drill.real-cube`, or `drill.solved`. Back > `lesson.default` |
| `drill.camera` | The camera reads their cube | The cube read > `drill.set-up`. **Use the cube on the screen** > `drill.on-screen`. Back > `lesson.default` |
| `drill.real-cube` | The same practice on a real cube | **It is done!** > `drill.solved`. **Show the turns** > `drill.set-up`. Back > `lesson.default`, nothing lost |
| `drill.solved` | You did it | **Another one** > `drill.on-screen` or `drill.set-up`. Back > `lesson.default` |

### comeback

Teaching mode, over a lesson. Lane: experience. Spec: `screens/comeback.md`.

| id | when | leaves to |
|---|---|---|
| `comeback.offer` | The lesson needs a cube further along than the one in hand | **Show the turns** > `comeback.camera` (or `comeback.turns`, the cube known). **Warm up** > `comeback.warm-up`. **Use the cube on the screen** > `drill.on-screen`. Back > `lesson.default` |
| `comeback.warm-up` | An earlier skill to do again | **It is done!** > the next, then `comeback.ready`. **Show the turns** > `comeback.camera` or `comeback.turns`. Back > `lesson.default` |
| `comeback.camera` | The camera reads their cube | The cube read > `comeback.turns`. **Use the cube on the screen** > `drill.on-screen`. Back > `lesson.default` |
| `comeback.turns` | One turn at a time to where the lesson starts | The last turn > `comeback.ready`, or the next warm-up. **The cube is different** > `comeback.camera`. Back > `lesson.default` |
| `comeback.ready` | Their cube is ready for the lesson | **Start the lesson** or Back > `lesson.default` |

## Interruptions

| what happens | scan | solve | elsewhere |
|---|---|---|---|
| The app goes to the background, the screen locks, the lid closes | The camera is released. On return: `scan.resuming`, sides kept | Place kept. Timer mode returns paused (`solve.auto-paused`) | As left |
| The app is killed, or the device restarts | Sides are lost; next launch is `home.*` | Next launch is `home.resume` | Next launch is `home.*` |
| A phone call or system dialog covers the app | As background | As background | - |
| The camera is unplugged | `scan.camera-lost` | No effect | `home.no-camera` when next on `home` |
| The window is resized across a size class, or the device is rotated | Layout changes; state, focus and scroll position are kept | The same | The same |
| The language, theme, text size or motion setting changes while the app is open | Applied at once, on every screen, without losing state | The same | The same |

## Journeys the system tests walk

From the plan, mapped to ids so each can be scripted:

1. **First launch to solved and round again.** `first-run.welcome` >
   `home.default` > `scan.starting` ... `scan.complete` > `solve.hold` >
   `solve.move` ... `solve.stage-done` ... `solve.last-move` >
   `complete.default` > `scan.starting`.
2. **Permission refused, then granted.** `home.default` > `permission.ask`
   > `permission.refused` > `permission.ask` > `scan.starting`.
3. **No camera.** `home.no-camera` > `review.empty` ... `review.valid` >
   `solve.hold`.
4. **Cancel mid-scan.** `scan.next-side` > `scan.confirm-leave` >
   `home.default`.
5. **A scan that does not make a valid cube.** `scan.conflict` >
   `review.miscount` > `review.valid` > `solve.hold`.
6. **Interrupted solve.** `solve.move` > (restart) > `home.resume` >
   `solve.hold-resume` > `solve.move`.
7. **Lost.** `solve.move` > `solve.menu` > `solve.lost` > `scan.starting`.
8. **Every setting changed and still set after a restart.**
9. **Language and theme switched live**, on `home`, `scan` and `solve`.
10. **Back at every screen**, by the platform's key and by the on-screen
    control.
11. All of the above **by keyboard alone**, at **compact and expanded**
    sizes, in **both themes**, in the **pseudo-locale** and in a
    **right-to-left** locale.
