#include "unicodeplots/canvas.hpp"

#include <algorithm>
#include <cmath>
#include <string>

#include "unicode/unicode.h"
#include "unicodeplots/tables.hpp"

namespace unicodeplots {

char32_t blank(const Canvas& c) {
    return c.kind == CanvasKind::Braille ? char32_t(BLANK_BRAILLE) : char32_t(BLANK);
}
int nrows(const Canvas& c) { return c.nrows(); }
int ncols(const Canvas& c) { return c.ncols(); }
std::pair<int, int> pixel_size(const Canvas& c) { return c.pixel_size(); }

int Canvas::nrows() const {
    if (kind == CanvasKind::Heatmap) return (char_height + 1) / 2;
    return char_height;
}
int Canvas::ncols() const { return char_width; }

static int y_pixel_per_char(CanvasKind k) {
    switch (k) {
        case CanvasKind::Braille:
        case CanvasKind::Octant: return 4;
        case CanvasKind::Ascii: return 3;
        default: return 2;
    }
}
static int x_pixel_per_char(CanvasKind k) {
    switch (k) {
        case CanvasKind::Braille:
        case CanvasKind::Octant: return 2;
        case CanvasKind::Block: return 2;
        case CanvasKind::Ascii: return 3;
        default: return 1;
    }
}
static int min_char_height(CanvasKind k) {
    switch (k) {
        case CanvasKind::Braille: return 2;
        case CanvasKind::Octant: return 5;
        case CanvasKind::Heatmap: return 1;
        default: return 5;
    }
}
static int min_char_width(CanvasKind k) {
    switch (k) {
        case CanvasKind::Braille: return 5;
        case CanvasKind::Octant: return 2;
        case CanvasKind::Heatmap: return 1;
        default: return 5;
    }
}
static std::uint32_t grid_zero(CanvasKind k) {
    return k == CanvasKind::Braille ? std::uint32_t(BLANK_BRAILLE) : std::uint32_t(0);
}

Canvas make_canvas(CanvasKind kind, int char_height, int char_width, bool blend, bool visible,
                   double origin_y, double origin_x, double height, double width, bool yflip,
                   bool xflip, Scale yscale, Scale xscale, double dscale_min_density) {
    Canvas c;
    c.kind = kind;
    c.char_height = std::max(char_height, min_char_height(kind));
    c.char_width = std::max(char_width, min_char_width(kind));
    c.pixel_height = c.char_height * y_pixel_per_char(kind);
    c.pixel_width = c.char_width * x_pixel_per_char(kind);
    c.blend = blend;
    c.visible = visible;
    c.origin_y = origin_y;
    c.origin_x = origin_x;
    c.height = height;
    c.width = width;
    c.yflip = yflip;
    c.xflip = xflip;
    c.yscale = yscale;
    c.xscale = xscale;
    c.grid.assign(std::size_t(c.char_height) * c.char_width, grid_zero(kind));
    c.colors.assign(std::size_t(c.char_height) * c.char_width, INVALID_COLOR);
    switch (kind) {
        case CanvasKind::Block: c.min_max_lo = 0b0000; c.min_max_hi = 0b1111; break;
        case CanvasKind::Ascii: c.min_max_lo = 0; c.min_max_hi = 0b111111111; break;
        case CanvasKind::Dot: c.min_max_lo = 0; c.min_max_hi = 0b11; break;
        case CanvasKind::Heatmap: c.min_max_lo = 0; c.min_max_hi = 1; break;
        case CanvasKind::Octant: c.min_max_lo = 0; c.min_max_hi = 0b11111111; break;
        default: c.min_max_lo = 0; c.min_max_hi = 0; break;
    }
    // `fill!(c.colors, ansi_color(:black))` (heatmapcanvas.jl:46)
    if (kind == CanvasKind::Heatmap)
        std::fill(c.colors.begin(), c.colors.end(), ansi_color(std::string("black")));
    c.max_density = dscale_min_density;
    return c;
}
// ------------------------------------------------------------------ pixel!

static void set_color(Canvas& c, int row, int col, ColorType color, bool blend) {
    ColorType cur = c.colors[c.idx(row, col)];
    c.colors[c.idx(row, col)] =
        (cur == INVALID_COLOR || !blend) ? color : blend_colors(cur, color);
}

void pixel(Canvas& c, int px, int py, ColorType color, bool blend) {
    if (!c.valid_x_pixel(px) || !c.valid_y_pixel(py)) return;
    int x = px >= c.pixel_width ? px - 1 : px;
    int y = py >= c.pixel_height ? py - 1 : py;
    int cx = x / x_pixel_per_char(c.kind);
    int cy = y / y_pixel_per_char(c.kind);
    if (cx < 0 || cy < 0 || cx >= c.char_width || cy >= c.char_height) return;
    int ox = x % x_pixel_per_char(c.kind);
    int oy = y % y_pixel_per_char(c.kind);
    std::uint32_t v = c.grid[c.idx(cy, cx)];
    switch (c.kind) {
        case CanvasKind::Braille: {
            /* Julia only ORs the dot in while the cell is still blank; a marker
               glyph keeps its codepoint and only takes the new colour. */
            if (v >= BLANK_BRAILLE && v <= 0x28FF)
                c.grid[c.idx(cy, cx)] = v | tables::BRAILLE_SIGNS[oy * 2 + ox];
            break;
        }
        case CanvasKind::Density:
            c.grid[c.idx(cy, cx)] = v + 1;
            break;
        case CanvasKind::Heatmap:
            if (v == 0 || (c.min_max_lo <= v && v <= c.min_max_hi))
                c.grid[c.idx(cy, cx)] = v | std::uint32_t(oy);
            break;
        case CanvasKind::Block:
            if (v == 0 || (c.min_max_lo <= v && v <= c.min_max_hi))
                c.grid[c.idx(cy, cx)] = v | (std::uint32_t(8) >> (oy * 2 + ox));
            break;
        case CanvasKind::Ascii:
            if (v == 0 || (c.min_max_lo <= v && v <= c.min_max_hi))
                c.grid[c.idx(cy, cx)] = v | (std::uint32_t(256) >> (oy * 3 + ox));
            break;
        case CanvasKind::Dot:
            if (v == 0 || (c.min_max_lo <= v && v <= c.min_max_hi))
                c.grid[c.idx(cy, cx)] = v | (std::uint32_t(2) >> oy);
            break;
        case CanvasKind::Octant:
            if (v == 0 || (c.min_max_lo <= v && v <= c.min_max_hi))
                c.grid[c.idx(cy, cx)] = v | (std::uint32_t(1) << (oy * 2 + ox));
            break;
    }
    set_color(c, cy, cx, color, blend);
}

// ------------------------------------------------------------------ lines!

void lines(Canvas& c, double x1, double y1, double x2, double y2, ColorType color, bool blend,
           std::optional<double> v2, const std::function<ColorType(double)>& col_cb) {
    (void)v2;
    (void)col_cb;
    if (!(c.valid_x(x1) || c.valid_x(x2))) return;
    if (!(c.valid_y(y1) || c.valid_y(y2))) return;
    double cur_x = c.scale_x_to_pixel(x1);
    if (!std::isfinite(cur_x)) return;
    double dx = c.scale_x_to_pixel(x2) - cur_x;
    if (!std::isfinite(dx)) return;
    double cur_y = c.scale_y_to_pixel(y1);
    double dy = c.scale_y_to_pixel(y2) - cur_y;
    if (!std::isfinite(dy)) return;

    double nsteps = std::min(std::max(std::abs(dx), std::abs(dy)), 2147483647.0);
    double len = std::min(std::floor(nsteps), 32767.0);
    double step_x = dx / nsteps;
    double step_y = dy / nsteps;

    double pxa = c.x_to_pixel(c.origin_x), pxb = c.x_to_pixel(c.origin_x + c.width);
    double pya = c.y_to_pixel(c.origin_y), pyb = c.y_to_pixel(c.origin_y + c.height);
    double px = std::min(pxa, pxb), Px = std::max(pxa, pxb);
    double py = std::min(pya, pyb), Py = std::max(pya, pyb);

    pixel(c, int(std::floor(cur_x)), int(std::floor(cur_y)), color, blend);
    for (double i = 1; i <= len; ++i) {
        cur_x += step_x;
        cur_y += step_y;
        if (cur_y < py || cur_y > Py) continue;
        if (cur_x < px || cur_x > Px) continue;
        pixel(c, int(std::floor(cur_x)), int(std::floor(cur_y)), color, blend);
    }
}

void lines(Canvas& c, const std::vector<double>& X, const std::vector<double>& Y,
           const std::vector<double>* Z, ColorType color, bool blend) {
    const std::size_t n = std::min(X.size(), Y.size());
    (void)Z;  // z is only meaningful for colormapped lines; unused here
    for (std::size_t i = 1; i < n; ++i) lines(c, X[i - 1], Y[i - 1], X[i], Y[i], color, blend);
}

void lines(Canvas& c, double x1, double y1, double x2, double y2, double v1, bool blend,
           double v2, const std::function<ColorType(double)>& cb) {
    if (!(c.valid_x(x1) || c.valid_x(x2))) return;
    if (!(c.valid_y(y1) || c.valid_y(y2))) return;
    double cur_x = c.scale_x_to_pixel(x1);
    double dx = c.scale_x_to_pixel(x2) - cur_x;
    double cur_y = c.scale_y_to_pixel(y1);
    double dy = c.scale_y_to_pixel(y2) - cur_y;
    if (!std::isfinite(dx) || !std::isfinite(dy)) return;
    double nsteps = std::min(std::max(std::abs(dx), std::abs(dy)), 2147483647.0);
    double len = std::min(std::floor(nsteps), 32767.0);
    double step_x = dx / nsteps, step_y = dy / nsteps;
    double pxa = c.x_to_pixel(c.origin_x), pxb = c.x_to_pixel(c.origin_x + c.width);
    double pya = c.y_to_pixel(c.origin_y), pyb = c.y_to_pixel(c.origin_y + c.height);
    double px = std::min(pxa, pxb), Px = std::max(pxa, pxb);
    double py = std::min(pya, pyb), Py = std::max(pya, pyb);

    pixel(c, int(std::floor(cur_x)), int(std::floor(cur_y)), cb(v1), blend);
    double start_x = cur_x, start_y = cur_y;
    double iD = 1.0 / std::sqrt(dx * dx + dy * dy);
    for (double i = 1; i <= len; ++i) {
        cur_x += step_x;
        cur_y += step_y;
        if (cur_y < py || cur_y > Py) continue;
        if (cur_x < px || cur_x > Px) continue;
        double w = std::sqrt((cur_x - start_x) * (cur_x - start_x) +
                             (cur_y - start_y) * (cur_y - start_y)) *
                   iD;
        pixel(c, int(std::floor(cur_x)), int(std::floor(cur_y)), cb((1 - w) * v1 + w * v2),
              blend);
    }
}

void points(Canvas& c, const std::vector<double>& X, const std::vector<double>& Y,
            ColorType color, bool blend) {
    std::size_t n = std::min(X.size(), Y.size());
    for (std::size_t i = 0; i < n; ++i) {
        if (!std::isfinite(X[i]) || !std::isfinite(Y[i])) continue;
        pixel(c, int(std::floor(c.scale_x_to_pixel(X[i]))),
              int(std::floor(c.scale_y_to_pixel(Y[i]))), color, blend);
    }
}
void points(Canvas& c, const std::vector<double>& X, const std::vector<double>& Y,
            const std::vector<ColorType>& color, const std::vector<bool>& blend) {
    std::size_t n = std::min({X.size(), Y.size(), color.size(), blend.size()});
    for (std::size_t i = 0; i < n; ++i) {
        if (!std::isfinite(X[i]) || !std::isfinite(Y[i])) continue;
        pixel(c, int(std::floor(c.scale_x_to_pixel(X[i]))),
              int(std::floor(c.scale_y_to_pixel(Y[i]))), color[i], blend[i]);
    }
}

// ------------------------------------------------------------------ annotate

void annotate(Canvas& c, double x, double y, const std::string& text, ColorType color,
              bool blend) {
    annotate(c, x, y, text, color, blend, HAlign::Center, VAlign::Center);
}

// ------------------------------------------------------------------ printing

namespace {

void put_char(std::string& out, bool io_color, bool nocol, ColorType color, std::uint32_t cp) {
    std::string s;
    rich::unicode::encode_utf8(char32_t(cp), s);
    print_color(out, io_color, nocol, color, s);
}

const std::uint32_t* decode_table(CanvasKind k) {
    switch (k) {
        case CanvasKind::Block: return tables::BLOCK_DECODE;
        case CanvasKind::Ascii: return tables::ASCII_DECODE;
        case CanvasKind::Dot: return tables::DOT_DECODE;
        case CanvasKind::Octant: return tables::OCTANT_DECODE;
        default: return nullptr;
    }
}
std::uint32_t decode_size(CanvasKind k) {
    switch (k) {
        case CanvasKind::Block: return 16;
        case CanvasKind::Ascii: return 512;
        case CanvasKind::Dot: return 4;
        case CanvasKind::Octant: return 256;
        default: return 0;
    }
}
// `lookup_decode(c)[grid + 1]`, with the UNICODE_TABLE tail for out-of-range values
std::uint32_t lookup_decode(CanvasKind k, std::uint32_t v) {
    std::uint32_t n = decode_size(k);
    if (v < n) return decode_table(k)[v];
    return v - n;
}

}  // namespace

void Canvas::preprocess() {
    if (kind != CanvasKind::Density || grid.empty()) return;
    double m = 0.0;
    for (std::uint32_t v : grid) {
        double raw = dscale ? dscale(double(v)) : double(v);
        m = std::max(m, raw);
    }
    max_density = std::max(std::numeric_limits<double>::epsilon(), m);
}

std::string Canvas::print_row(int row, bool io_color, bool nocol) const {
    std::string out;
    const int r = row - 1;  // 0-based
    if (kind == CanvasKind::Heatmap) {
        int g = row * 2;  // 1-based grid row
        if (char_height % 2 != 0) g -= 1;
        for (int col = 0; col < char_width; ++col) {
            std::optional<ColorType> bg;
            if (g > 1) bg = color_at(g - 2, col);
            ColorType fg = color_at(g - 1, col);
            std::string s;
            rich::unicode::encode_utf8(char32_t(0x2584), s);  // HALF_BLOCK
            print_color(out, io_color, nocol, fg, s, bg);
        }
        return out;
    }
    if (kind == CanvasKind::Density) {
        static const char32_t DEN_SIGNS[5] = {0x20, 0x2591, 0x2592, 0x2593, 0x2588};
        double fact = 4.0 / max_density;
        for (int col = 0; col < char_width; ++col) {
            double raw = dscale ? dscale(double(at(r, col))) : double(at(r, col));
            long idx = long(std::floor(fact * raw + 0.5));  // RoundNearestTiesUp
            if (idx < 0) idx = 0;
            if (idx > 4) idx = 4;
            put_char(out, io_color, nocol, color_at(r, col), DEN_SIGNS[idx]);
        }
        return out;
    }
    if (kind == CanvasKind::Braille) {
        for (int col = 0; col < char_width; ++col)
            put_char(out, io_color, nocol, color_at(r, col), at(r, col));
        return out;
    }
    for (int col = 0; col < char_width; ++col)
        put_char(out, io_color, nocol, color_at(r, col), lookup_decode(kind, at(r, col)));
    return out;
}

void annotate(Canvas& c, double x, double y, const std::string& text, ColorType color,
              bool blend, HAlign halign, VAlign valign) {
    if (!c.valid_x(x) || !c.valid_y(y)) return;
    double pxc = c.scale_x_to_pixel(x);
    double pyc = c.scale_y_to_pixel(y);
    if (pxc >= c.pixel_width) pxc -= 1;
    if (pyc >= c.pixel_height) pyc -= 1;
    int char_x = int(std::floor(pxc / x_pixel_per_char(c.kind)));
    int char_y = int(std::floor(pyc / y_pixel_per_char(c.kind)));
    std::size_t nchar = utf8_len(text);
    if (halign == HAlign::Center)
        char_x -= int(nchar) / 2;
    else if (halign == HAlign::Right)
        char_x -= int(nchar) - 1;
    if (valign == VAlign::Top)
        char_y += 1;
    else if (valign == VAlign::Bottom)
        char_y -= 1;
    std::size_t i = 0;
    for (char32_t ch : utf8_chars(text)) {
        int gx = char_x + int(i);
        if (gx >= 0 && gx < c.char_width && char_y >= 0 && char_y < c.char_height) {
            c.grid[c.idx(char_y, gx)] = decode_size(c.kind) + ch;
            set_color(c, char_y, gx, color, blend);
        }
        ++i;
    }
}

}  // namespace unicodeplots