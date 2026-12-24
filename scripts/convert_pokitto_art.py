#!/usr/bin/env python3
"""Makes the first art/*.png from the Pokitto originals (original/src/images).

    python3 scripts/convert_pokitto_art.py [--force] [Name ...]

The Pokitto ran O.B.S. in its 110 x 88 mode, so the pictures are already at
CHGame's scale and are kept pixel for pixel. Font.png is the Pokitto
library's fontTiny, the lettering of the story and the high scores.

It reads the Pokitto's .h files (exact palette indices, colour 14 = clear)
and writes indexed PNGs in the game's palette (scripts/make_art.py's PAL,
where the Pokitto's 14 and 15 change places: 15 is clear).

The Splash_*.png pictures are Regicide's (Regicide_CH/art), copied as they are.

A PNG already in art/ is left alone, so your edits are safe, unless you
name it or pass --force. Then run python3 scripts/make_art.py.
"""
import re
import sys
from pathlib import Path

from PIL import Image

ROOT = Path(__file__).resolve().parent.parent
SRC = ROOT / "original" / "src" / "images"
ART = ROOT / "art"

sys.path.insert(0, str(ROOT / "scripts"))
from make_art import PAL, CLEAR, FONT, FONT_COLS, FONT_FIRST, FONT_LAST, CELL_W, CELL_H  # noqa: E402

# art name: the Pokitto image it comes from (under original/src/images).
SOURCES = {
    **{n: f"game/{n}" for n in ("PlayerShip", "ShipParticle_00", "ShipParticle_01", "Enemy", "Bullet", "BossBullet",
                                "BigAsteroid_00", "BigAsteroid_01", "SmallAsteroid", "GetHealth_00", "GetHealth_01",
                                "Shield", "BossWarning")},
    **{f"Hit_{i:02d}": f"puffs/Hit_{i:02d}" for i in range(6)},
    **{f"Hit360_{i:02d}": f"puffs/Hit360_{i:02d}" for i in range(7)},
    **{f"Muzzle_{i:02d}": f"puffs/Muzzle_{i:02d}" for i in range(3)},
    **{f"Boss_Green_{i:02d}": f"boss/green/Boss_Green_{i:02d}" for i in range(4)},
    **{f"Boss_Blue_{i:02d}": f"boss/blue/Boss_Blue_{i:02d}" for i in range(4)},
    "Boss_Red": "boss/Boss_04_Red",
    "Boss_Health": "boss/Boss_Health",
    **{f"Number_{i}": f"numbers/Number_{i}" for i in range(10)},
    "Title": "title/Title",
    "Scenario": "title/Scenario",
    "HighScore": "title/HighScore",
    **{f"Sound_{k}": f"controls/Sound_{k}_White" for k in ("Both", "Music", "SFX", "None")},
    FONT: None,
}

# The Pokitto library's fontTiny, space to z: each character's columns, top row = bit 0.
FONT_TINY = [
    [], [0x2E], [0x03, 0x00, 0x03], [0x14, 0x3E, 0x14, 0x3E, 0x14],
    [0x24, 0x2A, 0x7F, 0x2A, 0x12], [0x32, 0x08, 0x26], [0x14, 0x2A, 0x3A, 0x28], [0x03],
    [0x3E, 0x41], [0x41, 0x3E], [0x0A, 0x04, 0x0A], [0x08, 0x1C, 0x08],
    [0x40, 0x20], [0x08, 0x08, 0x08], [0x20], [0x30, 0x08, 0x06],
    [0x1C, 0x22, 0x22, 0x1C], [0x04, 0x3E], [0x24, 0x32, 0x2A, 0x24], [0x22, 0x2A, 0x2A, 0x14],
    [0x18, 0x14, 0x3E, 0x10], [0x2E, 0x2A, 0x2A, 0x12], [0x1C, 0x2A, 0x2A, 0x10], [0x02, 0x32, 0x0A, 0x06],
    [0x14, 0x2A, 0x2A, 0x14], [0x04, 0x2A, 0x2A, 0x1C], [0x28], [0x40, 0x28],
    [0x08, 0x14], [0x14, 0x14, 0x14], [0x14, 0x08], [0x02, 0x2A, 0x0A, 0x04],
    [0x3C, 0x42, 0x5A, 0x5C], [0x3C, 0x0A, 0x0A, 0x3C], [0x3E, 0x2A, 0x2A, 0x14], [0x1C, 0x22, 0x22],
    [0x3E, 0x22, 0x22, 0x1C], [0x3E, 0x2A, 0x22], [0x3E, 0x0A, 0x0A], [0x1C, 0x22, 0x2A, 0x3A],
    [0x3E, 0x08, 0x08, 0x3E], [0x22, 0x3E, 0x22], [0x10, 0x22, 0x22, 0x1E], [0x3E, 0x08, 0x14, 0x22],
    [0x3E, 0x20, 0x20], [0x3E, 0x04, 0x08, 0x04, 0x3E], [0x3E, 0x04, 0x08, 0x3E], [0x1C, 0x22, 0x22, 0x1C],
    [0x3E, 0x0A, 0x0A, 0x04], [0x1C, 0x22, 0x22, 0x5C], [0x3E, 0x12, 0x12, 0x2C], [0x24, 0x2A, 0x2A, 0x12],
    [0x02, 0x3E, 0x02], [0x1E, 0x20, 0x20, 0x1E], [0x1E, 0x20, 0x18, 0x06], [0x1E, 0x20, 0x18, 0x20, 0x1E],
    [0x36, 0x08, 0x08, 0x36], [0x06, 0x28, 0x28, 0x1E], [0x32, 0x2A, 0x26], [0x7E, 0x42],
    [0x06, 0x08, 0x30], [0x42, 0x7E], [0x04, 0x02, 0x04], [0x40, 0x40, 0x40, 0x40, 0x40],
    [0x02, 0x04], [0x18, 0x24, 0x14, 0x3C], [0x3E, 0x24, 0x24, 0x18], [0x18, 0x24, 0x24, 0x24],
    [0x18, 0x24, 0x24, 0x3E], [0x18, 0x34, 0x2C, 0x08], [0x08, 0x3C, 0x0A], [0x18, 0xA4, 0xA4, 0x7C],
    [0x3E, 0x04, 0x04, 0x38], [0x3A], [0x80, 0x7A], [0x3E, 0x10, 0x18, 0x24],
    [0x3E], [0x3C, 0x04, 0x38, 0x04, 0x38], [0x3C, 0x08, 0x04, 0x38], [0x18, 0x24, 0x24, 0x18],
    [0x7C, 0x24, 0x24, 0x18], [0x18, 0x24, 0x24, 0x7C], [0x3C, 0x08, 0x04], [0x28, 0x2C, 0x34, 0x14],
    [0x04, 0x1E, 0x24], [0x1C, 0x20, 0x20, 0x1C], [0x1C, 0x20, 0x10, 0x0C], [0x1C, 0x20, 0x18, 0x20, 0x1C],
    [0x24, 0x18, 0x24], [0x1C, 0xA0, 0xA0, 0x7C], [0x24, 0x34, 0x2C, 0x24],
]


def read_h(name):
    """A Pokitto image (w, h, then 4 bpp rows, high nibble first) as rows of game colours."""
    path = SRC / f"{name}.h"
    if not path.exists():
        sys.exit(f"no {path.relative_to(ROOT)}")
    text = path.read_text()
    body = text[text.index("{") + 1:text.rindex("}")]
    nums = [int(v, 0) for v in re.findall(r"0x[0-9a-fA-F]+|\b\d+\b", body)]
    w, h, data = nums[0], nums[1], nums[2:]
    stride = (w + 1) // 2
    swap = {14: CLEAR, 15: 14}               # the Pokitto's clear 14, and its 15 (peach) as 14
    rows = []
    for y in range(h):
        row = []
        for x in range(w):
            b = data[y * stride + x // 2]
            c = b >> 4 if x % 2 == 0 else b & 15
            row.append(swap.get(c, c))
        rows.append(row)
    return rows


def font():
    """A sheet of cells, FONT_COLS across: the characters in white on clear."""
    n = FONT_LAST - FONT_FIRST + 1
    px = [[CLEAR] * (FONT_COLS * CELL_W) for _ in range(-(-n // FONT_COLS) * CELL_H)]
    for i, cols in enumerate(FONT_TINY[:n]):
        ox, oy = i % FONT_COLS * CELL_W, i // FONT_COLS * CELL_H
        for x, bits in enumerate(cols):
            for y in range(CELL_H):
                if bits >> y & 1:
                    px[oy + y][ox + x] = 7
    return px


def save(name, px):
    im = Image.new("P", (len(px[0]), len(px)))
    flat = [c for p in PAL for c in p]
    im.putpalette(flat + [0] * (768 - len(flat)))
    im.putdata([c for row in px for c in row])
    im.save(ART / f"{name}.png", transparency=CLEAR)


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    force = "--force" in sys.argv
    names = args or list(SOURCES)
    ART.mkdir(exist_ok=True)
    made = kept = 0
    for name in names:
        if name not in SOURCES:
            sys.exit(f"{name}: not one of the converted images")
        if (ART / f"{name}.png").exists() and not (force or args):
            kept += 1
            continue
        save(name, font() if name == FONT else read_h(SOURCES[name]))
        made += 1
    print(f"{made} written, {kept} already in art/ (kept)")


if __name__ == "__main__":
    main()
