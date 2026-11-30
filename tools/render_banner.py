#!/usr/bin/env python3
"""Rasterize the ANSI grid from `gen_banner` into assets/banner.png.

    gen_banner tools/monarch_256.rgb > banner.txt
    python tools/render_banner.py --in banner.txt --out assets/banner.png

Each character cell becomes a `cell_w` x `cell_h` rectangle; the 24-bit and
256-colour SGR sequences the port emits are resolved to RGB, and the Unicode
block elements are painted from a table (font coverage of U+2580..U+259F is
not reliable across platforms).
"""

from __future__ import annotations

import argparse
import sys

from PIL import Image, ImageDraw, ImageFont

BG = (33, 33, 33)
BORDER = (0x2E, 0x33, 0x36)
BORDER_W = 4
CELL_W = 14
CELL_H = 30
DEFAULT_FG = (229, 229, 229)

# Glyph size calibration: at 200 columns the reference render used a 117 px
# advance, i.e. 200 * 117 / 200 ... measured against the reference cell grid.
REF = 200
REF_ADV = 117
MARGIN = 12

FONT_CANDIDATES = ("CascadiaMono-Regular.ttf", "C:/Windows/Fonts/seguisym.ttf")

# cp -> ((left, top, right, bottom), ...) as fractions of the cell; the
# rectangles are inclusive on both ends.
BLOCKS = {
    0x2580: ((0, 0, 1, 0.5),),
    0x2581: ((0, 0.875, 1, 1),),
    0x2582: ((0, 0.75, 1, 1),),
    0x2583: ((0, 0.625, 1, 1),),
    0x2584: ((0, 0.5, 1, 1),),
    0x2585: ((0, 0.375, 1, 1),),
    0x2586: ((0, 0.25, 1, 1),),
    0x2587: ((0, 0.125, 1, 1),),
    0x2588: ((0, 0, 1, 1),),
    0x2589: ((0, 0, 0.875, 1),),
    0x258A: ((0, 0, 0.75, 1),),
    0x258B: ((0, 0, 0.625, 1),),
    0x258C: ((0, 0, 0.5, 1),),
    0x258D: ((0, 0, 0.375, 1),),
    0x258E: ((0, 0, 0.25, 1),),
    0x258F: ((0, 0, 0.125, 1),),
    0x2590: ((0.5, 0, 1, 1),),
    0x2594: ((0, 0, 1, 0.125),),
    0x2595: ((0.625, 0, 1, 1),),
    0x2596: ((0, 0.5, 0.5, 1),),
    0x2597: ((0.5, 0.5, 1, 1),),
    0x2598: ((0, 0, 0.5, 0.5),),
    0x2599: ((0, 0, 0.5, 0.5), (0, 0.5, 1, 1)),
    0x259A: ((0, 0, 0.5, 0.5), (0.5, 0.5, 1, 1)),
    0x259B: ((0, 0, 1, 0.5), (0, 0.5, 0.5, 1)),
    0x259C: ((0, 0, 1, 0.5), (0.5, 0.5, 1, 1)),
    0x259D: ((0.5, 0, 1, 0.5),),
    0x259E: ((0.5, 0, 1, 0.5), (0, 0.5, 0.5, 1)),
    0x259F: ((0, 0, 0.5, 1), (0.5, 0.5, 1, 1)),
}

_FONTS: dict[int, list[ImageFont.FreeTypeFont]] = {}
_MASKS: dict[tuple[int, int, int, int], Image.Image] = {}


def size_for(cell_w: int) -> int:
    return max(6, round(cell_w * REF / REF_ADV))


def _fonts(size: int) -> list[ImageFont.FreeTypeFont]:
    fonts = _FONTS.get(size)
    if fonts is None:
        fonts = []
        for path in FONT_CANDIDATES:
            try:
                fonts.append(ImageFont.truetype(path, size))
            except OSError:
                continue
        fonts.append(ImageFont.load_default())
        _FONTS[size] = fonts
    return fonts


def _draw_glyph(cp: int, size: int, cell_w: int, cell_h: int) -> Image.Image:
    """First font in the chain that actually puts ink on the cell.

    A font can claim a codepoint (cmap) and still draw nothing — Segoe UI
    Symbol has no hyphen at 24 px — so the check is the rendered mask.
    """
    ch = chr(cp)
    for font in _fonts(size):
        mask = Image.new("L", (cell_w, cell_h), 0)
        d = ImageDraw.Draw(mask)
        bb = d.textbbox((0, 0), ch, font=font)
        if bb[2] <= bb[0] or bb[3] <= bb[1]:
            continue
        d.text(
            ((cell_w - (bb[2] - bb[0])) / 2 - bb[0], (cell_h - (bb[3] - bb[1])) / 2 - bb[1]),
            ch,
            font=font,
            fill=255,
        )
        if mask.getbbox() is not None:
            return mask
    return Image.new("L", (cell_w, cell_h), 0)


def palette256(n: int) -> tuple[int, int, int]:
    if n < 16:
        base = (
            (0, 0, 0), (128, 0, 0), (0, 128, 0), (128, 128, 0),
            (0, 0, 128), (128, 0, 128), (0, 128, 128), (192, 192, 192),
            (128, 128, 128), (255, 0, 0), (0, 255, 0), (255, 255, 0),
            (0, 0, 255), (255, 0, 255), (0, 255, 255), (255, 255, 255),
        )
        return base[n]
    if n < 232:
        n -= 16
        levels = (0, 95, 135, 175, 215, 255)
        return (levels[n // 36], levels[(n % 36) // 6], levels[n % 6])
    g = 8 + (n - 232) * 10
    return (g, g, g)


def color(v):
    if v is None:
        return None
    if isinstance(v, tuple):
        return v
    if v >= 1 << 24:
        return palette256(v - (1 << 24))
    return ((v >> 16) & 255, (v >> 8) & 255, v & 255)


def _sgr(params: str, fg, bg):
    if not params:
        return None, None
    codes = [int(p) if p else 0 for p in params.split(";")]
    i = 0
    while i < len(codes):
        c = codes[i]
        if c == 0:
            fg = bg = None
        elif c == 39:
            fg = None
        elif c == 49:
            bg = None
        elif c in (38, 48) and i + 1 < len(codes):
            if codes[i + 1] == 5 and i + 2 < len(codes):
                v = (1 << 24) + codes[i + 2]
                i += 2
            elif codes[i + 1] == 2 and i + 4 < len(codes):
                v = (codes[i + 2] << 16) | (codes[i + 3] << 8) | codes[i + 4]
                i += 4
            else:
                i += 1
                continue
            if c == 38:
                fg = v
            else:
                bg = v
        i += 1
    return fg, bg


def _flush(row, text, a, b, fg, bg):
    for k in range(a, b):
        row.append((ord(text[k]), fg, bg))


def parse_ansi(text: str):
    rows, row = [], []
    i, seg, n = 0, 0, len(text)
    fg = bg = None
    while i < n:
        ch = text[i]
        if ch == "\x1b" and i + 1 < n and text[i + 1] == "[":
            _flush(row, text, seg, i, fg, bg)
            j = i + 2
            while j < n and not ("@" <= text[j] <= "~"):
                j += 1
            if j < n and text[j] == "m":
                fg, bg = _sgr(text[i + 2 : j], fg, bg)
            i = j + 1 if j < n else j
            seg = i
            continue
        if ch == "\n":
            _flush(row, text, seg, i, fg, bg)
            rows.append(row)
            row = []
            seg = i + 1
            i += 1
            continue
        i += 1
    _flush(row, text, seg, n, fg, bg)
    if row:
        rows.append(row)
    while rows and not rows[-1]:
        rows.pop()
    return rows


def glyph_mask(cp: int, size: int, cell_w: int, cell_h: int) -> Image.Image:
    key = (cp, size, cell_w, cell_h)
    mask = _MASKS.get(key)
    if mask is not None:
        return mask
    mask = Image.new("L", (cell_w, cell_h), 0)
    rects = BLOCKS.get(cp)
    if rects is not None:
        d = ImageDraw.Draw(mask)
        for l, t, r, b in rects:
            x0, x1 = round(l * cell_w), round(r * cell_w)
            y0, y1 = round(t * cell_h), round(b * cell_h)
            d.rectangle([x0, y0, max(x0, x1 - 1), max(y0, y1 - 1)], fill=255)
    else:
        mask = _draw_glyph(cp, size, cell_w, cell_h)
    _MASKS[key] = mask
    return mask


def render(rows, cell_h: int, cell_w: int) -> Image.Image:
    height = len(rows)
    width = max(len(r) for r in rows)
    img = Image.new("RGB", (width * cell_w + 2 * BORDER_W, height * cell_h + 2 * BORDER_W), BG)
    d = ImageDraw.Draw(img)
    d.rectangle([0, 0, img.width - 1, img.height - 1], outline=BORDER, width=BORDER_W)
    size = size_for(cell_w)
    for r, row in enumerate(rows):
        for c, (cp, fg, bg) in enumerate(row):
            x0 = BORDER_W + c * cell_w
            y0 = BORDER_W + r * cell_h
            bc = color(bg)
            if bc is not None:
                d.rectangle([x0, y0, x0 + cell_w - 1, y0 + cell_h - 1], fill=bc)
            if cp == 0x20:
                continue
            fc = color(fg) or DEFAULT_FG
            img.paste(Image.new("RGB", (cell_w, cell_h), fc), (x0, y0), glyph_mask(cp, size, cell_w, cell_h))
    return img


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--in", dest="src", required=True)
    ap.add_argument("--out", dest="dst", required=True)
    ap.add_argument("--cell-h", type=int, default=CELL_H)
    args = ap.parse_args(argv)

    with open(args.src, encoding="utf-8", newline="") as f:
        rows = parse_ansi(f.read())
    if not rows:
        print("no cells parsed", file=sys.stderr)
        return 1
    img = render(rows, args.cell_h, CELL_W)
    img.save(args.dst)
    print(f"{args.dst}: {img.width}x{img.height} from {len(rows)} rows")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())