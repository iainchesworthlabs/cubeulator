// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// A cube made of stickers, for the lesson drawings: turned by the same moves as
// cube::solver::Cube, so that no sticker in a drawing is placed by eye
// (tests/learn/art/art_test.cpp holds the two against each other).
//
// The frame is the solver's, which is how the lessons hold the cube: yellow up,
// white down, green front, orange right, red left, blue back. x runs from left
// to right, y from bottom to top, z from back to front. A sticker is where its
// piece sits (-1, 0, 1 on a 3x3; -1, 1 on a 2x2), which side it faces and its
// colour.
.pragma library

var NORMALS = { U: [0, 1, 0], D: [0, -1, 0], R: [1, 0, 0], L: [-1, 0, 0], F: [0, 0, 1], B: [0, 0, -1] };
var SCHEME = { U: "Yellow", D: "White", R: "Orange", L: "Red", F: "Green", B: "Blue" };

function solved(size) {
    var coords = size === 2 ? [-1, 1] : [-1, 0, 1];
    var stickers = [];
    ["U", "D", "L", "R", "F", "B"].forEach(function (face) {
        var normal = NORMALS[face];
        var axis = axisOf(face);
        coords.forEach(function (a) {
            coords.forEach(function (b) {
                var pos = [a, b];
                pos.splice(axis, 0, normal[axis]);
                stickers.push({ pos: pos, face: face, colour: SCHEME[face], look: "colour" });
            });
        });
    });
    return stickers;
}

function axisOf(face) {
    var n = NORMALS[face];
    return n[0] !== 0 ? 0 : (n[1] !== 0 ? 1 : 2);
}

function faceOf(normal) {
    for (var face in NORMALS) {
        var n = NORMALS[face];
        if (n[0] === normal[0] && n[1] === normal[1] && n[2] === normal[2])
            return face;
    }
    return "";
}

// A quarter turn about `axis`, clockwise as seen from its `sign` end.
function rotate(v, axis, sign) {
    var x = v[0], y = v[1], z = v[2];
    var r;
    if (axis === 0)
        r = sign > 0 ? [x, z, -y] : [x, -z, y];
    else if (axis === 1)
        r = sign > 0 ? [-z, y, x] : [z, y, -x];
    else
        r = sign > 0 ? [y, -x, z] : [-y, x, z];
    // No negative zeros: positions are compared and written out.
    return [r[0] + 0, r[1] + 0, r[2] + 0];
}

// "R U2 F'" as [{face, turns}], where turns counts quarter turns clockwise.
function parse(alg) {
    return alg.split(" ").filter(function (word) { return word !== ""; }).map(function (word) {
        var suffix = word.substring(1);
        return { face: word.charAt(0), turns: suffix === "'" ? 3 : (suffix === "2" ? 2 : 1), word: word };
    });
}

function inLayer(sticker, face) {
    var axis = axisOf(face);
    return sticker.pos[axis] === NORMALS[face][axis];
}

function turn(stickers, face, turns) {
    var axis = axisOf(face);
    var sign = NORMALS[face][axis];
    for (var i = 0; i < turns; ++i) {
        stickers = stickers.map(function (s) {
            if (!inLayer(s, face))
                return s;
            var to = rotate(s.pos, axis, sign);
            return { pos: to, face: faceOf(rotate(NORMALS[s.face], axis, sign)), colour: s.colour, look: s.look };
        });
    }
    return stickers;
}

// The solved cube with `alg` done to it.
function after(size, alg) {
    var stickers = solved(size);
    parse(alg).forEach(function (m) {
        stickers = turn(stickers, m.face, m.turns);
    });
    return stickers;
}

function isCentre(s) {
    var zeros = (s.pos[0] === 0 ? 1 : 0) + (s.pos[1] === 0 ? 1 : 0) + (s.pos[2] === 0 ? 1 : 0);
    return zeros === 2;
}

function isEdge(s) {
    var zeros = (s.pos[0] === 0 ? 1 : 0) + (s.pos[1] === 0 ? 1 : 0) + (s.pos[2] === 0 ? 1 : 0);
    return zeros === 1;
}

function at(s, x, y, z) {
    return s.pos[0] === x && s.pos[1] === y && s.pos[2] === z;
}

// --- Drawing ----------------------------------------------------------------

var DISTANCE = 14;

// Looking at the cube from a little to the side (`yaw`, negative to see the
// right side) and from above (`pitch`, negative to see underneath).
function camera(yaw, pitch) {
    var cy = Math.cos(yaw * Math.PI / 180), sy = Math.sin(yaw * Math.PI / 180);
    var cp = Math.cos(pitch * Math.PI / 180), sp = Math.sin(pitch * Math.PI / 180);
    function spin(v) {
        var x = cy * v[0] + sy * v[2];
        var z = -sy * v[0] + cy * v[2];
        return [x, cp * v[1] - sp * z, sp * v[1] + cp * z];
    }
    return {
        // A point of the cube as a point of the page, before it is sized.
        project: function (v) {
            var r = spin(v);
            var s = DISTANCE / (DISTANCE - r[2]);
            return [r[0] * s, -r[1] * s];
        },
        // Whether the flat piece at `centre` that faces `normal` is seen.
        sees: function (normal, centre) {
            var n = spin(normal), c = spin(centre);
            return -n[0] * c[0] - n[1] * c[1] + n[2] * (DISTANCE - c[2]) > 0.05;
        }
    };
}

// The four corners of a square of half-width `half` at `centre`, facing `face`.
function square(centre, face, half) {
    var axis = axisOf(face);
    var u = (axis + 1) % 3, v = (axis + 2) % 3;
    return [[-1, -1], [1, -1], [1, 1], [-1, 1]].map(function (k) {
        var p = centre.slice();
        p[u] += k[0] * half;
        p[v] += k[1] * half;
        return p;
    });
}

// Where the middle of a sticker is, a cubie being one unit across.
function stickerCentre(s, size) {
    var step = size === 2 ? 0.5 : 1;
    var n = NORMALS[s.face];
    return [s.pos[0] * step + n[0] * 0.5, s.pos[1] * step + n[1] * 0.5, s.pos[2] * step + n[2] * 0.5];
}

function polygon(ctx, points) {
    ctx.beginPath();
    ctx.moveTo(points[0][0], points[0][1]);
    for (var i = 1; i < points.length; ++i)
        ctx.lineTo(points[i][0], points[i][1]);
    ctx.closePath();
}

// Whether a sticker of a scene is drawn in its own colour, and not greyed (the
// ones that do not matter here), pinked (about to move) or left empty.
function showsItsColour(s) {
    return !s.look || s.look === "colour";
}

// The shape that says which colour a sticker is, for a person who cannot tell
// the six apart by hue: a ring on yellow, a slash on orange, a plus on red, a
// dot on green, a bar on blue, and white left plain. The same marks as
// ColourMark.qml puts on the stickers of the other screens, drawn here because
// a sticker of a drawing is not an item. `corners` are the sticker's four
// corners on the page, in the order of square(); `colour` is its name. Drawn
// only when palette.marks is true (the device asks for it: Theme.colourMarks).
//
// The shapes are laid out in the sticker's own square (-1 to 1 across and
// down), so that a sticker seen at a slant carries a slanted mark, and are
// drawn as paths of page points: not by turning the canvas, whose transform
// does not compose with the one a drawing has already set.
function mark(ctx, corners, colour, palette) {
    if (!palette.marks)
        return;
    var shape = { Yellow: "ring", Orange: "slash", Red: "plus", Green: "dot", Blue: "bar" }[colour];
    if (shape === undefined)
        return;
    var c0 = corners[0], c1 = corners[1], c2 = corners[2], c3 = corners[3];
    // The half-widths of the sticker across and down, and its middle.
    var ux = ((c1[0] - c0[0]) + (c2[0] - c3[0])) / 4, uy = ((c1[1] - c0[1]) + (c2[1] - c3[1])) / 4;
    var vx = ((c3[0] - c0[0]) + (c2[0] - c1[0])) / 4, vy = ((c3[1] - c0[1]) + (c2[1] - c1[1])) / 4;
    var mx = (c0[0] + c1[0] + c2[0] + c3[0]) / 4, my = (c0[1] + c1[1] + c2[1] + c3[1]) / 4;
    var reach = Math.min(Math.sqrt(ux * ux + uy * uy), Math.sqrt(vx * vx + vy * vy));
    if (!(reach > 0))
        return;
    function at(x, y) {
        return [mx + ux * x + vx * y, my + uy * x + vy * y];
    }
    // Half the sticker across, and a stroke a quarter of that, and never a hairline.
    var size = 1;
    var stroke = Math.max(0.24, 1.5 / reach);
    // A bar `w` by `h` through the middle, turned `turn` radians.
    function bar(w, h, turn) {
        var cos = Math.cos(turn), sin = Math.sin(turn);
        polygon(ctx, [[-w / 2, -h / 2], [w / 2, -h / 2], [w / 2, h / 2], [-w / 2, h / 2]].map(function (p) {
            return at(p[0] * cos - p[1] * sin, p[0] * sin + p[1] * cos);
        }));
        ctx.fill();
    }
    function circle(radius) {
        var points = [];
        for (var i = 0; i < 24; ++i)
            points.push(at(radius * Math.cos(i * Math.PI / 12), radius * Math.sin(i * Math.PI / 12)));
        polygon(ctx, points);
    }
    var ink = colour === "Red" || colour === "Blue" ? "#FFFFFF" : "#201E1D";
    ctx.save();
    ctx.setLineDash([]);
    ctx.fillStyle = ink;
    ctx.strokeStyle = ink;
    if (shape === "dot") {
        circle(size / 2);
        ctx.fill();
    } else if (shape === "ring") {
        circle((size - stroke) / 2);
        ctx.lineWidth = stroke * reach;
        ctx.stroke();
    } else if (shape === "bar") {
        bar(size, stroke, 0);
    } else if (shape === "plus") {
        bar(size, stroke, 0);
        bar(stroke, size, 0);
    } else {
        bar(size * 1.3, stroke, -Math.PI / 4);
    }
    ctx.restore();
}

function line(ctx, points) {
    ctx.beginPath();
    ctx.moveTo(points[0][0], points[0][1]);
    for (var i = 1; i < points.length; ++i)
        ctx.lineTo(points[i][0], points[i][1]);
    ctx.stroke();
}

// An arrow along `points` of the page, `width` thick, red with a white edge so
// that it reads over any sticker. `heads` is "end", "both" or "twice" (two heads
// one behind the other: do it twice).
function arrow(ctx, points, width, heads, palette) {
    var headLength = width * 2.1, headHalf = width * 1.55;

    function headAt(tip, from) {
        var dx = tip[0] - from[0], dy = tip[1] - from[1];
        var d = Math.sqrt(dx * dx + dy * dy) || 1;
        dx /= d;
        dy /= d;
        var base = [tip[0] - dx * headLength, tip[1] - dy * headLength];
        return [tip,
                [base[0] - dy * headHalf, base[1] + dx * headHalf],
                [base[0] + dy * headHalf, base[1] - dx * headHalf]];
    }
    // The point `back` along the line from its end.
    function along(list, back) {
        for (var i = list.length - 1; i > 0; --i) {
            var dx = list[i - 1][0] - list[i][0], dy = list[i - 1][1] - list[i][1];
            var d = Math.sqrt(dx * dx + dy * dy);
            if (d >= back && d > 0)
                return { point: [list[i][0] + dx * back / d, list[i][1] + dy * back / d], index: i };
            back -= d;
        }
        return { point: list[0], index: 1 };
    }
    // The line without its last `cut`, so that the shaft ends inside the head.
    function shortened(list, cut) {
        var a = along(list, cut);
        return list.slice(0, a.index).concat([a.point]);
    }

    var triangles = [headAt(points[points.length - 1], along(points, headLength).point)];
    if (heads === "twice") {
        var second = along(points, headLength * 0.95);
        var behind = shortened(points, headLength * 0.95);
        triangles.push(headAt(second.point, along(behind, headLength).point));
    }
    var shaft = shortened(points, headLength * (heads === "twice" ? 1.7 : 0.7));
    if (heads === "both") {
        var backwards = points.slice().reverse();
        triangles.push(headAt(backwards[backwards.length - 1], along(backwards, headLength).point));
        shaft = shortened(shaft.slice().reverse(), headLength * 0.7);
    }

    ctx.setLineDash([]);
    ctx.lineCap = "round";
    ctx.lineJoin = "round";
    ctx.strokeStyle = palette.halo;
    ctx.lineWidth = width * 1.8;
    line(ctx, shaft);
    ctx.lineWidth = width * 0.8;
    triangles.forEach(function (t) {
        polygon(ctx, t);
        ctx.stroke();
    });
    ctx.strokeStyle = palette.arrow;
    ctx.fillStyle = palette.arrow;
    ctx.lineWidth = width;
    line(ctx, shaft);
    ctx.lineWidth = width * 0.12;
    triangles.forEach(function (t) {
        polygon(ctx, t);
        ctx.fill();
        ctx.stroke();
    });
}

// Draws a cube scene (art_scenes.js) as large as it will go in `width` by
// `height`.
function paintCube(ctx, width, height, scene, palette) {
    var size = scene.size;
    var eye = camera(scene.view.yaw, scene.view.pitch);
    var half = size / 2;

    // The cube, and any piece lifted out of it, each a block of its own.
    var blocks = [{ centre: [0, 0, 0], half: half, stickers: scene.stickers.filter(function (s) {
        return !s.lifted;
    }), offset: [0, 0, 0] }];
    if (scene.lift) {
        var step = size === 2 ? 0.5 : 1;
        var p = scene.lift.piece;
        var o = scene.lift.offset;
        blocks.push({ centre: [p[0] * step + o[0], p[1] * step + o[1], p[2] * step + o[2]], half: 0.5,
                      stickers: scene.stickers.filter(function (s) { return s.lifted; }), offset: o });
    }

    var left = 1e9, right = -1e9, top = 1e9, bottom = -1e9;
    blocks.forEach(function (b) {
        for (var i = 0; i < 8; ++i) {
            var q = eye.project([b.centre[0] + (i & 1 ? b.half : -b.half),
                                 b.centre[1] + (i & 2 ? b.half : -b.half),
                                 b.centre[2] + (i & 4 ? b.half : -b.half)]);
            left = Math.min(left, q[0]);
            right = Math.max(right, q[0]);
            top = Math.min(top, q[1]);
            bottom = Math.max(bottom, q[1]);
        }
    });
    // Room round the cube for what is drawn over its edges.
    var margin = scene.margin === undefined ? 0.12 : scene.margin;
    left -= margin;
    right += margin;
    top -= margin;
    bottom += margin;
    var unit = Math.min(width / (right - left), height / (bottom - top));
    var ox = (width - (left + right) * unit) / 2;
    var oy = (height - (top + bottom) * unit) / 2;
    function page(v) {
        var q = eye.project(v);
        return [ox + q[0] * unit, oy + q[1] * unit];
    }

    function fillFor(s) {
        if (s.look === "grey")
            return palette.grey;
        if (s.look === "moving")
            return palette.moving;
        if (s.look === "space")
            return palette.space;
        return palette[s.colour];
    }

    ctx.lineJoin = "round";
    blocks.forEach(function (b) {
        ["U", "D", "L", "R", "F", "B"].forEach(function (face) {
            var n = NORMALS[face];
            var middle = [b.centre[0] + n[0] * b.half, b.centre[1] + n[1] * b.half, b.centre[2] + n[2] * b.half];
            if (!eye.sees(n, middle))
                return;
            polygon(ctx, square(middle, face, b.half).map(page));
            ctx.setLineDash([]);
            ctx.fillStyle = palette.body;
            ctx.fill();
            ctx.strokeStyle = palette.edge;
            ctx.lineWidth = Math.max(1, unit * 0.06);
            ctx.stroke();
        });
        b.stickers.forEach(function (s) {
            var c = stickerCentre(s, size);
            c = [c[0] + b.offset[0], c[1] + b.offset[1], c[2] + b.offset[2]];
            if (!eye.sees(NORMALS[s.face], c))
                return;
            var corners = square(c, s.face, 0.425).map(page);
            polygon(ctx, corners);
            ctx.fillStyle = fillFor(s);
            ctx.fill();
            if (showsItsColour(s))
                mark(ctx, corners, s.colour, palette);
        });
    });

    // The places a piece is going to, or has left: a dashed red frame.
    scene.stickers.forEach(function (s) {
        if (s.look !== "space")
            return;
        var c = stickerCentre(s, size);
        if (!eye.sees(NORMALS[s.face], c))
            return;
        polygon(ctx, square(c, s.face, 0.38).map(page));
        var w = Math.max(1.2, unit * 0.09);
        ctx.strokeStyle = palette.arrow;
        ctx.lineWidth = w;
        ctx.lineCap = "butt";
        ctx.setLineDash([1.9, 1.2]);  // Qt counts dashes in line widths
        ctx.stroke();
        ctx.setLineDash([]);
    });

    // A frame round two stickers of one side that are to be looked at together:
    // red with a white edge, like the arrows.
    (scene.frames || []).forEach(function (f) {
        var n = NORMALS[f.face];
        var a = stickerCentre({ pos: f.cells[0], face: f.face }, size);
        var b = stickerCentre({ pos: f.cells[1], face: f.face }, size);
        if (!eye.sees(n, a))
            return;
        var axis = axisOf(f.face);
        var u = (axis + 1) % 3, v = (axis + 2) % 3;
        var corners = [[-1, -1], [1, -1], [1, 1], [-1, 1]].map(function (k) {
            var p = a.slice();
            p[u] = k[0] < 0 ? Math.min(a[u], b[u]) - 0.48 : Math.max(a[u], b[u]) + 0.48;
            p[v] = k[1] < 0 ? Math.min(a[v], b[v]) - 0.48 : Math.max(a[v], b[v]) + 0.48;
            return p;
        }).map(page);
        polygon(ctx, corners);
        ctx.setLineDash([]);
        ctx.strokeStyle = palette.halo;
        ctx.lineWidth = Math.max(3, unit * 0.22);
        ctx.stroke();
        ctx.strokeStyle = palette.arrow;
        ctx.lineWidth = Math.max(2, unit * 0.12);
        ctx.stroke();
    });

    // An arrow from where a lifted piece was up to where it has been put.
    if (scene.lift) {
        var lifted = blocks[1].centre;
        var from = [lifted[0] - scene.lift.offset[0], half + 0.12, lifted[2] - scene.lift.offset[2]];
        var to = [lifted[0], lifted[1] - 0.62, lifted[2]];
        arrow(ctx, [page(from), page(to)], Math.max(1.5, unit * 0.12), "end", palette);
    }

    (scene.arrows || []).forEach(function (a) {
        arrow(ctx, a.points.map(page), unit * a.width, a.heads, palette);
    });
}

// One end of the cube seen straight on, with its four sides folded out flat: the
// layer of each side next to that end, and the middle layer beyond it. From
// above (`scene.end` "U") the front is at the bottom. From underneath ("D") it
// is the cube tipped back to look: the front is at the top. Either way left and
// right are the learner's own.
function paintNet(ctx, width, height, scene, palette) {
    var end = scene.end === "D" ? -1 : 1;
    var fold = 0.18;
    var span = 7 + 2 * fold + 0.5;
    var unit = Math.min(width, height) / span;
    var cx = width / 2, cy = height / 2;

    function place(s) {
        var x = s.pos[0], y = s.pos[1] * end, z = s.pos[2] * end;
        var out = 2 + fold + (1 - y);  // how far out a side's sticker lies
        if (s.face === scene.end)
            return [x, z];
        if (y < 0 || s.face === "U" || s.face === "D")
            return null;
        if (s.face === "F")
            return [x, out * end];
        if (s.face === "B")
            return [x, -out * end];
        if (s.face === "R")
            return [out, z];
        return [-out, z];
    }
    function rect(x, y, w, h) {
        ctx.beginPath();
        ctx.rect(cx + x * unit, cy + y * unit, w * unit, h * unit);
    }

    ctx.setLineDash([]);
    ctx.fillStyle = palette.body;
    // The plastic: the end, and a flap on each side.
    [[-1.5, -1.5, 3, 3], [-1.5, 1.5 + fold, 3, 2], [-1.5, -3.5 - fold, 3, 2],
     [1.5 + fold, -1.5, 2, 3], [-3.5 - fold, -1.5, 2, 3]].forEach(function (r) {
        rect(r[0], r[1], r[2], r[3]);
        ctx.fill();
        ctx.strokeStyle = palette.edge;
        ctx.lineWidth = Math.max(1, unit * 0.07);
        ctx.stroke();
    });
    scene.stickers.forEach(function (s) {
        var p = place(s);
        if (p === null)
            return;
        rect(p[0] - 0.425, p[1] - 0.425, 0.85, 0.85);
        ctx.fillStyle = s.look === "grey" ? palette.grey : palette[s.colour];
        ctx.fill();
        if (showsItsColour(s)) {
            var x0 = cx + (p[0] - 0.425) * unit, x1 = cx + (p[0] + 0.425) * unit;
            var y0 = cy + (p[1] - 0.425) * unit, y1 = cy + (p[1] + 0.425) * unit;
            mark(ctx, [[x0, y0], [x1, y0], [x1, y1], [x0, y1]], s.colour, palette);
        }
    });

    // A frame round each side's pair that matches.
    var below = [-0.58, 1.5 + fold - 0.08, 1.16, 2.16];
    var above = [-0.58, -3.5 - fold - 0.08, 1.16, 2.16];
    var frames = { F: end > 0 ? below : above, B: end > 0 ? above : below,
                   R: [1.5 + fold - 0.08, -0.58, 2.16, 1.16], L: [-3.5 - fold - 0.08, -0.58, 2.16, 1.16] };
    (scene.matched || []).forEach(function (side) {
        var f = frames[side];
        rect(f[0], f[1], f[2], f[3]);
        ctx.strokeStyle = palette.halo;
        ctx.lineWidth = unit * 0.34;
        ctx.stroke();
        ctx.strokeStyle = palette.arrow;
        ctx.lineWidth = unit * 0.2;
        ctx.stroke();
    });
}
