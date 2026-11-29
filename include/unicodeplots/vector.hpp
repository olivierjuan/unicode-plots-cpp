#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "unicodeplots/common.hpp"

namespace unicodeplots {

struct Plot;

// ------------------------------------------------------------- vector export
//
// The terminal renderer composes a character grid and colours it with ANSI
// escapes. The vector backends reuse that exact grid: `vector_cells` renders the
// plot once with colour and parses the escape sequences back into per-cell
// colours, so SVG/PDF cannot drift from the text output.
//
// Cells whose glyph is a dot-matrix or block glyph (braille, blocks, box
// drawing) become geometry; everything else becomes a text run.

struct VectorOptions {
    int cell_width = 10;   // px per character cell
    int cell_height = 20;  // px per character cell
    int margin = 10;       // px of padding around the grid
    bool color = true;     // false -> monochrome
    std::string font_family = "DejaVu Sans Mono, Liberation Mono, monospace";
    double font_scale = 0.8;  // font-size = cell_height * font_scale
};

// One rendered cell: glyph plus foreground/background (INVALID_COLOR = unset).
struct VectorCell {
    char32_t glyph = U' ';
    ColorType fg = INVALID_COLOR;
    ColorType bg = INVALID_COLOR;
};

using VectorGrid = std::vector<std::vector<VectorCell>>;

// Rendered grid of `p`, ANSI-free, one entry per character cell.
VectorGrid vector_cells(Plot& p);

enum class VectorOpKind { Rect, Line, Text };

// A single drawing operation in device-independent pixels (origin top-left).
struct VectorOp {
    VectorOpKind kind = VectorOpKind::Rect;
    double x = 0, y = 0, w = 0, h = 0;  // Rect/Line: x,y = top-left, w,h = size
    ColorType color = INVALID_COLOR;    // INVALID_COLOR -> black
    std::string text;                   // Text only
};

// Grid -> flat op list (shared by the SVG and PDF writers).
std::vector<VectorOp> vector_ops(const VectorGrid& grid, const VectorOptions& o);

// Complete documents, ready to write to a file.
std::string to_svg(Plot& p, const VectorOptions& o = {});
std::string to_pdf(Plot& p, const VectorOptions& o = {});

// RGB triple for any ColorType (8-bit palette entries are looked up).
bool vector_rgb(ColorType c, int& r, int& g, int& b);

}  // namespace unicodeplots