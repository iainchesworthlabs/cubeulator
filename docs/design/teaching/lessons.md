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
   Check my cube: "turn" (not "spin" or "rotate"), "centre", "edge piece",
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
6. **Say how they will know it worked**: "That's a petal!", "You see an
   upside-down T."
7. **Name the three pieces once, with a picture of each** (Meet your cube):
   *centre*, *edge piece*, *corner*. Then use those three names and no others
   for them.
8. **Where there are cases, show each one**, with what to turn for it. Do not
   describe a rule and leave the reader to apply it.
9. **Put the catch first.** If the thing looks done when it isn't (the daisy
   looks like a white cross; the side colours have to match), say so at the top,
   with a picture of right and of wrong.
10. **Write for the ear as well.** No brackets, symbols, arrows or capitals for
    shouting, and every instruction that is on screen is one read aloud can say.
11. **Praise only what they can see they did.**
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
| Turn the front the way a clock goes / against the clock | F / F' |
| Turn the back the way a clock goes / against the clock, as seen from the front | B' / B |
| Turn the top layer two times (and the same for every other side) | U2 |

"The way a clock goes" is said instead of "clockwise", which a young child may
not know.

### The six patterns

| name | what you do, said one turn at a time | the memory trick | notation | lesson |
|---|---|---|---|---|
| **The Lift** | right side up, top layer left, right side down, top layer right | "Up, left, down, right." | R U R' U' | 3 |
| **The Slide to the right** | top layer left, right side up, top layer right, right side down, top layer right, front against the clock, top layer left, front the way a clock goes | "First turn the top layer away from where the piece wants to go." | U R U' R' U' F' U F | 4 |
| **The Slide to the left** | top layer right, left side up, top layer left, left side down, top layer left, front the way a clock goes, top layer right, front against the clock | "The Slide to the right, the other way round." | U' L' U L U F U' F' | 4 |
| **The Door** | front the way a clock goes, **do the Lift**, front against the clock | "Open the door, do the Lift, shut the door." | F R U R' U' F' | 5 |
| **The Fish** | right side up, top layer left, right side down, top layer left, right side up, top layer two times, right side down, top layer left | "The right side goes up and down. The top layer only ever goes left." | R U R' U R U2 R' U | 6 |
| **The Chase** | top layer left, right side up, top layer right, left side up, top layer left, right side down, top layer right, left side down | "The top layer goes left, right, left, right. Your hands take turns." | U R U' L' U R' U' L | 7 |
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

### 0. Meet your cube

*On the cube on the screen.*

**First, the pieces.** "Your cube has three kinds of piece." Each with a drawing
of one lifted out:

| piece | words |
|---|---|
| **Centre** | One colour. It's in the middle of a side, and never moves. It tells you that side's colour. |
| **Edge piece** | Two colours. It sits between two corners. |
| **Corner** | Three colours. It sits on a point of the cube. |

**Then, turning**, one turn at a time, with an arrow on the cube:

1. Turn the top layer to the left.
2. Turn the right side up.

The side asked for, turned the other way: "Oops, wrong way!" Another side:
"Oops! You turned the *left side*." Then "Press Undo to put it back." Nothing
counts until it is back.

**Done when** both turns have been made.

### 1. Make a daisy

*On your own cube.*

**You will make:** "Put four white edge pieces round the yellow centre, like a
daisy." Each white edge piece on top is called a **petal**.

**Why:** it gets the white edge pieces together, ready for the white cross.

1. Hold your cube with yellow on top.
2. Find a white edge piece that isn't on top yet.
3. Turn the whole cube until its white faces you, or is underneath. Keep yellow
   on top.
4. Find your picture below. Do what it says.

**Where is the white?** Before each turn, look at the top, just above the side
you will turn. Is a petal there? Turn the top layer until it moves away.

| picture: the white... | do this | checked as |
|---|---|---|
| faces you, on the right | Turn the right side up. That's a petal! | R |
| faces you, on the left | Turn the left side up. That's a petal! | L' |
| faces you, at the top | Turn the front the way a clock goes. Now the white is on the right. Turn the right side up. | F R |
| faces you, at the bottom | Turn the front the way a clock goes. Now the white is on the left. Turn the left side up. | F L' |
| is underneath | Turn the front two times. That's a petal! | F2 |

Those five are every place the white of an edge piece can be, short of being a
petal already. With any number of petals already made, in any places, making room
first and then these turns makes one more and loses none.

Do it again with the next white edge piece, until you have four petals.

| hint | words |
|---|---|
| Which piece | This edge piece has white on it. It isn't a petal yet. |
| The idea | Turn its side until the white comes to the top. If a petal is in the way, turn the top layer first. |
| Show me | The exact turns, one at a time. |

**Watch out:** a white *corner* is not a petal. A petal is an edge piece: it has
two colours, not three.

### 2. White cross

*On your own cube.*

**You will make:** "Make a white cross on the bottom. The side colours must match
too."

Pictures, first thing: **Now: petals on top** and **Goal: cross underneath,
colours matching**, side by side. "Yellow stays on top. The white pieces move
down to the bottom." Then one crossed out: "Not this one. The cross is there, but
the side colours don't match."

**Why:** the cross is the floor of your cube. Everything else is built on it.

1. Hold your cube with yellow on top.
2. Pick a petal. Look at the colour on its side.
3. Turn the top layer until that colour is right above the centre of the same
   colour. *(Drawn.)*
4. Turn that side two times. The petal goes to the bottom. *(Drawn.)*
5. Do the same with the other three petals.
6. Turn your cube over to check. Do you see a white cross, with matching sides?

| hint | words |
|---|---|
| Which piece | This is a petal. Look at its other colour, the one that isn't white. |
| The idea | Turn the top layer until that colour is above the same colour. Then turn that side two times. |
| Show me | The exact turns, one at a time. |

**Watch out:** turned it before the colours matched? Turn that side two times
again. The petal comes back up.

### 3. White corners

*On your own cube.*

**You will make:** "Fill in the four white corners, so the whole bottom is white."

**Why:** this finishes the bottom of your cube.

**The move:** the Lift. "Up, left, down, right."

1. Hold your cube with yellow on top and your white cross underneath.
2. Look at the top. Find a corner with white on it.
3. Look at its other two colours. It goes between the centres of those colours.
4. Turn the top layer until the corner is right above where it goes.
5. Turn the whole cube until that corner is at the front, on your right.
6. Do the Lift until the corner drops in, white side down. It takes one, three or
   five goes.
7. Do the same for all four corners.

**A white corner stuck at the bottom?** Is it in the wrong place, or twisted?
Hold it at the front, on your right. Do the Lift once. It pops up to the top.

| hint | words |
|---|---|
| Which piece | Do this corner next. It goes between these two colours. |
| The idea | Turn the top layer until the corner is above its space. Then do the Lift until it drops in. |
| Show me | The exact turns, one at a time. |

### 4. The middle layer

*On your own cube.*

**You will make:** "Fill in the middle layer, all the way round."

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

**A piece in the middle layer, but wrong?** Hold it at the front, on your right.
Do the Slide to the right once. It comes out on top.

| hint | words |
|---|---|
| Which piece | This edge piece has no yellow. So it goes in the middle layer. |
| The idea | Turn the top layer until its front colour matches below. Then do the Slide towards its other colour. |
| Show me | The exact turns, one at a time. |

### 5. Yellow cross

*On your own cube.*

**You will make:** "Make a yellow cross on top. Don't worry about the corners
yet."

**Why:** it's the first thing to do on top.

**The move:** the Door. "Open the door, do the Lift, shut the door."

Look down at the top. Look only at the yellow edge pieces. Which shape do you
see?

| you see | do this |
|---|---|
| A dot: only the centre | Do the Door. |
| A bent line, like the letter L | Turn the top layer until the L points to the back and to the left. Then do the Door. |
| A straight line | Turn the top layer until the line goes from left to right. Then do the Door. |
| A cross | You're done! |

Look again after each Door. You never need it more than three times.

| hint | words |
|---|---|
| Which piece | Look at the yellow on top. It makes this shape. |
| The idea | Turn the top layer until your shape looks like the picture. Then do the Door. |
| Show me | The exact turns, one at a time. |

### 6. Match the edges

*On your own cube.*

**You will make:** "Make every yellow edge piece match the centre on its side."

**Why:** it puts the top edge pieces where they go.

**The move:** the Fish.

1. Look at the sides of the top layer. Turn it until two pieces, or more, match
   the centre below.
2. Do all four match? You're done!
3. Do two next to each other match? Hold one at the back and one on your right.
   Do the Fish.
4. Do two across from each other match? Do the Fish once. Then start again at
   step 1.

| hint | words |
|---|---|
| Which piece | These two edge pieces already match the colours below them. |
| The idea | Hold them at the back and on your right. Then do the Fish. |
| Show me | The exact turns, one at a time. |

### 7. Corners in their places

*On your own cube.*

**You will make:** "Move each top corner to the right place. It may be twisted.
That's fine."

**Why:** after this, every piece is in the right place. Only twisting is left.

**The move:** the Chase.

1. Find a top corner in the right place. It has the colours of the three centres
   round it, on any side.
2. Hold your cube so that corner is at the front, on your right.
3. Do the Chase.
4. Are all four corners in the right places now? If not, do the Chase again.

**No corner in the right place?** Do the Chase once. Then look again.

| hint | words |
|---|---|
| Which piece | This corner is already in the right place. Keep it at the front, on your right. |
| The idea | Do the Chase. This corner stays put and the other three move. |
| Show me | The exact turns, one at a time. |

### 8. Twist the corners

*On your own cube.*

**You will make:** "Twist the corners the right way up. Then your cube is solved!"

**The move:** the Twist. "Down, left, up, right."

> Halfway through, your cube will look broken. It isn't! Keep going and it all
> comes back.

1. Hold your cube with yellow on top.
2. Find a top corner where yellow is not on top. Hold it at the front, on your
   right.
3. Do the Twist until yellow is on top of that corner. It takes two or four goes.
4. Turn only the top layer, to bring the next twisted corner to the front, on
   your right.
5. Do the Twist again. Carry on until every corner has yellow on top.
6. Turn the top layer until the colours match. You solved it!

| hint | words |
|---|---|
| Which piece | This corner is turned the wrong way. Keep it at the front, on your right. |
| The idea | Do the Twist until yellow is on top. Then turn only the top layer to bring the next one. |
| Show me | The exact turns, one at a time. |

**Watch out:** don't turn the whole cube to reach the next corner. Turn only the
top layer. The app spots this and shows how to put it right.

## The 2x2 course

A 2x2 has only corners, so it uses three patterns a 3x3 learner already knows:
the Lift, the Chase and the Twist. It is also a good place to start.

### 0. Meet your 2x2

A drawing of a corner: "Corner. Three colours. It sits on a point of the cube."

1. Your 2x2 is made of corners, and nothing else.
2. Every corner has three colours.
3. There are no centres. So the first corner you put down decides where every
   colour goes.

### 1. The white side

**You will make:** "Make one side all white, with the colours round it matching."

1. Pick a corner with white on it. Hold it so its white faces down. That's your
   first corner!
2. Look at the top. Find another corner with white on it.
3. It goes next to a corner on the bottom with the same colour. Find that spot.
4. Turn the top layer until your corner is right above that spot.
5. Turn the whole cube until the spot is at the front, on your right. Keep white
   underneath.
6. Do the Lift until the corner drops in, white side down.
7. Do the same until the whole bottom is white.

| hint | words |
|---|---|
| Which piece | This corner goes next. Its colours match the pieces already at the bottom. |
| The idea | Turn the top layer until the corner is above its space. Then do the Lift until it drops in. |
| Show me | The exact turns, one at a time. |

### 2. Corners in their places

**You will make:** "Move each top corner to the right place. It may be twisted.
That's fine."

1. A top corner is in the right place when it has the same colours as the two
   sides under it.
2. Turn the top layer. Are all four in the right places? Then you're done!
3. If not, turn the top layer until just one is. Hold it at the front, on your
   right.
4. Do the Chase until all four are in the right places.

**Can't get just one?** Do the Chase once. Then try again.

| hint | words |
|---|---|
| Which piece | Only this corner is in the right place. Keep it at the front, on your right. |
| The idea | Do the Chase. This corner stays put and the other three move. |
| Show me | The exact turns, one at a time. |

### 3. Twist the corners

The same as lesson 8 of the 3x3 course, hints and all.

## What the app says when it checks

A heading, then what it found and what to do. The words are the `learn.check.*`
strings; these are examples ([Check my cube](../screens/check.md) has the rest).

| result | heading | example |
|---|---|---|
| Done | You did it! | "You made the white cross. Brilliant!" |
| Nearly | Nearly there! | "You need one more white corner." |
| A piece in the wrong place | Nearly there! | "One corner is stuck in the wrong place. Take it out. Then put it in again." |
| The whole cube was turned | Nearly there! | "You turned your whole cube round. Only the top layer should turn. That's OK! Nothing is lost. Do you want help to fix it?" |
| Something earlier broke | A bit came undone | "One white corner came out. That's OK! It happens to everyone. Do you want help to fix it?" |
| Not far enough along | Not ready yet | "Your cube needs some other steps first. That's OK!" |
| Could not see | I couldn't see your cube | "I didn't see all six sides. Go somewhere bright. Then try again." |

## Still to be decided

- The pattern names. They were chosen to be easy to say and to translate;
  translators may need a local equivalent.
- Whether "Meet your cube" is skippable for someone who has done it on another
  device. The proposal is yes: no lesson is locked.
