# How the app operates

This page tells you how Cubeulator gets from the camera picture to the 3D cube. The source code is public. The
[developer documentation](https://github.com/iainchesworthlabs/cubeulator/tree/develop/docs)
on GitHub has all the details.

## The scan { #reading-the-cube }

Cubeulator reads one side at a time, the side that you hold square to the camera. It finds the 9 stickers by the dark
plastic around them, measures the colour of each sticker and puts the results in groups. Each group is one side.

The position of a side is not necessary to name it. The centre sticker of a side does not move on a cube.
Thus, 6 different centres name 6 different sides. The colours around each centre show how the sides go together.

When it has 6 sides, Cubeulator tries each side in all directions. There are 4 to the power of 6 arrangements. It keeps
only the arrangements that make a correct cube. Usually there is only 1.

This step also identifies red and orange. In warm light, the hue of red and the hue of orange are almost the same.
The colour of one sticker is then not sufficient to give it a name. Cubeulator uses the full cube to name the colours,
because only 1 set of names makes a correct cube.

For approximately 1 scrambled cube in 80, the 6 flat sides agree with 2 different cubes. For these cubes, Cubeulator tells
you to turn the cube. Then the camera sees 2 or 3 sides at the same time, as when you hold the cube on a corner. A view of
a corner identifies your cube. See [Scan a cube](scan.md).

Cubeulator makes the camera picture smaller, to a width of 640 pixels. It reads the picture in memory and discards it.
Cubeulator does not save or send the picture. See [Privacy](../privacy.md).

## Three methods

Cubeulator has 3 methods to solve the same cube. Each method has its engine. They are not settings of one engine.

| Method | Description | Turns, on average |
| --- | --- | --- |
| **Beginner** | One layer after the other: the cross, the corners of the first layer, the middle edges, then the last layer in 2 looks | approximately 100 |
| **Intermediate** | CFOP, the method of fast solvers. The cross, then the first 2 layers in pairs. Then the last layer, with 1 look for orientation and 1 look for permutation | approximately 50 |
| **Advanced** | Kociemba's two-phase search. It tries to find the smallest number of turns | approximately 20 |

The figures are averages of many random scrambles on a desktop. Cubeulator finds a solution in approximately 1 second or
less. Beginner is the default. You can change the method at all times. Cubeulator then solves the cube from its position
at that time.

## How the camera sees your turns { #following-your-turns }

On the solve screen the camera stays on. It compares the side in view with the cube *after* the turn on the screen. If they
agree, the solution goes to the next turn. If they do not agree, the solution stays at the same turn.

The camera cannot see some turns. One example is a layer behind the front layer. A different example is a turn that
makes almost no change on the side in view. For these turns, press **Next turn**.
See [The solve screen](solve.md#the-camera-follows-you).

## Larger cubes { #bigger-cubes }

Cubeulator first changes a 4×4 or 5×5 cube until you can solve it as a 3×3. It moves the centres into groups and then puts
the edges together in pairs. Then it solves the cube as a 3×3 with the method that you selected. See
[Different size of cube](other-sizes.md).

## More data { #where-to-read-more }

These pages on GitHub have more details:

- the [vision pipeline](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/vision-pipeline.md)
- the [solve methods](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/solver-methods.md)
- the [solver for larger cubes](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/nxn-solver.md)
- the [architecture](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/architecture.md)
