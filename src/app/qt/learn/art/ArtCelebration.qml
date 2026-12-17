// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator
import "art_cube.js" as Cube

// The two celebrations: a tick in a burst of little squares for a lesson, and a
// solved cube wearing a crown for a whole course. The pieces fly out once as it
// appears; with reduced motion it is the still picture from the start.
Canvas {
    id: root

    // The bigger one, for finishing a course, and the cube it was.
    property bool course: false
    property int cubeSize: 3

    // 0 as the pieces set off, 1 when they have landed.
    property real progress: 1

    readonly property var colours: [Theme.faceD, Theme.faceF, Theme.faceL, Theme.faceB, Theme.faceR]
    readonly property bool dark: Theme.effectiveDark
    // A shape on each sticker of the cube, where the device asks for one (ColourMark).
    readonly property bool marks: Theme.colourMarks

    onCourseChanged: requestPaint()
    onCubeSizeChanged: requestPaint()
    onProgressChanged: requestPaint()
    onDarkChanged: requestPaint()
    onMarksChanged: requestPaint()
    onWidthChanged: requestPaint()
    onHeightChanged: requestPaint()

    Component.onCompleted: {
        if (!Theme.reducedMotion)
            burst.start();
    }
    NumberAnimation {
        id: burst
        target: root
        property: "progress"
        from: 0
        to: 1
        duration: root.course ? 1100 : 700
        easing.type: Easing.OutCubic
    }

    onPaint: {
        const ctx = getContext("2d");
        ctx.reset();
        ctx.clearRect(0, 0, width, height);
        const side = Math.min(width, height);
        if (side <= 0)
            return;
        // Everything below is drawn in a square 100 across, in the middle.
        ctx.translate((width - side) / 2, (height - side) / 2);
        ctx.scale(side / 100, side / 100);
        const t = root.progress;
        if (root.course)
            drawCourse(ctx, t);
        else
            drawLesson(ctx, t);
    }

    function poly(ctx, points) {
        ctx.beginPath();
        ctx.moveTo(points[0][0], points[0][1]);
        for (let i = 1; i < points.length; ++i)
            ctx.lineTo(points[i][0], points[i][1]);
        ctx.closePath();
    }

    // A square of confetti, `size` across, tilted by `tilt` degrees.
    function confetti(ctx, x, y, size, tilt, colour) {
        const a = tilt * Math.PI / 180;
        const c = Math.cos(a) * size / 2, s = Math.sin(a) * size / 2;
        poly(ctx, [[x - c + s, y - s - c], [x + c + s, y + s - c], [x + c - s, y + s + c], [x - c - s, y - s + c]]);
        ctx.fillStyle = colour;
        ctx.fill();
    }

    // A strip of streamer: a short thick line.
    function streamer(ctx, x, y, angle, length, colour) {
        const a = angle * Math.PI / 180;
        ctx.beginPath();
        ctx.moveTo(x, y);
        ctx.lineTo(x + Math.cos(a) * length, y + Math.sin(a) * length);
        ctx.strokeStyle = colour;
        ctx.lineWidth = 2.6;
        ctx.lineCap = "round";
        ctx.stroke();
    }

    function drawLesson(ctx, t) {
        const colours = root.colours;
        // Around the tick: squares far out and streamers closer in.
        for (let i = 0; i < 10; ++i) {
            const angle = (i * 36 - 90 + 18) * Math.PI / 180;
            const far = (i % 2 === 0 ? 42 : 37) * (0.4 + 0.6 * t);
            confetti(ctx, 50 + Math.cos(angle) * far, 50 + Math.sin(angle) * far,
                     i % 2 === 0 ? 8 : 6, i * 31 + 90 * t, colours[i % colours.length]);
        }
        for (let j = 0; j < 5; ++j) {
            const degrees = j * 72 - 90;
            const near = 31 + 5 * t;
            const a = degrees * Math.PI / 180;
            streamer(ctx, 50 + Math.cos(a) * near, 50 + Math.sin(a) * near, degrees, 8 * t,
                     colours[(j + 2) % colours.length]);
        }
        const r = 27 * (0.7 + 0.3 * t);
        ctx.beginPath();
        ctx.arc(50, 50, r, 0, 2 * Math.PI, false);
        ctx.fillStyle = Theme.detected;
        ctx.fill();
        ctx.beginPath();
        ctx.moveTo(50 - r * 0.5, 50 + r * 0.02);
        ctx.lineTo(50 - r * 0.12, 50 + r * 0.38);
        ctx.lineTo(50 + r * 0.52, 50 - r * 0.32);
        ctx.strokeStyle = "#FFFFFF";
        ctx.lineWidth = r * 0.24;
        ctx.lineCap = "round";
        ctx.lineJoin = "round";
        ctx.stroke();
    }

    function drawCourse(ctx, t) {
        const colours = root.colours;
        // Rays behind, flat wedges of yellow.
        ctx.fillStyle = Theme.faceD;
        ctx.globalAlpha = root.dark ? 0.28 : 0.45;
        for (let i = 0; i < 12; ++i) {
            const a = (i * 30 - 90) * Math.PI / 180;
            const wide = 7 * Math.PI / 180;
            // Short enough that none runs off the bottom of the square.
            const long = 24 + 18.5 * t;
            poly(ctx, [[50, 57], [50 + Math.cos(a - wide) * long, 57 + Math.sin(a - wide) * long],
                       [50 + Math.cos(a + wide) * long, 57 + Math.sin(a + wide) * long]]);
            ctx.fill();
        }
        ctx.globalAlpha = 1;

        const spots = [[10, 18, 7], [24, 6, 5], [88, 14, 7], [75, 5, 4.5], [6, 48, 5], [94, 45, 6],
                       [12, 80, 7], [90, 78, 5], [26, 93, 4.5], [74, 94, 6.5], [17, 34, 3.5], [84, 31, 3.5]];
        for (let k = 0; k < spots.length; ++k) {
            const x = 50 + (spots[k][0] - 50) * (0.35 + 0.65 * t);
            const y = 55 + (spots[k][1] - 55) * (0.35 + 0.65 * t);
            confetti(ctx, x, y, spots[k][2], k * 47 + 120 * t, colours[k % colours.length]);
        }

        // The solved cube.
        ctx.save();
        const grow = 0.75 + 0.25 * t;
        ctx.translate(50 - 27 * grow, 63 - 29 * grow);
        const cube = { size: root.cubeSize, view: { yaw: -45, pitch: 30 }, stickers: Cube.solved(root.cubeSize),
                       arrows: [], margin: 0.05 };
        const palette = {
            "Yellow": Theme.faceD, "White": Theme.faceU, "Green": Theme.faceF, "Blue": Theme.faceB,
            "Orange": Theme.faceL, "Red": Theme.faceR,
            "body": root.dark ? "#0E0D0D" : "#201E1D", "edge": root.dark ? "#8C8988" : "#201E1D",
            "marks": root.marks
        };
        Cube.paintCube(ctx, 54 * grow, 58 * grow, cube, palette);
        ctx.restore();

        // The crown, dropping on to it.
        const lift = (1 - t) * -14;
        ctx.save();
        ctx.translate(0, lift);
        poly(ctx, [[33, 35], [30, 13], [41, 22], [50, 7], [59, 22], [70, 13], [67, 35]]);
        ctx.fillStyle = Theme.faceD;
        ctx.fill();
        ctx.strokeStyle = Theme.ink;
        ctx.lineWidth = 2;
        ctx.lineJoin = "round";
        ctx.stroke();
        const jewels = [[30, 12.5, Theme.faceR], [50, 6.5, Theme.faceB], [70, 12.5, Theme.faceR]];
        for (let j = 0; j < jewels.length; ++j) {
            ctx.beginPath();
            ctx.arc(jewels[j][0], jewels[j][1], 3.6, 0, 2 * Math.PI, false);
            ctx.fillStyle = jewels[j][2];
            ctx.fill();
            ctx.stroke();
        }
        confetti(ctx, 41, 29, 5, 45, Theme.faceF);
        confetti(ctx, 50, 29, 6, 45, Theme.faceR);
        confetti(ctx, 59, 29, 5, 45, Theme.faceF);
        ctx.restore();
    }
}
