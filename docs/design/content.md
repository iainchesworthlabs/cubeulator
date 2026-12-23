# Content

> [!NOTE]
> **Status in 0.2.0-beta.4:** The voice, the glossary and the strings are the
> app's as far as they are used: the QML asks for 350 of the 535 strings in the
> inventory (`python tools/i18n/check_ids.py --lupdate <lupdate> --unused` lists
> the rest), and the rest belong to screens that are not built (First run,
> Privacy, Help, the design's camera states, the pause menu) or to settings that
> are not. Every word on every screen asks for its string by id, and there is one
> string for each meaning: where the scan and solve screens said a thing
> differently from this page the owner decided which wording stays
> ([`../i18n.md`](../i18n.md), "Completing the translations").

How Cubeulator talks, the words it uses, and every string it shows.

The strings live in [`strings.json`](strings.json), with a stable key and
a note for translators on each. The table at the end of this page is
generated from that file, and so is the wording in the prototype: neither
can drift from it.

## Voice

The scan screen's guidance is the model: *"Hold one side of the cube
square to the camera."* It says one thing, in the order the person does
it, in words a ten-year-old knows.

| do | so not |
|---|---|
| **Say what to do next.** "Hold it still" | Describe the system. "Detection unstable" |
| **One instruction at a time** | "Hold the cube still and make sure it is well lit and square to the camera" |
| **Plain words.** side, turn, top, the picture | face, move, U layer, orthographic view |
| **Say what happened, then what to do.** "The camera is in use. Another program is using it. Close that program, then try again." | "Error: device busy" |
| **Be exact about what is kept and lost.** "The 3 sides read so far will be lost." | "Are you sure?" |
| **State facts flatly.** "This cube is already solved." | "Great news!" "Oops!" "Sorry" |
| **Name the button for what it does.** Stop, Discard, Scan again | OK, Yes, Confirm |
| **Address the person as "you"; the app is "Cubeulator"**, and only when it must be named | "we", "I", "the app" |
| **Sentence case everywhere**, including buttons and titles | Title Case, ALL CAPS |

Smaller rules:

- A heading has no full stop. A sentence does, including a one-sentence
  body. Guidance on the scan screen has none: it is an instruction read at
  a glance, not prose.
- An ellipsis (one character, `…`) means "this is happening now":
  "Starting the camera…". Nowhere else.
- No exclamation marks, except in Learn. "Solved" is enough.
- Write in Simplified Technical English (ASD-STE100), by the rules in
  [Writing the site pages](../site-style.md): no contractions, no idioms,
  active voice, and no "-ing" or "has done" verb forms. Say "Wait for the
  camera…", not "Starting the camera…". The label of a button or a screen is
  a name, and stays short.
- Numbers are digits: "3 of 6 sides read". They are formatted by the
  locale.
- Never "please". Never "simply", "just" or "easy": if it were easy they
  would not need telling.
- A button's label and the title of where it leads use the same words.
- The safe choice in a dialog says what stays: **Keep scanning**, **Keep
  it**, **Keep editing**.

## Glossary

Each word has one meaning and each thing has one word. Translators get
this table.

| word | means | never |
|---|---|---|
| **cube** | The puzzle: a 3x3, and since 0.2.0-beta.1 any size from 2×2 to 5×5. Also the picture of it on screen | Rubik's (a trade mark), puzzle |
| **side** | One of the cube's six sides. Named by the colour of its centre ("the red side") or by where it is as held ("the top") | face (reads as a person's face; the repository is public and the rule is to say *side*) |
| **sticker** | One of the coloured squares on a side: nine on a 3x3, N × N on a cube of size N | facelet, tile, cell, square |
| **centre** | The middle sticker of a side. It never moves, so it names the side. A 2x2 or a 4x4 has none | - |
| **piece** | One of the small blocks the cube is made of. Used only in the stage explanations and in "this cannot be a real cube" | cubie |
| **layer** | A side together with the pieces that turn with it. Used only in the stage explanations ("bottom layer", "middle layer") | slice |
| **turn** | One movement: a side turned a quarter or a half | move (cubers' word; see notation) |
| **quarter turn, half turn** | 90 and 180 degrees | 90°, 180°, double |
| **top, bottom, left, right, front, back** | The six sides as the person holds the cube: yellow centre on top, green centre facing them | up, down (as side names); U, D, L, R, F, B |
| **to the left, to the right** | Which way the top or bottom goes, from where the person is | clockwise (for these sides) |
| **upwards, downwards** | Which way the left or right side goes: the part facing the person moves up or down | away, towards; forwards, backwards |
| **clockwise, anticlockwise** | Which way the front or back goes, **as seen from the front** | counter-clockwise (in the British source) |
| **scan** | Showing the cube to the camera so that it is read | capture, detect |
| **read** | What the app does to a side ("3 of 6 sides read") | captured, detected, recognised |
| **the picture** | The cube drawn on the solve screen | model, render, 3D view |
| **the camera picture** | What the camera sees, on the scan screen | preview, feed, frame |
| **stage** | One of the parts of the solve: five in the Beginner method, fewer in the others, more on a bigger cube | step (a step would be a turn), phase |
| **solve** | Following the turns. Also the record of one ("unfinished solve") | session, run |
| **history** | The list of past solves | log, records |
| **mark** | The shape drawn on a cube colour | pattern, symbol, icon |
| **continue** | Go on with what was in progress | carry on, resume, proceed |
| **this device** | The phone, tablet or computer | your computer, your phone |

## Naming a turn

A turn is shown as three parts, largest first, and read aloud as one
sentence. What a turn *is* belongs to the solve lane; this is how it is
worded.

| notation | shown | spoken (`turn.*`) |
|---|---|---|
| U | **Top** · to the left · Quarter turn | Turn the top a quarter turn to the left. |
| U' | **Top** · to the right · Quarter turn | Turn the top a quarter turn to the right. |
| U2 | **Top** · either way · Half turn | Turn the top a half turn. |
| D | **Bottom** · to the right · Quarter turn | Turn the bottom a quarter turn to the right. |
| D' | **Bottom** · to the left · Quarter turn | Turn the bottom a quarter turn to the left. |
| R | **Right** · upwards · Quarter turn | Turn the right side a quarter turn upwards. |
| R' | **Right** · downwards · Quarter turn | Turn the right side a quarter turn downwards. |
| L | **Left** · downwards · Quarter turn | Turn the left side a quarter turn downwards. |
| L' | **Left** · upwards · Quarter turn | Turn the left side a quarter turn upwards. |
| F | **Front** · clockwise · Quarter turn | Turn the front a quarter turn clockwise. |
| F' | **Front** · anticlockwise · Quarter turn | Turn the front a quarter turn anticlockwise. |
| B | **Back** · anticlockwise · Quarter turn · as seen from the front | Turn the back a quarter turn anticlockwise, as seen from the front. |
| B' | **Back** · clockwise · Quarter turn · as seen from the front | Turn the back a quarter turn clockwise, as seen from the front. |
| D2, R2, L2, F2, B2 | as U2 | as U2 |

Why this way:

- **Direction is always from where the person is.** In notation, a
  clockwise turn of the bottom is clockwise *looking up at it from
  underneath*, which from above goes the other way. That is the commonest
  beginner's mistake. Here nobody has to imagine looking at a side they
  cannot see.
- **The top and bottom go left or right; the left and right go up or
  down.** Those are the directions a thumb pushes.
- **The back is the hard one.** It is given as seen from the front, with
  those words added, and the picture shows it. E6 should watch this turn
  in particular.
- **The side's centre colour is shown beside its name**, as a swatch with
  its mark, so "Top" can be checked against the cube.
- **Left and right are never mirrored** in right-to-left languages. They
  are the cube's left and right.

## Notation

Off by default (Settings > Solving > Show cube notation).

- When on, the letters appear after the amount, in a key-name box, in the
  mono face: `R'`. They never replace the words.
- Notation is the standard one: U, D, L, R, F, B; an apostrophe for
  anticlockwise as that side is faced; 2 for a half turn. It is **never
  translated**, never mirrored, never shown in another script's digits.
- **Review the solution** shows each stage's turns as one line of notation
  when the setting is on, because that is how cubers read an algorithm.
- The word "move" appears nowhere. Help > Cube notation explains the
  letters to anyone who has switched them on.

## The stages

The Beginner method's five stages, in plain names. The other methods and the bigger cubes have stages of their own (`stage.f2l`, `stage.reduce`, `stage.finish`, `stage.parity`, `stage.centres`, `stage.edges`, `stage.corners`). "Orient" and "permute the last
layer" are cubers' terms and are not used.

| # | solver's name | shown as | what it does | why |
|---|---|---|---|---|
| 1 | Cross | **White cross** | Put the four white edge pieces on the bottom, each lined up with the colour of its side. | Everything else is built on this cross. |
| 2 | White corners | **White corners** | Put the four white corners in place to finish the bottom layer. | That is one whole layer solved, and it stays solved from here on. |
| 3 | Middle edges | **Middle layer** | Put the four edge pieces of the middle layer in place. | Two layers are then solved. Only the top is left. |
| 4 | Orient last layer | **Yellow top** | Turn the top layer's pieces over until the whole top is yellow. | The pieces are already in the top layer. This only turns them the right way up. |
| 5 | Permute last layer | **Top layer in order** | Move the top layer's pieces round to their own places. | They are the right way up but in the wrong order. Put them in order and the cube is solved. |

"What" is always shown at a stage change. "Why" is shown when Settings >
Solving > Explain each stage is on, which it is by default, and always in
Review the solution.

## For translators

- **Source language: British English.** "Colour", "centre", "licence"
  (noun), "anticlockwise". It is the only English: there is
  no US or Australian variant.
- **Keys are ids, not English.** A key never changes once a translation
  exists for it. A string whose meaning changes gets a new key.
- **Whole sentences.** Nothing is built by joining fragments, with one
  exception that is a display layout and not a sentence: the three parts
  of a turn (side, direction, amount) are shown on separate lines and are
  translated as three labels. The spoken form is a whole sentence of its
  own.
- **Placeholders** are `%1`, `%2`; they may be reordered. `%n` is a count
  and the string has plural forms: supply every form your language has
  (Arabic has six; Japanese and Chinese have one).
- **Length.** Design allows 40% more than the English. Buttons wrap rather
  than cut off, but one or two words is the aim for anything on the solve
  screen, which is read from arm's length.
- **Do not translate:** Cubeulator; notation letters; key names (`Space`).
- **Do translate** the six colour names, the six side names and the six
  directions with great care: they are the product. Test them against a
  real cube, held yellow on top and green in front.
- **Capitals.** Small-capital labels are capitalised by the app, not in
  the string. Write them in sentence case.
- **Right to left.** Write "left" and "right" as the physical left and
  right. The app does not swap them.
- Machine drafts are allowed as a start. Each language needs one fluent
  reader, with a cube, before release (plan, E5).

## String inventory

<!-- strings:begin -->
1127 strings. Generated from `strings.json` by `tools/build.py`; edit that file, not this table.


#### `app`

| key | English | note for translators |
|---|---|---|
| `app.name` | Cubeulator | The product name. Never translated, never transliterated. |
| `app.tagline` | Scan. Solve. / In your hands. | The headline on the home screen. Two lines. Short, confident. 'In your hands' means both 'you do the turning' and 'the cube is in your hands'; keep whichever sense reads naturally. |

#### `common`

| key | English | note for translators |
|---|---|---|
| `common.back` | Back | Button. Goes to the previous screen. |
| `common.close` | Close | Button. Closes a sheet or dialog. |
| `common.cancel` | Cancel | Button. |
| `common.done` | Done | Button. Leaves a screen the person has finished with. |
| `common.help` | Help | Button and screen title. |
| `common.settings` | Settings | Button and screen title. |
| `common.home` | Home | Button. Goes to the first screen. |
| `common.tryAgain` | Try again | Button. |
| `common.lookAgain` | Look again | Button. Searches for cameras again. |
| `common.on` | On | State of a switch. |
| `common.off` | Off | State of a switch. |
| `common.openDeviceSettings` | Open device settings | Button. Opens the operating system's settings, outside the app. |
| `common.enterByHand` | Enter colours by hand | Button. Opens the screen where the cube's colours are typed in instead of scanned. |
| `common.scanAgain` | Scan again | Button. |
| `common.scanInstead` | Scan the cube | Button on the hand-entry screen. Switches to the camera. |
| `common.more` | More | Button. Opens a short list of less common actions. |
| `common.carryOn` | Continue | Button. Continue what was in progress. US: 'Continue'. |

#### `colour`

| key | English | note for translators |
|---|---|---|
| `colour.white` | White | A cube colour, as a label under a swatch. |
| `colour.yellow` | Yellow | A cube colour. |
| `colour.orange` | Orange | A cube colour. |
| `colour.red` | Red | A cube colour. |
| `colour.green` | Green | A cube colour. |
| `colour.blue` | Blue | A cube colour. |
| `colour.unset` | Not set | Read out for a sticker whose colour has not been entered yet. |
| `colour.word.white` | white | A cube colour as a bare word inside a sentence (solve.holdLine.hold, solve.holdLine.holding), so lower case in English. Write it as your language writes a colour there: lower case where that is the rule, a capital where the colour is a noun, as in German. It is the same colour as colour.white. |
| `colour.word.yellow` | yellow | A cube colour as a bare word inside a sentence (solve.holdLine.hold, solve.holdLine.holding), so lower case in English. Write it as your language writes a colour there: lower case where that is the rule, a capital where the colour is a noun, as in German. It is the same colour as colour.yellow. |
| `colour.word.green` | green | A cube colour as a bare word inside a sentence (solve.holdLine.hold, solve.holdLine.holding), so lower case in English. Write it as your language writes a colour there: lower case where that is the rule, a capital where the colour is a noun, as in German. It is the same colour as colour.green. |
| `colour.word.blue` | blue | A cube colour as a bare word inside a sentence (solve.holdLine.hold, solve.holdLine.holding), so lower case in English. Write it as your language writes a colour there: lower case where that is the rule, a capital where the colour is a noun, as in German. It is the same colour as colour.blue. |
| `colour.word.orange` | orange | A cube colour as a bare word inside a sentence (solve.holdLine.hold, solve.holdLine.holding), so lower case in English. Write it as your language writes a colour there: lower case where that is the rule, a capital where the colour is a noun, as in German. It is the same colour as colour.orange. |
| `colour.word.red` | red | A cube colour as a bare word inside a sentence (solve.holdLine.hold, solve.holdLine.holding), so lower case in English. Write it as your language writes a colour there: lower case where that is the rule, a capital where the colour is a noun, as in German. It is the same colour as colour.red. |

#### `colourSide`

| key | English | note for translators |
|---|---|---|
| `colourSide.white` | White side | A side of the cube is named by the colour of its centre sticker. Use the word for 'side', never 'face'. |
| `colourSide.yellow` | Yellow side | See colourSide.white. |
| `colourSide.orange` | Orange side | See colourSide.white. |
| `colourSide.red` | Red side | See colourSide.white. |
| `colourSide.green` | Green side | See colourSide.white. |
| `colourSide.blue` | Blue side | See colourSide.white. |

#### `mark`

| key | English | note for translators |
|---|---|---|
| `mark.ring` | ring | The mark drawn on yellow stickers. Read by screen readers and used in Help. |
| `mark.slash` | slash | The mark drawn on orange stickers: a short diagonal line. |
| `mark.plus` | plus | The mark drawn on red stickers. |
| `mark.dot` | dot | The mark drawn on green stickers. |
| `mark.bar` | bar | The mark drawn on blue stickers. |
| `mark.none` | no mark | White stickers carry no mark. |

#### `side`

| key | English | note for translators |
|---|---|---|
| `side.top` | Top | Which side of the cube to turn, as the person holds it. Shown very large on the solve screen; keep it to one or two short words. |
| `side.bottom` | Bottom | See side.top. |
| `side.left` | Left | See side.top. The left-hand side of the cube. |
| `side.right` | Right | See side.top. The right-hand side of the cube. |
| `side.front` | Front | See side.top. The side facing the person. |
| `side.back` | Back | See side.top. The side facing away from the person. Not the 'Back' navigation button: that is common.back. |

#### `dir`

| key | English | note for translators |
|---|---|---|
| `dir.left` | to the left | Which way to turn the top or bottom, from where the person is holding the cube. Never mirrored in right-to-left languages: it is the physical left. |
| `dir.right` | to the right | See dir.left. |
| `dir.up` | up | Which way to turn the left or right side: the part facing the person moves up. |
| `dir.down` | down | Which way to turn the left or right side: the part facing the person moves down. |
| `dir.cw` | clockwise | Which way to turn the front or back, always as seen from the front. |
| `dir.ccw` | anticlockwise | See dir.cw. US: 'counterclockwise'. |
| `dir.either` | in one direction or the other | Shown for a half turn, where the direction does not matter. |
| `dir.seenFromFront` | as seen from the front | Added under a turn of the back side, because the person cannot see it. |

#### `amount`

| key | English | note for translators |
|---|---|---|
| `amount.quarter` | Quarter turn | How far to turn: 90 degrees. The solve screen's move label has the same amount after a dot, in lower case: solve.amount.quarter. Whether a word keeps its capital after a separator is each language's own, so that is a string of its own. |
| `amount.half` | Half turn | How far to turn: 180 degrees. See amount.quarter: the move label has it after a dot as solve.amount.half. |

#### `turn`

| key | English | note for translators |
|---|---|---|
| `turn.U1` | Turn the top a quarter turn to the left. | A whole instruction as one sentence. Read by screen readers and listed in Review the solution. 18 of these: six sides, three turns each. |
| `turn.U3` | Turn the top a quarter turn to the right. | See turn.U1. |
| `turn.U2` | Turn the top a half turn. | See turn.U1. |
| `turn.D1` | Turn the bottom a quarter turn to the right. | See turn.U1. |
| `turn.D3` | Turn the bottom a quarter turn to the left. | See turn.U1. |
| `turn.D2` | Turn the bottom a half turn. | See turn.U1. |
| `turn.R1` | Turn the right side a quarter turn up. | See turn.U1. Avoid any phrase that reads as the idiom 'right side up'. |
| `turn.R3` | Turn the right side a quarter turn down. | See turn.U1. |
| `turn.R2` | Turn the right side a half turn. | See turn.U1. |
| `turn.L1` | Turn the left side a quarter turn down. | See turn.U1. |
| `turn.L3` | Turn the left side a quarter turn up. | See turn.U1. |
| `turn.L2` | Turn the left side a half turn. | See turn.U1. |
| `turn.F1` | Turn the front a quarter turn clockwise. | See turn.U1. |
| `turn.F3` | Turn the front a quarter turn anticlockwise. | See turn.U1. |
| `turn.F2` | Turn the front a half turn. | See turn.U1. |
| `turn.B1` | Turn the back a quarter turn anticlockwise, as seen from the front. | See turn.U1. |
| `turn.B3` | Turn the back a quarter turn clockwise, as seen from the front. | See turn.U1. |
| `turn.B2` | Turn the back a half turn. | See turn.U1. |

#### `stage`

| key | English | note for translators |
|---|---|---|
| `stage.1.title` | White cross | Name of the first of five stages of the solve. |
| `stage.1.what` | Put the four white edge pieces on the bottom. The side colour of each piece must be the same as its centre. | What this stage does, in one sentence. |
| `stage.1.why` | All the other stages start from this cross. | Why this stage is done, for someone learning the method. |
| `stage.2.title` | White corners | Name of the second stage. |
| `stage.2.what` | Put the four white corners in position to complete the bottom layer. | What this stage does. |
| `stage.2.why` | Then one full layer is solved, and it stays solved. | Why. |
| `stage.3.title` | Middle layer | Name of the third stage. |
| `stage.3.what` | Put the four edge pieces of the middle layer in position. | What this stage does. |
| `stage.3.why` | Then two layers are solved. Only the top layer is not solved. | Why. |
| `stage.4.title` | Yellow top | Name of the fourth stage. Cubers call it 'orienting the last layer'; do not use that phrase. |
| `stage.4.what` | Turn the pieces of the top layer until all of the top is yellow. | What this stage does. |
| `stage.4.why` | The pieces are in the top layer. This stage only turns their yellow sides up. | Why. |
| `stage.5.title` | Top layer in sequence | Name of the fifth stage. Cubers call it 'permuting the last layer'; do not use that phrase. |
| `stage.5.what` | Move the pieces of the top layer to their correct positions. | What this stage does. |
| `stage.5.why` | The yellow sides are up, but the sequence is incorrect. When the sequence is correct, the cube is solved. | Why. |
| `stage.f2l.title` | First two layers | Name of a stage the Intermediate method has instead of 'White corners' and 'Middle layer'. Cubers call it 'F2L'; do not use that term. |
| `stage.f2l.what` | Put each white corner together with its middle-layer edge. Then put the pair in position. Do one pair at a time. | What this stage does, in one sentence. |
| `stage.reduce.title` | Prepare the cube | Name of the first of two stages of the Advanced method. It does not look like progress: the cube is made ready for the second stage. |
| `stage.reduce.what` | Turn all the pieces the correct side up. Then move the middle-layer edges back to the middle. | What this stage does, in one sentence. |
| `stage.finish.title` | Last stage | Name of the second of two stages of the Advanced method. Also the word on a button (solve.finish); here it is a heading. |
| `stage.finish.what` | Solve the remaining pieces. Use turns of the top and bottom, and half turns of the other four sides. | What this stage does, in one sentence. |
| `stage.parity.title` | Prepare the cube | Name of the first stage of a solve of a cube bigger than 3x3 when it needs one. Shown with a number, like the other stages. 'Parity' is the cuber's word; do not use it. |
| `stage.parity.what` | Do these turns first. They prevent a change of position between two pieces. Only a large cube can have this fault. | What this stage does, in one sentence. |
| `stage.centres.title` | Centres | Name of a stage of a solve of a cube bigger than 3x3: gathering the middle stickers of each side. |
| `stage.centres.what` | Move the middle stickers of each side together to make one square of one colour. | What this stage does, in one sentence. |
| `stage.edges.title` | Edges | Name of a stage of a solve of a cube bigger than 3x3: pairing the edge pieces. |
| `stage.edges.what` | Put the edge pieces of the same colours together to make full edges. The cube then has twelve edges, the same as a 3x3. | What this stage does, in one sentence. |
| `stage.corners.title` | Corners | Name of the only stage of a solve of a 2x2. |
| `stage.corners.what` | Put the eight corners in their correct positions. A 2x2 has only corners. | What this stage does, in one sentence. |

#### `home`

| key | English | note for translators |
|---|---|---|
| `home.lede` | Show your cube to the camera. Then do one turn at a time until the cube is solved. | One sentence under the headline on the home screen. |
| `home.scan` | Scan a cube | The main button. Starts the camera. |
| `home.scan.line` | Point the camera at your cube. Then do the turns. | Under home.scan on the same large button: what scanning does. Short. |
| `home.history` | History | Button. Opens the list of past solves. |
| `home.other` | Different size of cube | Button on Home. Opens the screen for a cube the camera does not read: a different size, or a cube typed in as the scramble that mixed it up. |
| `home.findingCamera` | Wait for the camera… | Shown briefly at start-up on a computer. |
| `home.noCamera.title` | No camera found | Heading of a notice. |
| `home.noCamera.body` | Connect a camera and look again. You can also enter the colours by hand. | Body of the notice. |
| `home.unsupported.title` | You cannot scan on this device | Heading of a notice on a device whose camera this version cannot use. |
| `home.unsupported.body` | This version cannot use this device's camera. You can enter the colours by hand. | Body of the notice. |
| `home.resume.title` | Unfinished solve | Heading of a card offering to continue a solve that was left part-way. |
| `home.resume.body` | Turn %1 of %2 | %1 is the turn reached, %2 the total. Both are numbers in the reader's own digits. |
| `home.resume.discard` | Discard | Button. Throws the unfinished solve away. |
| `home.discard.title` | Discard this solve? | Dialog title. |
| `home.discard.body` | If you want to solve the cube after this, you must scan it again. | Dialog body. |
| `home.discard.keep` | Keep it | Dialog button: the safe choice. |

#### `entry`

| key | English | note for translators |
|---|---|---|
| `entry.title` | Different cube | Title of the screen reached from Home by "Another size of cube". |
| `entry.size.label` | Size | Small heading above the buttons that choose the size of the cube: 2×2, 3×3 and so on. |
| `entry.size.option` | %1×%1 | A size of cube on a button: the side length twice, as in 5×5. %1 is the number in the reader's own digits. |
| `entry.size.camera` | The camera reads this cube. Scan it, or type its scramble here. | Under the size buttons: the camera reads every size offered. |
| `entry.scramble.label` | Its scramble | Small heading above the box where the scramble is typed. A scramble is the list of moves that mixed the cube up, as a timer or a puzzle site shows it. |
| `entry.scramble.placeholder` | Type or paste the moves, such as R U R' U' F2 2R Rw | Grey text in the empty scramble box, showing what a scramble looks like. The moves are cubing notation and are not translated. |
| `entry.scramble.help` | Write the moves with a space between them. U' turns in the opposite direction and F2 is a half turn. 2R is the second layer in from R. Rw turns two layers together. | Under the scramble box. The letters and marks are notation and stay as they are. |
| `entry.solve` | Solve it | Main button of the screen for another size of cube. Works out the solution from the scramble. |
| `entry.scan` | Scan the cube | Button shown when 3×3 is chosen. Goes to the camera. |
| `entry.error.unknownMove` | ‘%1’ is not a move. Examples of moves are R, U', F2, 2R and Rw. | Shown under the scramble box when a word in it is not a move. %1 is that word. |
| `entry.error.layer` | ‘%1’ turns a layer that a %2×%2 cube does not have. | Shown when a move names a layer the chosen size does not have, such as 5R on a 4×4. %1 is that move, %2 the size in the reader's own digits. |
| `entry.error.empty` | Type the scramble first. | Shown when Solve it is pressed with nothing typed. |
| `entry.error.solved` | These moves do not change the cube. Type a scramble that mixes the cube. | Shown when the scramble turns the cube back to solved, so there is nothing to solve. |

#### `firstRun`

| key | English | note for translators |
|---|---|---|
| `firstRun.title` | Solve your cube, one turn at a time | Headline of the welcome screen shown once, on first launch. |
| `firstRun.step1.title` | Scan | First of three numbered steps. |
| `firstRun.step1.body` | Show each of the cube's six sides to the camera. | Step body. |
| `firstRun.step2.title` | Hold | Second step. |
| `firstRun.step2.body` | Put this device in a vertical position. Hold the cube as shown in the picture. | Step body. 'This device' is a phone, tablet or computer. |
| `firstRun.step3.title` | Turn | Third step. |
| `firstRun.step3.body` | Do one turn at a time until the cube is solved. | Step body. |
| `firstRun.need.title` | These items are necessary | Heading above a short list. |
| `firstRun.need.cube` | A standard 3x3 cube with coloured stickers and dark plastic between them. | List item. 3x3 means three squares along each edge. |
| `firstRun.need.light` | Bright light on all of the cube, with no glare on the stickers. | List item. |
| `firstRun.start` | Start | Button. Leaves the welcome screen. |
| `firstRun.language` | Language | Button on the welcome screen. Opens the list of languages. |

#### `permission`

| key | English | note for translators |
|---|---|---|
| `permission.title` | Camera access | Screen title. |
| `permission.body` | Cubeulator reads your cube's colours with the camera. | First paragraph. |
| `permission.point1` | The camera picture stays on this device. | Reassurance, one of three. |
| `permission.point2` | The app does not save, upload or share pictures. | Reassurance. Must stay true: see docs/design/screens/privacy.md. |
| `permission.point3` | You can remove this permission in the settings of your device at all times. | Reassurance. |
| `permission.allow` | Let the app use the camera | Button. Makes the operating system show its own permission prompt. |
| `permission.notNow` | Not at this time | Button. Goes back without allowing. |
| `permission.refused.title` | Camera access is off | Screen title after the person refused, or when the device forbids it. |
| `permission.refused.body` | Cubeulator cannot scan without the camera. You can give camera access in your device's settings. You can also enter the colours by hand. | Body. |
| `permission.askAgain` | Try again | Button. Tries the system prompt once more. |
| `permission.system.camera` | Cubeulator uses the camera to read the colours on your cube. Pictures stay on this device. | The reason shown by iOS and macOS inside their own permission prompt (NSCameraUsageDescription). One or two sentences. |
| `permission.system.network` | The profiler lets a computer on this network measure the speed of Cubeulator. It sends times and data about this device. It does not send data to the internet. The profiler is not necessary to use Cubeulator. | The reason shown by iOS inside its own permission prompt (NSLocalNetworkUsageDescription). It is shown only when somebody has turned on Profile with Tracy on the Developer screen. |
| `permission.system.microphone` | Cubeulator does not record sound. It uses sound only to read lessons to you. | The reason iOS would show in a microphone prompt (NSMicrophoneUsageDescription). The app never asks for the microphone; Apple wants the text because of the library that reads lessons aloud. |

#### `scan`

| key | English | note for translators |
|---|---|---|
| `scan.title.starting` | Wait for the camera… | Headline on the scan screen. |
| `scan.title.progress` | %1 of 6 sides read | Headline. %1 is 0 to 5. |
| `scan.title.complete` | Cube read | Headline when all six sides are read and make a valid cube. |
| `scan.title.cameraUnavailable` | Camera not available | Headline on the scan screen when the camera could not be started, and the first words of the solve screen's camera view in the same case. The line under it (scan.camera.error.*) says why. The design's longer headlines are scan.camera.*.title. |
| `scan.guide.settling` | Wait. The camera adjusts to the light… | Guidance under the headline. Nothing is read while this shows. |
| `scan.guide.first` | Hold one side of the cube square to the camera | Guidance before any side is read. 'Square to' means facing it flat, not at an angle. |
| `scan.guide.inView` | Do not move it | Guidance when a side is seen but moving. |
| `scan.guide.reading` | The camera reads this side. Do not move it | Guidance while a side is being read. |
| `scan.guide.next` | Turn to a side that is not shown as read below. Hold it square to the camera | Guidance between sides. 'Below' refers to the row of six small squares at the bottom of the screen. |
| `scan.guide.seenBefore` | The scan has this side. Turn to a different side | Guidance when the side shown has been read before. |
| `scan.guide.conflict` | These six sides do not make a correct cube. Show each side again, square to the camera. | Guidance when six sides are read but something is wrong. |
| `scan.guide.ambiguous` | These six sides can go together in more than one arrangement. Turn the cube slowly to show two sides at the same time. | Guidance when six sides are read and fit together in two ways, so that showing them again changes nothing. Turning the cube between sides, so that two sides are in view at once, settles which. |
| `scan.guide.ambiguousCorner` | Turn the cube slowly to show the corner between %1, %2 and %3. | Guidance when six sides are read and fit together in more than one way, and showing one particular corner (two or three sides in one view) would tell the cubes they make apart. %1, %2 and %3 are the colours of the centres of the three sides that meet there - colour.white and the like, in no particular order. Shown in place of scan.guide.ambiguous, which says only that two sides should show at once. |
| `scan.guide.complete` | All six sides make a correct cube. Wait for the solution… | Guidance when the scan has finished. |
| `scan.guide.resuming` | Wait for the camera. You keep the sides that the camera read. | Guidance when the app comes back after being in the background. |
| `scan.stuck.title` | Problem with the scan? | Heading of a hint that appears after ten seconds without progress. |
| `scan.stuck.body` | Use bright light on all of the cube. Tilt the cube until there is no glare on the stickers. Fill approximately half of the picture with one side. | Hint body. Three short instructions. |
| `scan.startOver` | Start again | Button. Forgets the sides read so far. |
| `scan.size.auto` | Automatic | Button on the scan screen beside the sizes of cube: the app finds the size of the cube from what the camera sees. |
| `scan.checkColours` | Examine the colours | Button. Opens the screen where each sticker can be corrected. |
| `scan.more.enter` | Enter the remaining sides by hand | Item in the More sheet. |
| `scan.more.chooseCamera` | Select a camera | Item in the More sheet, on a computer with more than one camera. |
| `scan.more.switchCamera` | Change camera | Item in the More sheet, on a phone: front or back camera. |
| `scan.more.help` | Scanning help | Item in the More sheet. |
| `scan.picker.title` | Select a camera | Title of the list of cameras. |
| `scan.camera.none.title` | No camera found | Headline. For a richer set of camera states, not built: the scan screen says scan.title.cameraUnavailable and scan.camera.error.* today. |
| `scan.camera.none.body` | Connect a camera and look again. You can also enter the colours by hand. | Guidance. For a richer set of camera states, not built: the scan screen says scan.title.cameraUnavailable and scan.camera.error.* today. |
| `scan.camera.error.notFound` | there is no camera device | Guidance under 'Camera unavailable' when the computer has no camera, as the camera layer words it: lower case and no full stop in English, shown as it is. A short clause, not a sentence of its own. The design's longer wording is scan.camera.none.body. |
| `scan.camera.error.startFailed` | the camera did not start | Guidance under 'Camera unavailable' when the camera is there and would not start, as the camera layer words it: lower case and no full stop in English, shown as it is. The design's longer wording is scan.camera.failed.body. |
| `scan.camera.busy.title` | A different app uses the camera | Headline. For a richer set of camera states, not built: the scan screen says scan.title.cameraUnavailable and scan.camera.error.* today. |
| `scan.camera.busy.body` | Close that app. Then try again. | Guidance. For a richer set of camera states, not built: the scan screen says scan.title.cameraUnavailable and scan.camera.error.* today. |
| `scan.camera.blocked.title` | There is no camera access | Headline. For a richer set of camera states, not built: the scan screen says scan.title.cameraUnavailable and scan.camera.error.* today. |
| `scan.camera.blocked.body` | The settings of this device do not let Cubeulator use the camera. Change them there. Then try again. | Guidance. For a richer set of camera states, not built: the scan screen says scan.title.cameraUnavailable and scan.camera.error.* today. |
| `scan.camera.lost.title` | The camera stopped | Headline. For a richer set of camera states, not built: the scan screen says scan.title.cameraUnavailable and scan.camera.error.* today. |
| `scan.camera.lost.body` | Make sure that it is connected. You keep the sides that the camera read. | Guidance. For a richer set of camera states, not built: the scan screen says scan.title.cameraUnavailable and scan.camera.error.* today. |
| `scan.camera.failed.title` | The camera did not start | Headline. For a richer set of camera states, not built: the scan screen says scan.title.cameraUnavailable and scan.camera.error.* today. |
| `scan.camera.failed.body` | Try again. If the problem occurs again, tell us about it and give this code: %1 | Guidance. %1 is a short error code such as E-CAM-12. For a richer set of camera states, not built: the scan screen says scan.title.cameraUnavailable and scan.camera.error.* today. |
| `scan.solveFailed.title` | No solution found | Headline. Rare. |
| `scan.solveFailed.body` | Cubeulator read the cube but did not find a solution. Examine the colours, or scan again. | Guidance. |
| `scan.leave.title` | Stop the scan? | Dialog title. |
| `scan.leave.body` | *one:* The app will not keep the side that the camera read.<br>*other:* The app will not keep the %n sides that the camera read. | Dialog body. %n is 1 to 6. |
| `scan.leave.keep` | Continue the scan | Dialog button: the safe choice. |
| `scan.leave.confirm` | Stop | Dialog button. |
| `scan.restart.title` | Start again? | Dialog title. |
| `scan.restart.keep` | Keep these | Dialog button: the safe choice. 'These' are the sides read so far. |
| `scan.a11y.preview` | Camera picture | Screen-reader name of the live camera view. |
| `scan.a11y.sideRead` | Side %1 of 6 read. | Announced by a screen reader each time a side is read. |
| `scan.a11y.chipEmpty` | Side %1: not read | Screen-reader name of an empty chip. |
| `scan.a11y.chipRead` | Side %1: read. %2 | Screen-reader name of a filled chip. %2 is a colourSide string such as 'Red side'. |
| `scan.a11y.chipInView` | Side %1: read, and in view. %2 | Screen-reader name of the chip for the side currently shown to the camera. |
| `scan.a11y.cubeSeen` | A side is in view. | Announced once when the camera first sees a side. |
| `scan.dev.recording` | The app records this scan to %1 | Developer builds only. A line in the corner of the scan screen while a recording is on, so that a build that keeps pictures always says so. %1 is the folder the recording goes to: a path, which is not translated. settings.dev.recording says the same in Settings. |

#### `review`

| key | English | note for translators |
|---|---|---|
| `review.title.check` | Examine the colours | Screen title when checking a scan. |
| `review.title.enter` | Enter the colours | Screen title when entering a cube by hand. |
| `review.intro.enter` | Select a colour. Then tap each sticker of that colour. Do one side at a time. You can hold each side in all directions. | Instruction at the top of hand entry. |
| `review.intro.check` | Compare each side with your cube. Tap a colour. Then tap each sticker that is incorrect. | Instruction at the top when checking a scan. |
| `review.intro.enterN` | You can hold your cube with one side or the other up. The side that points up is the top. The side that points to you is the front. Select a colour. Then tap or drag across the stickers of that colour on the side that you see. The names around it are the sides that touch its edges. | Instruction at the top of entering a cube of any size by hand. Replaces review.intro.enter for a cube that has no centre sticker to name each side by. |
| `review.centre` | The centre does not change. It names the side. | Shown when the person taps a centre sticker, which cannot be edited. |
| `review.palette` | Colour to enter | Screen-reader name of the row of six colour buttons. |
| `review.sidePicker` | Side to edit | Screen-reader name of the row of six side buttons. |
| `review.status.empty` | 48 stickers to fill in | Status line before anything is entered. A cube has 54 stickers; the six centres are already set. |
| `review.status.emptyN` | %1 stickers to fill in | Status line before anything is entered, for a cube of any size. %1 is how many stickers the cube has, in the reader's own digits. |
| `review.fault.noScheme` | These colours cannot be the six sides of one cube. | Says what is wrong with colours that fit in no cube: two colours that belong on opposite sides sit next to each other. |
| `review.fault.centreColours` | The number of middle stickers is not the same for each colour. | Says what is wrong when the middle stickers of one side's ring have the wrong mix of colours. |
| `review.fault.unknownPiece` | One piece has colours that are not together on a cube. | Says what is wrong when a corner or an edge has two colours that are never next to each other. |
| `review.fault.repeatedPiece` | Two pieces show the same colours. Thus a different piece is missing. | Says what is wrong when the same corner or edge is entered twice. |
| `review.fault.twistedCorner` | It is possible that a corner is twisted in its position. | Says what is wrong when the corners are right but one is twisted. |
| `review.fault.flippedEdge` | It is possible that an edge is flipped. | Says what is wrong when the edges are right but one has its two colours the wrong way round. |
| `review.fault.swappedPieces` | It is possible that two pieces are in each other's position. | Says what is wrong when two pieces are in each other's places. |
| `review.clearAll` | Clear all | Button at the top of the hand-entry screen. Unsets every sticker of every side. |
| `review.fillSide` | Fill this side | Button under the colours on the hand-entry screen. Paints every sticker of the side being edited with the colour chosen. |
| `review.status.partial` | *one:* %n sticker to fill in<br>*other:* %n stickers to fill in | Status line during hand entry. |
| `review.status.miscount` | The number of each colour is incorrect | Status headline when some colour is used more or fewer than nine times. |
| `review.status.miscountOver` | Too many: %1 | %1 is a list such as 'Red (10), Blue (11)'. |
| `review.status.miscountUnder` | Not sufficient: %1 | %1 is a list such as 'Orange (8), Green (7)'. |
| `review.status.countItem` | %1 (%2) | One item in those lists. %1 is a colour name exactly as in colour.*, %2 how many stickers have it. |
| `review.status.impossible` | A cube cannot have these colours | Status headline when every colour appears nine times but the pieces do not fit together. |
| `review.status.impossibleBody` | It is possible that one sticker is on the incorrect piece. Compare each side with your cube again. | Status body. |
| `review.status.valid` | The colours make a correct cube | Status headline when the colours make a cube that can be solved. |
| `review.solve` | Solve | The main button. Works out the solution. |
| `review.clearSide` | Clear this side | Button. Unsets the eight stickers round the centre of the side being edited. |
| `review.working` | Wait for the solution… | Shown after Solve is pressed. |
| `review.failed.title` | No solution found | Headline. Rare. |
| `review.failed.body` | Cubeulator did not find a solution for this cube. Try again, or scan the cube. | Body. |
| `review.discard.title` | Discard these colours? | Dialog title. |
| `review.discard.body` | The app will not keep the colours that you entered. | Dialog body. |
| `review.discard.keep` | Keep the colours | Dialog button: the safe choice. |
| `review.discard.confirm` | Discard | Dialog button. |
| `review.a11y.sticker` | %1, row %2, column %3: %4 | Screen-reader name of one sticker. %1 is a colourSide string, %2 and %3 are 1 to 3, %4 a colour name or colour.unset. |
| `review.a11y.sideDone` | %1: complete | Screen-reader name of a side button when all nine stickers are set. %1 is a colourSide string. |
| `review.a11y.sideLeft` | *one:* %1: %n sticker to fill in<br>*other:* %1: %n stickers to fill in | Screen-reader name of a side button. %1 is a colourSide string. |
| `review.notUpright` | The camera did not find the direction in which you held each side. The screen shows each side as the camera saw it. Compare each side with your cube. Turn each side that is different. | Shown on the check screen when the camera named the colours of the sides but could not fit them together into a cube, so it does not know which way up each side was held. Each side is shown as the camera saw it and may need turning (review.turnSide). |
| `review.doubt.note` | *one:* The camera was not sure of %n sticker. It has a question mark.<br>*other:* The camera was not sure of %n stickers. They have a question mark. | Shown on the check screen when the camera was unsure of some stickers. %n is how many. The mark is a question mark drawn on the sticker itself; keep the question mark as the plain Latin character. |
| `review.a11y.stickerUnsure` | %1, row %2, column %3: %4. The camera was not sure of this one. | Screen-reader name of a sticker the camera was unsure of. Like review.a11y.sticker, with the extra sentence. %1 is a colourSide string, %2 and %3 are 1 to 9, %4 a colour name or colour.unset. |
| `review.undo` | Undo | Button on the colours screen. Takes back the last change. |
| `review.redo` | Redo | Button on the colours screen. Puts back the change that Undo took back. |
| `review.revert` | Back to the scan | Button on the check screen. Puts every sticker back as the camera read it, taking back all the corrections made here. Undo can bring them back. |
| `review.turnSide` | Turn this side | Button on the colours screen. Turns the side being edited a quarter turn clockwise, as seen from outside, in the picture only: for a side the camera read the wrong way up. It does not turn the cube. |
| `review.fix.intro` | *one:* One side can be in the incorrect direction. Turn it to make a correct cube.<br>*other:* %n sides can be in the incorrect direction. Turn them to make a correct cube. | Shown on the colours screen under the message that the cube cannot be one, when turning sides in place would make it one. %n is how many sides the fix turns. |
| `review.fix.several` | There is more than one solution. Select the one that agrees with your cube. Press Undo to go back. | Shown under review.fix.intro when there are several ways to turn sides, each a button. Undo is the Undo button. |
| `review.fix.quarter` | %1: a quarter turn clockwise | Part of a button on the colours screen that turns a side in place. %1 is a side name (a colourSide or side string); the turn is as seen from outside. A fix that turns several sides lists them with commas on one button. |
| `review.fix.half` | %1: a half turn | Part of a button on the colours screen that turns a side in place. %1 is a side name (a colourSide or side string). A half turn is the same either way. |
| `review.fix.quarterBack` | %1: a quarter turn anticlockwise | Part of a button on the colours screen that turns a side in place. %1 is a side name (a colourSide or side string); the turn is as seen from outside. |
| `review.describe.open` | Type the colours of this side | Button on the colours screen. Opens a box to type the colours of the whole side as letters instead of tapping each sticker. |
| `review.describe.help` | Look at this side (%1) on your cube. Type its colours from left to right, one row at a time. Use W for white, Y for yellow, G for green, B for blue, O for orange and R for red. Use ? for a sticker that you cannot identify. You can add spaces and slashes. | Instruction above the box where a side is described in letters. %1 is the side's name (colourSide.red, side.top and the like). The letters W Y G B O R are fixed, like the letters of a move, and are not translated; say in the language which colour each stands for, naming the colours as in colour.*. |
| `review.describe.field` | Colours of this side, as letters | Screen-reader name of the box where a side is described in letters. |
| `review.describe.apply` | Use these | Button under the box where a side is described in letters. Paints the side with what was typed. |
| `review.describe.tooFew` | That is only %1 of the %2 colours that are necessary for this side. | Shown when the description of a side has too few colours. %1 is how many were typed and %2 how many stickers the side has, in the reader's own digits. |
| `review.describe.tooMany` | That is %1 colours, but this side has only %2 stickers. | Shown when the description of a side has too many colours. %1 is how many were typed and %2 how many stickers the side has, in the reader's own digits. %1 is always larger than %2. |
| `review.describe.unknownLetter` | ‘%1’ is not a colour. Use W, Y, G, B, O or R. Use ? for a sticker that you cannot identify. | Shown when the description of a side has a letter that is no colour. %1 is that letter. The letters W Y G B O R are fixed and not translated. |

#### `solve`

| key | English | note for translators |
|---|---|---|
| `solve.solving` | Wait for the solution… | Shown beside a spinner on the solve screen while the solution is worked out, a strip's width: keep it short. An ellipsis means it is happening now. |
| `solve.failed.title` | No solution found | Headline. Rare. |
| `solve.failed.body` | Cubeulator did not find a solution for this cube. Examine the colours, or scan the cube again. | Body. |
| `solve.alreadySolved.title` | This cube is solved | Headline when a solved cube is scanned. |
| `solve.alreadySolved.body` | No turns are necessary. To start again, mix the cube and scan it. | Body. |
| `solve.hold.title` | Hold the cube like this | Headline of the step before the first turn. |
| `solve.hold.body` | Yellow centre on top. Green centre at the front. Keep the cube in this position for the full solve. | Body. Three short sentences. |
| `solve.hold.match` | Your cube must agree with the picture. | Line under the picture of the cube. |
| `solve.hold.ready` | The cube is in this position | The main button. Starts the first turn. |
| `solve.hold.check` | Is a colour incorrect? Examine the colours | Secondary button. |
| `solve.holdResume.title` | Continue from turn %1 | Headline when returning to an unfinished solve. |
| `solve.holdResume.body` | Hold the cube with the yellow centre on top and the green centre at the front. It must agree with the picture. | Body. |
| `solve.matches` | It is the same | Button. |
| `solve.differs` | It is different | Button. Opens advice for when the cube and the picture disagree. |
| `solve.holdLine.hold` | Hold %1 on top, %2 in front | The line across the top of the solve screen until the camera has seen how the cube is held: an instruction. %1 is the colour of the centre of the side on top and %2 the colour of the side facing the person, each as colour.word.*. It is read in a narrow strip and runs to two lines at most, so keep it short; a dash or a colon is fine in place of the commas. |
| `solve.holdLine.holding` | Cube: %1 on top, %2 in front | The same line once the camera has seen how the cube is held: it says what the camera saw, not what to do. %1 and %2 as solve.holdLine.hold. Keep it as short as that one. |
| `solve.progress` | Turn %1 of %2 | Progress through the solve. Numbers in the reader's own digits. |
| `solve.stageOf` | Stage %1 of %2 | Which stage of this solution is being worked on, and how many it has: five for Beginner, four for Intermediate, two for Advanced. Shown in small capitals. |
| `solve.stages` | Stages | Small heading over the list of the stages of the solve, on the wide layout of the solve screen. Shown in capitals by the app; write it in sentence case. |
| `solve.next` | Next turn | The main button on the solve screen. Very large. |
| `solve.move.layer` | %1 · layer %2 · %3 | The move in words for a layer inside a cube bigger than 3x3. %1 is the side, as 'Right' or 'Top' (side.*); %2 is how far in the layer is counted from that side, starting at 1 for the outer layer; %3 is 'quarter turn' or 'half turn' (solve.amount.*). The dots are separators. |
| `solve.move.layers` | %1 · layers %2 to %3 · %4 | The same for several layers turned together. %2 and %3 are the nearest and the farthest layer, counted from the side as above; %4 is 'quarter turn' or 'half turn'. |
| `solve.amount.quarter` | quarter turn | How far, in the move in words on the solve screen ('Right · quarter turn', and %3 of solve.move.layer). Lower case in English because it follows a dot. It is the same amount as amount.quarter, which is a label with a capital, and a string of its own because whether a word keeps its capital after a separator differs by language: write it as your language writes it there. |
| `solve.amount.half` | half turn | How far, in the move in words on the solve screen: see solve.amount.quarter, which says why this is not amount.half. Lower case in English because it follows a dot. |
| `solve.skipToCore` | Skip to the 3x3 stage | Button on the solve screen of a cube bigger than 3x3. Jumps over the stages that pair up its pieces. |
| `solve.skipToCore.note` | Use this after you complete the centres and edges without the app. The cube on the screen then changes to the 3x3. Your cube must agree with it. | Explains the button above it, for someone who can already solve a 3x3. |
| `solve.view.behind` | Seen from behind | Heading of a note on the solve screen while the picture of the cube has swung round behind it to show a turn of the back side. It is the view that turns, not the cube. |
| `solve.view.note` | Only the view turned. Do not turn your cube. | The sentence under solve.view.behind: the person should not turn the cube in their hand because the picture moved. |
| `solve.method.finishWith` | Method for the last stages | Small label above the three method buttons when the cube is bigger than 3x3: the methods apply to the 3x3 the cube has become, so they are said to be how it is finished. |
| `solve.camera.layerHidden` | Your cube agrees. The camera cannot see this layer. Press Next turn after this move. | Shown beside the camera preview on the solve screen of a cube bigger than 3x3 when the layer to turn is one the side facing the camera does not show (a layer behind the front one, say): the camera cannot tell that it was turned, so the person steps on with the button. 'Next turn' is the main button's text (solve.next). |
| `solve.camera.matched` | The screen agrees with your cube | Words under the move label on the solve screen, what the camera makes of the cube. Said when the solve is done and the side in view still matches. Short; at most three lines are kept for it. |
| `solve.camera.sideHidden` | Your cube agrees. The camera cannot see the front side. Press Next turn after this move. | Words under the move label on the solve screen, what the camera makes of the cube. Said for a 3x3 when the move to make is on the side that faces the person, which the camera cannot see being turned. solve.camera.layerHidden is the other message, for a bigger cube, where it is a layer the camera cannot see. 'Next turn' is the main button (solve.next): translate the button's name as the button has it. |
| `solve.camera.matchedMove` | Your cube agrees. Make the move. The next turn then shows. | Words under the move label on the solve screen, what the camera makes of the cube. Said when the side in view is where the solution has it. 'It steps on' means the solution moves to the next turn without the person pressing anything. |
| `solve.camera.unsure` | That side is the same in all directions. Show a different side. | Words under the move label on the solve screen, what the camera makes of the cube. Said when the side in view could be held more than one way up, so the camera cannot tell how the cube is held. |
| `solve.camera.wrongMove` | This is not the correct move | Words under the move label on the solve screen, what the camera makes of the cube. Said with the note solve.mistake.title.move when the cube was turned, but not as the solution asked. A short statement; no full stop. |
| `solve.camera.wrongSide` | This is not the correct side | Words under the move label on the solve screen, what the camera makes of the cube. Said with the note solve.mistake.title.side when the side in view is not one the solution has there. A short statement; no full stop. |
| `solve.camera.showAgain` | If you turn the cube to a different position, show a side again | Words under the move label on the solve screen, what the camera makes of the cube. Said when the camera has seen the cube held and it is not in view now. |
| `solve.camera.holdAny` | Hold one side square to the camera. The cube here turns to agree | Words under the move label on the solve screen, what the camera makes of the cube. Said before the camera has seen the cube held. 'The cube here' is the picture of the cube on the screen, which turns the way the cube in the hand turns. 'Square to' means facing it flat. |
| `solve.finish` | Complete | Replaces 'Next turn' on the last turn. |
| `solve.hint.touch` | Make the turn. Then tap the cube. | Shown once, on the first turn of a first solve, on touch devices. |
| `solve.hint.keys` | Make the turn. Then press Space. | The same, on a computer. 'Space' is the space bar. |
| `solve.hint.drag` | Drag the cube to see its other sides | Small hint in the corner of the picture of the cube on the wide layout of the solve screen: the picture can be dragged to look at it from another side. |
| `solve.stageDone.title` | %1 done | Headline between stages. %1 is a stage title such as 'White cross'. |
| `solve.stageDone.check` | Make sure that your cube agrees with the picture. | Line asking the person to compare. |
| `solve.stageDone.next` | Next: %1 | %1 is the next stage's title. |
| `solve.auto.tapToPause` | Tap the screen to pause | Shown in timer mode. |
| `solve.auto.keysToPause` | Press Space to pause | The same, on a computer. |
| `solve.paused` | Paused | Title of the pause menu, and of the paused state in timer mode. |
| `solve.menu.hold` | How to hold the cube | Menu item. |
| `solve.menu.lost` | The cube is different from the picture | Menu item. |
| `solve.menu.leave` | Close this solve | Menu item. |
| `solve.menu.leaveNote` | The app keeps your position. You can continue from Home. | Small text under 'Leave this solve'. |
| `solve.rescan` | Is it different? Scan again | Button on the solve screen: the way out when the cube in the hand and the solution have parted company. It reads the cube again and solves it from the state it is in now. A question and a command, in a button of two words or so. |
| `solve.lost.title` | The cube is different from the picture | Headline, on the screen that asks whether the cube still matches when a solve is carried on, once the person says it does not. The solve screen itself says the same things with solve.rescan and solve.mistake.rescan. |
| `solve.lost.body` | It is possible that you made one turn in the incorrect direction. Try these steps in sequence. | Body. |
| `solve.lost.step1` | Look at how you hold the cube. The yellow centre must be on top. The green centre must be at the front. | First thing to try. |
| `solve.lost.step2` | Go back one turn and compare again. | Second thing to try. |
| `solve.lost.step3` | Scan the cube again. Cubeulator then calculates a new solution. | Third thing to try. |
| `solve.lost.goBack` | Go back one turn | Button. |
| `solve.lost.rescan` | Scan the cube again | Button, under solve.lost.title. The solve screen's own button is solve.rescan. |
| `solve.lost.carryOn` | Continue | Button. |
| `solve.a11y.menu` | Pause and menu | Screen-reader name of the menu button on the solve screen. |
| `solve.a11y.cube` | The cube must agree with this picture. %1 | Screen-reader description of the picture of the cube. %1 is the current turn sentence. |
| `solve.a11y.progress` | Turn %1 of %2. %3, stage %4 of %5. | Read when the turn changes. %3 is a stage title. |
| `solve.a11y.notation` | In notation: %1 | Read after the turn sentence when notation is switched on. %1 is letters such as R' or U2; do not translate it. |
| `solve.a11y.move` | %1, %2 when you look at that side. | Spoken (screen readers) with each new turn on the solve screen, for a quarter turn or three. %1 is the turn in words, such as 'Top · quarter turn' (the same words as the screen shows, with the dot a separator). %2 is dir.cw or dir.ccw. 'As you look at that side' means from outside the cube, straight at the side that turns, which is how a quarter turn is counted whichever way the cube is held. A half turn has no direction and speaks %1 alone. |
| `solve.method.beginner` | Beginner | Name of the first way of solving a cube: layer by layer. A button label, one word. |
| `solve.method.intermediate` | Intermediate | Name of the second way of solving: the way fast solvers do it, in four stages. A button label, one word. |
| `solve.method.advanced` | Advanced | Name of the third way of solving: the fewest turns, with no stages to learn. A button label, one word. |
| `solve.method.beginner.note` | One layer after the other, in steps you can learn. Approximately 100 turns. | One line under the three method buttons, shown while Beginner is chosen. 'About 100' is an average; keep it approximate. |
| `solve.method.intermediate.note` | The method of fast solvers, in four stages. Approximately 50 turns. | One line under the three method buttons, shown while Intermediate is chosen. 'About 50' is an average; keep it approximate. |
| `solve.method.advanced.note` | The smallest number of turns, with no stages to learn. Approximately 20 turns. | One line under the three method buttons, shown while Advanced is chosen. 'About 20' is an average; keep it approximate. |
| `solve.mistake.title.move` | Incorrect move | A note on the solve screen, shown when the camera sees the cube is not as the solution has it. Its title when the camera can say which side was turned wrongly. A heading: no full stop. |
| `solve.mistake.title.side` | Incorrect side | A note on the solve screen, shown when the camera sees the cube is not as the solution has it. Its title when no single turn explains what the camera sees. A heading: no full stop. |
| `solve.mistake.wayWrong` | %1 turned in the incorrect direction. Turn it back and try again. | A note on the solve screen, shown when the camera sees the cube is not as the solution has it. Said when the side the move was on was turned, but the wrong way or too far. %1 is the side named by the colour of its centre, with its article, as solve.theSide.*. |
| `solve.mistake.sideWrong` | %1 (%2) turned. That is the incorrect side. Turn it back. Then make the correct move. | A note on the solve screen, shown when the camera sees the cube is not as the solution has it. Said when a different side from the one the move was on was turned. %1 is that side named by the colour of its centre, as solve.theSide.*; %2 is where it is for the person holding the cube, as solve.mistake.place.*, in brackets. |
| `solve.mistake.unknown` | The solution has a different side here. If you cannot correct the last move, scan the cube again. | A note on the solve screen, shown when the camera sees the cube is not as the solution has it. Said when no single turn explains what the camera sees. 'Rescan' is what the button below it says (solve.mistake.rescan). |
| `solve.mistake.rescan` | Scan the cube again and continue | Button in the note solve.mistake.title.move and its sibling. Reads the cube again and solves it from the state it is in now. The same action as solve.rescan. |
| `solve.theSide.white` | The white side | A side named by the colour of its centre, with its article, at the start of a sentence (solve.mistake.wayWrong, solve.mistake.sideWrong). The same side as colourSide.white, which has no article and a capital. |
| `solve.theSide.yellow` | The yellow side | A side named by the colour of its centre, with its article, at the start of a sentence (solve.mistake.wayWrong, solve.mistake.sideWrong). The same side as colourSide.yellow, which has no article and a capital. |
| `solve.theSide.green` | The green side | A side named by the colour of its centre, with its article, at the start of a sentence (solve.mistake.wayWrong, solve.mistake.sideWrong). The same side as colourSide.green, which has no article and a capital. |
| `solve.theSide.blue` | The blue side | A side named by the colour of its centre, with its article, at the start of a sentence (solve.mistake.wayWrong, solve.mistake.sideWrong). The same side as colourSide.blue, which has no article and a capital. |
| `solve.theSide.orange` | The orange side | A side named by the colour of its centre, with its article, at the start of a sentence (solve.mistake.wayWrong, solve.mistake.sideWrong). The same side as colourSide.orange, which has no article and a capital. |
| `solve.theSide.red` | The red side | A side named by the colour of its centre, with its article, at the start of a sentence (solve.mistake.wayWrong, solve.mistake.sideWrong). The same side as colourSide.red, which has no article and a capital. |
| `solve.mistake.place.top` | top | Where a side is for the person holding the cube, inside a sentence, in brackets after the side's colour (solve.mistake.sideWrong). Lower case in English. The same place as side.top, written as it reads in the middle of a sentence; 'side' is part of it for left and right. |
| `solve.mistake.place.bottom` | bottom | Where a side is for the person holding the cube, inside a sentence, in brackets after the side's colour (solve.mistake.sideWrong). Lower case in English. The same place as side.bottom, written as it reads in the middle of a sentence; 'side' is part of it for left and right. |
| `solve.mistake.place.left` | left side | Where a side is for the person holding the cube, inside a sentence, in brackets after the side's colour (solve.mistake.sideWrong). Lower case in English. The same place as side.left, written as it reads in the middle of a sentence; 'side' is part of it for left and right. |
| `solve.mistake.place.right` | right side | Where a side is for the person holding the cube, inside a sentence, in brackets after the side's colour (solve.mistake.sideWrong). Lower case in English. The same place as side.right, written as it reads in the middle of a sentence; 'side' is part of it for left and right. |
| `solve.mistake.place.front` | front | Where a side is for the person holding the cube, inside a sentence, in brackets after the side's colour (solve.mistake.sideWrong). Lower case in English. The same place as side.front, written as it reads in the middle of a sentence; 'side' is part of it for left and right. |
| `solve.mistake.place.back` | back | Where a side is for the person holding the cube, inside a sentence, in brackets after the side's colour (solve.mistake.sideWrong). Lower case in English. The same place as side.back, written as it reads in the middle of a sentence; 'side' is part of it for left and right. |

#### `complete`

| key | English | note for translators |
|---|---|---|
| `complete.eyebrow` | Solve complete | Small heading above 'Solved'. |
| `complete.title` | Solved | The big word on the finishing screen. |
| `complete.turns` | Turns | Label above a number. |
| `complete.time` | Time | Label above a duration such as 12:40. |
| `complete.method` | Method | Small label over the name of the method the cube was solved by (solve.method.beginner and the others), on the finishing screen. Shown in capitals by the app; write it in sentence case. |
| `complete.scanAnother` | Scan a different cube | The main button. |
| `complete.review` | Look at the solution again | Button. Opens the list of every turn. |
| `complete.notSolved` | The cube is not solved | Button for when the real cube did not end up solved. |
| `complete.notSolved.title` | Not solved? | Sheet title. |
| `complete.notSolved.body` | It is possible that you made one turn in the incorrect direction. Scan the cube again. Cubeulator then calculates a new solution. | Sheet body. |

#### `solution`

| key | English | note for translators |
|---|---|---|
| `solution.title` | The solution | Screen title. |
| `solution.summary` | *one:* %n turn in %1 stages<br>*other:* %n turns in %1 stages | Line under the title: how many turns the whole solution has, and how many stages. %1 is the number of stages, which depends on the method: five, four or two. Write it so that it reads for any of them. |
| `solution.method.beginner` | Method: one layer after the other. Most persons learn this method first. | One line for learners under the summary, shown when the solution is the Beginner method's. |
| `solution.method.intermediate` | Method: the method of fast solvers. | See solution.method.beginner. Shown for the Intermediate method. |
| `solution.method.advanced` | Method: the smallest number of turns. The app calculates them. It is not necessary to learn a method. | See solution.method.beginner. Shown for the Advanced method. |
| `solution.play` | Play | Button. Plays the turns one after another. |
| `solution.pause` | Pause | Button. |
| `solution.next` | Next | Button. Next turn. |
| `solution.previous` | Previous | Button. Previous turn. |
| `solution.startAgain` | Start again | Button. Returns to the first turn. |
| `solution.atStart` | The cube as the scan read it | Caption under the cube before the first turn. |
| `solution.atEnd` | Solved | Caption under the cube after the last turn. |
| `solution.stageTurns` | *one:* %n turn<br>*other:* %n turns | How many turns a stage has. |
| `solution.layer` | layer %1 | A turn of a layer inside a cube bigger than 3x3, in a row of the list of turns, between the side and the direction ('Right side · layer 2 · upwards · quarter turn'). %1 is how far in the layer is, counted from the side, starting at 1 for the outer layer, in the reader's own digits. |
| `solution.layers` | layers %1 to %2 | The same for several layers turned together. %1 and %2 are the nearest and the farthest layer, counted from the side as above. |
| `solution.a11y.turn` | Turn %1. %2 | Screen-reader name of one row in the list. %2 is a turn sentence. |

#### `history`

| key | English | note for translators |
|---|---|---|
| `history.title` | History | Screen title. |
| `history.empty.title` | There are no solves | Heading of the empty list. |
| `history.empty.body` | This list shows the cubes that you solve. It stays on this device. | Body of the empty list. |
| `history.item.done` | *one:* %n turn · %1<br>*other:* %n turns · %1 | One row. %1 is a duration such as 12:40. The dot is a separator. |
| `history.item.unfinished` | Unfinished · turn %1 of %2 | One row, for a solve left part-way. |
| `history.item.size` | %1×%1 · %2 | Start of one row for a cube that is not a 3x3: its size, as in 5×5 (%1 is the side length twice, in the reader's own digits), then the rest of the row (history.item.done or history.item.unfinished) as %2. |
| `history.delete` | Delete | Button on one row. |
| `history.clear` | Clear history | Button. Deletes every entry. |
| `history.off.title` | History is off | Heading shown when the setting is off. |
| `history.off.body` | The app does not keep your solves. You can turn history on in Settings. | Body. |
| `history.off.open` | Open Settings | Button. |
| `history.delete.title` | Delete this solve? | Dialog title. |
| `history.delete.keep` | Keep it | Dialog button: the safe choice. |
| `history.clear.title` | Clear all history? | Dialog title. |
| `history.clear.body` | *one:* This deletes %n solve from this device.<br>*other:* This deletes %n solves from this device. | Dialog body. |
| `history.clear.keep` | Keep them | Dialog button: the safe choice. |
| `history.clear.confirm` | Clear | Dialog button. |
| `history.a11y.row` | %1. %2 | Screen-reader name of one row: the date and time, then the summary (history.item.done or history.item.unfinished). %1 is the date and time, %2 the summary. |
| `history.a11y.delete` | Delete, %1 | Screen-reader name of the delete button on one row. %1 is the row's date and time, so that a list of them can be told apart. |
| `history.a11y.deleted` | Solve deleted. | Announced by a screen reader after one solve is deleted from the list. |
| `history.a11y.cleared` | History cleared. | Announced by a screen reader after every solve is deleted from the list. |

#### `settings`

| key | English | note for translators |
|---|---|---|
| `settings.section.language` | Language | Section heading and row label. |
| `settings.language.system` | Same as this device (%1) | First choice in the language list. %1 is the language's own name, such as Deutsch. |
| `settings.section.appearance` | Appearance | Section heading. |
| `settings.theme` | Theme | Row label. |
| `settings.theme.system` | Same as this device | Choice. |
| `settings.theme.light` | Light | Choice. |
| `settings.theme.dark` | Dark | Choice. |
| `settings.marks` | Marks on cube colours | Switch. Draws a small shape on each colour. |
| `settings.marks.note` | Puts a shape on each colour. The shapes help you to identify the colours without colour vision. | Explanation under the switch. |
| `settings.textSize` | Text size | Row label. |
| `settings.textSize.system` | Same as this device | Choice. |
| `settings.textSize.large` | Large | Choice. |
| `settings.textSize.larger` | Larger | Choice. |
| `settings.motion` | Motion | Row label. |
| `settings.motion.system` | Same as this device | Choice. |
| `settings.motion.reduced` | Decreased | Choice. Turns animations off. |
| `settings.motion.full` | Full | Choice. |
| `settings.section.solving` | Solving | Section heading. |
| `settings.advance` | Move to the next turn | Row label: how the solve screen advances. |
| `settings.advance.tap` | When I tap | Choice. |
| `settings.advance.timer` | On a timer | Choice. |
| `settings.pace` | Speed | Row label, shown when 'On a timer' is chosen. |
| `settings.pace.slow` | Slow | Choice. About six seconds a turn. |
| `settings.pace.steady` | Moderate | Choice. About four seconds a turn. |
| `settings.pace.quick` | Fast | Choice. About two and a half seconds a turn. |
| `settings.explain` | Show the function of each stage | Switch. |
| `settings.explain.note` | Gives the function of each stage when you start it. | Explanation under the switch. |
| `settings.notation` | Show cube notation | Switch. |
| `settings.notation.note` | Adds the letters that cube solvers use, such as R U R'. | Explanation under the switch. The letters are not translated. |
| `settings.sound` | Sound | Switch. A soft click when a side is read or a turn advances. |
| `settings.haptics` | Vibration | Switch. Phones only. |
| `settings.section.camera` | Camera | Section heading. |
| `settings.camera.finding` | Wait for the cameras… | Status. |
| `settings.camera.choose` | Cubeulator reads the cube with this camera. | Text above the list of cameras. |
| `settings.camera.none` | There is no camera. Connect a camera. Then look again. | Status. |
| `settings.camera.allowed` | Camera access is on. | Status on phones and macOS. |
| `settings.camera.refused` | Camera access is off. | Status on phones and macOS. |
| `settings.camera.unsupported` | This version cannot use this device's camera. | Status. |
| `settings.section.history` | History | Section heading. |
| `settings.history.keep` | Keep a history of solves | Switch. |
| `settings.history.note` | The history stays on this device. It has no pictures. | Explanation under the switch. |
| `settings.section.about` | About | Section heading. |
| `settings.about` | About Cubeulator | Row. Opens the About screen. |
| `settings.section.developer` | Developer | Section heading. Developer builds only; may stay in English. |
| `settings.dev.backend` | Graphics backend. Running %1. | Developer builds only. |
| `settings.dev.restart` | Restart Cubeulator to switch to this backend. | Developer builds only. |
| `settings.dev.cubeStyle` | Cube style | Developer builds only. |
| `settings.dev.cubeStyle.note` | Shader style for the 3D cube shown around the app. | Developer builds only. A line under the Cube style heading in Settings. The 3D cube is the spinning one on Home and in Settings. |
| `settings.dev.cubeStyle.pbr` | Physically-Based Realism | Developer builds only. A choice of how the 3D cube is drawn, in Settings: a realistic look with lighting like a real object's. 'Physically-based' is a graphics term. |
| `settings.dev.cubeStyle.glow` | Instructional Glow | Developer builds only. A choice of how the 3D cube is drawn, in Settings: the layer to turn glows. |
| `settings.dev.cubeStyle.cel` | Comic Cel-Shading | Developer builds only. A choice of how the 3D cube is drawn, in Settings: flat colours with a dark outline, like a cartoon. 'Cel-shading' is a graphics term. |
| `settings.dev.motion` | Cube motion | Developer builds only. Heading in Settings over the switch and the speeds for the 3D cube's turning by itself. Shown in capitals by the app; write it in sentence case. |
| `settings.dev.autoRotate` | Auto-rotate when idle | Developer builds only. Switch in Settings: the 3D cube turns slowly by itself while nobody is using the app. |
| `settings.dev.speed.normal` | Normal | Developer builds only. A choice of how fast the 3D cube turns by itself, between Slow (settings.pace.slow) and Fast. |
| `settings.dev.speed.fast` | Fast | Developer builds only. The last of the three speeds of the 3D cube's turning by itself: see settings.dev.speed.normal. |
| `settings.dev.rendering` | Rendering | Developer builds only. Heading in Settings over the graphics backend rows. Shown in capitals by the app; write it in sentence case. |
| `settings.dev.stats` | Show frame rate | Developer builds only. |
| `settings.dev.recording` | This developer build records failed scans on this device. | Developer builds only. Shown on the scan screen and in Settings so that a build that keeps pictures always says so. |
| `settings.dev.diagnostics` | Write diagnostics to a file | Developer builds only. A switch in Settings. While it is on, the app writes what it reads and decides - colours, how they were named, how the cube was put together - to a file a developer can open while the app runs. Off at every start. |
| `settings.dev.diagnosticsFrames` | Also keep camera frames | Developer builds only. A switch in Settings, under the diagnostics switch; it only takes effect while that one is on. The frames show whatever the camera sees, which can be a person. |
| `settings.dev.diagnosticsSnapshot` | Snapshot now | Developer builds only. A button in Settings. Writes the scan and the solve as they stand, in one record, to the diagnostics file. |
| `settings.dev.testTurn` | Test turn | Developer builds only. Button in Settings, under the 3D cube: turns one layer of it at random so that the cube's drawing can be checked. |
| `settings.dev.fps` | FPS %1 | Developer builds only. The frame rate in the corner of the window while Show frame rate (settings.dev.stats) is on. %1 is the number of frames drawn in the last second. FPS is frames per second; keep the letters unless your language has its own short form. |

#### `diagnostics`

| key | English | note for translators |
|---|---|---|
| `diagnostics.marker` | Writing diagnostics to %1 | Developer builds only. A strip on every screen while the diagnostics file is being written, so that it is never silent. %1 is the file's path. |
| `diagnostics.markerFrames` | Writing diagnostics and camera frames to %1 | Developer builds only. As diagnostics.marker, when camera frames are being kept as well. %1 is the folder the diagnostics are written to. |

#### `about`

| key | English | note for translators |
|---|---|---|
| `about.title` | About Cubeulator | Screen title, and the macOS menu item. |
| `about.version` | Version %1 | %1 is a version number such as 1.0.0. |
| `about.what` | A cube solver that uses a camera. | One-line description. |
| `about.author` | %1 made this app. | %1 is the author's name. |
| `about.licence.binary` | Free software with the GNU General Public License, version 3. You can also use its source code with a newer version of this licence. | Do not translate the licence's name. The program is distributed under version 3 only, because it includes Qt Quick 3D; the source code is version 3 or later. |
| `about.warranty` | This program comes with ABSOLUTELY NO WARRANTY; for details see the licence. | The GNU General Public License asks for this notice, in these words. Shown under the licence paragraph on About. Keep it as strong as the English. |
| `about.source` | Source code | Link. Opens a web page. |
| `about.licences` | Licences | Row. Opens the list of third-party notices. US: 'Licenses'. |
| `about.privacy` | Privacy | Row. |
| `about.trademark` | Cubeulator has no relation to the makers of cubes. | Small print. |
| `about.build` | %1 · made from %2 | Monospace line under the version. %1 is the platform and architecture, such as windows-x64; %2 is the first eight characters of the source revision. Keep the dot between the parts. Only 'built from' is translated. |
| `about.copyBuild` | Copy | Button beside the build line. Puts that line on the clipboard. |
| `about.copyDetails` | Copy data for a fault report | Row in About. Puts a block of text on the clipboard. |
| `about.copyDetails.note` | Text only: the version, this device and the app's settings. There is no picture and no data about your cube. | Note under the row. Must stay true of every build. |
| `about.copied` | Copied | Replaces the button's label for two seconds after either copy, and is announced to a screen reader. |

#### `developer`

| key | English | note for translators |
|---|---|---|
| `developer.title` | Developer | Title of the screen under About for people who work on the app, and the row in About that leads to it. The row is not shown until the version has been pressed five times. A screen reader says it when the row appears. |
| `developer.profiler` | Profile with Tracy | Developer screen. A switch. It starts the Tracy profiler at once, and each time the app opens, so that a developer can measure the app. Tracy is the name of a program; keep it. |
| `developer.profiler.note.local` | When this is on, Tracy on this computer can measure the speed of Cubeulator. It does not send data to the internet. | Developer screen. Under the Profile with Tracy switch while it is off, on a computer. Tracy is the name of a program; keep it. |
| `developer.profiler.note.network` | When this is on, Tracy on a computer on the same network can measure the speed of Cubeulator. It can also read data about this device. It does not send data to the internet. | Developer screen. Under the Profile with Tracy switch while it is off, on an iPhone or an iPad. Tracy is the name of a program; keep it. |
| `developer.profiler.listening` | Tracy can connect to %1 | Developer screen. Under the Profile with Tracy switch, while the app is being profiled. %1 is an address on this device, such as 127.0.0.1:8086, or two of them with a comma between. Tracy is the name of a program; keep it. |
| `developer.profiler.connected` | Tracy is connected. | Developer screen. Under the Profile with Tracy switch, while a computer is measuring the app. Tracy is the name of a program; keep it. |
| `developer.profiler.offline` | This device is not on a network. | Developer screen. Under the Profile with Tracy switch, when the app is being profiled and no computer can connect, because the phone or tablet has no Wi-Fi. |
| `developer.profiler.stopping` | The profiler stops when you close Cubeulator. | Developer screen. Under the Profile with Tracy switch, when it has just been turned off. The profiler cannot stop while the app is open. |
| `developer.wait` | Wait for Tracy | Developer screen. A switch, explained by the line under it (developer.wait.note). Tracy is the name of a program; keep it. |
| `developer.wait.note` | The next time you open Cubeulator, it starts the profiler. It waits up to %1 seconds for Tracy to connect, to record the full start. It does this one time. | Developer screen. Under the Wait for Tracy switch. %1 is a number of seconds, 10. Tracy is the name of a program; keep it. |
| `developer.none` | This build has no profiler. | Developer screen. In place of the switches, in a version of the app that was made without the profiler. |

#### `licences`

| key | English | note for translators |
|---|---|---|
| `licences.title` | Licences | Screen title. |
| `licences.intro` | Cubeulator includes these components. Each component has its licence. | Text above the list. |
| `licences.own` | Cubeulator | First row: the app's own licence. |
| `licences.unavailable.title` | The notices did not load | Heading. |
| `licences.unavailable.body` | You can also find them with the source code at %1. | Body. %1 is a web address. |

#### `privacy`

| key | English | note for translators |
|---|---|---|
| `privacy.title` | Privacy | Screen title. |
| `privacy.camera.title` | The camera | Heading. |
| `privacy.camera.body` | The app uses the camera picture on this device to read the colours of your cube. It does not save the picture or send it. | Body. Must stay true of every released build. |
| `privacy.history.title` | Solve history | Heading. |
| `privacy.history.body` | Cubeulator keeps a list of the cubes that you solved. The list has the colours, the turns, the date and the time of each solve. It stays on this device. You can clear it or turn it off in Settings. | Body. |
| `privacy.network.title` | The internet | Heading. |
| `privacy.network.body` | Cubeulator does not use the internet. It has no accounts, no adverts and no tracking. | Body. |

#### `help`

| key | English | note for translators |
|---|---|---|
| `help.title` | Help | Screen title. |
| `help.howItWorks` | How the app operates | Topic. |
| `help.scanning` | How to scan the cube | Topic. |
| `help.entering` | How to enter colours by hand | Topic. |
| `help.holding` | How to hold the cube | Topic. |
| `help.turns` | Words for the turns | Topic. |
| `help.lost` | If the cube is different from the picture | Topic. |
| `help.cubes` | Cubes that you can use | Topic. |
| `help.notation` | Cube notation | Topic. |
| `help.keys` | Keyboard | Topic. Computers only. |
| `help.scanning.body` | Hold one side of the cube square to the camera. Fill approximately half of the picture with it. /  / Do not move it until that side shows in the row at the bottom. Then turn to a different side. You can show the sides in all sequences and directions. /  / Use bright light on all of the cube. If there is glare on a sticker, tilt the cube until the glare goes. A window behind you is better than a window behind the cube. /  / If the camera does not read a side, you can enter the colours by hand. | Body of a Help topic. Paragraphs are separated by a blank line. Keep the short sentences. |
| `help.entering.body` | Select a colour. Then tap each sticker of that colour on the side that you look at. Then select the next colour. /  / Do one side at a time. The centre of each side has its colour from the start. It does not change, and it shows you which side you are on. /  / You can hold each side in all directions. Cubeulator finds the correct direction. /  / When all the stickers have a colour, Cubeulator makes sure that the colours make a correct cube. If they do not, compare each side with your cube again. | Body of a Help topic. Paragraphs are separated by a blank line. Keep the short sentences. The third paragraph is true only if the scan lane accepts a side in any rotation; see screens/review.md. |
| `help.holding.body` | Hold the cube in the same position for the full solve. The yellow centre must be on top. The green centre must be at the front. /  / Look at the centres only. The other stickers move. The centres do not move. /  / After a turn, do not turn the full cube to look at it. If you do, put it back with the yellow centre on top and the green centre at the front. /  / Put this device where you can see it with your two hands on the cube. | Body of a Help topic. Paragraphs are separated by a blank line. Keep the short sentences. |
| `help.turns.body` | A side is one of the six sides of the cube. Its name is its position when you hold the cube: top, bottom, left, right, front or back. /  / Four quarter turns move a side fully around. A half turn is two quarter turns. /  / The top and bottom turn to the left or to the right. The left and right sides turn up or down. This is the direction of the part at the front. The front and back turn clockwise or anticlockwise, as seen from the front. /  / The picture shows each turn. If the words and the picture do not agree, use the picture. | Body of a Help topic. Paragraphs are separated by a blank line. Keep the short sentences. Use exactly the words chosen for side.*, dir.* and amount.*. |
| `help.lost.body` | If your cube is different from the picture, it is possible that you made one turn in the incorrect direction. /  / First look at how you hold the cube. The yellow centre must be on top. The green centre must be at the front. /  / Then go back one turn and compare again. /  / If the cube continues to be different, scan it again. Cubeulator then calculates a new solution. | Body of a Help topic. Paragraphs are separated by a blank line. Keep the short sentences. |
| `help.cubes.body` | Cubeulator reads a 3x3 cube with nine coloured stickers on each side and dark plastic between them. The colours are white, yellow, red, orange, green and blue. /  / It does not read cubes without stickers, cubes with white or light plastic, cubes with pictures, or cubes in other colours. If you can compare the six colours of such a cube to the six colours here, you can enter it by hand. /  / For a 2x2, 4x4 or 5x5, select Different size of cube on the start screen. | Body of a Help topic. Paragraphs are separated by a blank line. Keep the short sentences. |
| `help.notation.body` | Cube solvers write turns as letters. Cubeulator can show the letters with its words. To see them, turn on Show cube notation in Settings. /  / U is the top, D the bottom, L the left, R the right, F the front and B the back. /  / One letter is a quarter turn clockwise when you look directly at that side. An apostrophe after the letter is an anticlockwise turn. A 2 is a half turn. /  / Thus the letters and the words can give different directions for the bottom and the back. Notation looks at the bottom from below and at the back from behind. The words of Cubeulator always give the direction from your position. | Body of a Help topic. Paragraphs are separated by a blank line. Keep the short sentences. Do not translate the letters U, D, L, R, F, B. |
| `help.keys.body` | On the solve screen, Space, Enter or Page Down goes to the next turn. Page Up goes back one turn. P pauses. Esc closes the solve and keeps your position. /  / On all screens, Tab goes to the next control. Space or Enter presses it. Esc goes back. /  / F1 opens Help. | Body of a Help topic. Paragraphs are separated by a blank line. Keep the short sentences. Computers only. Key names stay in English unless the keyboards sold in your country print them differently. |

#### `menu`

| key | English | note for translators |
|---|---|---|
| `menu.file` | File | Menu bar, macOS. |
| `menu.newScan` | New Scan | Menu item, macOS. Title case as macOS menus are. |
| `menu.view` | View | Menu bar, macOS. |
| `menu.window` | Window | Menu bar, macOS. |
| `menu.settings` | Settings… | Menu item, macOS application menu. |
| `menu.quit` | Quit Cubeulator | Menu item, macOS. |
| `menu.helpItem` | Cubeulator Help | Menu item, macOS Help menu. |
| `menu.enterByHand` | Enter Colours by Hand | Menu item, macOS File menu. Title case as macOS menus are. |
| `menu.closeWindow` | Close Window | Menu item, macOS File menu. Title case as macOS menus are. Closing the only window quits the app. |
| `menu.help` | Help | Menu bar, macOS. Use the word macOS itself uses for its Help menu in this language, so that the system adds its search field to it. |
| `menu.enterFullScreen` | Enter Full Screen | Menu item, macOS View menu. Use macOS's own wording for this command in this language. |
| `menu.exitFullScreen` | Exit Full Screen | Menu item, macOS View menu, shown while the window is full screen. Use macOS's own wording. |
| `menu.minimise` | Minimise | Menu item, macOS Window menu. Use macOS's own wording for this command in this language. |
| `menu.zoom` | Zoom | Menu item, macOS Window menu. Makes the window as large as the screen allows. Use macOS's own wording. |
| `menu.bringAllToFront` | Bring All to Front | Menu item, macOS Window menu. Use macOS's own wording for this command in this language. |

#### `learn`

| key | English | note for translators |
|---|---|---|
| `learn.home` | Learn to solve it | Button on the home screen. Opens the mode that teaches a person to solve the cube themselves. |
| `learn.home.line` | Do one step at a time, until you can solve it without the app. | Under learn.home on the same large button: what Learn does. Short. |
| `learn.cards.title` | Who wants to learn? | Title of the screen with a picture card for each person who is learning on this device. |
| `learn.cards.card` | %1, at %2 | What a screen reader says for a person's card. %1 is their name, or their picture's name; %2 is the title of the lesson they are up to (learn.lesson.*.title). |
| `learn.cards.card.finished` | %1, all lessons done | What a screen reader says for the card of a person who has done every lesson. %1 is their name, or their picture's name. |
| `learn.cards.allDone` | All lessons done | On a person's card, in place of the lesson they are up to, when they have ticked every lesson of the course. |
| `learn.cards.someoneNew` | New person | A card with a plus sign on it, for adding another person who is learning. Also the title of the screen where that person picks a picture. |
| `learn.cards.notMe` | Different person | Button beside the only card on a shared device: the person using it is someone else, and wants a card of their own. |
| `learn.cards.remove` | Remove | Small button under a person's card, and the button that does it in the question that follows. |
| `learn.cards.remove.name` | Remove the card for %1 | What a screen reader says for the Remove button under a card. %1 is the person's name, or their picture's name. |
| `learn.cards.remove.title` | Remove the card for %1? | Dialog title. %1 is the person's name, or their picture's name. |
| `learn.cards.remove.body` | This erases the lessons that this person completed. | Dialog body, under learn.cards.remove.title. |
| `learn.cards.remove.keep` | Keep it | Dialog button: the safe choice. Keeps the card. |
| `learn.cards.welcome` | Good to see you again | Title of the screen someone sees on coming back to the web app, with the choice to carry on or to start fresh. |
| `learn.cards.welcome.upTo` | Your next lesson: %1 | Said to someone coming back to the web app. %1 is the title of the lesson they are up to (learn.lesson.*.title). |
| `learn.cards.startFresh` | Start from lesson 1 | Button for someone coming back to the web app who is not the person who was learning, or wants to begin again: forgets the progress saved in this browser. |
| `learn.cards.startFresh.title` | Start from lesson 1? | Dialog title. |
| `learn.cards.startFresh.body` | This erases the lessons that you completed in this browser. | Dialog body, under learn.cards.startFresh.title. |
| `learn.cards.startFresh.keep` | Keep them | Dialog button: the safe choice. Keeps the ticked lessons. |
| `learn.cards.startAgain` | Start again | Button in the menu on the list of lessons, and the button that does it in the question that follows. Clears every tick, back to the first lesson. |
| `learn.cards.startAgain.title` | Start again? | Dialog title. |
| `learn.cards.startAgain.body` | This clears all the marks. You will go back to the first lesson. | Dialog body, under learn.cards.startAgain.title. |
| `learn.cards.startAgain.keep` | Keep the marks | Dialog button: the safe choice. |
| `learn.cards.addPerson` | Add a person | Button in the menu on the list of lessons. Makes a picture card for another person. |
| `learn.cards.pickPicture` | Select a picture | Button, and the title of the screen where a person chooses the picture for their card. Keep it short: it sits in a narrow top bar. |
| `learn.cards.changePicture` | Change the picture | Button in the menu on the list of lessons. |
| `learn.cards.menu.name` | Menu for %1 | What a screen reader says for the button that opens the menu, when the button shows a person's name. %1 is the name, or their picture's name. |
| `learn.cards.name` | Name (optional) | Label of the box where a person may type a name for their card. They do not have to. |
| `learn.cards.picture.fox` | Fox | Name of one of twelve pictures a person can choose for their card. The animal. |
| `learn.cards.picture.frog` | Frog | Name of one of twelve pictures a person can choose for their card. The animal. |
| `learn.cards.picture.owl` | Owl | Name of one of twelve pictures a person can choose for their card. The bird. |
| `learn.cards.picture.cat` | Cat | Name of one of twelve pictures a person can choose for their card. The animal. |
| `learn.cards.picture.dog` | Dog | Name of one of twelve pictures a person can choose for their card. The animal. |
| `learn.cards.picture.rabbit` | Rabbit | Name of one of twelve pictures a person can choose for their card. The animal. |
| `learn.cards.picture.lion` | Lion | Name of one of twelve pictures a person can choose for their card. The animal. |
| `learn.cards.picture.penguin` | Penguin | Name of one of twelve pictures a person can choose for their card. The bird. |
| `learn.cards.picture.turtle` | Turtle | Name of one of twelve pictures a person can choose for their card. The animal. |
| `learn.cards.picture.whale` | Whale | Name of one of twelve pictures a person can choose for their card. The animal. |
| `learn.cards.picture.bee` | Bee | Name of one of twelve pictures a person can choose for their card. The insect. |
| `learn.cards.picture.octopus` | Octopus | Name of one of twelve pictures a person can choose for their card. The sea animal. |
| `learn.path.title` | Learn | Title of the screen that lists the lessons in order. |
| `learn.path.list` | Lessons | What a screen reader calls the list of lessons. |
| `learn.path.done` | Done | Under a lesson in the list: the learner has done this one. |
| `learn.path.here` | Your position | Under a lesson in the list: the one the learner is up to. |
| `learn.path.toDo` | Not done | Under a lesson in the list: the learner has still to do this one. |
| `learn.path.step` | Lesson %1: %2. %3 | What a screen reader says for a lesson in the list. %1 is its number, %2 its title, %3 one of learn.path.done, learn.path.here or learn.path.toDo. |
| `learn.path.solved` | Solved | The end of the list of lessons: where they lead, a solved cube. |
| `learn.path.upNext` | Next | Small heading above the lesson the learner is up to. |
| `learn.path.start` | Start | Button that opens the first lesson of a course. |
| `learn.course.cube3` | The 3x3 course | Name of the set of lessons for a cube with three squares along each edge. |
| `learn.course.cube2` | The 2x2 course | Name of the set of lessons for a cube with two squares along each edge. |
| `learn.course.hold` | Always hold your cube with yellow on top and white on the bottom. | How to hold the cube in every lesson. |
| `learn.course.cube2.intro` | A 2x2 has only corners. Only three moves are necessary: the Lift, the Chase and the Twist. It is a good cube for a start. | Introduces the 2x2 course. Use the pattern names as learn.pattern.*.name have them. |
| `learn.course.cube3.done` | You can solve the 3x3! | Heading when every lesson of the 3x3 course has been done. |
| `learn.course.cube2.done` | You can solve the 2x2! | Heading when every lesson of the 2x2 course has been done. |
| `learn.course.allDone` | You completed all the lessons of this course. Good work! | Under learn.course.cube3.done or learn.course.cube2.done. |
| `learn.course.tryCube2` | Try the 2x2 | Button after finishing the 3x3 course: goes to the lessons for the 2x2 cube. |
| `learn.course.tryCube3` | Try the 3x3 | Button after finishing the 2x2 course: goes to the lessons for the 3x3 cube. |
| `learn.say.topLeft` | Turn the top layer to the left | A turn, as a whole instruction. This is the one way a turn is said in teaching mode: on the turn buttons, in the lessons and in Help. The top layer moves the way its front edge goes: to the left. Never mirrored: it is the physical left. |
| `learn.say.topRight` | Turn the top layer to the right | A turn, as a whole instruction. This is the one way a turn is said in teaching mode: on the turn buttons, in the lessons and in Help. As learn.say.topLeft, to the right. |
| `learn.say.rightUp` | Turn the right side up | A turn, as a whole instruction. This is the one way a turn is said in teaching mode: on the turn buttons, in the lessons and in Help. The right side's front edge goes up. |
| `learn.say.rightDown` | Turn the right side down | A turn, as a whole instruction. This is the one way a turn is said in teaching mode: on the turn buttons, in the lessons and in Help. The right side's front edge goes down. |
| `learn.say.leftUp` | Turn the left side up | A turn, as a whole instruction. This is the one way a turn is said in teaching mode: on the turn buttons, in the lessons and in Help. The left side's front edge goes up. |
| `learn.say.leftDown` | Turn the left side down | A turn, as a whole instruction. This is the one way a turn is said in teaching mode: on the turn buttons, in the lessons and in Help. The left side's front edge goes down. |
| `learn.say.bottomLeft` | Turn the bottom layer to the left | A turn, as a whole instruction. This is the one way a turn is said in teaching mode: on the turn buttons, in the lessons and in Help. The bottom layer's front edge goes to the left. |
| `learn.say.bottomRight` | Turn the bottom layer to the right | A turn, as a whole instruction. This is the one way a turn is said in teaching mode: on the turn buttons, in the lessons and in Help. The bottom layer's front edge goes to the right. |
| `learn.say.frontClockwise` | Turn the front clockwise | A turn, as a whole instruction. This is the one way a turn is said in teaching mode: on the turn buttons, in the lessons and in Help. The side facing the person, clockwise. Said without the word 'clockwise', which a young child may not know. |
| `learn.say.frontAnticlockwise` | Turn the front anticlockwise | A turn, as a whole instruction. This is the one way a turn is said in teaching mode: on the turn buttons, in the lessons and in Help. The side facing the person, anticlockwise. |
| `learn.say.backClockwise` | Turn the back clockwise | A turn, as a whole instruction. This is the one way a turn is said in teaching mode: on the turn buttons, in the lessons and in Help. The side facing away, clockwise as seen from the front, not from behind. |
| `learn.say.backAnticlockwise` | Turn the back anticlockwise | A turn, as a whole instruction. This is the one way a turn is said in teaching mode: on the turn buttons, in the lessons and in Help. The side facing away, anticlockwise as seen from the front. |
| `learn.say.topTwice` | Turn the top layer two times | A turn, as a whole instruction. This is the one way a turn is said in teaching mode: on the turn buttons, in the lessons and in Help. A turn made twice, either way. |
| `learn.say.bottomTwice` | Turn the bottom layer two times | A turn, as a whole instruction. This is the one way a turn is said in teaching mode: on the turn buttons, in the lessons and in Help. A turn made twice, either way. |
| `learn.say.leftTwice` | Turn the left side two times | A turn, as a whole instruction. This is the one way a turn is said in teaching mode: on the turn buttons, in the lessons and in Help. A turn made twice, either way. |
| `learn.say.rightTwice` | Turn the right side two times | A turn, as a whole instruction. This is the one way a turn is said in teaching mode: on the turn buttons, in the lessons and in Help. A turn made twice, either way. |
| `learn.say.frontTwice` | Turn the front two times | A turn, as a whole instruction. This is the one way a turn is said in teaching mode: on the turn buttons, in the lessons and in Help. A turn made twice, either way. |
| `learn.say.backTwice` | Turn the back two times | A turn, as a whole instruction. This is the one way a turn is said in teaching mode: on the turn buttons, in the lessons and in Help. A turn made twice, either way. |
| `learn.pattern.lift.name` | The Lift | Name of a short run of turns the learner memorises. Choose a word that is easy to say; it need not be a literal translation. |
| `learn.pattern.lift.use` | Use it to move a corner from the top layer down into its space. | What a move is for, in Cube words and on the lesson's card for it, under its name. Read aloud. |
| `learn.pattern.lift.trick` | Up, left, down, right. | A memory trick for the pattern. |
| `learn.pattern.slideRight.name` | The Slide to the right | Name of a short run of turns the learner memorises. Choose a word that is easy to say; it need not be a literal translation. |
| `learn.pattern.slideRight.use` | Use it to move an edge piece from the top layer down into the middle layer, on the right. | What a move is for, in Cube words and on the lesson's card for it, under its name. Read aloud. |
| `learn.pattern.slideRight.trick` | First turn the top layer away from the space for the piece. | A memory trick for the pattern. Read aloud. |
| `learn.pattern.slideLeft.name` | The Slide to the left | Name of a short run of turns the learner memorises. Choose a word that is easy to say; it need not be a literal translation. |
| `learn.pattern.slideLeft.use` | Use it to move an edge piece from the top layer down into the middle layer, on the left. | What a move is for, in Cube words and on the lesson's card for it, under its name. Read aloud. |
| `learn.pattern.slideLeft.trick` | Do the Slide to the right, but in the opposite direction. | A memory trick for the pattern. Read aloud. |
| `learn.pattern.door.name` | The Door | Name of a short run of turns the learner memorises. Choose a word that is easy to say; it need not be a literal translation. |
| `learn.pattern.door.use` | Use it to make the yellow cross on top. | What a move is for, in Cube words and on the lesson's card for it, under its name. Read aloud. |
| `learn.pattern.door.doLift` | Do the Lift | The middle step of the Door, in the list of its turns. The Lift is learn.pattern.lift.name. Read aloud. |
| `learn.pattern.door.trick` | Open the door, do the Lift, close the door. | A memory trick for the pattern. |
| `learn.pattern.fish.name` | The Fish | Name of a short run of turns the learner memorises. Choose a word that is easy to say; it need not be a literal translation. |
| `learn.pattern.fish.use` | Use it to put the yellow edge pieces above the centres of the same colour. | What a move is for, in Cube words and on the lesson's card for it, under its name. Read aloud. |
| `learn.pattern.fish.trick` | The right side goes up and down. The top layer goes only to the left. | A memory trick for the pattern. Read aloud. |
| `learn.pattern.chase.name` | The Chase | Name of a short run of turns the learner memorises. Choose a word that is easy to say; it need not be a literal translation. |
| `learn.pattern.chase.use` | Use it to move three top corners. The corner at the front, on the right, does not move. | What a move is for, in Cube words and on the lesson's card for it, under its name. Read aloud. |
| `learn.pattern.chase.trick` | The top layer goes left, right, left, right. Use one hand, then the other. | A memory trick for the pattern. |
| `learn.pattern.twist.name` | The Twist | Name of a short run of turns the learner memorises. Choose a word that is easy to say; it need not be a literal translation. |
| `learn.pattern.twist.use` | Use it to twist the corner at the front, on the right, until yellow is on top. | What a move is for, in Cube words and on the lesson's card for it, under its name. Read aloud. |
| `learn.pattern.twist.trick` | Down, left, up, right. | A memory trick for the pattern. |
| `learn.words.title` | Cube words | Title of the page that says what the words in the lessons mean, and the button that opens it. A small dictionary. Short: on a phone the button is narrow. |
| `learn.words.whatMove` | Show this move | Button under a step that names a move, such as 'Do the Lift'. Opens Cube words. |
| `learn.words.here` | In this lesson | Small heading in Cube words above the move or moves that the lesson uses. |
| `learn.words.moves` | Moves | Small heading in Cube words above all the moves of the course. |
| `learn.words.otherMoves` | Other moves | Small heading in Cube words above the moves that the lesson does not use. |
| `learn.words.moveLine` | A move is a short set of turns. Do turn 1, then turn 2, and continue to the last turn. Cubeulator gives each move a name, because a name is easy to learn. Other guides can use different names. | In Cube words, above the moves: what a move is, and that the names are this app's own. Read aloud. |
| `learn.words.parts` | Parts of the cube | Small heading in Cube words above centre, edge piece, corner, side, layer and petal. |
| `learn.words.side` | Side | A word explained in Cube words: one of the six sides of the cube. |
| `learn.words.sideLine` | A cube has six sides. The right side is the one on the right when you hold the cube. | Under learn.words.side. Read aloud. |
| `learn.words.layer` | Layer | A word explained in Cube words: the pieces at one height. |
| `learn.words.layerLine` | All the pieces at the same height. A cube has a top layer, a middle layer and a bottom layer. | Under learn.words.layer, for a 3x3. Read aloud. |
| `learn.words.layerLine2` | All the pieces at the same height. A 2x2 has a top layer and a bottom layer. | Under learn.words.layer, for a 2x2. Read aloud. |
| `learn.words.petal` | Petal | A word explained in Cube words, beside a drawing of the daisy: a yellow middle with four white pieces round it. |
| `learn.words.petalLine` | A white edge piece on top that touches the yellow centre. Four petals make a daisy. | Under learn.words.petal. Read aloud. |
| `learn.lesson.why` | Function of this lesson | Small heading above the sentence saying why a lesson's step matters. |
| `learn.lesson.move` | The move to learn | Small heading above the pattern a lesson uses. |
| `learn.lesson.slip` | Be careful | Small heading above a mistake people often make. |
| `learn.lesson.haveAGo` | Do these steps | Small heading above a lesson's instructions. |
| `learn.lesson.goal` | A picture of the result | Under the cube on screen in a lesson, which shows the cube as the lesson leaves it, and is only to be looked at. Grey squares do not matter yet. |
| `learn.lesson.goalUnderneath` | The result, seen from below | As learn.lesson.goal, where the cube on screen is shown from below. |
| `learn.lesson.cubeName` | The cube when this lesson is done | What a screen reader calls the cube on screen in a lesson. |
| `learn.lesson.useScreen` | Use the cube on the screen | A banner at the top of a lesson that is done on the cube drawn on the screen, not a real one. Short. Read aloud. |
| `learn.lesson.useScreenLine` | Your cube is not necessary for this lesson. | Under learn.lesson.useScreen. Read aloud. |
| `learn.lesson.useOwn` | Use the cube in your hand | A banner at the top of a lesson done on a real cube, in the learner’s hands. Short. Read aloud. |
| `learn.lesson.useOwn2` | Use the 2x2 in your hand | As learn.lesson.useOwn, in the course for the 2x2 cube. Read aloud. |
| `learn.lesson.useOwnLine` | Turn the cube in your hand, not the picture. | Under learn.lesson.useOwn. Read aloud. |
| `learn.lesson.iveDoneIt` | It is done | Button on a lesson: the learner says they have done it, without the camera checking. |
| `learn.lesson.ticked` | You did this one. | At the top of a lesson the learner has already done. |
| `learn.lesson.next` | Next lesson | Button on a lesson that has been done. |
| `learn.lesson.wellDone` | Good work! | Heading shown when the learner finishes a lesson. |
| `learn.lesson.nextOwnCube` | Your cube is necessary for the next lesson. Go and get it! | After the lesson done on the screen, before the first one done on a real cube. Read aloud. |
| `learn.lesson.finished` | You completed “%1”. | Under learn.lesson.wellDone. %1 is the lesson's title. |
| `learn.lesson.nextNamed` | Next: %1 | Button after finishing a lesson. %1 is the next lesson's title. |
| `learn.lesson.toPath` | All lessons | Button that goes back to the list of lessons. |
| `learn.lesson.meet3.title` | Look at your cube | Title of a lesson. The first lesson of the 3x3 course. |
| `learn.lesson.meet3.make` | Your cube has three types of piece. | First line of a lesson. Read aloud. |
| `learn.lesson.meet3.centre` | Centre | Name of a kind of piece of the cube: the one in the middle of a side. |
| `learn.lesson.meet3.centreLine` | One colour. It is in the middle of a side, and it does not move. It shows you the colour of that side. | Under learn.lesson.meet3.centre, beside a picture of one. Read aloud. |
| `learn.lesson.meet3.edge` | Edge piece | Name of a kind of piece of the cube: the one with two colours. |
| `learn.lesson.meet3.edgeLine` | Two colours. It is between two corners. | Under learn.lesson.meet3.edge, beside a picture of one. Read aloud. |
| `learn.lesson.meet3.corner` | Corner | Name of a kind of piece of the cube: the one with three colours. |
| `learn.lesson.meet3.cornerLine` | Three colours. It is on a point of the cube. | Under learn.lesson.meet3.corner, beside a picture of one. A point is where three sides meet. Read aloud. |
| `learn.lesson.meet3.next` | Next, you will turn the cube on the screen. | Under the three kinds of piece, before the button that goes to the turning. Read aloud. |
| `learn.lesson.meet3.tryIt` | Try some turns | Button under the three kinds of piece. Goes to the part where the learner turns the cube on screen. |
| `learn.lesson.meet3.pieces` | The three pieces | Button on the turning part of the first lesson. Goes back to the three kinds of piece. |
| `learn.lesson.try.progress` | Turn %1 of %2 | Small heading above a turn the learner is asked to make: which one of how many. Here "turn" is the turn of the cube. |
| `learn.lesson.try.how` | Look at the arrow. Press the coloured button, or drag the cube. | Under the turn that is asked for: how to make it. An arrow on the cube shows the way, and the button that makes it is filled with colour, where the others are only outlines. Read aloud. |
| `learn.lesson.try.yes` | Yes, that is correct! | Said when the learner has made the turn that was asked for, above the next one. Read aloud. |
| `learn.lesson.try.wrongWay` | That is the incorrect direction. | The learner turned the side that was asked for, but the other way. Read aloud. |
| `learn.lesson.try.wrongSide` | That is the incorrect side. You turned the %1. | The learner turned a different side from the one asked for. %1 is where that side is (solve.mistake.place.*): top, left side and so on. Read aloud. |
| `learn.lesson.try.wrongHow` | Press Undo to put it back. | Under learn.lesson.try.wrongWay or wrongSide. Undo is the button learn.lesson.try.undo. Read aloud. |
| `learn.lesson.try.undo` | Undo | Button. Takes back the turns that were not asked for. |
| `learn.lesson.try.back` | Good, it is back. Try again. | Said once a turn that was not asked for has been taken back. Read aloud. |
| `learn.lesson.try.done` | You made the two turns! | Said when the learner has made every turn asked for. Read aloud. |
| `learn.lesson.daisy.title` | Make a daisy | Title of a lesson. A daisy: a yellow centre with four white pieces round it, like a flower. |
| `learn.lesson.daisy.make` | Put four white edge pieces around the yellow centre. The shape is a daisy. | First line of a lesson: what the learner will make. Read aloud. |
| `learn.lesson.daisy.goal` | The name of each white edge piece on top is a petal. | Under a drawing of the daisy: a yellow middle with four white pieces round it. Read aloud. |
| `learn.lesson.daisy.why` | It puts the white edge pieces together. This prepares the cube for the white cross. | Why the step matters, under the heading learn.lesson.why. |
| `learn.lesson.daisy.step1` | Hold your cube with yellow on top. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.daisy.step2` | Find a white edge piece that is not on top. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.daisy.step3` | Turn the full cube until its white is at the front or on the bottom. Keep yellow on top. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.daisy.step4` | Find your picture below. Do its instruction. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.daisy.casesTitle` | Where is the white? | Heading above five pictures, one for each place the white sticker of an edge can be. Read aloud. |
| `learn.lesson.daisy.makeRoom` | Before each turn, look at the top, directly above the side you will turn. Is a petal there? Turn the top layer until it moves away. | A rule that applies to every one of the five pictures, shown above them. Read aloud. |
| `learn.lesson.daisy.caseRight` | The white is at the front, on the right | One of the five places the white sticker can be: on the side facing the learner, in the middle row, at its right. Read aloud. |
| `learn.lesson.daisy.caseRightDo` | Turn the right side up. That is a petal! | What to do for learn.lesson.daisy.caseRight. Read aloud. |
| `learn.lesson.daisy.caseLeft` | The white is at the front, on the left | One of the five places: on the side facing the learner, in the middle row, at its left. Read aloud. |
| `learn.lesson.daisy.caseLeftDo` | Turn the left side up. That is a petal! | What to do for learn.lesson.daisy.caseLeft. Read aloud. |
| `learn.lesson.daisy.caseTop` | The white is at the front, at the top | One of the five places: on the side facing the learner, in the middle of its top row. Read aloud. |
| `learn.lesson.daisy.caseTopDo` | Turn the front clockwise. Then the white is on the right. Turn the right side up. | What to do for learn.lesson.daisy.caseTop. Read aloud. |
| `learn.lesson.daisy.caseBottom` | The white is at the front, at the bottom | One of the five places: on the side facing the learner, in the middle of its bottom row. Read aloud. |
| `learn.lesson.daisy.caseBottomDo` | Turn the front clockwise. Then the white is on the left. Turn the left side up. | What to do for learn.lesson.daisy.caseBottom. Read aloud. |
| `learn.lesson.daisy.caseUnder` | The white is on the bottom | One of the five places: facing down, at the front. Read aloud. |
| `learn.lesson.daisy.caseUnderDo` | Turn the front two times. That is a petal! | What to do for learn.lesson.daisy.caseUnder. Read aloud. |
| `learn.lesson.daisy.again` | Do it again with the next white edge piece, until you have four petals. | Under the five pictures. Read aloud. |
| `learn.lesson.daisy.hintPiece` | This edge piece has white on it. It is not a petal. | Help, first press: which piece to work on. The app lights that piece up. |
| `learn.lesson.daisy.hintIdea` | Turn its side until the white comes to the top. If there is a petal in that position, turn the top layer first. | Help, second press: the idea, without the exact turns. |
| `learn.lesson.daisy.slip` | A white corner is not a petal. A petal is an edge piece: it has two colours, not three. | A common mistake, under the heading learn.lesson.slip. |
| `learn.lesson.whiteCross.title` | White cross | Title of a lesson. A white plus sign on one side of the cube. |
| `learn.lesson.whiteCross.make` | Make a white cross on the bottom. The side colours must also agree with the centres. | First line of a lesson: what the learner will make. Both halves matter: the cross goes underneath, and each side colour must match the centre beside it. Read aloud. |
| `learn.lesson.whiteCross.before` | Start: petals on top | Under a picture of the daisy, which the learner has made: what the cube is like before this lesson. Short. Read aloud. |
| `learn.lesson.whiteCross.after` | Goal: cross on the bottom, side colours that agree | Under a picture of the cube seen from below with a white cross, each side colour matching the middle beside it: what the cube will be like after this lesson. Short. Read aloud. |
| `learn.lesson.whiteCross.yellowStays` | Yellow stays on top. The white pieces move down to the bottom. | Under the two pictures, before and after. Read aloud. |
| `learn.lesson.whiteCross.noMatch` | Not this one. The cross is there, but the side colours do not agree. | Beside a picture of a white cross whose side colours do not match. Read aloud. |
| `learn.lesson.whiteCross.why` | The cross is the floor of your cube. You put all the other parts on it. | Why the step matters, under the heading learn.lesson.why. |
| `learn.lesson.whiteCross.step1` | Hold your cube with yellow on top. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.whiteCross.step2` | Select a petal. Look at the colour on its side. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.whiteCross.step3` | Turn the top layer until that colour is directly above the centre of the same colour. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.whiteCross.step4` | Turn that side two times. The petal goes to the bottom. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.whiteCross.step5` | Do the same with the other three petals. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.whiteCross.step6` | Look at the bottom of your cube. Do you see a white cross? Do the side colours agree with the centres? | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.whiteCross.hintPiece` | This is a petal. Look at its other colour, the one that is not white. | Help, first press: which piece to work on. The app lights that piece up. |
| `learn.lesson.whiteCross.hintIdea` | Turn the top layer until that colour is above the same colour. Then turn that side two times. | Help, second press: the idea, without the exact turns. |
| `learn.lesson.whiteCross.slip` | Did you turn it before the colours were the same? Turn that side two times again. The petal comes back up. | A common mistake, under the heading learn.lesson.slip. |
| `learn.lesson.whiteCorners.title` | White corners | Title of a lesson. The corner pieces with white on them. |
| `learn.lesson.whiteCorners.make` | Put in the four white corners, until all of the bottom is white. | First line of a lesson: what the learner will make. Read aloud. |
| `learn.lesson.whiteCorners.why` | This completes the bottom of your cube. | Why the step matters, under the heading learn.lesson.why. |
| `learn.lesson.whiteCorners.step1` | Hold your cube with yellow on top and your white cross on the bottom. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.whiteCorners.step2` | Look at the top. Find a corner with white on it. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.whiteCorners.step3` | Look at its other two colours. It goes between the centres of those colours. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.whiteCorners.step4` | Turn the top layer until the corner is directly above its space. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.whiteCorners.step5` | Turn the full cube until that corner is at the front, on the right. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.whiteCorners.step6` | Do the Lift until the corner goes into its space, white side down. Do it one, three or five times. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.whiteCorners.step7` | Do the same for all four corners. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.whiteCorners.stuckTitle` | Is a white corner in an incorrect position at the bottom? | A question heading a short note about getting unstuck. |
| `learn.lesson.whiteCorners.stuck` | Is it in the incorrect space, or twisted? Hold it at the front, on the right. Do the Lift one time. It comes up to the top. | What to do, under the question before it. |
| `learn.lesson.whiteCorners.hintPiece` | Do this corner next. It goes between these two colours. | Help, first press: which piece to work on. The app lights that piece up. |
| `learn.lesson.whiteCorners.hintIdea` | Turn the top layer until the corner is above its space. Then do the Lift until it goes in. | Help, second press: the idea, without the exact turns. |
| `learn.lesson.middleLayer.title` | The middle layer | Title of a lesson. The layer between the top and the bottom. |
| `learn.lesson.middleLayer.make` | Put in the four edge pieces of the middle layer. | First line of a lesson: what the learner will make. Read aloud. |
| `learn.lesson.middleLayer.why` | After this, only the top layer is not solved! | Why the step matters, under the heading learn.lesson.why. |
| `learn.lesson.middleLayer.step1` | Hold your cube with yellow on top. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.middleLayer.step2` | Look at the top. Find an edge piece with no yellow on it. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.middleLayer.step3` | Turn the top layer until its front colour is above the same colour. The two colours make the shape of a T. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.middleLayer.step4` | Look at the colour on top of that piece. Is its centre on the right or on the left? | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.middleLayer.step5` | Do the Slide to that side. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.middleLayer.step6` | Do the same for all four edge pieces. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.middleLayer.stuckTitle` | Is a piece in the middle layer, but in an incorrect position? | A question heading a short note about getting unstuck. |
| `learn.lesson.middleLayer.stuck` | Hold it at the front, on the right. Do the Slide to the right one time. It comes out on top. | What to do, under the question before it. |
| `learn.lesson.middleLayer.hintPiece` | This edge piece has no yellow. Thus it goes in the middle layer. | Help, first press: which piece to work on. The app lights that piece up. |
| `learn.lesson.middleLayer.hintIdea` | Turn the top layer until its front colour is above the same colour. Then do the Slide in the direction of its other colour. | Help, second press: the idea, without the exact turns. |
| `learn.lesson.yellowCross.title` | Yellow cross | Title of a lesson. A yellow plus sign on top of the cube. |
| `learn.lesson.yellowCross.make` | Make a yellow cross on top. Do not look at the corners at this time. | First line of a lesson: what the learner will make. Read aloud. |
| `learn.lesson.yellowCross.why` | It is the first step for the top. | Why the step matters, under the heading learn.lesson.why. |
| `learn.lesson.yellowCross.look` | Look down at the top. Look only at the yellow edge pieces. Which shape do you see? | Comes before the list of shapes. |
| `learn.lesson.yellowCross.dot` | A dot: only the centre | A shape the yellow stickers on top can make. Read aloud. |
| `learn.lesson.yellowCross.dotDo` | Do the Door. | What to do when the top shows the shape before it. |
| `learn.lesson.yellowCross.bent` | A line with a bend, the shape of the letter L | A shape the yellow stickers on top can make. Read aloud. |
| `learn.lesson.yellowCross.bentDo` | Turn the top layer until the L points to the back and to the left. Then do the Door. | What to do when the top shows the shape before it. |
| `learn.lesson.yellowCross.line` | A straight line | A shape the yellow stickers on top can make. Read aloud. |
| `learn.lesson.yellowCross.lineDo` | Turn the top layer until the line goes from left to right. Then do the Door. | What to do when the top shows the shape before it. |
| `learn.lesson.yellowCross.plus` | A cross | A shape the yellow stickers on top can make: a plus sign. Read aloud. |
| `learn.lesson.yellowCross.plusDo` | This lesson is done! | What to do when the top shows the shape before it. |
| `learn.lesson.yellowCross.atMost` | Look again after each Door. It is not necessary to do it more than three times. | A reassurance under the list of shapes. |
| `learn.lesson.yellowCross.hintPiece` | Look at the yellow on top. It makes this shape. | Help, first press: which piece to work on. The app lights that piece up. |
| `learn.lesson.yellowCross.hintIdea` | Turn the top layer until your shape agrees with the picture. Then do the Door. | Help, second press: the idea, without the exact turns. |
| `learn.lesson.matchEdges.title` | Edges of the same colour | Title of a lesson. Making each top edge's side colour match the centre under it. |
| `learn.lesson.matchEdges.make` | Put each yellow edge piece above the centre of the same colour. | First line of a lesson: what the learner will make. Read aloud. |
| `learn.lesson.matchEdges.why` | It puts the top edge pieces in their correct positions. | Why the step matters, under the heading learn.lesson.why. |
| `learn.lesson.matchEdges.step1` | Look at the sides of the top layer. Turn it until two or more pieces are above the same colour. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.matchEdges.step2` | Are all four above the same colour? Then this lesson is done! | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.matchEdges.step3` | Are two adjacent pieces correct? Hold one at the back and one on the right. Do the Fish. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.matchEdges.step4` | Are two opposite pieces correct? Do the Fish one time. Then start again at step 1. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.matchEdges.hintPiece` | These two edge pieces are above the same colours. | Help, first press: which piece to work on. The app lights that piece up. |
| `learn.lesson.matchEdges.hintIdea` | Hold them at the back and on the right. Then do the Fish. | Help, second press: the idea, without the exact turns. |
| `learn.lesson.placeCorners3.title` | Corners in position | Title of a lesson. Moving the top corners to where they belong. |
| `learn.lesson.placeCorners3.make` | Move each top corner to its correct position. It can be twisted. That is permitted at this time. | First line of a lesson: what the learner will make. Read aloud. |
| `learn.lesson.placeCorners3.why` | After this, each piece is in its correct position. You only have to twist the corners. | Why the step matters, under the heading learn.lesson.why. |
| `learn.lesson.placeCorners3.step1` | Find a top corner in its correct position. It has the colours of the three centres around it. The colours can be on different sides. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.placeCorners3.step2` | Hold your cube with that corner at the front, on the right. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.placeCorners3.step3` | Do the Chase. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.placeCorners3.step4` | Are all four corners in their correct positions? If not, do the Chase again. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.placeCorners3.stuckTitle` | Is no corner in its correct position? | A question heading a short note about getting unstuck. |
| `learn.lesson.placeCorners3.stuck` | Do the Chase one time. Then look again. | What to do, under the question before it. |
| `learn.lesson.placeCorners3.hintPiece` | This corner is in its correct position. Keep it at the front, on the right. | Help, first press: which piece to work on. The app lights that piece up. |
| `learn.lesson.placeCorners3.hintIdea` | Do the Chase. This corner stays in its position and the other three move. | Help, second press: the idea, without the exact turns. |
| `learn.lesson.twistCorners3.title` | Twist the corners | Title of a lesson. Turning each top corner the right way up. The last lesson. |
| `learn.lesson.twistCorners3.make` | Twist the corners until yellow is on top. Then your cube is solved! | First line of a lesson: what the learner will make. Read aloud. |
| `learn.lesson.twistCorners3.warning` | In the middle of this lesson, the colours of your cube are mixed. This is correct. Continue, and all the colours come back. | A warning shown before the steps, so that nobody gives up halfway. |
| `learn.lesson.twistCorners3.step1` | Hold your cube with yellow on top. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.twistCorners3.step2` | Find a top corner where yellow is not on top. Hold it at the front, on the right. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.twistCorners3.step3` | Do the Twist until yellow is on top of that corner. Do it two or four times. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.twistCorners3.step4` | Turn only the top layer. Move the next twisted corner to the front, on the right. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.twistCorners3.step5` | Do the Twist again. Continue until each corner has yellow on top. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.twistCorners3.step6` | Turn the top layer until each side is one colour. You solved it! | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.twistCorners3.hintPiece` | This corner is twisted. Keep it at the front, on the right. | Help, first press: which piece to work on. The app lights that piece up. |
| `learn.lesson.twistCorners3.hintIdea` | Do the Twist until yellow is on top. Then turn only the top layer to get the next one. | Help, second press: the idea, without the exact turns. |
| `learn.lesson.twistCorners3.slip` | Do not turn the full cube to get the next corner. Turn only the top layer. | A common mistake, under the heading learn.lesson.slip. |
| `learn.lesson.meet2.title` | Look at your 2x2 | Title of a lesson. The first lesson of the 2x2 course. |
| `learn.lesson.meet2.step1` | Your 2x2 has only corners. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.meet2.step2` | Each corner has three colours. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.meet2.step3` | There are no centres. Thus the first corner you put down sets the position of all the colours. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.whiteSide2.title` | The white side | Title of a lesson. A 2x2 lesson: making one side all white. |
| `learn.lesson.whiteSide2.make` | Make one side all white. The adjacent colours around it must be the same. | First line of a lesson: what the learner will make. Read aloud. |
| `learn.lesson.whiteSide2.step1` | Select a corner with white on it. Hold it with its white down. That is your first corner! | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.whiteSide2.step2` | Look at the top. Find one more corner with white on it. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.whiteSide2.step3` | It goes adjacent to a corner on the bottom with the same colour. Find that space. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.whiteSide2.step4` | Turn the top layer until your corner is directly above that space. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.whiteSide2.step5` | Turn the full cube until the space is at the front, on the right. Keep white on the bottom. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.whiteSide2.step6` | Do the Lift until the corner goes into its space, white side down. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.whiteSide2.step7` | Do the same until all of the bottom is white. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.whiteSide2.hintPiece` | This corner goes next. Its colours agree with the pieces at the bottom. | Help, first press: which piece to work on. The app lights that piece up. |
| `learn.lesson.whiteSide2.hintIdea` | Turn the top layer until the corner is above its space. Then do the Lift until it goes in. | Help, second press: the idea, without the exact turns. |
| `learn.lesson.placeCorners2.title` | Corners in position | Title of a lesson. A 2x2 lesson: moving the top corners to where they belong. |
| `learn.lesson.placeCorners2.make` | Move each top corner to its correct position. It can be twisted. That is permitted at this time. | First line of a lesson: what the learner will make. Read aloud. |
| `learn.lesson.placeCorners2.step1` | A top corner is in its correct position when it has the same colours as the two sides below it. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.placeCorners2.step2` | Turn the top layer. Are all four in their correct positions? Then this lesson is done! | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.placeCorners2.step3` | If not, turn the top layer until only one is. Hold it at the front, on the right. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.placeCorners2.step4` | Do the Chase until all four are in their correct positions. | One numbered instruction of a lesson. Plain words, for a reader of about eight. One action. Read aloud. |
| `learn.lesson.placeCorners2.stuckTitle` | Is it not possible to get only one? | A question heading a short note about getting unstuck. |
| `learn.lesson.placeCorners2.stuck` | Do the Chase one time. Then try again. | What to do, under the question before it. |
| `learn.lesson.placeCorners2.hintPiece` | Only this corner is in its correct position. Keep it at the front, on the right. | Help, first press: which piece to work on. The app lights that piece up. |
| `learn.lesson.placeCorners2.hintIdea` | Do the Chase. This corner stays in its position and the other three move. | Help, second press: the idea, without the exact turns. |
| `learn.lesson.twistCorners2.title` | Twist the corners | Title of a lesson. The last 2x2 lesson; its steps are those of learn.lesson.twistCorners3. |
| `learn.speak.button` | Listen | Button beside a lesson's words. The device's own voice reads them. |
| `learn.speak.stop` | Stop the voice | What the Read aloud button says while the voice is reading. Pressing it stops the voice. |
| `learn.cube.title` | Cube on screen | What a screen reader calls the cube on screen that the learner can turn. |
| `learn.cube.hint` | Drag across the cube to turn it. | Small line under the cube on screen. Drag means to move a finger (or the mouse) across part of the cube. Keep it short: it shares the line with a button. |
| `learn.cube.keys` | Keys: U D L R F B. Shift: the opposite direction. | Small line under the cube on screen while a keyboard is on it. The six letters are the keys to press and are not translated. Keep it very short. |
| `learn.cube.help` | Drag across the cube to turn it, or use the turn buttons. On a keyboard, U, D, L, R, F and B turn the top, bottom, left, right, front and back. Shift turns in the opposite direction. The arrow keys move the view. | What a screen reader says about the cube on screen: how to turn it. The six letters are keys and are not translated. |
| `learn.cube.did` | That was: %1 | Under the cube on screen, just after the learner has turned it: the turn they made. %1 is that turn as learn.say.* words it, such as 'Turn the left side down'. It must not read as the next thing to do. |
| `learn.cube.middle` | The middle layer does not turn. Drag a layer on the outer side. | Said under the cube on screen when someone drags across the middle, which does not turn: they should drag one of the rows at the outside of the cube instead. |
| `learn.cube.buttons.show` | Show turn buttons | Button under the cube on screen. Shows a button for every turn, for someone who cannot drag. |
| `learn.cube.buttons.hide` | Hide turn buttons | The same button as learn.cube.buttons.show while the turn buttons are on show. |
| `learn.cube.buttons.title` | Turn buttons | Heading of the panel of buttons that turn the cube on screen, one for every turn. |
| `learn.check.title` | Cube check | Button on a lesson. The learner shows the camera their cube and the app says how they got on. |
| `learn.check.looking.title` | Show your cube | Heading while the camera looks at the cube in the child's hand. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.looking.starting` | Wait for the camera. | While the camera is opening. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.looking.settling` | Wait. Do not move your cube. | While the camera gets used to the light. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.looking.first` | Hold your cube near the camera. Show it one flat side. | Before any side has been seen. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.looking.hold` | Good. Do not move it. | A side of the cube is in view and being read. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.looking.next` | Good. Turn your cube. Show a different side. | A side has been seen; asks for another. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.looking.corner` | Almost done! Show the camera the corner that is %1, %2 and %3. | All six sides are seen and one corner is needed to be sure. %1, %2 and %3 are colour words (colour.word.*). |
| `learn.check.looking.twoSides` | Almost done! Tilt your cube until the camera can see two sides. | All six sides are seen and the app needs to see two at once to be sure. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.looking.mismatch` | The colours do not agree. Show all the sides again. | All six sides were seen but they do not fit together. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.looking.tip` | Is there a problem? Go to a bright area. Hold your cube nearer. | Smaller words under the instruction while the camera looks: what to do if it is not working. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.looking.sides` | Sides seen: %1 of 6 | While the camera looks. %1 is a number from 0 to 6. |
| `learn.check.done.title` | You did it! | Heading when the check finds the lesson done. |
| `learn.check.done.daisy` | You made a daisy on your cube. Good work! | The daisy lesson is done. A daisy is four white pieces round the yellow centre. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.done.whiteCross` | You made the white cross. Good work! | The white cross lesson is done. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.done.whiteCorners` | One side of your cube is all white. Good work! | The white corners lesson is done. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.done.middleLayer` | Two full layers are done. Good work! | The middle layer lesson is done. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.done.yellowCross` | You made a yellow cross on top. Good work! | The yellow cross lesson is done. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.done.matchEdges` | All the side colours of your cross are correct. Good work! | The lesson that matches the top edge pieces to their centres is done. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.done.placeCorners` | All the corners are in their correct positions. Good work! | The lesson that puts the top corners where they belong is done. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.done.solved3` | You solved the full cube. Good work! | The last lesson of the 3x3 course is done. |
| `learn.check.done.whiteSide` | One side of your cube is all white. Good work! | The white side lesson of the 2x2 course is done. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.done.solved2` | You solved the full cube. Good work! | The last lesson of the 2x2 course is done. |
| `learn.check.nearly.title` | Almost done! | Heading when the lesson is almost done. |
| `learn.check.nearly.some` | Only a small part is not done. | The lesson is not finished and the app cannot say how much is left. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.nearly.petalOne` | One more white petal is necessary. | One of the daisy's four white petals is not there yet. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.nearly.petalMany` | White petals that are missing: %1 | %1 is a number from 2 to 4. |
| `learn.check.nearly.edgeOne` | One more white edge piece is necessary. | One piece of the white cross is not in yet. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.nearly.edgeMany` | White edge pieces that are missing: %1 | %1 is a number from 2 to 4. |
| `learn.check.nearly.corners` | One more white corner is necessary. | One of the four white corners is not in yet. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.nearly.cornersMany` | White corners that are missing: %1 | %1 is a number from 2 to 4. |
| `learn.check.nearly.middleOne` | One more piece is necessary in the middle layer. | One edge piece of the middle layer is not in yet. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.nearly.middleMany` | Middle layer pieces that are missing: %1 | %1 is a number from 2 to 4. |
| `learn.check.nearly.yellowCross` | Your yellow cross is not complete. | Said in the yellow cross lesson. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.nearly.matchEdges` | Some side colours of your cross are not correct. | Said in the lesson that matches the top edge pieces to their centres. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.nearly.placeCorners` | Some top corners are in incorrect positions. | Said in the lesson that puts the top corners where they belong. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.nearly.twistOne` | You must twist one more corner. | Last lesson: one top corner is still twisted. 'Twist' is the move the lesson teaches. |
| `learn.check.nearly.twistMany` | Corners that you must twist: %1 | %1 is a number from 2 to 4. |
| `learn.check.nearly.spin` | Almost done! Turn the top layer to complete the cube. | Last lesson: every corner is right and only the top has to be turned into place. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.nearly.wrongPlace` | One white piece is in an incorrect position. Move it back to the top. Then try again. | A white edge piece was put in the wrong place. The picture lights it up. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.nearly.wrongCorner` | One corner is in an incorrect position. Move it out. Then put it in again. | The picture lights the corner up. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.nearly.wrongEdge` | One piece is in an incorrect position. Move it out. Then put it in again. | An edge piece of the middle layer. The picture lights it up. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.nearly.turned` | You turned your full cube. Turn only the top layer. | Last lesson: the learner turned the whole cube to reach the next corner, instead of only its top layer. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.nearly.turnedFix` | This is not a problem. Do you want to see how to correct it? | Follows learn.check.nearly.turned. Goes with the button learn.check.putItBack. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.lit.next` | Look at the picture. Do the bright piece next. | 'The picture' is the 3D cube on the screen, not the cube in the child's hand. One piece in it is brighter than the rest. |
| `learn.check.lit.daisy` | Look at the picture. Find the bright piece on your cube. | 'The picture' is the 3D cube on the screen, not the cube in the child's hand. One piece in it is brighter than the rest. |
| `learn.check.lit.shape` | Look at the yellow shape in the picture. Then do the Door. | 'The picture' is the 3D cube on the screen, not the cube in the child's hand. 'The Door' is the name of a move (learn.pattern.door.name). |
| `learn.check.lit.match` | The bright pieces in the picture are correct. | 'The picture' is the 3D cube on the screen, not the cube in the child's hand. |
| `learn.check.lit.home` | Find the bright corner. Hold it at the front, on the right. | 'The picture' is the 3D cube on the screen, not the cube in the child's hand. That corner is already where it belongs. |
| `learn.check.lit.noHome` | No corner is in its correct position. Do the Chase one time. Then show your cube again. | 'The Chase' is the name of a move (learn.pattern.chase.name). 'Check again' is the button learn.check.again. |
| `learn.check.lit.twist` | Look at the picture. Twist the bright corner first. | 'The picture' is the 3D cube on the screen, not the cube in the child's hand. |
| `learn.check.broke.title` | A part came apart | Heading when something made in an earlier lesson has been undone. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.broke.daisy` | Some of your white petals came off. | The daisy has come undone. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.broke.whiteCross` | Your white cross came apart. | The white cross has come undone. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.broke.cornerOne` | One white corner came out. | One of the white corners is no longer in place. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.broke.cornerMany` | Some white corners came out. | More than one white corner is no longer in place. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.broke.middleOne` | One piece came out of the middle layer. | Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.broke.middleMany` | Some pieces came out of the middle layer. | Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.broke.yellowCross` | Your yellow cross came apart. | The yellow cross has come undone. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.broke.matchEdges` | The side colours of your cross are not correct at this time. | The top edge pieces no longer match their centres. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.broke.topCorners` | Your top corners moved. | The top corners are no longer where they belong. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.broke.ask` | This is not a problem. Do you want to see how to correct it? | Follows the sentence that says what came undone. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.earlierBroken` | A part that you made before came apart. Do you want to see how to correct it? | When something from an earlier lesson came undone and the app cannot say what. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.notReady.title` | Do a different step first | Heading when the cube has not got as far as this lesson. |
| `learn.check.notReady.body` | Some other steps are necessary first. This is not a problem. | A lot from earlier lessons is missing, perhaps because someone else has had the cube. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.notReady.first` | Start with the lesson “%1”. | %1 is the title of an earlier lesson (learn.lesson.*.title). |
| `learn.check.unseen.title` | The camera did not see your cube | Heading when the camera could not read the cube. |
| `learn.check.unseen` | The camera did not see all six sides. Go to a bright area. Then try again. | The camera read only some of the six sides. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.unseen.nothing` | Go to a bright area. Hold your cube near the camera. Then try again. | The camera never saw the cube. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.unseen.mismatch` | Some colours do not agree. Move away from bright lamps. Then try again. | All six sides were seen but they do not fit together. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.unseen.cannotTell` | The camera did not see the cube clearly. Try again, and also show a corner. | All six sides were seen and they could be more than one cube. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.unseen.colours` | The camera saw some different colours as the same. Go to a bright area. Then try again. | All six sides were seen, but the camera could not be sure which colour is which, as when red and orange look alike in poor light. Said by Check my cube and by Help, over a Try again button. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.unseen.noCamera` | There is no camera on this device. | There is no camera. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.unseen.cameraFailed` | The camera did not start. Close your other apps. Then try again. | The camera is there but would not open. Read by a child of about eight who has never solved a cube: short sentences, one thing to do in each, everyday words. |
| `learn.check.unseen.notAllowed` | The camera is necessary to see your cube. Press “%1”. Then let the app use the camera. | The app has not been let use the camera. %1 is the button common.tryAgain. |
| `learn.check.unseen.orTell` | Did you do it? Press “%1”. | Follows why the camera could not see the cube. %1 is the button learn.lesson.iveDoneIt. |
| `learn.check.back` | Back to the lesson | Button, on every part of the check. Leaves the check and goes back to the lesson. |
| `learn.check.helpMe` | Help | Button. Opens help with the lesson. |
| `learn.check.putItBack` | Show how to correct it | Button. Opens help to repair what came undone. |
| `learn.check.getReady` | Show how to prepare | Button. Offers ways to get the cube as far as this lesson. |
| `learn.check.again` | Do the check again | Button. Uses the camera to check the cube once more. |
| `learn.check.cube.yours` | A picture of your cube | Names the 3D picture of the learner's own cube to a screen reader. |
| `learn.check.cube.edge` | The bright piece is %1 and %2. | Under the picture of the cube. %1 and %2 are colour words (colour.word.*). |
| `learn.check.cube.corner` | The bright corner is %1, %2 and %3. | Under the picture of the cube. %1, %2 and %3 are colour words (colour.word.*). |
| `learn.check.cube.hold` | Hold your cube with yellow on top and %1 at the front. | Under the picture, so the cube in the hand can be held the same way. %1 is a colour word (colour.word.*). |
| `learn.check.cube.below` | The picture shows the bottom of your cube. | Under a picture of the cube seen from underneath. |
| `learn.help.showMe` | Show the turns | Help, third press: the app gives the exact turns. |
| `learn.help.showMe.body` | The correct turns, one at a time. | What learn.help.showMe does, in a few words. |
| `learn.help.whichPiece` | Which piece | Help, first press: the app lights up the piece of the cube to work on. Short: it is one of three steps listed in a row. |
| `learn.help.idea` | How to do it | Help, second press: a sentence and a drawing of what to do with the piece. Also the button that goes to it. Short: it is one of three steps listed in a row. |
| `learn.help.cube.yours` | Use the cube in your hand | Banner at the top of Help when it is about the learner's own real cube. It has to be plain which cube is meant: the real one they hold, not the picture on the screen. |
| `learn.help.cube.screen` | Use the cube on the screen | Banner at the top of Help when it is about the cube drawn on the screen, which the learner turns by swiping, and not a real one. |
| `learn.help.close` | Back to the lesson | Button at the top of Help, always there. Closes Help. |
| `learn.help.need.title` | Which cube do you want to use? | Heading in Help when the app does not know what the learner's cube looks like. The reader is about eight and has never solved a cube: short, everyday words. |
| `learn.help.need.body` | You can get help with your cube. First the camera must see it. You can also use a cube on the screen. | Under learn.help.need.title. 'I' is the app speaking. The reader is about eight and has never solved a cube: short, everyday words. |
| `learn.help.need.scan` | Show the cube to the camera | Button in Help. Opens the camera to read the colours on the learner's own cube. |
| `learn.help.need.screen` | Use a cube on the screen | Button in Help. Gives the learner a cube drawn on the screen to try this step on, instead of their own. |
| `learn.help.need.noCamera` | The app cannot use the camera. You can use a cube on the screen. | Said in Help after the person has refused the camera. |
| `learn.help.unreadable` | The app cannot read that cube. A piece can be twisted or in an incorrect position. Show the cube again. | Said in Help when the colours read make a cube that cannot be solved. |
| `learn.help.scan.title` | Show your cube | Heading in Help while the camera reads the learner's own cube. |
| `learn.help.scan.starting` | Wait for the camera. | In Help, while the camera opens. |
| `learn.help.scan.first` | Hold your cube near the camera. Show it one flat side. | In Help, before the camera has read any side. The reader is about eight and has never solved a cube: short, everyday words. |
| `learn.help.scan.still` | Good. Do not move it. | In Help, while the camera is reading a side. |
| `learn.help.scan.next` | Good. Turn your cube. Show a different side. | In Help, after a side has been read and before all six have. |
| `learn.help.scan.corner` | Almost done! Show the camera the corner that is %1, %2 and %3. | In Help, when the camera needs to see one corner of the cube, three sides at once. %1, %2 and %3 are colour words (colour.word.*). |
| `learn.help.scan.twoSides` | Almost done! Tilt your cube until the camera can see two sides. | In Help, when the camera needs to see two sides in one picture. |
| `learn.help.scan.again` | The colours do not agree. Show all the sides again. | In Help, when the six sides read do not make a cube. |
| `learn.help.scan.count` | Sides seen: %1 of 6 | In Help while the camera reads the cube. %1 is 0 to 6. |
| `learn.help.scan.failed` | The camera does not operate. Try again, or use a cube on the screen. | In Help when the camera would not start. |
| `learn.help.notReady.title` | Do some other steps first | Heading in Help when the learner's own cube has not got as far as the lesson they asked about. |
| `learn.help.notReady.body` | Before this lesson comes “%1”. The app can show you how to do it, one turn at a time. | Under learn.help.notReady.title. %1 is the title of the earlier lesson. |
| `learn.help.notReady.fromHere` | Yes, show the turns | Button under learn.help.notReady.body: the app shows the turns from where the cube is. |
| `learn.help.find.yours` | Find the bright piece on your cube. | In Help, under the sentence about which piece, when helping with the learner's own cube. 'It' is the piece. |
| `learn.help.find.screen` | It is the bright piece on the screen. | As learn.help.find.yours, when helping with the cube drawn on the screen. |
| `learn.help.notLikeThis` | Is your cube different? Press Show the cube again. | In Help, in case the learner's real cube is not as the picture shows it. 'Show my cube again' is learn.help.scanAgain. |
| `learn.help.earlier` | A part came apart. Do this lesson first: “%1”. | In Help, when something the learner made earlier has come undone and is put right before going on. %1 is the title of that lesson. |
| `learn.help.hold` | Hold your cube with %1 on top and %2 at the front. | In Help: how to hold the learner's own 3x3. %1 and %2 are colour words (colour.word.*), of the middle square of each side. |
| `learn.help.holdPicture` | Hold your cube in the same position as the picture. | In Help: how to hold the learner's own 2x2, whose sides have no middle square to name them by. |
| `learn.help.turnRound` | Turn your full cube until %1 is at the front. | In Help between two steps, when the whole real cube has to be turned in the hands. %1 is a colour word (colour.word.*). |
| `learn.help.turnRoundPicture` | Turn your full cube until it agrees with the picture. | As learn.help.turnRound, for a 2x2. |
| `learn.help.screenTurned` | The app turned the cube for you. | In Help between two steps, when the cube drawn on the screen has been turned as a whole to show another side. 'I' is the app. |
| `learn.help.takeOut.petal` | This white petal is in an incorrect position. | Help in the white cross lesson. A petal is one of the white pieces round the yellow middle; here it was turned down to the wrong place. |
| `learn.help.takeOut.petal.idea` | Turn its side two times. The petal comes back to the top. | What to do about learn.help.takeOut.petal. |
| `learn.help.takeOut.corner` | This white corner is in an incorrect position. | Help in the white corners lesson. |
| `learn.help.takeOut.corner.idea` | Hold it at the front, on the right. Do the Lift one time. The corner comes up to the top. | What to do about learn.help.takeOut.corner. 'The Lift' is learn.pattern.lift.name. |
| `learn.help.takeOut.edge` | This edge piece is in the middle layer, but it is not correct. | Help in the middle layer lesson. |
| `learn.help.takeOut.edge.idea` | Hold it at the front, on the right. Do the Slide to the right one time. The piece comes out on top. | What to do about learn.help.takeOut.edge. 'The Slide to the right' is learn.pattern.slideRight.name. |
| `learn.help.opposite` | These two edge pieces are correct. But they are opposite each other. | Help in the lesson that matches the top pieces to the middle squares: the two that match are on opposite sides. |
| `learn.help.opposite.idea` | Do the Fish one time. Then look again. | What to do about learn.help.opposite. 'The Fish' is learn.pattern.fish.name. |
| `learn.help.allMatch` | You can put all four of these edge pieces above the same colour. | Help when one turn of the top will line all four top pieces up with their colours. |
| `learn.help.allMatch.idea` | Turn the top layer until each one is above the same colour. | What to do about learn.help.allMatch. |
| `learn.help.noneHome` | No corner is in its correct position. | Help in the lesson that puts the top corners in their places. |
| `learn.help.noneHome.idea` | This is not a problem. Do the Chase one time. Then look again. | What to do about learn.help.noneHome. 'The Chase' is learn.pattern.chase.name. |
| `learn.help.allHome` | All four corners can go to their correct positions. | Help in the 2x2 when one turn of the top will put all four corners in their places. |
| `learn.help.allHome.idea` | Turn the top layer until the colours of each corner agree with the colours below it. | What to do about learn.help.allHome. |
| `learn.help.nextTwisted` | This corner is next. It is twisted. | Help in the last lesson. The corner is in the right place but turned, so its colours face the wrong way. |
| `learn.help.nextTwisted.idea` | Turn only the top layer, until this corner is at the front, on the right. Do not turn the full cube. | What to do about learn.help.nextTwisted. |
| `learn.help.finish` | All the corners have yellow on top! | Help at the very end of the last lesson. |
| `learn.help.finish.idea` | Turn the top layer to complete the cube. | What to do about learn.help.finish. |
| `learn.help.wholeCube` | You turned your full cube. Turn only the top layer. | Help in the last lesson, when the learner has turned the whole cube in their hands to reach the next corner instead of turning only its top layer. |
| `learn.help.wholeCube.find` | This is not a problem. You can correct it. | Under learn.help.wholeCube. |
| `learn.help.wholeCube.idea` | Do the Twist this number of times: %1. Do not turn the full cube. | How to put learn.help.wholeCube right. %1 is a number, from 2 to 5 or so. 'The Twist' is learn.pattern.twist.name. Written so that no plural is needed. |
| `learn.help.onYourCube` | On your cube | Small heading over the turn to make, when it is to be made on the learner's own real cube. |
| `learn.help.onTheScreen` | On the screen | Small heading over the turn to make, when it is to be made on the cube drawn on the screen. |
| `learn.help.copyThis` | Copy this turn | Label on the picture of the cube that shows the turn, beside the camera's view of the learner's own cube. |
| `learn.help.yourCube` | Your cube | Label on the camera's view, which shows the learner's own cube. |
| `learn.help.picture` | Picture of your cube | Label under the drawing of the learner's own cube, so that it is not mistaken for something to turn. |
| `learn.help.next` | Next turn | Button in Help's Show me. The learner has made the turn shown; show the one after. |
| `learn.help.back` | Go back one | Button in Help's Show me. Goes back one turn. |
| `learn.help.scanAgain` | Show the cube again | Button in Help. Reads the learner's own cube with the camera again, when it has changed or something went wrong. |
| `learn.help.turnOf` | Turn %1 of %2 | In Help's Show me: which turn this is of those for this piece. %1 and %2 are numbers. |
| `learn.help.patternRound` | %1, time %2 of %3 | In Help's Show me, when a memorised run of turns is done several times in a row. %1 is its name (learn.pattern.*.name), %2 which time this is and %3 how many there are, as in 'The Lift, time 2 of 3'. |
| `learn.help.nextPiece` | Good. Do the next piece. | In Help's Show me, when the turns for one piece are all made and the turns for the next piece start. |
| `learn.help.onceMore` | Good. Turn it one more time. | In Help, on the cube on screen: a turn that has to be made twice has been made once. |
| `learn.help.strayed` | That was a different turn. Turn it back. The cube shows you how. | In Help, on the cube on screen: the learner made another turn than the one asked for. The cube now shows how to undo it. |
| `learn.help.screenTurn` | Swipe the cube to turn it, or press Next turn. | In Help's Show me with the cube on screen. 'Next turn' is learn.help.next. |
| `learn.help.camera.show` | Hold your cube near the camera. | In Help's Show me, before the camera has found the cube. |
| `learn.help.camera.following` | The camera can see your cube. Make the turn. | In Help's Show me, when the camera sees the cube and will notice the turn. |
| `learn.help.camera.hidden` | The camera cannot see this turn. Do it. Then press Next turn. | In Help's Show me: the camera cannot see the side this turn is on. 'Next turn' is learn.help.next. |
| `learn.help.camera.unsure` | Show a different side of your cube. | In Help's Show me, when the side in view could be held more than one way. |
| `learn.help.camera.off` | Do the turn. Then press Next turn. | In Help's Show me, when the camera is not watching the turns. 'Next turn' is learn.help.next. |
| `learn.help.camera.offer` | The camera can look at your turns. Press Show the cube again. | In Help's Show me, under learn.help.camera.off: the camera can watch the turns once it has read the cube again. 'Show my cube again' is learn.help.scanAgain. |
| `learn.help.camera.staysOn` | The camera stays on to see your turns. | In Help, before Show me, after the camera has read the cube: says why the camera is still on. |
| `learn.help.camera.wrongWay` | That is the incorrect direction. Turn it back. | In Help's Show me: the camera saw the right side of the cube turned the wrong way. |
| `learn.help.camera.wrongSide` | That is the incorrect side. You turned the %1. Turn it back. | In Help's Show me: the camera saw a different side turned. %1 is where that side is (solve.mistake.place.*): 'top', 'left side' and so on. |
| `learn.help.camera.mismatch` | Your cube is different from the picture. Press Show the cube again. | In Help's Show me: the camera sees a side that is not on the cube as the app knows it. 'Show my cube again' is learn.help.scanAgain. |
| `learn.help.done.title` | You did it! | Heading in Help when the cube has what the lesson makes. |
| `learn.help.done.body` | You completed “%1”. | Under learn.help.done.title. %1 is the lesson's title. |
| `learn.help.done.another` | Do one more | Button in Help after finishing on the cube on screen: sets up another cube to try the same step. |
| `learn.drill.title` | Practice | Button on a lesson. Starts a short, optional practice of that one skill. |
| `learn.drill.cube.screen` | The cube on this screen | Heading along the top: the cube being talked about is the one drawn on the screen, not a real one. |
| `learn.drill.cube.yours` | The cube in your hand | Heading along the top: the cube being talked about is the real one in the person's hands, not the one on the screen. |
| `learn.drill.close` | Back to the lesson | Button. Leaves practice (or getting ready) and goes back to the lesson. Nothing is lost. |
| `learn.drill.choose.title` | Which cube do you want to use? | Heading when practice starts: the person picks the cube on the screen or their own real cube. |
| `learn.drill.choose.body` | Do one small puzzle at a time. You can stop at all times. | Under 'Which cube do you want to use?'. Practice is short and optional. |
| `learn.drill.choose.screen` | The cube on this screen | Button: practise on the cube drawn on the screen. |
| `learn.drill.choose.screenAbout` | The cube is prepared. Turn it with your finger. | Under the button for the cube on the screen. |
| `learn.drill.choose.own` | The cube in your hand | Button: practise on the person's real cube. |
| `learn.drill.choose.ownAbout` | Start with a solved cube. The app will help you to prepare it. | Under the button for the person's own cube. 'It' is their cube. The app speaks as 'I'. |
| `learn.drill.useScreen` | Use the cube on the screen | Button: switch to the cube drawn on the screen. |
| `learn.drill.useOwn` | Use the cube in your hand | Button: switch to the person's real cube. |
| `learn.drill.screenOnly` | This one is only on the screen. | Under the practice of the last lesson, which is only done on the cube on the screen. |
| `learn.drill.solvedFirst.title` | Is your cube solved? | Heading before practising on a real cube: it has to be solved first. |
| `learn.drill.solvedFirst.body` | Each side must be all one colour. | Under 'Is your cube solved?'. What solved means. |
| `learn.drill.solvedFirst.yes` | Yes, it is solved | Button under 'Is your cube solved?'. |
| `learn.drill.solvedFirst.no` | No, help to solve it | Button under 'Is your cube solved?'. The app will give the turns. |
| `learn.drill.turns.setUp` | Prepare the cube | Small heading above the turns that mix up a solved cube a little, to make something to practise. |
| `learn.drill.turns.setUp.body` | These turns mix the cube a small quantity. Then you can solve it. | Under 'Set it up'. 'It' is the cube. |
| `learn.drill.turns.showMe` | This is how | Small heading above the turns that show how to do the practice. |
| `learn.drill.turns.solveIt` | Solve your cube | Small heading above the turns that solve the person's real cube. |
| `learn.drill.turns.getThere` | Prepare your cube | Small heading above the turns that bring the person's cube to where a lesson starts. |
| `learn.drill.turns.making` | This part: %1 | Under the heading, while turns bring the cube to where a lesson starts. %1 is the title of the earlier lesson these turns redo. |
| `learn.drill.onScreen` | On the screen | Small heading above one turn: make it on the cube drawn on the screen. |
| `learn.drill.onYours` | On the cube in your hand | Small heading above one turn: make it on the real cube in your hands. |
| `learn.drill.turnOf` | Turn %1 of %2 | Which turn this is. %1 and %2 are numbers. |
| `learn.drill.next` | Next | Button: the person has made the turn on their real cube, show the next one. |
| `learn.drill.back` | Back one | Button: go back to the turn before. |
| `learn.drill.doItForMe` | Do it automatically | Button: the app makes this turn on the cube on the screen. |
| `learn.drill.looksDifferent` | The cube is different | Button: the person's real cube does not match the picture. The camera looks at it again. |
| `learn.drill.turns.swipe` | Swipe the cube, or press Do it automatically. | Under a turn to make on the cube on the screen. Use the same words as learn.drill.doItForMe. |
| `learn.drill.turns.pressNext` | Make the turn. Then press Next. | Under a turn to make on the real cube, with no camera watching. Use the same word as learn.drill.next. |
| `learn.drill.turns.onceMore` | Good. Turn it in the same direction one more time. | A turn that is made twice has been made once. |
| `learn.drill.turns.different` | That was a different turn. Turn it back. | Said when the person turned something other than what was asked on the cube on the screen. The next instruction shows how to undo it. |
| `learn.drill.turnRound` | First, turn your full cube. | Said before a turn when the person must hold their real cube another way up. How to hold it follows. |
| `learn.drill.turnedRound` | The app turned the full cube for you. | Said when the app has turned the cube on the screen to face another way. |
| `learn.drill.hold` | Hold your cube with %1 on top and %2 at the front. | How to hold the real cube. %1 and %2 are colours, as colour.word.* has them. |
| `learn.drill.holdPicture` | Hold your cube in the same position as the picture. | How to hold a 2x2 cube, which has no middle squares to name sides by. |
| `learn.drill.picture` | A picture of your cube | Under a drawing of the person's real cube. It cannot be turned by touching it. |
| `learn.drill.picture.copy` | Turn your cube as shown | Under a drawing of the person's real cube, which shows which way to turn it. 'Yours' is the person's cube. |
| `learn.drill.picture.solved` | A solved cube | Under a drawing of a solved cube. |
| `learn.drill.yourCube` | Your cube | A label on the camera picture. |
| `learn.drill.camera.starting` | Wait for the camera… | While the camera opens. |
| `learn.drill.camera.show` | Show your cube to the camera. Or press Next. | Under a turn, while the camera cannot see the cube. Use the same word as learn.drill.next. |
| `learn.drill.camera.watching` | The camera can see your cube. Make the turn. | Under a turn, while the camera sees the cube. The app speaks as 'I'. |
| `learn.drill.camera.hidden` | The camera cannot see this turn. Make it. Then press Next. | The camera cannot see this particular turn. Use the same word as learn.drill.next. |
| `learn.drill.camera.wrongWay` | You turned it in the incorrect direction. Turn it back. | The camera saw the right side of the cube turned, but the wrong way. |
| `learn.drill.camera.wrongSide` | You turned a different side. Turn it back. | The camera saw another side of the cube turned. |
| `learn.drill.camera.mismatch` | Your cube is different from the picture. Hold it in the same position. | What the camera sees does not match the drawing of the cube. |
| `learn.drill.scan.title` | Show your cube | Heading while the camera reads all six sides of the cube. |
| `learn.drill.scan.body` | Hold your cube near the camera. Show it one flat side. | How to show the cube to the camera. The same words as learn.check.looking.first. |
| `learn.drill.scan.next` | Good. Turn your cube. Show a different side. | After the camera has read a side of the cube. The same words as learn.check.looking.next. |
| `learn.drill.scan.corner` | Almost done! Tilt your cube until the camera can see two sides. | Asked when the six sides could be more than one cube. The same words as learn.check.looking.twoSides. |
| `learn.drill.scan.progress` | Sides seen: %1 of 6 | How many of the cube's six sides the camera has read. %1 is a number. The same words as learn.check.looking.sides. |
| `learn.drill.scan.unreadable` | The app did not read your cube. Try again. | The camera's reading made no sense. |
| `learn.drill.scan.noCamera` | The app cannot use the camera. | The camera could not be started, or was not allowed. |
| `learn.drill.try.title` | Your turn | Small heading: now the person tries the practice themselves. |
| `learn.drill.try.own` | Do it on the cube in your hand. There is no time limit. | Practising on a real cube. |
| `learn.drill.use.lift` | Use the Lift. | Under what to do in a practice: which memorised run of turns helps. The lift is its name; use it as learn.pattern.*.name has it. |
| `learn.drill.use.slide` | Use the Slide. | Under what to do in a practice: which memorised run of turns helps. The slide is its name; use it as learn.pattern.*.name has it. |
| `learn.drill.use.door` | Use the Door. | Under what to do in a practice: which memorised run of turns helps. The door is its name; use it as learn.pattern.*.name has it. |
| `learn.drill.use.fish` | Use the Fish. | Under what to do in a practice: which memorised run of turns helps. The fish is its name; use it as learn.pattern.*.name has it. |
| `learn.drill.use.chase` | Use the Chase. | Under what to do in a practice: which memorised run of turns helps. The chase is its name; use it as learn.pattern.*.name has it. |
| `learn.drill.use.twist` | Use the Twist. | Under what to do in a practice: which memorised run of turns helps. The twist is its name; use it as learn.pattern.*.name has it. |
| `learn.drill.didIt` | It is done! | Button: the person says they have done it. |
| `learn.drill.showHow` | Show the turns | Button: the app gives the turns one at a time. |
| `learn.drill.undo` | Undo | Button: takes back the last turn made on the cube on the screen. |
| `learn.drill.different` | A new one | Button: swaps this practice for another one. |
| `learn.drill.goal.daisy` | Move the white edge piece up to the top. | What to do in this practice (the daisy lesson). An edge piece has two colours. Word it as learn.check.nearly.edgeOne does. |
| `learn.drill.goal.daisyOwn` | Move the white edge piece up to the top. Then put it back down. | As learn.drill.goal.daisy, on a real cube, which should end up solved again. |
| `learn.drill.goal.whiteCross` | Put its colour above the same colour first. Then move the white petal down. | What to do in this practice (the white cross). A petal is a white edge on top, from the daisy. |
| `learn.drill.goal.corner` | Put the white corner back in its space. | What to do in this practice. A corner is a piece with three colours. |
| `learn.drill.goal.middle` | Put the edge piece back in the middle layer. | What to do in this practice (the middle layer). |
| `learn.drill.goal.yellowCross` | Make a yellow cross on top. | What to do in this practice (the yellow cross). |
| `learn.drill.goal.matchEdges` | Make all the side colours of your cross correct. | What to do in this practice: the colour on the side of each top edge matches the middle square below it. |
| `learn.drill.goal.placeCorners` | Put all the top corners in their correct positions. | What to do in this practice. A corner is in its place even if it is twisted. |
| `learn.drill.goal.twist` | Twist the corners until your cube is solved. | What to do in this practice (the last lesson). |
| `learn.drill.solved.title` | You did it! | Heading when a practice is done. |
| `learn.drill.solved.cube` | Your cube is solved! | Heading when the app has helped the person solve their cube. |
| `learn.drill.solved.more` | Do you want to try one more? | Under 'You did it!'. |
| `learn.drill.solved.ask` | Is your cube solved again? Is each side one colour? | Under 'You did it!' on a real cube, before another practice. |
| `learn.drill.solved.yes` | Yes! One more | Button: the cube is solved, start another practice. |
| `learn.drill.solved.no` | No, help to solve it | Button: the cube is not solved. |
| `learn.drill.solved.again` | One more | Button: another practice. |
| `learn.drill.comeBack.heading` | Prepare your cube | Heading along the top when a lesson needs a cube that is partly solved and the person's is not. |
| `learn.drill.comeBack.title` | Your cube is not prepared for this lesson | Heading when the lesson needs a cube that is further along than the person's. |
| `learn.drill.comeBack.first` | This is not a problem. Start with the lesson “%1”. | %1 is the title of the earlier lesson the cube still needs. The same words as learn.check.notReady.first. |
| `learn.drill.comeBack.body` | Some other steps are necessary first. This is not a problem. | As learn.drill.comeBack.first, when the app does not know the person's cube. The same words as learn.check.notReady.body. |
| `learn.drill.comeBack.startsLike` | The start of this lesson | Under a drawing of how the cube should look at the start of the lesson. |
| `learn.drill.fromUnderneath` | (seen from below) | Added after the words under a drawing that shows the cube from below. |
| `learn.drill.comeBack.takeMe` | Show the turns | Button: the app gives the turns, one at a time, until the person's cube is ready for the lesson. |
| `learn.drill.comeBack.takeMeAbout` | The app tells you each turn. | Under 'Take me there'. The app speaks as 'I'. |
| `learn.drill.comeBack.warmUp` | Do a warm-up | Button: the person does the earlier lessons again themselves. |
| `learn.drill.comeBack.warmUpAbout` | You do the previous steps again. | Under 'Warm up'. |
| `learn.drill.comeBack.otherWays` | Other procedures | Button in Help, when the cube is not ready for the lesson: offers warming up, being taken there, or the cube on the screen. |
| `learn.drill.comeBack.screenAbout` | It is prepared for you. | Under the button for the cube on the screen: it is ready for the lesson. |
| `learn.drill.warmUp.step` | Warm-up %1 of %2 | Which earlier step this is. %1 and %2 are numbers. |
| `learn.drill.warmUp.body` | Do it on the cube in your hand. Then press It is done! | Under an earlier step to do again. Use the same words as learn.drill.didIt. |
| `learn.drill.warmUp.picture` | Make your cube the same as this | Under a drawing of how the cube should look after this step. |
| `learn.drill.ready.title` | Your cube is prepared! | Heading when the person's cube is ready for the lesson. |
| `learn.drill.ready.body` | Try this lesson: %1. | %1 is the lesson's title. |
| `learn.drill.ready.start` | Start the lesson | Button: closes this and shows the lesson. |

#### `store`

| key | English | note for translators |
|---|---|---|
| `store.summary` | Scan your cube with the camera. Then do one turn at a time until the cube is solved. | The one-line description in app stores and software centres. 80 characters at most in every language. |
| `store.caption.1` | Scan. Solve. In your hands. | Caption on the first store screenshot. The same line as app.tagline, on one line. |
| `store.caption.2` | Show each side to the camera | Caption on the screenshot of the scan screen. |
| `store.caption.3` | Do one turn at a time | Caption on the screenshot of the solve screen. |
| `store.caption.4` | See the function of each stage | Caption on the screenshot of a stage change. |
| `store.caption.5` | Colours that you can identify | Caption on the screenshot showing the marks on cube colours, in the dark theme. |
| `store.caption.6` | Solved | Caption on the screenshot of the finishing screen. |
| `store.caption.7` | Learn to solve the cube | Caption on the store screenshot of Learn, the path of lessons. Learn is the mode that teaches a person to solve the cube. |
| `store.caption.8` | Short lessons with pictures | Caption on the store screenshot of one lesson of Learn, with the drawings of the cube in it. |
<!-- strings:end -->

### Still to write

Help's topic bodies (`help.*.body`) are written with the Help screen spec,
after the first review of the prototype. Their titles are above.
