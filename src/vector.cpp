#include "unicodeplots/vector.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string_view>

#include "unicodeplots/plot.hpp"
#include "unicodeplots/tables.hpp"

namespace unicodeplots {
namespace {

// ---------------------------------------------------------------- ANSI parse

struct AnsiState {
    ColorType fg = INVALID_COLOR;
    ColorType bg = INVALID_COLOR;
};

// Parses `38;2;r;g;b`, `38;5;n`, `48;...` and `0` out of an SGR parameter list.
void apply_sgr(const std::string& params, AnsiState& st) {
    std::vector<int> v;
    std::size_t i = 0;
    while (i <= params.size()) {
        const std::size_t j = params.find(';', i);
        const std::string tok =
            params.substr(i, j == std::string::npos ? std::string::npos : j - i);
        if (!tok.empty()) v.push_back(std::atoi(tok.c_str()));
        if (j == std::string::npos) break;
        i = j + 1;
    }
    for (std::size_t k = 0; k < v.size(); ++k) {
        if (v[k] == 0) {
            st = AnsiState{};
        } else if (v[k] == 38 && k + 1 < v.size() && v[k + 1] == 2 && k + 4 < v.size()) {
            st.fg = (ColorType(v[k + 2]) << 16) | (ColorType(v[k + 3]) << 8) | ColorType(v[k + 4]);
            k += 4;
        } else if (v[k] == 38 && k + 1 < v.size() && v[k + 1] == 5 && k + 2 < v.size()) {
            st.fg = ColorType(THRESHOLD + std::uint8_t(v[k + 2]));
            k += 2;
        } else if (v[k] == 48 && k + 1 < v.size() && v[k + 1] == 2 && k + 4 < v.size()) {
            st.bg = (ColorType(v[k + 2]) << 16) | (ColorType(v[k + 3]) << 8) | ColorType(v[k + 4]);
            k += 4;
        } else if (v[k] == 48 && k + 1 < v.size() && v[k + 1] == 5 && k + 2 < v.size()) {
            st.bg = ColorType(THRESHOLD + std::uint8_t(v[k + 2]));
            k += 2;
        }
    }
}

// Decodes one UTF-8 sequence starting at `i`; returns the codepoint and advances.
char32_t next_utf8(std::string_view s, std::size_t& i) {
    const unsigned char c = static_cast<unsigned char>(s[i]);
    int extra = 0;
    char32_t cp = c;
    if ((c & 0xE0) == 0xC0) {
        extra = 1;
        cp = c & 0x1F;
    } else if ((c & 0xF0) == 0xE0) {
        extra = 2;
        cp = c & 0x0F;
    } else if ((c & 0xF8) == 0xF0) {
        extra = 3;
        cp = c & 0x07;
    }
    for (int k = 1; k <= extra && i + k < s.size(); ++k)
        cp = (cp << 6) | (static_cast<unsigned char>(s[i + k]) & 0x3F);
    i += std::size_t(extra + 1);
    return cp;
}

}  // namespace

bool vector_rgb(ColorType c, int& r, int& g, int& b) {
    if (c == INVALID_COLOR) return false;
    if (c < THRESHOLD) {
        r = int((c >> 16) & 0xff);
        g = int((c >> 8) & 0xff);
        b = int(c & 0xff);
        return true;
    }
    const std::uint32_t idx = std::uint32_t(c - THRESHOLD);
    if (idx > 255) return false;
    const std::uint32_t rgb = tables::LUT_8BIT[idx];
    r = int((rgb >> 16) & 0xff);
    g = int((rgb >> 8) & 0xff);
    b = int(rgb & 0xff);
    return true;
}

VectorGrid vector_cells(Plot& p) {
    const std::string rendered = show_plot(p, true);
    VectorGrid g;
    AnsiState st;
    std::size_t i = 0;
    while (i < rendered.size()) {
        if (rendered[i] == '\x1b' && i + 1 < rendered.size() && rendered[i + 1] == '[') {
            const std::size_t m = rendered.find('m', i + 2);
            if (m == std::string::npos) break;
            apply_sgr(rendered.substr(i + 2, m - i - 2), st);
            i = m + 1;
            continue;
        }
        const std::size_t esc = rendered.find('\x1b', i);
        const std::size_t len =
            esc == std::string::npos ? rendered.size() - i : esc - i;
        // View, not a `substr` temporary: the temporary would die right here.
        const std::string_view chunk(rendered.data() + i, len);
        // Re-decode the chunk into codepoints, keeping the ANSI state per cell.
        std::size_t k = 0;
        while (k < chunk.size()) {
            const char32_t cp = next_utf8(chunk, k);
            if (cp == '\n') {
                g.emplace_back();
                continue;
            }
            if (g.empty()) g.emplace_back();
            VectorCell cell;
            cell.glyph = cp;
            cell.fg = st.fg;
            cell.bg = st.bg;
            g.back().push_back(cell);
        }
        if (esc == std::string::npos) break;
        i = esc;
    }
    while (!g.empty() && g.back().empty()) g.pop_back();
    return g;
}

namespace {

bool is_braille(char32_t c) { return c >= 0x2800 && c <= 0x28ff; }
bool is_block(char32_t c) { return c >= 0x2580 && c <= 0x259f; }
bool is_box(char32_t c) { return c >= 0x2500 && c <= 0x257f; }

// Braille dot -> (row, col) inside the 4x2 cell.
void braille_dot(int bit, int& row, int& col) {
    static const int kRow[8] = {0, 1, 2, 3, 0, 1, 2, 3};
    static const int kCol[8] = {0, 0, 0, 0, 1, 1, 1, 1};
    row = kRow[bit];
    col = kCol[bit];
}

// Block glyph -> (x0, y0, x1, y1) in unit-cell fractions.
bool block_rect(char32_t c, double& x0, double& y0, double& x1, double& y1) {
    switch (c) {
        case 0x2588: x0 = 0; y0 = 0; x1 = 1; y1 = 1; return true;  // █
        case 0x2580: x0 = 0; y0 = 0; x1 = 1; y1 = 0.5; return true;  // ▀
        case 0x2584: x0 = 0; y0 = 0.5; x1 = 1; y1 = 1; return true;  // ▄
        case 0x258c: x0 = 0; y0 = 0; x1 = 0.5; y1 = 1; return true;  // ▌
        case 0x2590: x0 = 0.5; y0 = 0; x1 = 1; y1 = 1; return true;  // ▐
        case 0x2596: x0 = 0; y0 = 0.5; x1 = 0.5; y1 = 1; return true;  // ▖
        case 0x2597: x0 = 0.5; y0 = 0.5; x1 = 1; y1 = 1; return true;  // ▗
        case 0x2598: x0 = 0; y0 = 0; x1 = 0.5; y1 = 0.5; return true;  // ▘
        case 0x2599: x0 = 0; y0 = 0; x1 = 0.5; y1 = 1; return true;  // ▙
        case 0x259a: x0 = 0.5; y0 = 0; x1 = 1; y1 = 0.5; return true;  // ▚
        case 0x259b: x0 = 0; y0 = 0; x1 = 1; y1 = 0.5; return true;  // ▛
        case 0x259c: x0 = 0.5; y0 = 0; x1 = 1; y1 = 1; return true;  // ▜
        case 0x259d: x0 = 0.5; y0 = 0; x1 = 1; y1 = 0.5; return true;  // ▝
        case 0x259e: x0 = 0; y0 = 0; x1 = 0.5; y1 = 0.5; return true;  // ▞
        case 0x259f: x0 = 0.5; y0 = 0.5; x1 = 1; y1 = 1; return true;  // ▟
        default: return false;  // shades and the rest stay text
    }
}

// Box-drawing glyph -> line segments in unit-cell fractions.
void box_lines(char32_t c, std::vector<std::array<double, 4>>& segs) {
    const double h = 0.5;
    switch (c) {
        case 0x2500: case 0x2501:  // ─ ━
            segs.push_back({0, h, 1, h});
            break;
        case 0x2502: case 0x2503:  // │ ┃
            segs.push_back({h, 0, h, 1});
            break;
        case 0x250c: case 0x250f:  // ┌ ┏
            segs.push_back({0, h, h, h});
            segs.push_back({h, h, h, 0});
            break;
        case 0x2510: case 0x2513:  // ┐ ┓
            segs.push_back({h, h, 1, h});
            segs.push_back({h, h, h, 0});
            break;
        case 0x2514: case 0x2517:  // └ ┗
            segs.push_back({0, h, h, h});
            segs.push_back({h, h, h, 1});
            break;
        case 0x2518: case 0x251b:  // ┘ ┛
            segs.push_back({h, h, 1, h});
            segs.push_back({h, h, h, 1});
            break;
        case 0x251c:  // ├
            segs.push_back({0, h, 1, h});
            segs.push_back({h, 0, h, 1});
            break;
        case 0x2524:  // ┤
            segs.push_back({0, h, 1, h});
            segs.push_back({h, 0, h, 1});
            break;
        case 0x252c:  // ┬
            segs.push_back({0, h, 1, h});
            segs.push_back({h, h, h, 0});
            break;
        case 0x2534:  // ┴
            segs.push_back({0, h, 1, h});
            segs.push_back({h, h, h, 1});
            break;
        case 0x253c:  // ┼
            segs.push_back({0, h, 1, h});
            segs.push_back({h, 0, h, 1});
            break;
        case 0x250a: case 0x254c:  // ┊ ╌ (dotted: short dash)
            segs.push_back({h, h, 1, h});
            break;
        default:
            break;
    }
}

bool text_glyph(char32_t c) {
    if (is_braille(c) || is_box(c)) return false;
    if (is_block(c)) {
        double x0, y0, x1, y1;
        return !block_rect(c, x0, y0, x1, y1);
    }
    return true;
}

void push_rect(std::vector<VectorOp>& ops, double x, double y, double w, double h, ColorType c) {
    if (w <= 0 || h <= 0) return;
    VectorOp op;
    op.kind = VectorOpKind::Rect;
    op.x = x;
    op.y = y;
    op.w = w;
    op.h = h;
    op.color = c;
    ops.push_back(op);
}

}  // namespace

std::vector<VectorOp> vector_ops(const VectorGrid& grid, const VectorOptions& o) {
    std::vector<VectorOp> ops;
    const double cw = o.cell_width, ch = o.cell_height;
    const double ox = o.margin, oy = o.margin;
    const double dot_w = cw / 2.0, dot_h = ch / 4.0;
    const double thick = std::max(1.0, ch / 10.0);

    for (std::size_t r = 0; r < grid.size(); ++r) {
        const VectorGrid::value_type& row = grid[r];
        for (std::size_t c = 0; c < row.size();) {
            const VectorCell& cell = row[c];
            const double x = ox + double(c) * cw;
            const double y = oy + double(r) * ch;

            if (cell.bg != INVALID_COLOR) push_rect(ops, x, y, cw, ch, cell.bg);

            if (is_braille(cell.glyph)) {
                const std::uint32_t bits = std::uint32_t(cell.glyph) - 0x2800u;
                for (int b = 0; b < 8; ++b) {
                    if (!(bits & (1u << b))) continue;
                    int dr, dc;
                    braille_dot(b, dr, dc);
                    push_rect(ops, x + double(dc) * dot_w, y + double(dr) * dot_h, dot_w, dot_h,
                              cell.fg);
                }
                ++c;
                continue;
            }
            if (is_box(cell.glyph)) {
                std::vector<std::array<double, 4>> segs;
                box_lines(cell.glyph, segs);
                for (const auto& s : segs) {
                    VectorOp op;
                    op.kind = VectorOpKind::Line;
                    op.x = x + s[0] * cw;
                    op.y = y + s[1] * ch;
                    op.w = (s[2] - s[0]) * cw;
                    op.h = (s[3] - s[1]) * ch;
                    op.color = cell.fg;
                    if (op.w == 0)
                        op.w = thick;
                    else
                        op.h = thick;
                    ops.push_back(op);
                }
                if (!segs.empty()) {
                    ++c;
                    continue;
                }
            }
            if (is_block(cell.glyph)) {
                double x0, y0, x1, y1;
                if (block_rect(cell.glyph, x0, y0, x1, y1)) {
                    push_rect(ops, x + x0 * cw, y + y0 * ch, (x1 - x0) * cw, (y1 - y0) * ch,
                              cell.fg);
                    ++c;
                    continue;
                }
            }

            // Text run: same colours, same row, all text glyphs.
            std::string text;
            ColorType fg = cell.fg;
            std::size_t end = c;
            while (end < row.size() && text_glyph(row[end].glyph) && row[end].fg == fg &&
                   row[end].bg == cell.bg) {
                const char32_t g = row[end].glyph;
                if (g < 0x80) {
                    text += char(char(g));
                } else if (g < 0x800) {
                    text += char(0xC0 | (g >> 6));
                    text += char(0x80 | (g & 0x3F));
                } else if (g < 0x10000) {
                    text += char(0xE0 | (g >> 12));
                    text += char(0x80 | ((g >> 6) & 0x3F));
                    text += char(0x80 | (g & 0x3F));
                } else {
                    text += char(0xF0 | (g >> 18));
                    text += char(0x80 | ((g >> 12) & 0x3F));
                    text += char(0x80 | ((g >> 6) & 0x3F));
                    text += char(0x80 | (g & 0x3F));
                }
                ++end;
            }
            VectorOp op;
            op.kind = VectorOpKind::Text;
            op.x = x;
            op.y = y + ch * 0.8;  // baseline
            op.w = double(end - c) * cw;
            op.h = ch;
            op.color = fg;
            op.text = std::move(text);
            ops.push_back(op);
            c = end;
        }
    }
    if (!o.color)
        for (VectorOp& op : ops) op.color = INVALID_COLOR;
    return ops;
}

// ------------------------------------------------------------------- SVG

namespace {

std::string hex(ColorType c) {
    int r, g, b;
    if (!vector_rgb(c, r, g, b)) return "#000000";
    char buf[8];
    std::snprintf(buf, sizeof buf, "#%02x%02x%02x", r, g, b);
    return buf;
}

std::string xml_escape(std::string_view s) {
    std::string out;
    out.reserve(s.size());
    for (char c : s) {
        switch (c) {
            case '&': out += "&amp;"; break;
            case '<': out += "&lt;"; break;
            case '>': out += "&gt;"; break;
            case '"': out += "&quot;"; break;
            case '\'': out += "&apos;"; break;
            default: out += c;
        }
    }
    return out;
}

std::string num(double v) {
    char buf[32];
    std::snprintf(buf, sizeof buf, "%.2f", v);
    std::string s(buf);
    while (s.size() > 1 && s.back() == '0') s.pop_back();
    if (!s.empty() && s.back() == '.') s.pop_back();
    return s;
}

}  // namespace

std::string to_svg(Plot& p, const VectorOptions& o) {
    const VectorGrid g = vector_cells(p);
    const std::vector<VectorOp> ops = vector_ops(g, o);
    const double w = o.margin * 2 + double(g.empty() ? 0 : g.front().size()) * o.cell_width;
    const double h = o.margin * 2 + double(g.size()) * o.cell_height;

    std::string out;
    out += "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    out += "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" + num(w) + "\" height=\"" +
           num(h) + "\" viewBox=\"0 0 " + num(w) + " " + num(h) + "\">\n";
    out += "<rect x=\"0\" y=\"0\" width=\"" + num(w) + "\" height=\"" + num(h) +
           "\" fill=\"#ffffff\"/>\n";
    out += "<g font-family=\"" + xml_escape(o.font_family) + "\" font-size=\"" +
           num(o.cell_height * o.font_scale) + "\" xml:space=\"preserve\">\n";
    for (const VectorOp& op : ops) {
        if (op.kind != VectorOpKind::Text) continue;
        out += "<text x=\"" + num(op.x) + "\" y=\"" + num(op.y) + "\" fill=\"" + hex(op.color) +
               "\">" + xml_escape(op.text) + "</text>\n";
    }
    out += "</g>\n<g>\n";
    for (const VectorOp& op : ops) {
        const std::string fill = hex(op.color);
        if (op.kind == VectorOpKind::Rect) {
            out += "<rect x=\"" + num(op.x) + "\" y=\"" + num(op.y) + "\" width=\"" + num(op.w) +
                   "\" height=\"" + num(op.h) + "\" fill=\"" + fill + "\"/>\n";
        } else if (op.kind == VectorOpKind::Line) {
            out += "<line x1=\"" + num(op.x) + "\" y1=\"" + num(op.y) + "\" x2=\"" +
                   num(op.x + op.w) + "\" y2=\"" + num(op.y + op.h) + "\" stroke=\"" + fill +
                   "\" stroke-width=\"" + num(std::max(1.0, o.cell_height / 10.0)) + "\"/>\n";
        }
    }
    out += "</g>\n</svg>\n";
    return out;
}

// ------------------------------------------------------------------- PDF

namespace {

std::string pdf_escape(std::string_view s) {
    std::string out;
    out.reserve(s.size() * 2);
    for (unsigned char c : s) {
        if (c == '\\' || c == '(' || c == ')') {
            out += '\\';
            out += char(c);
        } else if (c < 0x20 || c > 0x7e) {
            char buf[8];
            std::snprintf(buf, sizeof buf, "\\%03o", unsigned(c));
            out += buf;
        } else {
            out += char(c);
        }
    }
    return out;
}

}  // namespace

std::string to_pdf(Plot& p, const VectorOptions& o) {
    const VectorGrid g = vector_cells(p);
    const std::vector<VectorOp> ops = vector_ops(g, o);
    const double w = o.margin * 2 + double(g.empty() ? 0 : g.front().size()) * o.cell_width;
    const double h = o.margin * 2 + double(g.size()) * o.cell_height;

    std::string c;
    c.reserve(ops.size() * 64);
    char buf[128];
    for (const VectorOp& op : ops) {
        int r, g_, b;
        if (!vector_rgb(op.color, r, g_, b)) {
            r = g_ = b = 0;
        }
        const double y = h - op.y;  // PDF origin is bottom-left
        if (op.kind == VectorOpKind::Text) {
            std::snprintf(buf, sizeof buf, "BT /F1 %.2f Tf %.3f %.3f %.3f rg %.2f %.2f Td (",
                          o.cell_height * o.font_scale, r / 255.0, g_ / 255.0, b / 255.0, op.x, y);
            c += buf;
            c += pdf_escape(op.text);
            c += ") Tj ET\n";
        } else if (op.kind == VectorOpKind::Rect) {
            std::snprintf(buf, sizeof buf, "%.3f %.3f %.3f rg %.2f %.2f %.2f %.2f re f\n",
                          r / 255.0, g_ / 255.0, b / 255.0, op.x, y - op.h, op.w, op.h);
            c += buf;
        } else {
            std::snprintf(buf, sizeof buf,
                          "%.3f %.3f %.3f RG %.2f w %.2f %.2f m %.2f %.2f l S\n", r / 255.0,
                          g_ / 255.0, b / 255.0, std::max(1.0, o.cell_height / 10.0), op.x,
                          y - op.h, op.x + op.w, y);
            c += buf;
        }
    }

    struct Obj {
        std::string body;
    };
    std::vector<Obj> objs(5);
    objs[0].body = "<< /Type /Catalog /Pages 2 0 R >>";
    objs[1].body = "<< /Type /Pages /Kids [3 0 R] /Count 1 >>";
    std::snprintf(buf, sizeof buf,
                  "<< /Type /Page /Parent 2 0 R /MediaBox [0 0 %.2f %.2f] "
                  "/Resources << /Font << /F1 5 0 R >> >> /Contents 4 0 R >>",
                  w, h);
    objs[2].body = buf;
    std::snprintf(buf, sizeof buf, "<< /Length %zu >>\nstream\n", c.size());
    objs[3].body = std::string(buf) + c + "endstream";
    objs[4].body = "<< /Type /Font /Subtype /Type1 /BaseFont /Courier "
                   "/Encoding /WinAnsiEncoding >>";

    std::string out = "%PDF-1.4\n";
    std::vector<std::size_t> offsets(objs.size() + 1, 0);
    for (std::size_t i = 0; i < objs.size(); ++i) {
        offsets[i + 1] = out.size();
        out += std::to_string(i + 1) + " 0 obj\n" + objs[i].body + "\nendobj\n";
    }
    const std::size_t xref = out.size();
    out += "xref\n0 " + std::to_string(objs.size() + 1) + "\n";
    out += "0000000000 65535 f \n";
    for (std::size_t i = 1; i <= objs.size(); ++i) {
        std::snprintf(buf, sizeof buf, "%010zu 00000 n \n", offsets[i]);
        out += buf;
    }
    std::snprintf(buf, sizeof buf, "trailer\n<< /Size %zu /Root 1 0 R >>\nstartxref\n%zu\n",
                  objs.size() + 1, xref);
    out += buf;
    out += "%%EOF\n";
    return out;
}

}  // namespace unicodeplots