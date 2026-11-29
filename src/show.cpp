#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <stdexcept>
#include <string>
#include <vector>

#include "unicode/unicode.h"
#include "unicodeplots/plot.hpp"
#include "unicodeplots/vector.hpp"

namespace unicodeplots {

namespace {

constexpr char BLANK_OUT = ' ';  // 🗷

long round_ties_up(double x) { return static_cast<long>(std::floor(x + 0.5)); }
long round_ties_away(double x) {
    return x < 0 ? -static_cast<long>(std::floor(-x + 0.5))
                 : static_cast<long>(std::floor(x + 0.5));
}

std::string repeat_str(const std::string& s, long n) {
    std::string r;
    if (n <= 0) return r;
    r.reserve(s.size() * static_cast<std::size_t>(n));
    for (long i = 0; i < n; ++i) r += s;
    return r;
}
std::string blanks(long n) { return n > 0 ? std::string(static_cast<std::size_t>(n), ' ') : std::string(); }

std::string strip_newlines(const std::string& s) {
    std::size_t b = 0, e = s.size();
    while (b < e && s[b] == '\n') ++b;
    while (e > b && s[e - 1] == '\n') --e;
    return s.substr(b, e - b);
}

ColorType border_color() { return ansi_color(std::string("dark_gray")); }

// print_title (show.jl); returns {height, width}
std::pair<long, long> print_title(std::string& out, bool io_color, const std::string& left_pad,
                                  const std::string& title, const std::string& right_pad,
                                  char32_t blank, long p_width, bool bright = false) {
    if (title.empty()) return {0, 0};
    long offset = round_ties_up(double(p_width) / 2.0 - double(utf8_len(title)) / 2.0);
    std::string pre_pad = repeat_str(u8(blank), std::max(0L, offset));
    out += left_pad;
    out += pre_pad;
    if (bright && io_color)
        out += "\x1b[97;1m";
    out += title;
    if (bright && io_color) out += "\x1b[0m";
    long post = std::max(0L, p_width - long(utf8_len(pre_pad)) - long(utf8_len(title)));
    out += repeat_str(u8(blank), post);
    out += right_pad;
    std::string all = left_pad + pre_pad + title + std::string(post, ' ') + right_pad;
    long h = 1;
    for (char c : title)
        if (c == '\n') ++h;
    return {h, long(utf8_len(strip_newlines(all)))};
}

// print_labels (show.jl); returns 1 when something was printed
long print_labels(std::string& out, bool io_color, const Plot& p, Loc mloc, long border_length,
                  const std::string& left_pad, const std::string& right_pad, char32_t blank) {
    if (!p.labels) return 0;
    ColorType bc = border_color();
    int lloc = int(mloc) - 1;
    int rloc = int(mloc) + 1;
    auto getd = [&](int k) -> std::string {
        auto it = p.decorations.find(k);
        return it == p.decorations.end() ? std::string() : it->second;
    };
    std::string left_str = getd(lloc), mid_str = getd(int(mloc)), right_str = getd(rloc);
    if (left_str.empty() && mid_str.empty() && right_str.empty()) return 0;
    ColorType left_col = bc, mid_col = bc, right_col = bc;
    auto getc = [&](int k, ColorType d) {
        auto it = p.colors_deco.find(k);
        return it == p.colors_deco.end() ? d : it->second;
    };
    left_col = getc(lloc, bc);
    mid_col = getc(int(mloc), bc);
    right_col = getc(rloc, bc);
    long left_len = long(utf8_len(left_str));
    long mid_len = long(utf8_len(mid_str));
    long right_len = long(utf8_len(right_str));
    out += left_pad;
    print_color(out, io_color, false, left_col, left_str);
    long cnt = round_ties_away(double(border_length) / 2.0 - double(mid_len) / 2.0 -
                               double(left_len));
    out += repeat_str(u8(blank), cnt > 0 ? cnt : 0);
    print_color(out, io_color, false, mid_col, mid_str);
    long cnt2 = border_length - right_len - left_len - mid_len + 2 - cnt;
    out += repeat_str(u8(blank), cnt2 > 0 ? cnt2 : 0);
    print_color(out, io_color, false, right_col, right_str);
    out += right_pad;
    return 1;
}

void print_border(std::string& out, bool io_color, char32_t bl, const std::string& bd,
                  char32_t br, const std::string& left_pad, const std::string& right_pad) {
    ColorType bc = border_color();
    out += left_pad;
    std::string mid;
    mid.reserve(1 + bd.size() + 1);
    mid += u8(bl);
    mid += bd;
    mid += u8(br);
    print_color(out, io_color, false, bc, mid);
    out += right_pad;
}

void print_colorbar_lim(std::string& out, bool io_color, const Plot& p, const std::string& lab,
                        long max_len, char32_t blank, const std::string& trail) {
    ColorType bc = border_color();
    constexpr long WIDTH_CB = 4;
    long len = long(utf8_len(lab));
    long lpad;
    if (len >= WIDTH_CB) {
        lpad = -((len - WIDTH_CB) / 2);
    } else {
        char c = lab.empty() ? '_' : lab[0];
        lpad = (c == '-' || c == '+') ? 0 : 1;
    }
    lpad = std::max(0L, lpad + p.padding);
    long rpad = std::max(0L, max_len - (lpad - p.padding) - len);
    out += blanks(lpad);
    print_color(out, io_color, false, bc, lab);
    out += blanks(rpad);
    out += trail;
}

void print_colorbar_row(std::string& out, bool io_color, const Plot& p, long row, long nr,
                        const std::string& zlab, long max_len, char32_t blank) {
    ColorType bc = border_color();
    std::string lab;
    const ColorMap& cmap = p.cmap;
    Border b = border(cmap.border);
    bool first_r = row == 1;
    if (first_r || row == nr) {
        char32_t syml = first_r ? b.tl : b.bl;
        char32_t symm = first_r ? b.t : b.b;
        char32_t symr = first_r ? b.tr : b.br;
        std::string s;
        s += u8(syml);
        s += repeat_str(u8(symm), 2);
        s += u8(symr);
        print_color(out, io_color, false, bc, s);
    } else {
        print_color(out, io_color, false, bc, u8(b.l));
        ColorType fgcol, bgcol;
        bool close = std::abs(cmap.lim[0] - cmap.lim[1]) < 1e-8;
        if (close) {
            fgcol = bgcol = cmap.callback(1, 1, 1);
        } else {
            long n = 2 * (nr - 2);
            long r = row - 2;
            fgcol = cmap.callback(double(n - 2 * r - 1), 1, double(n));
            bgcol = cmap.callback(double(n - 2 * r), 1, double(n));
        }
        std::string half;
        rich::unicode::encode_utf8(char32_t(0x2584), half);
        half += half;  /* print_color(io, fgcol, HALF_BLOCK, HALF_BLOCK; bgcol) */
        print_color(out, io_color, false, fgcol, half, bgcol);
        print_color(out, io_color, false, bc, u8(b.r));
        if (row == nr / 2 + 1) lab = zlab;
    }
    long lpad = zlab.empty() ? 0 : p.padding;
    long rpad = max_len - lpad - 4 - long(utf8_len(lab));
    out += blanks(lpad);
    out += lab;
    out += blanks(rpad);
}

}  // namespace

std::string show_plot(Plot& p, bool io_color) {
    std::string out;
    GraphicsArea& g = *p.graphics;
    char32_t blank_in = p.canvas ? blank(*p.canvas) : char32_t(BLANK);
    std::string blank_in_s = u8(blank_in);

    std::string xlab = p.xlabel, ylab = p.ylabel, zlab = p.zlabel;
    g.preprocess();
    long nr = nrows(g), nc = ncols(g);

    long p_width = nc + 2;
    if (p.compact_labels) {
        if (!xlab.empty()) p.label(Loc::B, xlab);
        if (!ylab.empty()) p.label(Loc::L, int(round_ties_up(double(nr) / 2.0)), ylab);
    }

    BorderStyle bs = (p.border == BorderStyle::None && p.canvas &&
                              p.canvas->kind == CanvasKind::Braille)
                         ? BorderStyle::BNone
                         : p.border;
    Border bmap = border(bs);
    ColorType bc = border_color();

    long max_len_l = 0, max_len_r = 0;
    if (p.labels && !p.labels_left.empty()) {
        for (const auto& kv : p.labels_left)
            max_len_l = std::max(max_len_l, long(utf8_len(no_ansi_escape(kv.second))));
    }
    if (p.labels && !p.labels_right.empty()) {
        for (const auto& kv : p.labels_right)
            max_len_r = std::max(max_len_r, long(utf8_len(no_ansi_escape(kv.second))));
    }
    long max_len_a = 0;
    if (p.labels) {
        for (const auto& s : {xlab, ylab, zlab})
            max_len_a = std::max(max_len_a, long(utf8_len(no_ansi_escape(s))));
    }
    if (!p.compact_labels && p.labels && !ylab.empty()) max_len_l += long(utf8_len(ylab)) + 1;

    bool has_labels =
        max_len_l > 0 || max_len_r > 0 || max_len_a > 0 || !p.decorations.empty();
    has_labels = has_labels && p.labels;

    long plot_offset = max_len_l + p.margin + p.padding;
    std::string border_left_pad = blanks(plot_offset);
    std::string plot_padding = blanks(p.padding);

    std::string cbar_pad;
    std::string min_z_str, max_z_str;
    long cbar_max_len = 0;
    if (p.cmap.bar) {
        auto fmt = [&](double x) {
            return nice_repr(roundable(x) ? x : float_round_log10(x), p.unicode_exponent,
                             p.thousands_separator);
        };
        min_z_str = fmt(p.cmap.lim[0]);
        max_z_str = fmt(p.cmap.lim[1]);
        long len_z_lab = long(utf8_len(no_ansi_escape(zlab)));
        cbar_max_len = std::max({long(utf8_len(min_z_str)), long(utf8_len(max_z_str)),
                                 4L + (len_z_lab > 0 ? p.padding + len_z_lab : 0)});
        cbar_pad = blanks(cbar_max_len);
    }

    std::string border_right_pad =
        p.cmap.bar ? blanks(max_len_r) : plot_padding + blanks(max_len_r);
    std::string border_right_cbar_pad = plot_padding + blanks(max_len_r) + cbar_pad;

    // title
    long h_ttl, w_ttl;
    {
        std::string rp = border_right_cbar_pad + "\n";
        auto r = print_title(out, io_color, border_left_pad, p.title, rp, blank_in, p_width, true);
        h_ttl = r.first;
        w_ttl = r.second;
    }
    long h_lbl = print_labels(out, io_color, p, Loc::T, nc - 2,
                              border_left_pad + blank_in_s,
                              blank_in_s + border_right_cbar_pad + "\n", blank_in);

    if (g.shown())
        print_border(out, io_color, bmap.tl,
                     repeat_str(u8(bmap.t), nc), bmap.tr,
                     border_left_pad,
                     border_right_pad + (p.cmap.bar ? "" : "\n"));

    if (p.cmap.bar)
        print_colorbar_lim(out, io_color, p, max_z_str, cbar_max_len, char32_t(BLANK_OUT), "\n");

    long y_lab_row = round_ties_up(double(nr) / 2.0);

    for (long row = 1; row <= nr; ++row) {
        out += blanks(p.margin);
        std::string left_str, right_str;
        ColorType left_col = bc, right_col = bc;
        long left_len = 0, right_len = 0;
        if (has_labels) {
            auto it = p.labels_left.find(int(row));
            if (it != p.labels_left.end()) left_str = it->second;
            auto it2 = p.labels_right.find(int(row));
            if (it2 != p.labels_right.end()) right_str = it2->second;
            auto it3 = p.colors_left.find(int(row));
            if (it3 != p.colors_left.end()) left_col = it3->second;
            auto it4 = p.colors_right.find(int(row));
            if (it4 != p.colors_right.end()) right_col = it4->second;
            std::string left_str_ = no_ansi_escape(left_str);
            std::string right_str_ = no_ansi_escape(right_str);
            left_len = long(utf8_len(left_str_));
            right_len = long(utf8_len(right_str_));
            if (!io_color) {
                left_str = left_str_;
                right_str = right_str_;
            }
            if (!p.compact_labels && row == y_lab_row) {
                print_color(out, io_color, false, INVALID_COLOR, ylab);
                out += blanks(max_len_l - long(utf8_len(ylab)) - left_len);
            } else {
                out += blanks(max_len_l - left_len);
            }
            print_color(out, io_color, false, left_col, left_str);
        }
        if (g.shown()) {
            out += plot_padding;
            print_color(out, io_color, false, bc, u8(bmap.l));
            out += g.print_row(int(row), io_color, false);
            print_color(out, io_color, false, bc, u8(bmap.r));
            out += plot_padding;
        }
        if (has_labels) {
            print_color(out, io_color, false, right_col, right_str);
            out += blanks(max_len_r - right_len);
        }
        if (p.cmap.bar)
            print_colorbar_row(out, io_color, p, row, nr, zlab, cbar_max_len, char32_t(BLANK_OUT));
        if (row < nr) out += '\n';
    }
    g.postprocess();

    if (g.shown() || p.cmap.bar || has_labels) out += '\n';

    if (g.shown())
        print_border(out, io_color, bmap.bl,
                     repeat_str(u8(bmap.b), nc), bmap.br,
                     border_left_pad, border_right_pad);
    if (p.cmap.bar)
        print_colorbar_lim(out, io_color, p, min_z_str, cbar_max_len, char32_t(BLANK_OUT), "");

    long w_lbl = 0;
    if (has_labels) {
        h_lbl += print_labels(out, io_color, p, Loc::B, nc - 2,
                              "\n" + border_left_pad + blank_in_s,
                              blank_in_s + border_right_cbar_pad, blank_in);
        if (!p.compact_labels) {
            auto r = print_title(out, io_color, "\n" + border_left_pad, xlab,
                                 border_right_cbar_pad, blank_in, p_width);
            h_lbl += r.first;
            w_lbl += r.second;
        }
    }
    (void)h_ttl;
    (void)w_ttl;
    (void)h_lbl;
    (void)w_lbl;
    return out;
}

void savefig(Plot& p, const std::string& filename, bool color) {
  const std::string lowered = [](std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return char(std::tolower(c)); });
    return s;
  }(filename);
  const std::size_t slash = lowered.find_last_of("/\\");
  const std::size_t dot = lowered.rfind('.');
  const std::string ext =
      (dot == std::string::npos || (slash != std::string::npos && dot < slash))
          ? std::string()
          : lowered.substr(dot);
  if (ext.empty() || ext == ".txt") {
    std::FILE* f = std::fopen(filename.c_str(), "wb");
    if (!f) throw std::runtime_error("savefig: cannot open \"" + filename + "\"");
    const std::string body = show_plot(p, color);
    std::fwrite(body.data(), 1, body.size(), f);
    std::fclose(f);
    return;
  }
  if (ext == ".svg" || ext == ".pdf") {
    VectorOptions vo;
    vo.color = color;
    const std::string body = (ext == ".svg") ? to_svg(p, vo) : to_pdf(p, vo);
    std::FILE* f = std::fopen(filename.c_str(), "wb");
    if (!f) throw std::runtime_error("savefig: cannot open \"" + filename + "\"");
    std::fwrite(body.data(), 1, body.size(), f);
    std::fclose(f);
    return;
  }
  if (ext == ".png")
    throw std::runtime_error(
        "savefig: png output needs a font rasterizer, which this port does not bundle");
  throw std::invalid_argument(
      "extension \"" + ext +
      "\" is unsupported: `savefig` only supports writing to `txt`, `svg` or `pdf` files");
}

}  // namespace unicodeplots