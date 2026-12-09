# How it works

This page is a short account of what Cubeulator does between your camera and the 3D cube. It is for anyone who wants to
know. The code is open. The [developer documentation](https://github.com/iainchesworthlabs/cubeulator/tree/develop/docs)
on GitHub has the detail.

## Reading the cube

Cubeulator reads one side at a time, the side that you hold square to the camera. It finds the 9 stickers by the dark
plastic around them, measures the colour of each sticker and groups the reads into sides.

Cubeulator does not need the position of a side to name the side. The centre sticker of a side never moves on a real cube.
So 6 different centres name 6 different sides. The colours around each centre show how the sides fit together.

When it has 6 sides, Cubeulator tries each side in every way up. There are 4 to the power of 6 ways. It keeps only the
arrangements that make a cube that can exist. Usually only 1 arrangement remains.

That check also tells red from orange. Under a warm bulb the hue of red and the hue of orange are only a few degrees apart.
A name that comes from the colour alone is then a guess. The cube decides the names, because only 1 way to name them makes
a cube that can exist.

About 1 scrambled cube in 80 looks the same from its 6 flat sides in 2 different ways. For these cubes, Cubeulator asks you
to turn the cube. Then the camera sees 2 or 3 sides at once, as when you hold the cube on a corner. A view of a corner shows
which cube you have. See [Scanning a cube](scan.md).

Cubeulator shrinks the camera picture to 640 pixels across, reads it in memory and discards it. Cubeulator saves nothing and
sends nothing. See [Privacy](../privacy.md).

## Three methods

Cubeulator has 3 methods to solve the same cube. Each method is a separate engine. It is not one engine with a setting.

| Method | What it is | Turns, on average |
| --- | --- | --- |
| **Beginner** | Layer by layer: the cross, the corners of the first layer, the middle edges, then the last layer in 2 looks | about 100 |
| **Intermediate** | CFOP, the method that fast solvers use. The cross, then the first 2 layers in pairs. Then the last layer, with 1 look for orientation and 1 look for permutation | about 50 |
| **Advanced** | Kociemba's two-phase search. It looks for the fewest turns | about 20 |

The figures are averages over many random scrambles on a desktop. Cubeulator finds a solution in about 1 second or less.
Beginner is the default. You can change the method at any time. Cubeulator then solves the cube from the position it has
now.

## Following your turns

On the solve screen the camera stays on. If the side that the camera sees matches the cube *after* the turn that the
solution shows, the solution goes to the next turn. It does not go to the next turn if the cube that the camera sees and the
solution do not agree.

The camera cannot see some turns. One example is a layer behind the front layer. Another is a turn that
changes almost nothing on the visible side. For these turns, press **Next turn**.
See [Following the solution](solve.md#the-camera-follows-you).

## Bigger cubes

Cubeulator first changes a cube from 2×2 to 5×5 to look like a 3×3. It gathers the centres into blocks and then pairs the
edges. Then it solves the cube that remains as a 3×3 with the method you chose. See [Another size of cube](other-sizes.md).

## Where to read more

These pages on GitHub have more detail:

- the [vision pipeline](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/vision-pipeline.md)
- the [solve methods](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/solver-methods.md)
- the [solver for bigger cubes](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/nxn-solver.md)
- the [architecture](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/architecture.md)
