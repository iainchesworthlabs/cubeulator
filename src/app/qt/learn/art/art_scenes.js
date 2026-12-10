// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// What each lesson drawing shows, by the name LessonArt.qml is asked for.
//
// A drawing of a situation is a solved cube with the moves in `notation` done to
// it, with the stickers that matter in their colours and the rest grey. A strip
// is one small cube for each turn of its pattern, with the layer that turns
// picked out and an arrow along it, the way its front edge moves
// (docs/design/teaching/lessons.md, "How we say a turn").
.pragma library
.import "art_cube.js" as Cube

// The patterns, as lessons.md writes them.
var PATTERNS = {
    lift: "R U R' U'",
    slideRight: "U R U' R' U' F' U F",
    slideLeft: "U' L' U L U F U' F'",
    door: "F R U R' U' F'",
    fish: "R U R' U R U2 R' U",
    chase: "U R U' L' U R' U' L",
    twist: "R' D' R D"
};

// The moves that undo `alg`: what has to have happened for `alg` to finish it.
function invert(alg) {
    return Cube.parse(alg).reverse().map(function (m) {
        return m.face + (m.turns === 1 ? "'" : (m.turns === 3 ? "" : "2"));
    }).join(" ");
}

// How the four yellow shapes come about: each Door moves a cube one shape on,
// from the dot to the L, to the line, to the plus.
var SHAPES = {
    yellowPlus: "",
    yellowLine: invert(PATTERNS.door),
    yellowL: invert(PATTERNS.door) + " U2 " + invert(PATTERNS.door),
    yellowDot: invert(PATTERNS.door) + " U2 " + invert(PATTERNS.door) + " U2 " + invert(PATTERNS.door)
};

// A pair of matching edges at the back and on the right: the Fish finishes it.
var MATCHING_PAIR = "U' R U2 R' U' R U' R'";

// A corner above its space, white to the right: one Lift puts it in.
var CORNER_ABOVE = invert(PATTERNS.lift);

// The front right corner twisted in its place, and one other to make up for it.
var TWISTED_CORNER = [PATTERNS.twist, PATTERNS.twist, "U",
                      PATTERNS.twist, PATTERNS.twist, PATTERNS.twist, PATTERNS.twist, "U'"].join(" ");

function cube(size, notation, view, look) {
    var stickers = Cube.after(size, notation);
    stickers.forEach(function (s) { s.look = look(s) || "grey"; });
    return { kind: "cube", size: size, notation: notation, view: view, stickers: stickers, arrows: [] };
}

// One of the three kinds of piece, lifted out of the cube so that all of its
// colours can be counted. A 2x2 has only corners.
function piece(position, showCentres, size) {
    var scene = cube(size === 2 ? 2 : 3, "", { yaw: -35, pitch: 27 }, function (s) {
        return showCentres && Cube.isCentre(s) ? "colour" : "grey";
    });
    var holes = [];
    scene.stickers.forEach(function (s) {
        if (!Cube.at(s, position[0], position[1], position[2]))
            return;
        s.lifted = true;
        s.look = "colour";
        holes.push({ pos: s.pos, face: s.face, colour: s.colour, look: "space" });
    });
    scene.stickers = scene.stickers.concat(holes);
    scene.lift = { piece: position, offset: [0, size === 2 ? 1.6 : 1.95, 0] };
    return scene;
}

// The top of the cube from above, front towards the learner.
function fromAbove(notation, look) {
    return cube(3, notation, { yaw: 0, pitch: 57 }, look);
}

function daisy() {
    return fromAbove("F2 R2 B2 L2", function (s) {
        return Cube.isCentre(s) || (s.face === "U" && Cube.isEdge(s) && s.colour === "White") ? "colour" : "grey";
    });
}

function yellowShape(name) {
    return fromAbove(SHAPES[name], function (s) {
        if (Cube.isCentre(s))
            return "colour";
        return s.face === "U" && Cube.isEdge(s) && s.colour === "Yellow" ? "colour" : "grey";
    });
}

// The cube seen from underneath, with its sides folded out: the white cross, and
// all four of its sides the colour of the centre they meet.
function whiteCross() {
    var stickers = Cube.solved(3);
    stickers.forEach(function (s) {
        s.look = Cube.isCentre(s) || (Cube.isEdge(s) && s.pos[1] === -1) ? "colour" : "grey";
    });
    return { kind: "net", size: 3, notation: "", end: "D", stickers: stickers, matched: [] };
}

// The five places the white sticker of an edge can be while it is not yet a
// petal, with the edge at the front: what has happened to a solved cube to put
// it there, where the piece is, and where the arrow goes (the way the lesson's
// words say to turn). tests/learn/art/art_test.cpp does each lesson's turns on
// the solver's cube and finds the white sticker on top.
var WHITE_EDGE = {
    whiteOnRight: { notation: "R", at: [1, 0, 1], view: { yaw: -33, pitch: 29 } },
    whiteOnLeft: { notation: "L'", at: [-1, 0, 1], view: { yaw: 33, pitch: 29 } },
    whiteAtTop: { notation: "R F'", at: [0, 1, 1], view: { yaw: -24, pitch: 29 } },
    whiteAtBottom: { notation: "R F", at: [0, -1, 1], view: { yaw: -24, pitch: 22 } },
    whiteUnder: { notation: "", at: [0, -1, 1], view: { yaw: -26, pitch: -40 } }
};

// Part of a circle on the front of a 3x3, from one angle to another (degrees,
// anticlockwise from the right, as on paper).
function onTheFront(radius, from, to) {
    var points = [];
    for (var i = 0; i <= 30; ++i) {
        var a = (from + (to - from) * i / 30) * Math.PI / 180;
        points.push([radius * Math.cos(a), radius * Math.sin(a), 1.62]);
    }
    return points;
}

function whiteEdge(name) {
    var place = WHITE_EDGE[name];
    // The middle underneath is white too: it stays grey, so that there is one
    // white to look for.
    var scene = cube(3, place.notation, place.view, function (s) {
        return (Cube.isCentre(s) && s.face !== "D") || Cube.at(s, place.at[0], place.at[1], place.at[2])
            ? "colour" : "grey";
    });
    var points, heads = "end";
    if (name === "whiteOnRight" || name === "whiteOnLeft") {
        // Up off the front and on to the top.
        var x = place.at[0];
        points = curve([x, 0.5, 1.68], [x, 2.15, 2.15], [x, 1.68, 0.35]);
    } else if (name === "whiteAtTop") {
        points = onTheFront(1.2, 66, 8);
    } else if (name === "whiteAtBottom") {
        points = onTheFront(1.2, 246, 188);
    } else {
        // Twice round the front: from underneath to the top.
        points = onTheFront(1.15, -62, 78);
        heads = "twice";
    }
    scene.arrows.push({ points: points, width: 0.2, heads: heads });
    scene.margin = 0.3;
    return scene;
}

// A frame round a side's sticker and the middle it is next to, to say "look:
// these two".
function framed(scene, face, one, other) {
    scene.frames = (scene.frames || []).concat([{ face: face, cells: [one, other] }]);
    return scene;
}

// The white cross as it is seen from underneath, with the colours beside it that
// have to match: they do, or (`notation` "D") they are one turn out.
function crossFromBelow(notation) {
    var scene = cube(3, notation, { yaw: -34, pitch: -46 }, function (s) {
        return Cube.isCentre(s) || (Cube.isEdge(s) && s.pos[1] === -1) ? "colour" : "grey";
    });
    framed(scene, "F", [0, 0, 1], [0, -1, 1]);
    framed(scene, "R", [1, 0, 0], [1, -1, 0]);
    scene.margin = 0.2;
    return scene;
}

// A petal turned until its side colour is above the middle of that colour, and
// (with `turn`) the arrow for the two turns of that side that take it down.
function linedUp(turn) {
    var scene = cube(3, "F2", { yaw: -28, pitch: 31 }, function (s) {
        return Cube.isCentre(s) || Cube.at(s, 0, 1, 1) ? "colour" : "grey";
    });
    if (turn)
        scene.arrows.push({ points: onTheFront(1.2, 40, -170), width: 0.2, heads: "twice" });
    else
        framed(scene, "F", [0, 0, 1], [0, 1, 1]);
    scene.margin = 0.3;
    return scene;
}

// A curve through three points of the cube, as the points to draw it by.
function curve(a, b, c) {
    var points = [];
    for (var i = 0; i <= 24; ++i) {
        var t = i / 24;
        points.push([0, 1, 2].map(function (k) {
            return (1 - t) * (1 - t) * a[k] + 2 * (1 - t) * t * b[k] + t * t * c[k];
        }));
    }
    return points;
}

function cornerAbove(size) {
    var scene = cube(size, CORNER_ABOVE, { yaw: -34, pitch: 27 }, function (s) {
        if (s.pos[0] === 1 && s.pos[2] === 1 && s.pos[1] === -1)
            return "space";
        if (Cube.isCentre(s) || s.pos[1] === -1)
            return "colour";
        return s.pos[0] === 1 && s.pos[1] === 1 && s.pos[2] === 1 ? "colour" : "grey";
    });
    var x = (size - 1) / 2;
    var z = size / 2 + 0.06;
    var from = size === 3 ? 0.62 : 0.3;
    var to = size === 3 ? -0.72 : -0.44;
    scene.arrows.push({ points: [[x, from, z], [x, to, z]], width: size === 3 ? 0.2 : 0.13, heads: "end" });
    return scene;
}

// The upside-down T on the front, with the edge's other colour on top, going to
// the side that colour belongs to. `side` is 1 for the right, -1 for the left.
function upsideDownT(side) {
    var pattern = side > 0 ? PATTERNS.slideRight : PATTERNS.slideLeft;
    var scene = cube(3, invert(pattern), { yaw: -31 * side, pitch: 32 }, function (s) {
        if (s.pos[0] === side && s.pos[1] === 0 && s.pos[2] === 1)
            return "space";
        if (Cube.isCentre(s) || s.pos[1] === -1)
            return "colour";
        return Cube.at(s, 0, 1, 1) ? "colour" : "grey";
    });
    scene.arrows.push({ points: curve([0.62 * side, 1.62, 1.12], [1.85 * side, 2.0, 2.0], [1.08 * side, 0.34, 1.6]),
                        width: 0.19, heads: "end" });
    scene.margin = 0.3;
    return scene;
}

function twistedCorner(size) {
    var scene = cube(size, TWISTED_CORNER, { yaw: -45, pitch: 35 }, function (s) {
        // A 2x2 has no centres to say where home is: the layer underneath does.
        var guide = size === 2 ? s.pos[1] === -1 : Cube.isCentre(s);
        return guide || (s.pos[0] === 1 && s.pos[1] === 1 && s.pos[2] === 1) ? "colour" : "grey";
    });
    // A ring round the corner, a head at each end: it is turned where it sits.
    var middle = size / 2 + 0.12;
    var radius = 0.84;
    var a = [0.7071, 0, -0.7071], b = [-0.4082, 0.8165, -0.4082];
    var points = [];
    for (var i = 0; i <= 48; ++i) {
        var t = (-55 + 290 * i / 48) * Math.PI / 180;
        points.push([0, 1, 2].map(function (k) {
            return middle + radius * (Math.cos(t) * a[k] + Math.sin(t) * b[k]);
        }));
    }
    scene.arrows.push({ points: points, width: 0.095, heads: "both" });
    scene.margin = 0.3;
    return scene;
}

function matchingPair() {
    var stickers = Cube.after(3, MATCHING_PAIR);
    stickers.forEach(function (s) {
        var topEdge = Cube.isEdge(s) && s.pos[1] === 1;
        s.look = Cube.isCentre(s) || topEdge ? "colour" : "grey";
    });
    // The sides whose top edge is the colour of its centre.
    var matched = ["F", "R", "B", "L"].filter(function (side) {
        var colours = stickers.filter(function (s) {
            return s.face === side && (Cube.isCentre(s) || (Cube.isEdge(s) && s.pos[1] === 1));
        }).map(function (s) { return s.colour; });
        return colours[0] === colours[1];
    });
    return { kind: "net", size: 3, notation: MATCHING_PAIR, end: "U", stickers: stickers, matched: matched };
}

var LAYERS = { U: "top", D: "bottom", R: "right", L: "left", F: "front" };

// One turn: the cube with the layer that turns picked out, and an arrow on its
// front going the way that layer's front edge goes.
function turn(size, move) {
    var stickers = Cube.solved(size);
    stickers.forEach(function (s) {
        s.look = Cube.isCentre(s) ? "colour" : (Cube.inLayer(s, move.face) ? "moving" : "grey");
    });

    // Which way it goes, from where a point on the front of the layer ends up.
    var axis = Cube.axisOf(move.face);
    var sign = Cube.NORMALS[move.face][axis];
    var start = move.face === "F" ? [0, 1, 1] : (axis === 1 ? [0, sign, 1] : [sign, 0, 1]);
    var end = start;
    for (var i = 0; i < (move.turns === 3 ? 3 : 1); ++i)
        end = Cube.rotate(end, axis, sign);
    var direction;
    if (move.face === "F")
        direction = end[0] > 0 ? "cw" : "ccw";
    else if (axis === 1)
        direction = end[0] < 0 ? "left" : "right";
    else
        direction = end[1] > 0 ? "up" : "down";

    var z = size / 2 + 0.04;
    var row = sign * (size - 1) / 2;
    var reach = size / 2 - 0.1;
    var points = [];
    if (direction === "left" || direction === "right") {
        var to = direction === "right" ? reach : -reach;
        points = [[-to, row, z], [to, row, z]];
    } else if (direction === "up" || direction === "down") {
        var toY = direction === "up" ? reach : -reach;
        points = [[row, -toY, z], [row, toY, z]];
    } else {
        var radius = size === 3 ? 0.93 : 0.58;
        var from = direction === "cw" ? 165 : 15;
        var sweep = direction === "cw" ? -250 : 250;
        for (var k = 0; k <= 40; ++k) {
            var angle = (from + sweep * k / 40) * Math.PI / 180;
            points.push([radius * Math.cos(angle), radius * Math.sin(angle), z]);
        }
    }

    return {
        kind: "cube", size: size, notation: move.word, view: { yaw: -24, pitch: 25 }, stickers: stickers,
        margin: 0.08,
        arrows: [{ points: points, width: size === 3 ? 0.3 : 0.23, heads: move.turns === 2 ? "twice" : "end" }],
        move: move.word, layer: LAYERS[move.face], direction: direction, twice: move.turns === 2
    };
}

function strip(size, name) {
    return {
        kind: "strip", size: size, notation: PATTERNS[name],
        turns: Cube.parse(PATTERNS[name]).map(function (move) { return turn(size, move); })
    };
}

// The scene called `name`, drawn on a cube `size` across where the drawing is
// one a 2x2 lesson shows too.
function scene(name, size) {
    var n = size === 2 ? 2 : 3;
    switch (name) {
    case "pieces":
        return { kind: "row", parts: [piece([0, 1, 0], true), piece([0, 1, 1], false), piece([1, 1, 1], false)] };
    case "pieceCentre":
        return piece([0, 1, 0], true);
    case "pieceEdge":
        return piece([0, 1, 1], false);
    case "pieceCorner":
        return piece([1, 1, 1], false, n);
    case "whiteOnRight":
    case "whiteOnLeft":
    case "whiteAtTop":
    case "whiteAtBottom":
    case "whiteUnder":
        return whiteEdge(name);
    case "crossUnder":
        return crossFromBelow("");
    case "crossWrong":
        return crossFromBelow("D");
    case "lineUp":
        return linedUp(false);
    case "turnTwice":
        return linedUp(true);
    case "daisy":
        return daisy();
    case "whiteCross":
        return whiteCross();
    case "cornerAbove":
        return cornerAbove(n);
    case "tGoesLeft":
        return upsideDownT(-1);
    case "tGoesRight":
        return upsideDownT(1);
    case "yellowDot":
    case "yellowL":
    case "yellowLine":
    case "yellowPlus":
        return yellowShape(name);
    case "matchingPair":
        return matchingPair();
    case "twistedCorner":
        return twistedCorner(n);
    case "lift":
    case "slideRight":
    case "slideLeft":
    case "door":
    case "fish":
    case "chase":
    case "twist":
        return strip(n, name);
    case "lessonDone":
        return { kind: "celebration", size: n, course: false };
    case "courseDone":
        return { kind: "celebration", size: n, course: true };
    }
    return { kind: "none" };
}
