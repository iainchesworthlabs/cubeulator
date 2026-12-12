// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The twelve animals a learner's card can carry, in the order plan.md numbers
// them. Each is drawn in a square 100 across: flat colours, one weight of
// outline, and a shape of its own, so that a child can pick theirs out by shape
// alone. The colours are the cube's and their shades; the outline is the
// theme's ink, so each reads on a light page and on a dark one.
.pragma library

var NAMES = ["fox", "frog", "owl", "cat", "dog", "rabbit", "lion", "penguin", "turtle", "whale", "bee", "octopus"];

var C = {
    orange: "#E8822C", rust: "#B25A17",
    green: "#3FA862", leaf: "#2C7F49", mint: "#A5D88F",
    blue: "#3B80C3", sky: "#B4D7F2", slate: "#3D4D63",
    yellow: "#F4C93F", red: "#DA4A3B", coral: "#F08A7D", pink: "#F5A9A0",
    white: "#FBF9F5", cream: "#F8E8C8", fur: "#E6DDD3",
    brown: "#9A6337", bark: "#6F4524", tan: "#E3AD6C",
    grey: "#8A8584",
    dark: "#252221"
};

var OUTLINE = 2.6;

// A path written as in SVG, with M, L, C, Q and Z, every number absolute.
function path(ctx, d) {
    var words = d.split(" ");
    var i = 0;
    function n() { return parseFloat(words[i++]); }
    ctx.beginPath();
    while (i < words.length) {
        var command = words[i++];
        if (command === "M") {
            ctx.moveTo(n(), n());
        } else if (command === "L") {
            ctx.lineTo(n(), n());
        } else if (command === "C") {
            var a = n(), b = n(), c = n(), d2 = n(), e = n(), f = n();
            ctx.bezierCurveTo(a, b, c, d2, e, f);
        } else if (command === "Q") {
            var p = n(), q = n(), r = n(), s = n();
            ctx.quadraticCurveTo(p, q, r, s);
        } else if (command === "Z") {
            ctx.closePath();
        }
    }
}

// The same path seen in a mirror down the middle.
function mirrored(d) {
    var words = d.split(" ");
    var isX = true;
    return words.map(function (w) {
        if (isNaN(parseFloat(w))) {
            isX = true;
            return w;
        }
        var out = isX ? String(100 - parseFloat(w)) : w;
        isX = !isX;
        return out;
    }).join(" ");
}

// A filled shape with its outline; `bare` leaves the outline off.
function shape(ctx, ink, d, fill, bare) {
    path(ctx, d);
    ctx.fillStyle = fill;
    ctx.fill();
    if (!bare) {
        ctx.strokeStyle = ink;
        ctx.lineWidth = OUTLINE;
        ctx.stroke();
    }
}

function both(ctx, ink, d, fill, bare) {
    shape(ctx, ink, d, fill, bare);
    shape(ctx, ink, mirrored(d), fill, bare);
}

// An oval, `tilt` degrees round.
function oval(ctx, ink, x, y, rx, ry, fill, bare, tilt) {
    var k = 0.5523;
    var t = (tilt || 0) * Math.PI / 180;
    var cos = Math.cos(t), sin = Math.sin(t);
    function p(u, v) { return [x + u * rx * cos - v * ry * sin, y + u * rx * sin + v * ry * cos]; }
    var quarters = [[[1, 0], [1, k], [k, 1], [0, 1]], [[0, 1], [-k, 1], [-1, k], [-1, 0]],
                    [[-1, 0], [-1, -k], [-k, -1], [0, -1]], [[0, -1], [k, -1], [1, -k], [1, 0]]];
    ctx.beginPath();
    var start = p(1, 0);
    ctx.moveTo(start[0], start[1]);
    quarters.forEach(function (q) {
        var a = p(q[1][0], q[1][1]), b = p(q[2][0], q[2][1]), c = p(q[3][0], q[3][1]);
        ctx.bezierCurveTo(a[0], a[1], b[0], b[1], c[0], c[1]);
    });
    ctx.closePath();
    ctx.fillStyle = fill;
    ctx.fill();
    if (!bare) {
        ctx.strokeStyle = ink;
        ctx.lineWidth = OUTLINE;
        ctx.stroke();
    }
}

function stroke(ctx, colour, d, width) {
    path(ctx, d);
    ctx.strokeStyle = colour;
    ctx.lineWidth = width;
    ctx.stroke();
}

// A thick curved limb or tail: the outline first, wider, and the colour inside.
function limb(ctx, ink, d, width, fill) {
    stroke(ctx, ink, d, width + 2 * OUTLINE);
    stroke(ctx, fill, d, width);
}

// The eye every one of them has: dark, with a glint.
function eye(ctx, x, y, r) {
    oval(ctx, C.dark, x, y, r, r * 1.08, C.dark, true);
    oval(ctx, C.dark, x + r * 0.32, y - r * 0.38, r * 0.34, r * 0.34, "#FFFFFF", true);
}

function fox(ctx, ink) {
    both(ctx, ink, "M 14 7 C 27 11 39 21 45 34 L 19 52 C 13 37 12 21 14 7 Z", C.orange);
    both(ctx, ink, "M 19 18 C 26 21 32 27 36 33 L 22 43 C 19 35 18 26 19 18 Z", C.dark, true);
    shape(ctx, ink, "M 50 27 C 69 27 81 37 83 51 L 97 63 L 83 67 C 76 79 63 89 50 93 C 37 89 24 79 17 67 L 3 63 L 17 51 C 19 37 31 27 50 27 Z", C.orange);
    shape(ctx, ink, "M 3 63 L 18 60 C 31 57 43 64 50 76 C 57 64 69 57 82 60 L 97 63 L 83 67 C 76 79 63 89 50 93 C 37 89 24 79 17 67 Z", C.white);
    eye(ctx, 34, 51, 4.6);
    eye(ctx, 66, 51, 4.6);
    shape(ctx, ink, "M 43 79 C 45 76 55 76 57 79 C 56 83 53 86 50 86 C 47 86 44 83 43 79 Z", C.dark, true);
}

function frog(ctx, ink) {
    both(ctx, ink, "M 24 76 C 14 78 7 85 4 93 C 9 95 12 93 14 91 C 15 95 20 96 23 93 C 25 91 27 91 29 93 C 33 95 37 92 36 88 C 34 82 30 78 24 76 Z", C.green);
    oval(ctx, ink, 28, 32, 17, 17, C.green);
    oval(ctx, ink, 72, 32, 17, 17, C.green);
    shape(ctx, ink, "M 6 61 C 6 45 22 37 50 37 C 78 37 94 45 94 61 C 94 77 76 87 50 87 C 24 87 6 77 6 61 Z", C.green);
    oval(ctx, ink, 28, 32, 15.7, 15.7, C.green, true);
    oval(ctx, ink, 72, 32, 15.7, 15.7, C.green, true);
    oval(ctx, ink, 50, 77, 23, 7.5, C.mint, true);
    oval(ctx, C.dark, 28, 31, 10.5, 10.5, C.white);
    oval(ctx, C.dark, 72, 31, 10.5, 10.5, C.white);
    eye(ctx, 29, 32, 5.6);
    eye(ctx, 71, 32, 5.6);
    stroke(ctx, C.dark, "M 25 57 Q 50 77 75 57", 3.2);
    oval(ctx, ink, 44, 50, 1.5, 1.5, C.dark, true);
    oval(ctx, ink, 56, 50, 1.5, 1.5, C.dark, true);
    oval(ctx, ink, 18, 62, 5.5, 3.6, C.coral, true);
    oval(ctx, ink, 82, 62, 5.5, 3.6, C.coral, true);
}

function owl(ctx, ink) {
    limb(ctx, ink, "M 6 89 L 94 89", 4.5, C.bark);
    shape(ctx, ink, "M 50 16 C 59 16 66 17 72 20 L 88 5 C 87 16 85 24 81 30 C 84 37 86 44 86 52 C 86 74 70 87 50 87 C 30 87 14 74 14 52 C 14 44 16 37 19 30 C 15 24 13 16 12 5 L 28 20 C 34 17 41 16 50 16 Z", C.brown);
    both(ctx, ink, "M 15 47 C 26 52 31 66 28 80 C 19 74 14 62 15 47 Z", C.bark);
    oval(ctx, ink, 50, 68, 18, 17, C.cream, true);
    stroke(ctx, C.brown, "M 40 64 L 43.5 68 L 47 64", 2.4);
    stroke(ctx, C.brown, "M 53 64 L 56.5 68 L 60 64", 2.4);
    stroke(ctx, C.brown, "M 46.5 73 L 50 77 L 53.5 73", 2.4);
    oval(ctx, C.dark, 35.5, 39, 15, 15, C.cream);
    oval(ctx, C.dark, 64.5, 39, 15, 15, C.cream);
    oval(ctx, ink, 36.5, 39, 8.6, 8.6, C.yellow, true);
    oval(ctx, ink, 63.5, 39, 8.6, 8.6, C.yellow, true);
    eye(ctx, 36.5, 39, 5.4);
    eye(ctx, 63.5, 39, 5.4);
    shape(ctx, C.dark, "M 44 49 C 47 47 53 47 56 49 L 50 61 Z", C.orange);
    [36, 43, 57, 64].forEach(function (x) {
        oval(ctx, ink, x, 87.5, 3.4, 5, C.orange);
    });
}

function cat(ctx, ink) {
    limb(ctx, ink, "M 62 86 C 82 92 94 82 93 68 C 92 58 90 52 83 51 C 78 50 76 54 78 57", 9, C.grey);
    shape(ctx, ink, "M 24 91 C 20 74 26 58 38 50 L 60 50 C 72 58 78 74 74 91 C 60 95 38 95 24 91 Z", C.grey);
    oval(ctx, ink, 49, 70, 11, 15, C.white, true);
    oval(ctx, ink, 39, 90, 8.5, 5, C.white);
    oval(ctx, ink, 59, 90, 8.5, 5, C.white);
    shape(ctx, ink, "M 19 34 L 18 4 L 37 15 C 41 13 45 12 49 12 C 53 12 57 13 61 15 L 80 4 L 79 34 C 79 49 67 59 49 59 C 31 59 19 49 19 34 Z", C.grey);
    shape(ctx, ink, "M 23 12 L 33 18 L 24 26 Z", C.pink, true);
    shape(ctx, ink, "M 75 12 L 65 18 L 74 26 Z", C.pink, true);
    oval(ctx, C.dark, 36.5, 33, 6.4, 6.8, C.yellow);
    oval(ctx, C.dark, 61.5, 33, 6.4, 6.8, C.yellow);
    oval(ctx, ink, 36.5, 33, 2.4, 5.4, C.dark, true);
    oval(ctx, ink, 61.5, 33, 2.4, 5.4, C.dark, true);
    oval(ctx, ink, 49, 47, 10, 6.5, C.white, true);
    shape(ctx, ink, "M 45 42.5 L 53 42.5 L 49 47 Z", C.coral, true);
    stroke(ctx, C.dark, "M 49 47 Q 47 52 43 50", 1.8);
    stroke(ctx, C.dark, "M 49 47 Q 51 52 55 50", 1.8);
    stroke(ctx, ink, "M 31 44 L 6 39", 1.8);
    stroke(ctx, ink, "M 31 48 L 7 51", 1.8);
    stroke(ctx, ink, "M 67 44 L 92 39", 1.8);
    stroke(ctx, ink, "M 67 48 L 91 51", 1.8);
}

function dog(ctx, ink) {
    shape(ctx, ink, "M 50 13 C 70 13 79 27 79 46 C 79 69 68 87 50 87 C 32 87 21 69 21 46 C 21 27 30 13 50 13 Z", C.tan);
    oval(ctx, ink, 63, 40, 12, 13, C.brown, true);
    both(ctx, ink, "M 34 17 C 17 12 4 28 4 49 C 4 65 11 77 20 74 C 29 71 26 55 29 43 C 31 34 36 27 42 21 C 40 19 37 18 34 17 Z", C.brown);
    shape(ctx, ink, "M 43 74 C 43 90 46 96 50 96 C 54 96 57 90 57 74 Z", C.coral);
    oval(ctx, C.dark, 50, 66, 20, 15, C.cream);
    shape(ctx, ink, "M 40.5 57 C 43 52 57 52 59.5 57 C 58 62 53 65.5 50 65.5 C 47 65.5 42 62 40.5 57 Z", C.dark, true);
    stroke(ctx, C.dark, "M 50 65 L 50 71", 2.4);
    stroke(ctx, C.dark, "M 40 70 Q 45 77 50 71 Q 55 77 60 70", 2.4);
    eye(ctx, 38, 40, 4.8);
    eye(ctx, 62, 40, 4.8);
}

function rabbit(ctx, ink) {
    shape(ctx, ink, "M 37 50 C 25 40 19 5 31 3 C 43 1 50 26 49 47 Z", C.fur);
    shape(ctx, ink, "M 37 41 C 31 32 27 12 32 10 C 37 9 43 27 43 40 Z", C.pink, true);
    shape(ctx, ink, "M 51 47 C 51 26 57 5 68 4 C 78 3 86 13 93 28 C 96 35 89 39 84 34 C 79 28 75 22 72 21 C 68 26 66 38 65 50 Z", C.fur);
    shape(ctx, ink, "M 56 40 C 57 27 61 13 67 10 C 66 17 61 28 60 40 Z", C.pink, true);
    shape(ctx, ink, "M 50 42 C 70 42 82 53 82 66 C 82 73 79 77 76 79 C 72 89 61 95 50 95 C 39 95 28 89 24 79 C 21 77 18 73 18 66 C 18 53 30 42 50 42 Z", C.fur);
    path(ctx, "M 46 78 L 54 78 L 54 85 Q 54 87 52 87 L 48 87 Q 46 87 46 85 Z");
    ctx.fillStyle = "#FFFFFF";
    ctx.fill();
    stroke(ctx, C.dark, "M 46 79 L 46 85 Q 46 87 48 87 L 52 87 Q 54 87 54 85 L 54 79", 1.6);
    stroke(ctx, C.dark, "M 50 79 L 50 86.5", 1.2);
    oval(ctx, ink, 28, 74, 6, 4, C.pink, true);
    oval(ctx, ink, 72, 74, 6, 4, C.pink, true);
    eye(ctx, 36, 63, 5);
    eye(ctx, 64, 63, 5);
    shape(ctx, ink, "M 45 71 C 47 69 53 69 55 71 L 50 76 Z", C.coral, true);
    stroke(ctx, C.dark, "M 50 76 Q 48 82 42 79", 1.9);
    stroke(ctx, C.dark, "M 50 76 Q 52 82 58 79", 1.9);
}

function lion(ctx, ink) {
    // The mane: a ring of rounded tufts.
    var tufts = 11;
    ctx.beginPath();
    for (var i = 0; i <= tufts; ++i) {
        var a = (i / tufts) * 2 * Math.PI - Math.PI / 2;
        var x = 50 + 39 * Math.cos(a), y = 51 + 39 * Math.sin(a);
        if (i === 0) {
            ctx.moveTo(x, y);
            continue;
        }
        var from = ((i - 1) / tufts) * 2 * Math.PI - Math.PI / 2;
        var spread = 0.07;
        ctx.bezierCurveTo(50 + 52 * Math.cos(from + spread), 51 + 52 * Math.sin(from + spread),
                          50 + 52 * Math.cos(a - spread), 51 + 52 * Math.sin(a - spread), x, y);
    }
    ctx.closePath();
    ctx.fillStyle = C.rust;
    ctx.fill();
    ctx.strokeStyle = ink;
    ctx.lineWidth = OUTLINE;
    ctx.stroke();

    oval(ctx, C.dark, 28, 28, 10, 10, C.yellow);
    oval(ctx, C.dark, 72, 28, 10, 10, C.yellow);
    oval(ctx, ink, 28, 28, 4.5, 4.5, C.rust, true);
    oval(ctx, ink, 72, 28, 4.5, 4.5, C.rust, true);
    shape(ctx, C.dark, "M 50 25 C 68 25 77 37 77 52 C 77 69 65 80 50 80 C 35 80 23 69 23 52 C 23 37 32 25 50 25 Z", C.yellow);
    oval(ctx, ink, 43, 65, 10, 8, C.cream, true);
    oval(ctx, ink, 57, 65, 10, 8, C.cream, true);
    shape(ctx, ink, "M 42 56 C 45 53 55 53 58 56 C 56 61 52 63 50 63 C 48 63 44 61 42 56 Z", C.bark, true);
    stroke(ctx, C.dark, "M 50 63 L 50 67", 2.2);
    stroke(ctx, C.dark, "M 42 68 Q 46 72 50 67 Q 54 72 58 68", 2.2);
    eye(ctx, 39, 46, 4.5);
    eye(ctx, 61, 46, 4.5);
}

function penguin(ctx, ink) {
    oval(ctx, ink, 36, 91, 12, 5, C.orange);
    oval(ctx, ink, 64, 91, 12, 5, C.orange);
    both(ctx, ink, "M 28 40 C 16 47 7 60 6 74 C 15 73 23 66 29 57 Z", C.slate);
    shape(ctx, ink, "M 50 4 C 68 4 76 19 76 36 C 76 43 78 48 79 54 C 82 76 70 90 50 90 C 30 90 18 76 21 54 C 22 48 24 43 24 36 C 24 19 32 4 50 4 Z", C.slate);
    shape(ctx, ink, "M 50 24 C 54 17 67 18 68 31 C 69 38 65 41 68 47 C 74 61 72 84 50 85 C 28 84 26 61 32 47 C 35 41 31 38 32 31 C 33 18 46 17 50 24 Z", C.white, true);
    eye(ctx, 41, 31, 4.2);
    eye(ctx, 59, 31, 4.2);
    shape(ctx, C.dark, "M 42 40 C 46 36 54 36 58 40 L 50 50 Z", C.orange);
    oval(ctx, ink, 35, 41, 4.4, 2.8, C.pink, true);
    oval(ctx, ink, 65, 41, 4.4, 2.8, C.pink, true);
}

function turtle(ctx, ink) {
    shape(ctx, ink, "M 14 65 L 2 74 L 17 76 Z", C.mint);
    shape(ctx, ink, "M 18 66 L 17 83 C 17 88 21 89 26 89 C 31 89 34 88 34 83 L 35 68 Z", C.mint);
    shape(ctx, ink, "M 52 68 L 53 83 C 53 88 57 89 62 89 C 67 89 70 88 70 83 L 69 66 Z", C.mint);
    shape(ctx, ink, "M 65 60 C 70 56 71 49 73 43 C 76 33 89 30 95 38 C 100 47 96 58 85 59 C 82 66 76 71 68 72 Z", C.mint);
    shape(ctx, ink, "M 7 66 C 7 41 22 23 41 23 C 60 23 74 41 74 66 Z", C.leaf);
    stroke(ctx, C.dark, "M 31 37 L 25 29", OUTLINE * 0.8);
    stroke(ctx, C.dark, "M 50 37 L 56 29", OUTLINE * 0.8);
    stroke(ctx, C.dark, "M 58 50 L 70 53.5", OUTLINE * 0.8);
    stroke(ctx, C.dark, "M 23 50 L 11 53.5", OUTLINE * 0.8);
    stroke(ctx, C.dark, "M 31 63 L 29 66", OUTLINE * 0.8);
    stroke(ctx, C.dark, "M 50 63 L 52 66", OUTLINE * 0.8);
    shape(ctx, C.dark, "M 31 37 L 50 37 L 58 50 L 50 63 L 31 63 L 23 50 Z", C.green);
    shape(ctx, ink, "M 6 65 L 75 65 C 78 65 78 73 73 74 C 52 77 29 77 8 74 C 3 73 3 65 6 65 Z", C.yellow);
    eye(ctx, 86, 43, 3.8);
    stroke(ctx, C.dark, "M 87 52 Q 91 53 94 49", 1.9);
    oval(ctx, ink, 82, 51, 3.2, 2.2, C.coral, true);
}

function whale(ctx, ink) {
    limb(ctx, ink, "M 66 33 C 66 20 59 15 53 18 C 50 20 49 23 51 25", 3.6, C.sky);
    limb(ctx, ink, "M 66 33 C 66 20 73 15 79 18 C 82 20 83 23 81 25", 3.6, C.sky);
    oval(ctx, ink, 66, 8, 3, 4, C.sky);
    shape(ctx, ink, "M 34 61 C 23 58 15 50 15 40 C 7 42 1 35 2 26 C 11 25 17 29 19 35 C 22 28 28 24 37 25 C 37 34 31 40 25 41 C 27 47 33 50 42 50 Z", C.blue);
    shape(ctx, ink, "M 22 58 C 26 44 43 33 64 33 C 85 33 98 46 98 61 C 98 77 80 89 57 89 C 39 89 26 76 22 58 Z", C.blue);
    shape(ctx, ink, "M 34 76 C 50 68 76 65 97 66 C 93 80 77 89 57 89 C 48 89 40 84 34 76 Z", C.sky);
    stroke(ctx, C.blue, "M 52 78 Q 68 74 88 74", 2);
    stroke(ctx, C.blue, "M 54 84 Q 66 81 78 81", 2);
    eye(ctx, 76, 52, 4.8);
    oval(ctx, ink, 71, 61, 4.6, 3, C.coral, true);
    stroke(ctx, C.dark, "M 81 61 Q 88 65 96 59", 2.4);
}

function bee(ctx, ink) {
    oval(ctx, ink, 33, 31, 13, 22, C.sky, false, -28);
    oval(ctx, ink, 55, 28, 12.5, 22, C.white, false, 16);
    shape(ctx, ink, "M 17 59 L 2 66 L 17 73 Z", C.dark);
    oval(ctx, ink, 42, 65, 29, 22, C.yellow, true);
    // Two stripes, cut to the shape of the body.
    shape(ctx, ink, "M 25 47.2 C 28 45.6 31 44.5 35 43.7 L 35 86.3 C 31 85.5 28 84.4 25 82.8 Z", C.dark, true);
    shape(ctx, ink, "M 45 43.2 C 49 43.5 52 44.3 55 45.5 L 55 84.5 C 52 85.7 49 86.5 45 86.8 Z", C.dark, true);
    oval(ctx, "transparent", 42, 65, 29, 22, "transparent", true);
    ctx.strokeStyle = ink;
    ctx.lineWidth = OUTLINE;
    ctx.stroke();
    limb(ctx, ink, "M 74 42 C 73 31 77 25 83 23", 1.4, C.dark);
    limb(ctx, ink, "M 84 45 C 87 37 91 34 95 34", 1.4, C.dark);
    oval(ctx, ink, 84, 22.5, 3.8, 3.8, C.dark);
    oval(ctx, ink, 95, 34, 3.8, 3.8, C.dark);
    oval(ctx, ink, 76, 59, 19, 19, C.yellow);
    eye(ctx, 82, 55, 5);
    stroke(ctx, C.dark, "M 77 67 Q 83 72 89 65", 2.4);
    oval(ctx, ink, 73, 65, 4, 2.7, C.coral, true);
}

function octopus(ctx, ink) {
    var arms = ["M 33 52 C 28 66 13 61 9 71 C 6 79 12 84 17 81",
                "M 40 58 C 40 72 29 75 27 84 C 26 91 32 94 36 91",
                "M 47 58 C 49 70 42 80 46 91"];
    arms.concat(arms.map(mirrored)).forEach(function (arm) {
        limb(ctx, ink, arm, 7.5, C.red);
    });
    shape(ctx, ink, "M 50 6 C 70 6 82 22 82 40 C 82 56 69 65 50 65 C 31 65 18 56 18 40 C 18 22 30 6 50 6 Z", C.red);
    oval(ctx, ink, 32, 18, 3.6, 2.8, C.coral, true);
    oval(ctx, ink, 40, 13, 2.2, 1.8, C.coral, true);
    oval(ctx, C.dark, 38.5, 39, 9.5, 10.5, C.white);
    oval(ctx, C.dark, 61.5, 39, 9.5, 10.5, C.white);
    eye(ctx, 40, 41, 5.4);
    eye(ctx, 60, 41, 5.4);
    stroke(ctx, C.dark, "M 44 54 Q 50 60 56 54", 2.6);
    oval(ctx, ink, 27, 52, 4.4, 2.8, C.coral, true);
    oval(ctx, ink, 73, 52, 4.4, 2.8, C.coral, true);
}

var DRAWINGS = [fox, frog, owl, cat, dog, rabbit, lion, penguin, turtle, whale, bee, octopus];

// Draws animal `picture` in a square `size` across, outlined in `ink`. Anything
// but 0 to 11 draws nothing.
function paint(ctx, size, picture, ink) {
    var draw = DRAWINGS[picture];
    if (!draw)
        return;
    ctx.save();
    // A little room round the edge, so that no outline is cut off.
    ctx.translate(size * 0.02, size * 0.02);
    ctx.scale(size * 0.0096, size * 0.0096);
    ctx.lineJoin = "round";
    ctx.lineCap = "round";
    draw(ctx, ink);
    ctx.restore();
}
