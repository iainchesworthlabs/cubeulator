# Teaching mode: the method and the lesson words

> [!NOTE]
> **Rewritten for a beginner on 2026-12-10, after the maintainer tried it.** The
> words are in `../strings.json` (the `learn.*` keys), which is the source: change
> them there. Every move pattern and every "how to hold it" rule here was checked
> on a sticker-level model of the cube, on every case it can meet.

The design is in [README.md](README.md). The build plan is in [plan.md](plan.md).

## How we write for a beginner

The reader is about eight, has never solved a cube, is holding one, and may be
hearing the words read aloud rather than reading them. At every moment it must be
plain which cube to use, what to do now, which way to turn, whether it worked,
and what the cube should look like at the end.

1. **One sentence, one idea. One step, one action.** About twelve words at most.
   If a step has "and then" in it, it is two steps.
2. **Everyday words, and the same ones everywhere**, in the lessons, Help and
   Cube check: "turn" (not "spin" or "rotate"), "centre", "edge piece",
   "corner", "layer" (the top layer, the middle layer), "the right place". Not
   "belongs", "position" or "orientation". A pattern keeps its name ("the
   Lift", "the Door").
3. **Say which cube.** "Your cube" is the real one in the reader's hands. "The
   cube on the screen" is the other. Every lesson says which at the top, and a
   picture of a cube is called a picture.
4. **Say where to look before saying what to do.** "Look at the top. Find a
   corner with white on it."
5. **Say a turn one way only: as a whole instruction**, "Turn the top layer to
   the left", "Turn the right side up". The same sentence is on the turn
   buttons, in the lessons and in Help, because two wordings sound like two
   turns. The top and bottom are *layers*, the left and right are *sides*, and
   the front and back are *the front* and *the back*. Never "top left": it reads
   as a place. Show the turn too: an arrow, or the layer moving. The sentences
   are in [How we say a turn](#how-we-say-a-turn).
6. **Say how they will know it worked**: "That is a petal!", "You see an
   upside-down T."
7. **Name the three pieces once, with a picture of each** (Look at your cube):
   *centre*, *edge piece*, *corner*. Then use those three names and no others
   for them.
8. **Where there are cases, show each one**, with what to turn for it. Do not
   describe a rule and leave the reader to apply it.
9. **Put the catch first.** If the thing looks done when it isn't (the daisy
   looks like a white cross; the side colours have to match), say so at the top,
   with a picture of right and of wrong.
10. **Write for the ear as well.** No brackets, symbols, arrows or capitals for
    shouting, and every instruction that is on screen is one read aloud can say.
11. **Praise only what they can see they did**, with the same two words each time: "Good work!"
12. **Check every instruction on a model of the cube before writing it**, from
    every state the reader could be in.

## The method

Layer by layer, from the bottom up, with **six move patterns** to remember. It is
not the shortest way to solve a cube. It is a short list of things a person of
eight can keep in their head.

Yellow stays on top and white underneath for the whole course.

### How we say a turn

A whole sentence, which names the side and then the way its front moves. These
are the `learn.say.*` strings, and every screen that names a turn takes its words
from them (`LessonText.turnWords`). Notation is shown only to people who switch
it on.

| we say | notation |
|---|---|
| Turn the top layer to the left / to the right | U / U' |
| Turn the right side up / down | R / R' |
| Turn the left side up / down | L' / L |
| Turn the bottom layer to the left / to the right | D' / D |
| Turn the front clockwise / against the clock | F / F' |
| Turn the back clockwise / against the clock, as seen from the front | B' / B |
| Turn the top layer two times (and the same for every other side) | U2 |

"The way a clock goes" is said instead of "clockwise", which a young child may
not know.

### The six patterns

| name | what you do, said one turn at a time | the memory trick | notation | lesson |
|---|---|---|---|---|
| **The Lift** | right side up, top layer left, right side down, top layer right | "Up, left, down, right." | R U R' U' | 3 |
| **The Slide to the right** | top layer left, right side up, top layer right, right side down, top layer right, front against the clock, top layer left, front the way a clock goes | "First turn the top layer away from the space for the piece." | U R U' R' U' F' U F | 4 |
| **The Slide to the left** | top layer right, left side up, top layer left, left side down, top layer left, front the way a clock goes, top layer right, front against the clock | "Do the Slide to the right, but in the opposite direction." | U' L' U L U F U' F' | 4 |
| **The Door** | front the way a clock goes, **do the Lift**, front against the clock | "Open the door, do the Lift, close the door." | F R U R' U' F' | 5 |
| **The Fish** | right side up, top layer left, right side down, top layer left, right side up, top layer two times, right side down, top layer left | "The right side goes up and down. The top layer goes only to the left." | R U R' U R U2 R' U | 6 |
| **The Chase** | top layer left, right side up, top layer right, left side up, top layer left, right side down, top layer right, left side down | "The top layer goes left, right, left, right. Use one hand, then the other." | U R U' L' U R' U' L | 7 |
| **The Twist** | right side down, bottom layer left, right side up, bottom layer right | "Down, left, up, right." | R' D' R D | 8 |

The table is shortened to fit. On screen each turn is the whole sentence
("Turn the right side up"), in a numbered list.

A pattern's card also says what it is for (`learn.pattern.*.use`), since the names
are ours and mean nothing to someone who has not met them. All of them can be
looked up from any lesson ([Cube words](../screens/lesson.md#cube-words)).

The Slide counts as one pattern with a mirror image, which is why the table has
seven rows.

## The 3x3 course

A lesson says which cube to use, what you will make (with a picture), why, what
to do, and has three hints that are given one at a time.

### 0. Look at your cube

*On the cube on the screen.*

**First, the pieces.** "Your cube has three types of piece." Each with a drawing
of one lifted out:

| piece | words |
|---|---|
| **Centre** | One colour. It is in the middle of a side, and it does not move. It shows you the colour of that side. |
| **Edge piece** | Two colours. It is between two corners. |
| **Corner** | Three colours. It is on a point of the cube. |

**Then, turning**, one turn at a time, with an arrow on the cube:

1. Turn the top layer to the left.
2. Turn the right side up.

The side asked for, turned the other way: "That is the incorrect direction." Another side:
"That is the wrong side. You turned the *left side*." Then "Press Undo to put it back." Nothing
counts until it is back.

**Done when** both turns have been made.

### 1. Make a daisy

*On your own cube.*

**You will make:** "Put four white edge pieces round the yellow centre, like a
daisy." Each white edge piece on top is called a **petal**.

**Why:** it gets the white edge pieces together, ready for the white cross.

1. Hold your cube with yellow on top.
2. Find a white edge piece that is not on top.
3. Turn the full cube until its white is at the front or on the bottom. Keep yellow on top.
4. Find your picture below. Do its instruction.

**Where is the white?** Before each turn, look at the top, just above the side
you will turn. Is a petal there? Turn the top layer until it moves away.

| picture: the white... | do this | checked as |
|---|---|---|
| faces you, on the right | Turn the right side up. That is a petal! | R |
| faces you, on the left | Turn the left side up. That is a petal! | L' |
| faces you, at the top | Turn the front clockwise. Then the white is on the right. Turn the right side up. | F R |
| faces you, at the bottom | Turn the front clockwise. Then the white is on the left. Turn the left side up. | F L' |
| is underneath | Turn the front two times. That is a petal! | F2 |

Those five are every place the white of an edge piece can be, short of being a
petal already. With any number of petals already made, in any places, making room
first and then these turns makes one more and loses none.

Do it again with the next white edge piece, until you have four petals.

| hint | words |
|---|---|
| Which piece | This edge piece has white on it. It isn't a petal yet. |
| The idea | Turn its side until the white comes to the top. If there is a petal in that position, turn the top layer first. |
| Show me | The correct turns, one at a time. |

**Be careful:** a white *corner* is not a petal. A petal is an edge piece: it has
two colours, not three.

### 2. White cross

*On your own cube.*

**You will make:** "Make a white cross on the bottom. The side colours must match
too."

Pictures, first thing: **Now: petals on top** and **Goal: cross on the bottom, side colours that agree**, side by side. "Yellow stays on top. The white pieces move
down to the bottom." Then one crossed out: "Not this one. The cross is there, but the side colours do not agree."

**Why:** the cross is the floor of your cube. Everything else is built on it.

1. Hold your cube with yellow on top.
2. Select a petal. Look at the colour on its side.
3. Turn the top layer until that colour is right above the centre of the same
   colour. *(Drawn.)*
4. Turn that side two times. The petal goes to the bottom. *(Drawn.)*
5. Do the same with the other three petals.
6. Look at the bottom of your cube. Do you see a white cross? Do the side colours agree with the centres?

| hint | words |
|---|---|
| Which piece | This is a petal. Look at its other colour, the one that isn't white. |
| The idea | Turn the top layer until that colour is above the same colour. Then turn that side two times. |
| Show me | The correct turns, one at a time. |

**Be careful:** turned it before the colours matched? Turn that side two times
again. The petal comes back up.

### 3. White corners

*On your own cube.*

**You will make:** "Put in the four white corners, until all of the bottom is white."

**Why:** this finishes the bottom of your cube.

**The move:** the Lift. "Up, left, down, right."

1. Hold your cube with yellow on top and your white cross on the bottom.
2. Look at the top. Find a corner with white on it.
3. Look at its other two colours. It goes between the centres of those colours.
4. Turn the top layer until the corner is directly above its space.
5. Turn the full cube until that corner is at the front, on the right.
6. Do the Lift until the corner goes into its space, white side down. Do it one, three or five times.
7. Do the same for all four corners.

**Is a white corner in an incorrect position at the bottom?** Is it in the incorrect space, or twisted? Hold it at the front, on the right. Do the Lift one time. It comes up to the top.

| hint | words |
|---|---|
| Which piece | Do this corner next. It goes between these two colours. |
| The idea | Turn the top layer until the corner is above its space. Then do the Lift until it goes in. |
| Show me | The correct turns, one at a time. |

### 4. The middle layer

*On your own cube.*

**You will make:** "Put in the four edge pieces of the middle layer."

**Why:** after this, only the top is left!

**The move:** the Slide, to the right or to the left.

1. Hold your cube with yellow on top.
2. Look at the top. Find an edge piece with no yellow on it.
3. Turn the top layer until its front colour is above the same colour. You see
   an upside-down T.
4. Look at the colour on top of that piece. Is its centre on your right, or your
   left?
5. Do the Slide to that side.
6. Do the same for all four edge pieces.

**Is a piece in the middle layer, but in an incorrect position?** Hold it at the front, on your right.
Do the Slide to the right once. It comes out on top.

| hint | words |
|---|---|
| Which piece | This edge piece has no yellow. Thus it goes in the middle layer. |
| The idea | Turn the top layer until its front colour is above the same colour. Then do the Slide in the direction of its other colour. |
| Show me | The correct turns, one at a time. |

### 5. Yellow cross

*On your own cube.*

**You will make:** "Make a yellow cross on top. Do not look at the corners at this time."

**Why:** it's the first thing to do on top.

**The move:** the Door. "Open the door, do the Lift, close the door."

Look down at the top. Look only at the yellow edge pieces. Which shape do you
see?

| you see | do this |
|---|---|
| A dot: only the centre | Do the Door. |
| A line with a bend, the shape of the letter L | Turn the top layer until the L points to the back and to the left. Then do the Door. |
| A straight line | Turn the top layer until the line goes from left to right. Then do the Door. |
| A cross | This lesson is done! |

Look again after each Door. It is not necessary to do it more than three times.

| hint | words |
|---|---|
| Which piece | Look at the yellow on top. It makes this shape. |
| The idea | Turn the top layer until your shape agrees with the picture. Then do the Door. |
| Show me | The correct turns, one at a time. |

### 6. Match the edges

*On your own cube.*

**You will make:** "Put each yellow edge piece above the centre of the same colour."

**Why:** it puts the top edge pieces where they go.

**The move:** the Fish.

1. Look at the sides of the top layer. Turn it until two pieces, or more, match
   the centre below.
2. Are all four above the same colour? Then this lesson is done!
3. Are two adjacent pieces correct? Hold one at the back and one on the right. Do the Fish.
4. Are two opposite pieces correct? Do the Fish one time. Then start again at step 1.

| hint | words |
|---|---|
| Which piece | These two edge pieces are above the same colours. |
| The idea | Hold them at the back and on the right. Then do the Fish. |
| Show me | The correct turns, one at a time. |

### 7. Corners in their places

*On your own cube.*

**You will make:** "Move each top corner to its correct position. It can be twisted. That is permitted at this time."

**Why:** after this, every piece is in the right place. Only twisting is left.

**The move:** the Chase.

1. Find a top corner in its correct position. It has the colours of the three centres around it. The colours can be on different sides.
2. Hold your cube with that corner at the front, on the right.
3. Do the Chase.
4. Are all four corners in their correct positions? If not, do the Chase again.

**Is no corner in its correct position?** Do the Chase one time. Then look again.

| hint | words |
|---|---|
| Which piece | This corner is in its correct position. Keep it at the front, on the right. |
| The idea | Do the Chase. This corner stays in its position and the other three move. |
| Show me | The correct turns, one at a time. |

### 8. Twist the corners

*On your own cube.*

**You will make:** "Twist the corners until yellow is on top. Then your cube is solved!"

**The move:** the Twist. "Down, left, up, right."

> Halfway through, your cube will look broken. It isn't! Keep going and it all
> comes back.

1. Hold your cube with yellow on top.
2. Find a top corner where yellow is not on top. Hold it at the front, on your
   right.
3. Do the Twist until yellow is on top of that corner. Do it two or four times.
4. Turn only the top layer, to bring the next twisted corner to the front, on
   your right.
5. Do the Twist again. Continue until each corner has yellow on top.
6. Turn the top layer until each side is one colour. You solved it!

| hint | words |
|---|---|
| Which piece | This corner is twisted. Keep it at the front, on the right. |
| The idea | Do the Twist until yellow is on top. Then turn only the top layer to get the next one. |
| Show me | The correct turns, one at a time. |

**Be careful:** don't turn the whole cube to reach the next corner. Turn only the
top layer. The app spots this and shows how to put it right.

## The 2x2 course

A 2x2 has only corners, so it uses three patterns a 3x3 learner already knows:
the Lift, the Chase and the Twist. It is also a good place to start.

### 0. Meet your 2x2

A drawing of a corner: "Corner. Three colours. It is on a point of the cube."

1. Your 2x2 has only corners.
2. Each corner has three colours.
3. There are no centres. So the first corner you put down decides where every
   colour goes.

### 1. The white side

**You will make:** "Make one side all white. The adjacent colours around it must be the same."

1. Select a corner with white on it. Hold it with its white down. That is your first corner!
2. Look at the top. Find one more corner with white on it.
3. It goes adjacent to a corner on the bottom with the same colour. Find that space.
4. Turn the top layer until your corner is directly above that space.
5. Turn the full cube until the space is at the front, on the right. Keep white on the bottom.
6. Do the Lift until the corner goes into its space, white side down.
7. Do the same until all of the bottom is white.

| hint | words |
|---|---|
| Which piece | This corner goes next. Its colours agree with the pieces at the bottom. |
| The idea | Turn the top layer until the corner is above its space. Then do the Lift until it goes in. |
| Show me | The correct turns, one at a time. |

### 2. Corners in their places

**You will make:** "Move each top corner to its correct position. It can be twisted. That is permitted at this time."

1. A top corner is in the right place when it has the same colours as the two
   sides under it.
2. Turn the top layer. Are all four in their correct positions? Then this lesson is done!
3. If not, turn the top layer until only one is. Hold it at the front, on the right.
4. Do the Chase until all four are in their correct positions.

**Is it not possible to get only one?** Do the Chase one time. Then try again.

| hint | words |
|---|---|
| Which piece | Only this corner is in its correct position. Keep it at the front, on the right. |
| The idea | Do the Chase. This corner stays in its position and the other three move. |
| Show me | The correct turns, one at a time. |

### 3. Twist the corners

The same as lesson 8 of the 3x3 course, hints and all.

## What the app says when it checks

A heading, then what it found and what to do. The words are the `learn.check.*`
strings; these are examples ([Cube check](../screens/check.md) has the rest).

| result | heading | example |
|---|---|---|
| Done | You did it! | "You made the white cross. Good work!" |
| Nearly | Almost done! | "One more white corner is necessary." |
| A piece in the wrong place | Almost done! | "One corner is in an incorrect position. Move it out. Then put it in again." |
| The whole cube was turned | Almost done! | "You turned your full cube. Turn only the top layer. This is not a problem. Do you want to see how to correct it?" |
| Something earlier broke | A part came apart | "One white corner came out. This is not a problem. Do you want to see how to correct it?" |
| Not far enough along | Do a different step first | "Some other steps are necessary first. This is not a problem." |
| Could not see | The camera did not see your cube | "The camera did not see all six sides. Go to a bright area. Then try again." |

## Still to be decided

- The pattern names. They were chosen to be easy to say and to translate;
  translators may need a local equivalent.
- Whether "Look at your cube" is skippable for someone who has done it on another
  device. The proposal is yes: no lesson is locked.
