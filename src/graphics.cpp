#include "unicodeplots/graphics.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <limits>
#include <string>

#include "unicode/unicode.h"

namespace unicodeplots {

int nrows(const GraphicsArea& c) { return int(c.nrows_ncols().first); }
int ncols(const GraphicsArea& c) { return int(c.nrows_ncols().second); }

namespace {

std::string repeat_str(const std::string& s, int n) {
    std::string r;
    if (n <= 0) return r;
    r.reserve(s.size() * static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) r += s;
    return r;
}

}  // namespace

// ---------------------------------------------------------------- generic show

std::string print_graphics(GraphicsArea& c, bool io_color) {
    std::string out;
    c.preprocess();
    int nr = nrows(c);
    for (int row = 1; row <= nr; ++row) {
        out += c.print_row(row, io_color, false);
        if (row < nr) out += '\n';
    }
    c.postprocess();
    return out;
}

std::string show_graphics(GraphicsArea& c, bool io_color) {
    std::string out;
    const Border& bd = border(BorderStyle::Solid);
    ColorType bc = ansi_color(std::string("dark_gray"));
    int bd_len = ncols(c);
    std::string mid = repeat_str(u8(bd.t), bd_len);
    print_color(out, io_color, false, bc, u8(bd.tl) + mid + u8(bd.tr));
    out += '\n';
    c.preprocess();
    for (int row = 1; row <= nrows(c); ++row) {
        print_color(out, io_color, false, bc, u8(bd.l));
        out += c.print_row(row, io_color, false);
        print_color(out, io_color, false, bc, u8(bd.r));
        if (row < nrows(c)) out += '\n';
    }
    c.postprocess();
    out += '\n';
    print_color(out, io_color, false, bc,
                u8(bd.bl) + repeat_str(u8(bd.b), bd_len) + u8(bd.br));
    return out;
}

// ---------------------------------------------------------------- barplot

void BarplotGraphics::preprocess() {
    max_val = -Inf;
    std::size_t i = 0;
    for (std::size_t k = 0; k < bars.size(); ++k) {
        double v = scale_apply(xscale, bars[k]);
        if (k == 0 || v > max_val) {
            max_val = v;
            i = k;
        }
    }
    max_val = std::max(max_val, maximum);
    max_len = i < bars.size() ? utf8_len(formatter(bars[i])) : 0;
}

std::string BarplotGraphics::print_row(int row, bool io_color, bool nocol) const {
    std::string out;
    double val = scale_apply(xscale, bars[std::size_t(row - 1)]);
    std::size_t nsyms = symbols.size();
    double frac = max_val > 0 ? std::max(val, 0.0) / max_val : 0.0;
    int max_bar_width = std::max(char_width - 2 - int(max_len), 1);
    double raw = frac * max_bar_width;
    long bar_head = nsyms > 1 ? long(std::floor(raw)) : long(std::floor(raw + 0.5));
    ColorType col = colors[std::size_t(row - 1)];

    std::string piece;
    for (long k = 0; k < bar_head; ++k) rich::unicode::encode_utf8(symbols[nsyms - 1], piece);
    print_color(out, io_color, nocol, col, piece);

    if (nsyms > 1) {
        double rem = (raw - double(bar_head)) * double(nsyms - 2);
        piece.clear();
        if (rem > 0) {
            long idx = long(std::nearbyint(rem));
            if (idx < 0) idx = 0;
            if (std::size_t(idx) >= nsyms) idx = long(nsyms) - 1;
            rich::unicode::encode_utf8(symbols[std::size_t(idx)], piece);
        } else {
            piece = " ";
        }
        print_color(out, io_color, nocol, col, piece);
        bar_head += 1;
    }
    long len = -1;
    if (bars[std::size_t(row - 1)] >= 0) {
        std::string bar_lbl = formatter(bars[std::size_t(row - 1)]);
        print_color(out, io_color, nocol, INVALID_COLOR, " " + bar_lbl);
        len = long(utf8_len(bar_lbl));
    }
    long pad_len = std::max(long(max_bar_width) + 1 + long(max_len) - bar_head - len, 0L);
    out.append(std::size_t(pad_len), ' ');
    return out;
}

// ---------------------------------------------------------------- boxplot

double percentile(std::vector<double> v, double p) {
    if (v.empty()) return 0;
    std::sort(v.begin(), v.end());
    double h = (double(v.size()) - 1.0) * p / 100.0;
    double lo = std::floor(h);
    double hi = std::ceil(h);
    double a = v[static_cast<std::size_t>(lo)];
    double b = v[static_cast<std::size_t>(hi)];
    return a + (h - lo) * (b - a);
}

std::string BoxplotGraphics::print_row(int row, bool io_color, bool nocol) const {
    std::string out;
    std::size_t I = static_cast<std::size_t>((row - 1) / 3);
    const FiveNumberSummary& s = data[I];
    int sr = (row - 1) % 3;  // 0,1,2
    static const char32_t MIN_C[3] = {0x2577, 0x251C, 0x2575};
    static const char32_t LINE_C[3] = {0x20, 0x2500, 0x20};
    static const char32_t LBOX[3] = {0x250C, 0x2524, 0x2514};
    static const char32_t LINEBOX[3] = {0x2500, 0x20, 0x2500};
    static const char32_t MED[3] = {0x252C, 0x2502, 0x2534};
    static const char32_t RBOX[3] = {0x2510, 0x251C, 0x2518};
    static const char32_t MAXC[3] = {0x2577, 0x2524, 0x2575};

    std::vector<char32_t> chars(static_cast<std::size_t>(char_width), char32_t(0x20));
    auto tr = [&](double value) {
        long r = static_cast<long>(std::nearbyint((value - min_x) / (max_x - min_x) * char_width));
        return std::max(1L, std::min(static_cast<long>(char_width), r));
    };
    chars[static_cast<std::size_t>(tr(s.minimum) - 1)] = MIN_C[sr];
    chars[static_cast<std::size_t>(tr(s.lower_quartile) - 1)] = LBOX[sr];
    chars[static_cast<std::size_t>(tr(s.median) - 1)] = MED[sr];
    chars[static_cast<std::size_t>(tr(s.upper_quartile) - 1)] = RBOX[sr];
    chars[static_cast<std::size_t>(tr(s.maximum) - 1)] = MAXC[sr];
    for (long i = tr(s.minimum) + 1; i <= tr(s.lower_quartile) - 1; ++i)
        chars[static_cast<std::size_t>(i - 1)] = LINE_C[sr];
    for (long i = tr(s.lower_quartile) + 1; i <= tr(s.median) - 1; ++i)
        chars[static_cast<std::size_t>(i - 1)] = LINEBOX[sr];
    for (long i = tr(s.median) + 1; i <= tr(s.upper_quartile) - 1; ++i)
        chars[static_cast<std::size_t>(i - 1)] = LINEBOX[sr];
    for (long i = tr(s.upper_quartile) + 1; i <= tr(s.maximum) - 1; ++i)
        chars[static_cast<std::size_t>(i - 1)] = LINE_C[sr];

    std::string piece;
    for (char32_t ch : chars) rich::unicode::encode_utf8(ch, piece);
    ColorType col = I < colors.size() ? colors[I] : ansi_color(std::string("green"));
    print_color(out, io_color, nocol, col, piece);
    return out;
}

// ---------------------------------------------------------------- image

std::string ImageGraphics::print_row(int row, bool io_color, bool nocol) const {
    std::string out;
    if (row < 1 || row > encoded_h) return out;
    const auto& bg = bgcols[static_cast<std::size_t>(row - 1)];
    const auto& fg = fgcols[static_cast<std::size_t>(row - 1)];
    const auto& ch = chars[static_cast<std::size_t>(row - 1)];
    for (std::size_t col = 0; col < static_cast<std::size_t>(encoded_w); ++col) {
        std::optional<ColorType> bgc;
        if (bg[col] != INVALID_COLOR) bgc = bg[col];
        std::string s;
        rich::unicode::encode_utf8(ch[col], s);
        print_color(out, io_color, nocol, fg[col], s, bgc);
    }
    return out;
}


// ------------------------------------------------------------- BarplotGraphics

BarplotGraphics::BarplotGraphics(std::vector<double> bars_, int char_width_, ColorType color,
                                 Scale xscale_, const std::vector<char32_t>& symbols_,
                                 bool unicode_exponent_, char thousands_separator_)
    : bars(std::move(bars_)),
      char_width(std::max(10, char_width_)),
      maximum(-Inf),
      symbols(symbols_),
      unicode_exponent(unicode_exponent_),
      thousands_separator(thousands_separator_),
      xscale(xscale_) {
    std::size_t imax = 0;
    double best = -Inf;
    for (std::size_t i = 0; i < bars.size(); ++i) {
        double v = scale_apply(xscale, bars[i]);
        if (i == 0 || v > best) { best = v; imax = i; }
    }
    if (!bars.empty()) {
        char buf[32];
        std::snprintf(buf, sizeof buf, "%.0f", bars[imax]);
        char_width = std::max(char_width, int(std::char_traits<char>::length(buf)) + 7);
    }
    colors.assign(bars.size(), color);
}

void BarplotGraphics::addrow(double bar, ColorType color) {
    bars.push_back(bar);
    colors.push_back(color == INVALID_COLOR && !colors.empty() ? colors.back() : color);
}

void BarplotGraphics::addrow(const std::vector<double>& bars_,
                             const std::vector<ColorType>& colors_) {
    bars.insert(bars.end(), bars_.begin(), bars_.end());
    if (!colors_.empty())
        colors.insert(colors.end(), colors_.begin(), colors_.end());
    else
        colors.resize(bars.size(), colors.empty() ? INVALID_COLOR : colors.back());
}

// ------------------------------------------------------------- BoxplotGraphics

BoxplotGraphics::BoxplotGraphics(const std::vector<double>& d, int char_width_, ColorType color,
                                 double min_x_, double max_x_)
    : char_width(std::max(10, char_width_)), min_x(min_x_), max_x(max_x_) {
    double mi = 0, ma = 0;
    if (!d.empty()) {
        mi = ma = d.front();
        for (double v : d) {
            mi = std::min(mi, v);
            ma = std::max(ma, v);
        }
    }
    if (std::isnan(min_x)) min_x = mi;
    if (std::isnan(max_x)) max_x = ma;
    if (min_x == max_x) {
        min_x -= 1;
        max_x += 1;
    }
    colors.assign(1, color);
    data.push_back({mi, percentile(d, 25), percentile(d, 50), percentile(d, 75), ma});
}

void BoxplotGraphics::addseries(const std::vector<double>& d) {
    double mi = d.front(), ma = d.front();
    for (double v : d) {
        mi = std::min(mi, v);
        ma = std::max(ma, v);
    }
    data.push_back({mi, percentile(d, 25), percentile(d, 50), percentile(d, 75), ma});
    min_x = std::min(min_x, mi);
    max_x = std::max(max_x, ma);
    colors.push_back(colors.empty() ? INVALID_COLOR : colors.back());
}
}  // namespace unicodeplots