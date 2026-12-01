#!/usr/bin/env python3
"""Rasterize the ANSI grid from `gen_banner` into assets/banner.png.

    gen_banner tools/monarch_256.rgb > banner.txt
    python tools/render_banner.py --in banner.txt --out assets/banner.png

Each character cell becomes a `cell_w` x `cell_h` rectangle; the 24-bit and
256-colour SGR sequences the port emits are resolved to RGB. Terminal drawing
characters (blocks, box lines, braille) are painted from tables at fixed
coordinates: fonts have inconsistent coverage and metrics, and per-glyph
centering destroys the braille dot grid and the text baseline.
"""

from __future__ import annotations

import argparse
import os
import sys

from PIL import Image, ImageDraw, ImageFont
from fontTools.ttLib import TTFont

BG = (33, 33, 33)
BORDER = (0x2E, 0x33, 0x36)
BORDER_W = 4
CELL_W = 14
CELL_H = 30
DEFAULT_FG = (229, 229, 229)

# Font size calibration: the reference 200-column render used a ~24 px font.
REF = 200
REF_ADV = 117

# Monospace fonts first. The last resort is proportional, but is only reached
# for codepoints no monospace font covers.
FONT_CANDIDATES = (
    "CascadiaMono-Regular.ttf",
    "C:/Windows/Fonts/consola.ttf",
    "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf",
    "/usr/share/fonts/truetype/liberation2/LiberationMono-Regular.ttf",
    "C:/Windows/Fonts/seguisym.ttf",
)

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

# Box drawing: which half-arms are present (U/D/L/R from the cell centre).
BOX_ARMS = {
    0x2500: "LR", 0x2502: "UD",
    0x250C: "DR", 0x2510: "DL", 0x2514: "UR", 0x2518: "UL",
    0x251C: "UDR", 0x2524: "UDL", 0x252C: "LRD", 0x2534: "LRU",
    0x2575: "U", 0x2577: "D",
}
ROUNDED = {0x256D: "DR", 0x256E: "DL", 0x256F: "UL", 0x2570: "UR"}

# Braille: (column, row, bit) for dots 1..8 in a fixed 2x4 grid.
BRAILLE_DOTS = (
    (0, 0, 0x01), (0, 1, 0x02), (0, 2, 0x04), (0, 3, 0x40),
    (1, 0, 0x08), (1, 1, 0x10), (1, 2, 0x20), (1, 3, 0x80),
)

SHADES = {0x2591: 1, 0x2592: 2, 0x2593: 3}  # quarters of coverage
_BAYER = ((0, 2, 3, 1), (3, 1, 0, 2), (1, 3, 2, 0), (2, 0, 1, 3))

_FONTS_BY_SIZE: dict[int, list[tuple[str, ImageFont.FreeTypeFont]]] = {}
_CMAPS: dict[str, frozenset[int]] = {}
_FONT_FOR: dict[tuple[int, int], ImageFont.FreeTypeFont | None] = {}
_MASKS: dict[tuple[int, int, int, int], Image.Image] = {}


def size_for(cell_w: int) -> int:
    return max(6, round(cell_w * REF / REF_ADV))


def _cmap(path: str) -> frozenset[int]:
    cmap = _CMAPS.get(path)
    if cmap is None:
        try:
            cmap = frozenset(TTFont(path, lazy=True).getBestCmap() or ())
        except Exception:
            cmap = frozenset()
        _CMAPS[path] = cmap
    return cmap


def _font_for(cp: int, size: int):
    """First monospace font that really has the codepoint (not a .notdef box)."""
    key = (cp, size)
    if key in _FONT_FOR:
        return _FONT_FOR[key]
    fonts = _FONTS_BY_SIZE.get(size)
    if fonts is None:
        fonts = []
        for path in FONT_CANDIDATES:
            try:
                fonts.append((path, ImageFont.truetype(path, size)))
            except OSError:
                continue
        _FONTS_BY_SIZE[size] = fonts
    found = None
    for path, font in fonts:
        if cp in _cmap(path):
            found = font
            break
    _FONT_FOR[key] = found
    return found


def _text_mask(cp: int, size: int, cell_w: int, cell_h: int) -> Image.Image:
    """Text on ONE shared baseline, centred by the font's advance.

    Centring each glyph by its own ink box puts '-' at mid-cell height and
    makes every letter wobble; a terminal advances by a fixed cell instead.
    """
    mask = Image.new("L", (cell_w, cell_h), 0)
    font = _font_for(cp, size)
    ch = chr(cp) if font is not None else "?"
    if font is None:
        font = ImageFont.load_default()
    ascent, descent = font.getmetrics()
    d = ImageDraw.Draw(mask)
    d.text(
        ((cell_w - font.getlength(ch)) / 2, (cell_h - (ascent + descent)) / 2),
        ch,
        font=font,
        fill=255,
    )
    return mask


def _braille_mask(cp: int, cell_w: int, cell_h: int) -> Image.Image:
    mask = Image.new("L", (cell_w, cell_h), 0)
    d = ImageDraw.Draw(mask)
    r = max(1, round(cell_w * 0.14))
    xs = (cell_w * 0.30, cell_w * 0.70)
    ys = (cell_h * 0.15, cell_h * 0.38, cell_h * 0.62, cell_h * 0.85)
    bits = cp - 0x2800
    for col, row, bit in BRAILLE_DOTS:
        if bits & bit:
            x, y = xs[col], ys[row]
            d.ellipse([round(x - r), round(y - r), round(x + r), round(y + r)], fill=255)
    return mask


def _box_mask(cp: int, cell_w: int, cell_h: int) -> Image.Image:
    mask = Image.new("L", (cell_w, cell_h), 0)
    d = ImageDraw.Draw(mask)
    sw = max(1, round(cell_h / 15))
    cx, cy = cell_w / 2, cell_h / 2
    arms = BOX_ARMS.get(cp) or ROUNDED.get(cp)
    radius = max(2, round(min(cell_w, cell_h) / 3))

    def h(x0, x1):
        d.rectangle([round(x0), round(cy - sw / 2), round(x1), round(cy + sw / 2)], fill=255)

    def v(y0, y1):
        d.rectangle([round(cx - sw / 2), round(y0), round(cx + sw / 2), round(y1)], fill=255)

    if cp in ROUNDED:
        if "L" in arms:
            h(0, cx - radius)
        if "R" in arms:
            h(cx + radius, cell_w)
        if "U" in arms:
            v(0, cy - radius)
        if "D" in arms:
            v(cy + radius, cell_h)
        arcs = {
            "DR": ([cx, cy, cx + 2 * radius, cy + 2 * radius], 180, 270),
            "DL": ([cx - 2 * radius, cy, cx, cy + 2 * radius], 270, 360),
            "UL": ([cx - 2 * radius, cy - 2 * radius, cx, cy], 0, 90),
            "UR": ([cx, cy - 2 * radius, cx + 2 * radius, cy], 90, 180),
        }
        box, a0, a1 = arcs[arms]
        d.arc([round(z) for z in box], a0, a1, fill=255, width=sw)
    else:
        if "L" in arms:
            h(0, cx)
        if "R" in arms:
            h(cx, cell_w)
        if "U" in arms:
            v(0, cy)
        if "D" in arms:
            v(cy, cell_h)
    return mask


def _shade_mask(cp: int, cell_w: int, cell_h: int) -> Image.Image:
    mask = Image.new("L", (cell_w, cell_h), 0)
    density = SHADES[cp]
    px = mask.load()
    for gy in range(cell_h):
        for gx in range(cell_w):
            if _BAYER[gy % 4][gx % 4] < density:
                px[gx, gy] = 255
    return mask


def _square_mask(cell_w: int, cell_h: int) -> Image.Image:
    mask = Image.new("L", (cell_w, cell_h), 0)
    # Full cell width so horizontal runs of ■ touch without gaps.
    # Height is cell_w (square 1:1), vertically centred in the cell.
    h = cell_w
    cy = cell_h / 2
    ImageDraw.Draw(mask).rectangle(
        [0, round(cy - h / 2), cell_w - 1, round(cy + h / 2)],
        fill=255,
    )
    return mask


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
        cp = ord(text[k])
        # Windows text-mode stdout emits CRLF; a CR is not a cell.
        if cp >= 32:
            row.append((cp, fg, bg))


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
    if 0x2800 <= cp <= 0x28FF:
        mask = _braille_mask(cp, cell_w, cell_h)
    elif cp in BOX_ARMS or cp in ROUNDED:
        mask = _box_mask(cp, cell_w, cell_h)
    elif cp in SHADES:
        mask = _shade_mask(cp, cell_w, cell_h)
    elif cp == 0x25A0:
        mask = _square_mask(cell_w, cell_h)
    else:
        rects = BLOCKS.get(cp)
        if rects is not None:
            mask = Image.new("L", (cell_w, cell_h), 0)
            d = ImageDraw.Draw(mask)
            for l, t, r, b in rects:
                x0, x1 = round(l * cell_w), round(r * cell_w)
                y0, y1 = round(t * cell_h), round(b * cell_h)
                d.rectangle([x0, y0, max(x0, x1 - 1), max(y0, y1 - 1)], fill=255)
        else:
            mask = _text_mask(cp, size, cell_w, cell_h)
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
    docs_asset = os.path.join("docs", "assets", os.path.basename(args.dst))
    if os.path.isdir(os.path.dirname(docs_asset)) and os.path.abspath(args.dst) != os.path.abspath(docs_asset):
        img.save(docs_asset)
        print(f"{docs_asset}: synced")
    print(f"{args.dst}: {img.width}x{img.height} from {len(rows)} rows")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())