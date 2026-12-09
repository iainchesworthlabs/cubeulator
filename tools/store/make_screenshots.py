#!/usr/bin/env python3
# SPDX-FileCopyrightText: 2026 Iain Chesworth
# SPDX-License-Identifier: GPL-3.0-or-later
"""Compose the App Store screenshots from a run of the screenshot tour.

    python tools/store/make_screenshots.py <tour screens folder> [--out docs/store/screenshots]

<tour screens folder> is `<build>/system-test-output/tour/narrow/screens` (or wherever
CUBE_SYSTEM_TEST_OUT pointed): the folder with `launch-narrow-light.png` and the rest.
To get pictures sharp enough to be shrunk to the store's size, run the tour at three
times the scale (a Windows build of `cube_system_tests`, from a shell with Qt's bin
folder on PATH), which grabs the 390 x 844 window as 1170 x 2532:

    set QT_SCALE_FACTOR=3
    ctest --test-dir <build> -R system.tour.narrow

(The tour's one timing check, the "Cube read" headline turning green within a second,
can fail at that scale; every picture is still written.) Then run this script on
`<build>/system-test-output/tour/narrow/screens`.

Each picture follows docs/design/identity/README.md, "Store screenshots": the caption
in the `title` style (Archivo ExtraBold), the screen under it with a rule round it,
all on the theme's `paper`.
No device frame, no gradient, no hand. The captions are `store.caption.1` to
`store.caption.6` of docs/design/strings.json, so they cannot drift from the app's
own words. Only the standard library and Pillow are needed.

The App Store takes PNG without an alpha channel. 1320 x 2868 is the 6.9-inch
iPhone, the size Apple asks for first and the only set made by default (Apple scales it
down for smaller phones); `--sizes 6.7` also makes the 1290 x 2796 6.7-inch set.
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parent.parent.parent
TOKENS = json.loads((ROOT / "docs/design/tokens.json").read_text(encoding="utf-8"))["color"]
STRINGS = json.loads((ROOT / "docs/design/strings.json").read_text(encoding="utf-8"))
FONT = ROOT / "src/app/qt/fonts/Archivo-ExtraBold.ttf"

# (number, tour picture, theme). The theme picks the paper and the ink round the picture.
# The number is the caption's (`store.caption.<number>`). There is no number 5: its caption,
# "Colours you can tell apart", is about the marks on the cube colours in the dark theme, and
# the tour's dark solve picture shows plain stickers. Put it back (as 5, "solve-start-narrow-dark")
# once the tour shows the marks.
SHOTS = [
    (1, "launch-narrow-light", "light"),
    (2, "scan-reading-narrow-light", "light"),
    (3, "solve-start-narrow-light", "light"),
    (4, "solution-start-narrow-light", "light"),
    (6, "complete-narrow-light", "light"),
]

SIZES = {"6.9": (1320, 2868), "6.7": (1290, 2796)}
DEFAULT_SIZES = ["6.9"]  # Apple scales this set down for every smaller iPhone


def caption(number: int) -> str:
    return STRINGS[f"store.caption.{number}"][0]


def fit_text(draw, text, max_width, size):
    """One line if the caption fits at 62 % of `size` or more, else two lines of near-equal length."""
    floor = round(size * 0.62)
    for px in range(size, floor - 1, -2):
        font = ImageFont.truetype(str(FONT), px)
        if draw.textlength(text, font=font) <= max_width:
            return font, [text]
    words = text.split()
    best = None
    for i in range(1, len(words)):
        lines = [" ".join(words[:i]), " ".join(words[i:])]
        widest = max(draw.textlength(t, font=ImageFont.truetype(str(FONT), floor)) for t in lines)
        if best is None or widest < best[0]:
            best = (widest, lines)
    lines = best[1]
    for px in range(floor, 10, -2):
        font = ImageFont.truetype(str(FONT), px)
        if all(draw.textlength(t, font=font) <= max_width for t in lines):
            return font, lines
    raise ValueError(f"caption does not fit: {text!r}")


def compose(picture: Path, number: int, theme: str, size: tuple[int, int]) -> Image.Image:
    width, height = size
    paper = TOKENS["paper"][theme]
    ink = TOKENS["ink"][theme]
    canvas = Image.new("RGB", size, paper)
    draw = ImageDraw.Draw(canvas)

    margin = round(width * 0.07)
    font, lines = fit_text(draw, caption(number), width - 2 * margin, round(width * 0.075))
    leading = round(font.size * 1.12)
    top = round(height * 0.04)
    for i, text in enumerate(lines):
        w = draw.textlength(text, font=font)
        draw.text(((width - w) / 2, top + i * leading), text, font=font, fill=ink)
    text_bottom = top + len(lines) * leading

    screen = Image.open(picture).convert("RGB")
    rule = max(2, round(width * 0.003))
    avail_h = height - (text_bottom + round(height * 0.025)) - margin
    avail_w = width - 2 * margin
    scale = min(avail_w / screen.width, avail_h / screen.height)
    shown = screen.resize((round(screen.width * scale), round(screen.height * scale)), Image.LANCZOS)
    x = (width - shown.width) // 2
    y = text_bottom + round(height * 0.025)
    draw.rectangle([x - rule, y - rule, x + shown.width + rule - 1, y + shown.height + rule - 1], fill=ink)
    canvas.paste(shown, (x, y))
    return canvas


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("screens", type=Path, help="the tour's narrow screens folder")
    parser.add_argument("--out", type=Path, default=ROOT / "docs/store/screenshots")
    parser.add_argument("--sizes", nargs="+", default=DEFAULT_SIZES, choices=list(SIZES))
    args = parser.parse_args()

    missing = [name for _, name, _ in SHOTS if not (args.screens / f"{name}.png").exists()]
    if missing:
        print("missing from the tour: " + ", ".join(missing), file=sys.stderr)
        return 1
    for label in args.sizes:
        out = args.out / f"iphone-{label}"
        out.mkdir(parents=True, exist_ok=True)
        for number, name, theme in SHOTS:
            image = compose(args.screens / f"{name}.png", number, theme, SIZES[label])
            target = out / f"{number:02d}-{name.replace('-narrow', '')}.png"
            image.save(target, "PNG", optimize=True)
            print(f"{target.relative_to(ROOT) if target.is_relative_to(ROOT) else target}  {image.width}x{image.height}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
