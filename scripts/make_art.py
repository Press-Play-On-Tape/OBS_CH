#!/usr/bin/env python3
"""Builds src/images/Sprites.h and Sprites.cpp, the art of OBS on CHGame.

    python3 scripts/make_art.py            (from the sketch folder)

Every sprite is a PNG in art/, named as the game names it (art/Title.png is
Images::Title), drawn at the size it appears on the 128 x 128 screen. Edit
them freely and run this again. A PNG may be indexed in the game's palette
(PAL below, index 15 = clear: what scripts/convert_pokitto_art.py writes) or
RGB(A): RGB(A) colours go to the nearest palette colour, and see-through
pixels, or magenta (255, 0, 255), to clear.

The splash screen's pictures (art/Splash_*.png, Scrambler's: the Press
Play On Tape splash of the CHGame ports) are drawn in a palette of their own, SPLASH_PAL, which
the game loads while it shows them (OBS_CH.ino). The arrays the game
indexes (Images::BigAsteroid[] ...) are in src/images/Images.cpp, by hand.

art/sheet.png is a preview of them all, 4x.

Each sprite is in CHGame's span4 format (gfx_sprite4: w, h, then each row's
runs, colour 15 = clear).
"""

import sys
from pathlib import Path

from PIL import Image

ROOT = Path(__file__).resolve().parent.parent
ART = ROOT / "art"
OUT = ROOT / "src" / "images"
SHEET = "sheet.png"

CLEAR = 15

# art/Font.png: the lettering, one character to a 6 x 8 cell, 16 cells to a row,
# from the space to z. Any pixel that is not clear or black is ink.
FONT = "Font"
FONT_COLS, CELL_W, CELL_H = 16, 6, 8
FONT_FIRST, FONT_LAST = ord(" "), ord("z")

# The game's palette: the Pokitto's palettePico (PICO-8's colours), with 14 and
# 15 changed places: 15 is clear here (the Pokitto's clear was 14), so the
# Pokitto's 15, peach, is 14. The same colours as Palettes::Game in src/utils/Palettes.h.
PAL = [(0, 0, 0), (29, 43, 83), (126, 37, 83), (0, 135, 81), (171, 82, 54), (95, 87, 79), (194, 195, 199),
       (255, 241, 232), (255, 0, 77), (255, 163, 0), (255, 236, 39), (0, 228, 54), (41, 173, 255),
       (131, 118, 156), (255, 204, 170), (255, 0, 255)]

# The splash screen's own colours (Scrambler's, from Dark Trails), as Palettes::Splash.
SPLASH_PAL = [(0, 0, 0), (255, 255, 255), (0, 0, 255), (37, 155, 255), (251, 0, 61), (253, 146, 9),
              (255, 255, 10), (15, 119, 64)] + [(0, 0, 0)] * 7 + [(255, 0, 255)]


def palette_of(name):
    return SPLASH_PAL if name.startswith("Splash_") else PAL


def load_png(path, pal):
    im = Image.open(path)
    if im.mode == "P":
        p = im.getpalette() or []
        if len(p) >= 45 and [tuple(p[i * 3:i * 3 + 3]) for i in range(15)] == pal[:15]:
            return [[im.getpixel((x, y)) & 15 for x in range(im.width)] for y in range(im.height)]
    im = im.convert("RGBA")
    cache = {}

    def colour(p):
        if p not in cache:
            # The nearest of all 16, so a near-magenta (an editor's colour management
            # can turn #FF00FF into #FB00FF) is still clear.
            if p[3] < 128:
                cache[p] = CLEAR
            else:
                cache[p] = min(range(16), key=lambda i: sum((a - b) ** 2 for a, b in zip(p[:3], pal[i])))
        return cache[p]
    return [[colour(im.getpixel((x, y))) for x in range(im.width)] for y in range(im.height)]


def span4(pixels):
    """w, h, then per row: the number of runs, then each run as (length - 1) << 4 | colour."""
    h = len(pixels)
    w = len(pixels[0]) if h else 0
    out = [w, h]
    for row in pixels:
        row = list(row)
        while row and row[-1] == CLEAR:
            row.pop()
        runs = []
        i = 0
        while i < len(row):
            c = row[i]
            n = 1
            while i + n < len(row) and row[i + n] == c and n < 16:
                n += 1
            runs.append(((n - 1) << 4) | c)
            i += n
        out.append(len(runs))
        out += runs
    return out


def font_glyphs(pixels):
    """For each character: its width, then 5 columns (bit 0 = the top row)."""
    rows = -(-(FONT_LAST - FONT_FIRST + 1) // FONT_COLS)
    if len(pixels) != rows * CELL_H or len(pixels[0]) != FONT_COLS * CELL_W:
        sys.exit(f"Font.png must be {FONT_COLS * CELL_W} x {rows * CELL_H}")
    out = []
    for i in range(FONT_LAST - FONT_FIRST + 1):
        ox, oy = i % FONT_COLS * CELL_W, i // FONT_COLS * CELL_H
        cols = [sum((pixels[oy + y][ox + x] not in (0, CLEAR)) << y for y in range(CELL_H)) for x in range(5)]
        width = max((x + 1 for x in range(5) if cols[x]), default=3)      # the space: 3
        out += [width] + cols
    return out


def c_bytes(data, per_line=24):
    return "\n".join("    " + ", ".join(f"0x{b:02x}" for b in data[i:i + per_line]) + ","
                     for i in range(0, len(data), per_line))


def main():
    pngs = sorted(p for p in ART.glob("*.png") if p.name != SHEET)
    skipped = [p.name for p in pngs if not p.stem.isidentifier()]
    if skipped:
        print("skipped (not a C name): " + ", ".join(skipped))
    pngs = [p for p in pngs if p.stem.isidentifier()]
    if not pngs:
        sys.exit("no PNGs in art/")

    sprites = [(p.stem, load_png(p, palette_of(p.stem))) for p in pngs]

    h = ["// Generated by scripts/make_art.py from art/*.png: do not edit.", "", "#pragma once", "",
         "#include <stdint.h>", "", "namespace Images {", ""]
    cpp = ["// Generated by scripts/make_art.py from art/*.png: do not edit.", "", '#include "Sprites.h"', "",
           "namespace Images {", ""]
    total = 0
    for name, px in sprites:
        data = font_glyphs(px) if name == FONT else span4(px)
        total += len(data)
        h.append(f"    extern const uint8_t {name}[];{' ' * max(1, 28 - len(name))}// {len(px[0])} x {len(px)}")
        cpp.append(f"const uint8_t {name}[] = {{\n{c_bytes(data)}\n}};\n")
    h += ["", "}", ""]
    cpp += ["}", ""]

    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "Sprites.h").write_text("\n".join(h))
    (OUT / "Sprites.cpp").write_text("\n".join(cpp))

    # A sheet of every sprite, 4x, on grey, to look at.
    x = y = rowh = 0
    W = 260
    place = []
    for name, px in sprites:
        w, hh = len(px[0]), len(px)
        if x + w > W:
            x, y, rowh = 0, y + rowh + 3, 0
        place.append((name, px, x, y))
        x += w + 3
        rowh = max(rowh, hh)
    sheet = Image.new("RGB", (W, y + rowh), (90, 90, 90))
    for name, px, ox, oy in place:
        pal = palette_of(name)
        for yy, row in enumerate(px):
            for xx, c in enumerate(row):
                if c != CLEAR:
                    sheet.putpixel((ox + xx, oy + yy), pal[c])
    sheet.resize((sheet.width * 4, sheet.height * 4), Image.NEAREST).save(ART / SHEET)
    print(f"{len(sprites)} sprites, {total} bytes. Sheet: {(ART / SHEET).relative_to(ROOT)}")


if __name__ == "__main__":
    main()
