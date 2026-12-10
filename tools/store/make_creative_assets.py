#!/usr/bin/env python3
# SPDX-FileCopyrightText: 2026 Iain Chesworth
# SPDX-License-Identifier: GPL-3.0-or-later
"""Draw the App Store's creative assets: the product page header and the search results image.

    python tools/store/make_creative_assets.py <tour narrow screens folder> [--out docs/store/creative]

The header is drawn here: a mixed-up cube, the icon's cube part-way through a turn, a solved
one. The search results image shows the app at work, cut out of the screenshot tour's phone
pictures (see make_screenshots.py for how to take them): a side being read by the camera, and
the cube the app then walks you through.

Neither has any words in it, so neither needs translating; Apple asks for the wording of an
asset to be in each language, and forbids prices, "Free" among them. What matters is kept
inside Apple's "art safe area" of each template; the rest may be cut off on some devices:

    https://developer.apple.com/help/app-store-connect/reference/app-information/creative-assets-specifications/

Only the standard library and Pillow are needed.
"""
from __future__ import annotations

import argparse
import json
import math
import re
import sys
from pathlib import Path

from PIL import Image, ImageChops, ImageDraw

ROOT = Path(__file__).resolve().parent.parent.parent
sys.path.insert(0, str(ROOT / "docs/design/tools"))
import make_icon  # noqa: E402

TOKENS = json.loads((ROOT / "docs/design/tokens.json").read_text(encoding="utf-8"))
PAPER = TOKENS["color"]["paper"]["light"]
INK = TOKENS["color"]["ink"]["light"]
ACCENT = TOKENS["color"]["accent"]["light"]
CUBE = {name: value["value"] for name, value in TOKENS["cube"].items() if isinstance(value, dict)}

# name: (size, art safe area as left, top, width, height), from Apple's templates.
HEADER = ((3840, 1646), (1097, 493, 1646, 661))
SEARCH = ((3840, 2560), (836, 765, 2168, 1030))
OVERSAMPLE = 2  # drawn at twice the size and shrunk, for smooth edges


class Canvas:
    def __init__(self, size):
        self.size = size
        self.image = Image.new("RGB", (size[0] * OVERSAMPLE, size[1] * OVERSAMPLE), PAPER)
        self.draw = ImageDraw.Draw(self.image)

    def points(self, points):
        return [(x * OVERSAMPLE, y * OVERSAMPLE) for x, y in points]

    def line(self, points, colour, width):
        scaled = self.points(points)
        w = max(1, round(width * OVERSAMPLE))
        self.draw.line(scaled, fill=colour, width=w, joint="curve")
        for x, y in (scaled[0], scaled[-1]):  # round ends
            self.draw.ellipse([x - w / 2, y - w / 2, x + w / 2, y + w / 2], fill=colour)

    def polygon(self, points, fill, width):
        self.draw.polygon(self.points(points), fill=fill)
        self.line(list(points) + [points[0], points[1]], INK, width)

    def paste(self, picture, left, top, width, height):
        resized = picture.resize((width * OVERSAMPLE, height * OVERSAMPLE), Image.LANCZOS)
        see_through = resized if resized.mode == "RGBA" else None
        self.image.paste(resized, (left * OVERSAMPLE, top * OVERSAMPLE), see_through)

    def finished(self):
        return self.image.resize(self.size, Image.LANCZOS)


def grid(canvas: Canvas, step: float):
    """The faint isometric paper the cubes are drawn on: filler, safe to lose at the edges."""
    width, height = canvas.size
    faint = tuple(
        round(p * 0.93 + i * 0.07)
        for p, i in zip(ImageDraw.ImageColor.getrgb(PAPER), ImageDraw.ImageColor.getrgb(INK))
    )
    slope = math.tan(math.radians(30))
    rise = width * slope
    n = int((height + rise) / step) + 2
    for k in range(-n, n):
        y = k * step
        canvas.line([(0, y), (width, y + rise)], faint, 2)
        canvas.line([(0, y + rise), (width, y)], faint, 2)


def stickered_cube(canvas: Canvas, cx: float, cy: float, u: float, top, left, right):
    """A cube in the icon's projection, with nine stickers on each of its three sides."""
    h = math.cos(math.radians(30)) * u

    def p(i, j, k):
        return (cx + (i - j) * h, cy - 3 * u + (i + j) * 0.5 * u + k * u)

    for n in range(9):
        a, b = n % 3, n // 3
        canvas.polygon([p(a, b, 0), p(a + 1, b, 0), p(a + 1, b + 1, 0), p(a, b + 1, 0)], CUBE[top[n]], u * 0.09)
        canvas.polygon([p(a, 3, b), p(a + 1, 3, b), p(a + 1, 3, b + 1), p(a, 3, b + 1)], CUBE[left[n]], u * 0.09)
        canvas.polygon([p(3, 3 - a, b), p(3, 2 - a, b), p(3, 2 - a, b + 1), p(3, 3 - a, b + 1)], CUBE[right[n]], u * 0.09)
    for face in ([p(0, 0, 0), p(3, 0, 0), p(3, 3, 0), p(0, 3, 0)],
                 [p(0, 3, 0), p(3, 3, 0), p(3, 3, 3), p(0, 3, 3)],
                 [p(3, 3, 0), p(3, 0, 0), p(3, 0, 3), p(3, 3, 3)]):
        canvas.line(face + [face[0], face[1]], INK, u * 0.2)


def icon_cube(canvas: Canvas, cx: float, cy: float, size: float):
    """The app icon's own drawing, without its background."""
    svg = make_icon.icon(1024, background=False)
    k = size / 1024

    def place(x, y):
        return (cx + (float(x) - 512) * k, cy + (float(y) - 512) * k)

    for element in re.finditer(r"<(polygon|line) ([^>]*)/>", svg):
        kind = element.group(1)
        attrs = dict(re.findall(r'([\w-]+)="([^"]*)"', element.group(2)))
        width = float(attrs["stroke-width"]) * k
        if kind == "polygon":
            points = [place(*pair.split(",")) for pair in attrs["points"].split()]
            canvas.polygon(points, attrs["fill"], width)
        else:
            canvas.line([place(attrs["x1"], attrs["y1"]), place(attrs["x2"], attrs["y2"])], INK, width)


def arrow(canvas: Canvas, x0: float, x1: float, y: float, weight: float):
    head = weight * 2.4
    canvas.line([(x0, y), (x1 - head, y)], ACCENT, weight)
    canvas.draw.polygon(canvas.points([(x1 - head * 1.2, y - head), (x1, y), (x1 - head * 1.2, y + head)]), fill=ACCENT)


def header() -> Image.Image:
    size, (sx, sy, sw, sh) = HEADER
    canvas = Canvas(size)
    grid(canvas, 190)
    cx, cy = sx + sw / 2, sy + sh / 2

    mixed_top = ["white", "red", "green", "blue", "yellow", "orange", "green", "white", "red"]
    mixed_left = ["orange", "green", "yellow", "red", "blue", "white", "yellow", "orange", "blue"]
    mixed_right = ["red", "yellow", "blue", "white", "green", "red", "orange", "blue", "white"]
    side_u = 78
    reach = 1010  # centre to centre: the outer cubes may be cut off, the middle one never is
    stickered_cube(canvas, cx - reach, cy, side_u, mixed_top, mixed_left, mixed_right)
    stickered_cube(canvas, cx + reach, cy, side_u, ["red"] * 9, ["blue"] * 9, ["green"] * 9)
    icon_cube(canvas, cx, cy, sh * 1.24)  # the drawing fills three quarters of its square
    arrow(canvas, cx - 690, cx - 460, cy, 20)
    arrow(canvas, cx + 460, cx + 690, cy, 20)
    return canvas.finished()


def cut_out(picture: Image.Image, box) -> Image.Image:
    """What is inside `box` and is not its background, cut square with a little air.

    The background round it is made clear, so that what it is pasted on shows.
    """
    region = picture.crop(box)
    background = Image.new("RGB", region.size, region.getpixel((0, 0)))
    found = ImageChops.difference(region, background).convert("L").point(lambda v: 255 if v > 12 else 0).getbbox()
    if found is None:
        raise ValueError("nothing to cut out: the tour's picture is not what was expected")
    part = region.crop(found)
    side = round(max(part.size) * 1.02)
    square = Image.new("RGB", (side, side), region.getpixel((0, 0)))
    square.paste(part, ((side - part.width) // 2, (side - part.height) // 2))
    # Flooded from a corner, so that only the background round the edge goes: a pale
    # sticker inside the cube stays.
    marker = (255, 0, 255)
    flooded = square.copy()
    ImageDraw.floodfill(flooded, (0, 0), marker, thresh=12)
    solid = ImageChops.difference(flooded, Image.new("RGB", flooded.size, marker))
    square.putalpha(solid.convert("L").point(lambda v: 255 if v else 0))
    return square


def search(screens: Path) -> Image.Image:
    size, (sx, sy, sw, sh) = SEARCH
    canvas = Canvas(size)
    grid(canvas, 190)

    scan = Image.open(screens / "scan-reading-narrow-light.png").convert("RGB")
    solve = Image.open(screens / "solve-middle-narrow-light.png").convert("RGB")
    wide, tall = scan.size
    # The side the camera is reading: the black square in the middle of the picture,
    # found by its colour so that the room behind it is left out.
    middle = (round(wide * 0.10), round(tall * 0.22), round(wide * 0.90), round(tall * 0.62))
    dark = scan.crop(middle).convert("L").point(lambda v: 255 if v < 30 else 0).getbbox()
    if dark is None:
        raise ValueError("the scan picture has no cube side in the middle of it")
    face = scan.crop((middle[0] + dark[0], middle[1] + dark[1], middle[0] + dark[2], middle[1] + dark[3]))
    # The cube the solve screen draws, between the words above it and the buttons below.
    wide, tall = solve.size
    cube = cut_out(solve, (round(wide * 0.08), round(tall * 0.25), round(wide * 0.92), round(tall * 0.585)))

    cy = sy + sh // 2
    square = 880
    left, right = sx + 40, sx + sw - 40 - square
    top = cy - square // 2
    canvas.paste(face, left, top, square, square)
    canvas.paste(cube, right, top, square, square)
    # The corners of a viewfinder round what the camera is reading.
    out, arm = 56, 170
    for x, dx in ((left - out, 1), (left + square + out, -1)):
        for y, dy in ((top - out, 1), (top + square + out, -1)):
            canvas.line([(x + dx * arm, y), (x, y), (x, y + dy * arm)], ACCENT, 24)
    arrow(canvas, left + square + 100, right - 40, cy, 30)
    return canvas.finished()


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("screens", type=Path, help="the tour's narrow screens folder")
    parser.add_argument("--out", type=Path, default=ROOT / "docs/store/creative")
    args = parser.parse_args()

    missing = [n for n in ("scan-reading", "solve-middle") if not (args.screens / f"{n}-narrow-light.png").exists()]
    if missing:
        print("missing from the tour: " + ", ".join(missing), file=sys.stderr)
        return 1
    args.out.mkdir(parents=True, exist_ok=True)
    for name, image in (("product-page-header", header()), ("search-results", search(args.screens))):
        target = args.out / f"{name}.png"
        image.save(target, "PNG", optimize=True)
        print(f"{target.relative_to(ROOT) if target.is_relative_to(ROOT) else target}  {image.width}x{image.height}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
