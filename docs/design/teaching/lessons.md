# Teaching mode: the method and the lesson words

> [!NOTE]
> **First draft, 2026-12-10, for the maintainer to read.** The words are now in
> `../strings.json` (the `learn.*` keys), which is the source: change them there.
> Every move pattern and every "how to hold it" rule here was checked on a
> sticker-level model of the cube, on every case it can meet.

The design is in [README.md](README.md). The build plan is in [plan.md](plan.md).

## The method

Layer by layer, from the bottom up, with **six move patterns** to remember. It is
not the shortest way to solve a cube. It is a short list of things a person of
eight can keep in their head.

Yellow stays on top and white underneath for the whole course.

### How we say a turn

The same words the solve screen uses. Notation is shown only to people who switch
it on.

| we say | means | notation |
|---|---|---|
| top left / top right | the top layer, the way its front edge moves | U / U' |
| right up / right down | the right side, the way its front edge moves | R / R' |
| left up / left down | the left side, the way its front edge moves | L' / L |
| bottom left / bottom right | the bottom layer, the way its front edge moves | D' / D |
| front clockwise / front anticlockwise | the front side, as you look at it | F / F' |

### The six patterns

| name | what you do | the memory trick | notation | lesson |
|---|---|---|---|---|
| **The Lift** | right up, top left, right down, top right | "Up, left, down, right." | R U R' U' | 3 |
| **The Slide** (to the right) | top left, right up, top right, right down, top right, front anticlockwise, top left, front clockwise | "First push it away from where it wants to go." | U R U' R' U' F' U F | 4 |
| **The Slide** (to the left) | top right, left up, top left, left down, top left, front clockwise, top right, front anticlockwise | The same, in a mirror. | U' L' U L U F U' F' | 4 |
| **The Door** | front clockwise, the Lift, front anticlockwise | "Open the door, do the Lift, shut the door." | F R U R' U' F' | 5 |
| **The Fish** | right up, top left, right down, top left, right up, top left twice, right down, top left | "The right side bobs up and down. The top only ever goes left." | R U R' U R U2 R' U | 6 |
| **The Chase** | top left, right up, top right, left up, top left, right down, top right, left down | "The top goes left, right, left, right. Your hands take turns." | U R U' L' U R' U' L | 7 |
| **The Twist** | right down, bottom left, right up, bottom right | "Down, left, up, right." | R' D' R D | 8 |

The Slide counts as one pattern with a mirror image, which is why the table has
seven rows.

## The 3x3 course

Each lesson has the same parts: what you will make, why, what to do, and three
hints that are given one at a time.

### 0. Meet your cube

**You will learn** the three kinds of piece, and the words for a turn.

1. Your cube has three kinds of piece.
2. A **centre** has one colour. Centres never move, so each one tells you what
   colour its side is going to be.
3. An **edge** has two colours.
4. A **corner** has three colours.
5. Now try. On the cube on screen, turn the top left. Turn the right side up.

**Done when** the two turns have been made.

### 1. Make a daisy

**You will make** a yellow centre with four white petals round it.

**Why:** it gets all four white edges together, where you can see them.

1. Hold your cube with yellow on top.
2. Find an edge with white on it.
3. Turn the side it is on until the white sticker comes up to the top.
4. If a turn would knock off a petal you already have, spin the top first to
   move that petal out of the way.
5. Do this until you have four petals.

| hint | words |
|---|---|
| Which piece | Look at this edge. It has white on it and it isn't a petal yet. |
| The idea | Bring it up to the top. Move any petal that is in the way first. |
| Show me | The exact turns, one at a time. |

**Common slip:** a white *corner* is not a petal. Petals are edges: two colours,
not three.

### 2. White cross

**You will make** a white cross underneath, with every side colour matching its
centre.

**Why:** the cross is the floor of your cube. If the side colours don't match,
nothing else will fit on it.

1. Pick a petal. Look at its **other** colour.
2. Spin the top until that colour sits above the centre of the same colour.
3. Turn that side twice. The petal drops to the bottom.
4. Do all four petals.

| hint | words |
|---|---|
| Which piece | Start with this petal. Its other colour is the one to match. |
| The idea | Line the colour up with its centre, then turn that side twice. |
| Show me | The exact turns, one at a time. |

**Common slip:** dropping a petal before its colour is lined up. Turn that side
twice again to bring it back.

### 3. White corners

**You will make** a whole white side, with a band of matching colours round the
bottom.

**Why:** the corners fill the gaps in your cross and finish the first layer.

**The move:** the Lift. "Up, left, down, right."

1. Find a corner in the top layer with white on it.
2. Look at its other two colours. It belongs between those two centres.
3. Spin the top until the corner is right above that space.
4. Hold your cube so the space is at the front, on the right.
5. Do the Lift again and again until the corner drops in with white underneath.
   It takes one, three or five goes.

**Stuck at the bottom?** If a white corner is down there in the wrong place, or
twisted, hold it at the front right and do the Lift once. It pops up to the top.

| hint | words |
|---|---|
| Which piece | This corner is ready to go in. It belongs between these two centres. |
| The idea | Put it above its space, then do the Lift until it drops in. |
| Show me | The exact turns, one at a time. |

### 4. The middle layer

**You will make** two whole layers.

**Why:** with two layers done, only the top is left.

**The move:** the Slide, to the right or to the left.

1. Find an edge on top with **no yellow** on it.
2. Spin the top until its front colour matches the centre below. It makes an
   upside-down T.
3. Look at the colour on top of that edge. Is that centre on your right, or on
   your left?
4. Do the Slide to that side.
5. Do all four edges.

**Stuck in the middle?** If an edge is in the middle layer but wrong, hold it at
the front right and do the Slide to the right once. It comes out on top.

| hint | words |
|---|---|
| Which piece | This edge has no yellow, so it belongs in the middle. |
| The idea | Make the upside-down T, then slide it towards its other colour. |
| Show me | The exact turns, one at a time. |

### 5. Yellow cross

**You will make** a yellow plus sign on top. The corners don't matter yet.

**Why:** it is the first step of the last layer.

**The move:** the Door. "Open the door, do the Lift, shut the door."

Look only at the yellow edges on top. You will see one of these:

| you see | do this |
|---|---|
| A dot: just the centre | Do the Door. |
| A bent line, like an L | Spin the top until the L points to the back and to the left. Do the Door. |
| A straight line | Spin the top until the line goes from left to right. Do the Door. |
| A plus sign | You're done. |

You will never need the Door more than three times.

| hint | words |
|---|---|
| Which piece | Look at the yellow edges on top. This is the shape you have. |
| The idea | Hold the shape the right way round, then do the Door. |
| Show me | The exact turns, one at a time. |

### 6. Match the edges

**You will make** a yellow cross where every arm matches the centre under it.

**Why:** it puts the last four edges where they belong.

**The move:** the Fish.

1. Spin the top until at least two edges match their centres.
2. All four match? You're done.
3. Two next to each other match? Hold them at the **back** and on the **right**.
   Do the Fish.
4. Two opposite each other match? Do the Fish from any side, then go back to
   step 1.

| hint | words |
|---|---|
| Which piece | These two already match. |
| The idea | Hold the matching pair at the back and right, then do the Fish. |
| Show me | The exact turns, one at a time. |

### 7. Corners in their places

**You will make** every top corner sit between its own three colours. Some may
still be twisted. That's fine.

**Why:** after this, every piece is home. Only the twisting is left.

**The move:** the Chase.

1. Look for a corner that is in the right place: its three colours are the same
   as the three centres around it, even if they face the wrong way.
2. Hold it at the front, on the right.
3. Do the Chase.
4. Not all in place yet? Do the Chase again.

**No corner in the right place?** Do the Chase once from any side, then look
again.

| hint | words |
|---|---|
| Which piece | This corner is already home. Keep it at the front right. |
| The idea | The Chase leaves that corner alone and moves the other three. |
| Show me | The exact turns, one at a time. |

### 8. Twist the corners

**You will make** a solved cube.

**The move:** the Twist. "Down, left, up, right."

> Halfway through, your cube will look broken. It isn't. Keep going and it all
> comes back.

1. Keep yellow on top. Hold a twisted corner at the front, on the right.
2. Do the Twist until that corner has yellow on top. It takes two or four goes.
3. Spin **only the top** to bring the next twisted corner to the front right.
   Do not turn the whole cube round.
4. Do the same for every twisted corner.
5. Spin the top to finish.

| hint | words |
|---|---|
| Which piece | This corner is twisted. Keep it at the front right. |
| The idea | Twist until yellow is on top, then spin only the top to fetch the next one. |
| Show me | The exact turns, one at a time. |

**Common slip:** turning the whole cube to reach the next corner. Only the top
moves. The app spots this and shows how to put it right.

## The 2x2 course

A 2x2 is a 3x3 with only the corners, so it uses three patterns a 3x3 learner
already knows: the Lift, the Chase and the Twist. It is also a good place to
start.

### 0. Meet your 2x2

Your 2x2 is all corners. There are no centres, so the first corner you place
decides where every colour goes.

### 1. The white side

**You will make** a whole white side, with matching colours round the bottom.

1. Pick any corner with white. Turn your cube so that white is underneath. That
   is your first corner, done.
2. Find a white corner that shares a colour with it.
3. Spin the top until that corner is above the space where the colours will
   match.
4. Hold the space at the front right. Do the Lift until the corner drops in.
5. Do all the corners.

| hint | words |
|---|---|
| Which piece | This corner goes next. It belongs where its colours match the corners already there. |
| The idea | Put it above its space, then do the Lift until it drops in. |
| Show me | The exact turns, one at a time. |

### 2. Corners in their places

1. A corner is in the right place when its side colours match the ones
   underneath. Spin the top. All four right? You're done.
2. If not, spin until **exactly one** is right. Hold it at the front right and
   do the Chase until the rest are home.

**Can't get exactly one?** Do the Chase once, then try again.

| hint | words |
|---|---|
| Which piece | This is the only corner in the right place. Keep it at the front right. |
| The idea | The Chase leaves that corner alone and moves the other three. |
| Show me | The exact turns, one at a time. |

### 3. Twist the corners

The same as lesson 8 of the 3x3 course, hints and all.

## What the app says when it checks

| result | example |
|---|---|
| Done | "That's your white cross. Brilliant." |
| Nearly | "Three corners are in. This one is still on top." |
| In the wrong place | "This edge is above the wrong centre. Bring it back up, line it up and drop it again." |
| Something earlier broke | "Your middle layer looks great, but one white corner came out. Shall we put it back?" |
| Could not see | "I couldn't read that side. Move into more light, or just tell me you've done it." |

## Still to be decided

- The pattern names. They were chosen to be easy to say and to translate;
  translators may need a local equivalent.
- Whether "Meet your cube" is skippable for someone who has done it on another
  device. The proposal is yes: no lesson is locked.
