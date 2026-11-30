#include "unicodeplots/interface.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <stdexcept>

#include "unicodeplots/tables.hpp"

#include "unicode/unicode.h"

namespace unicodeplots {

namespace {

ColorType area_color(const GraphicsArea& g, const std::vector<ColorType>& cs,
                     ColorType fallback) {
    if (!cs.empty()) return cs.back();
    return fallback;
}

Plot area_plot(std::unique_ptr<GraphicsArea> g, const Options& o, BorderStyle border,
               const std::string& xlabel) {
    bool vis = true;
    if (auto* c = dynamic_cast<Canvas*>(g.get())) vis = c->visible;
    if (auto* b = dynamic_cast<BarplotGraphics*>(g.get())) vis = b->visible;
    if (auto* b = dynamic_cast<BoxplotGraphics*>(g.get())) vis = b->visible;
    int margin = o.margin, padding = o.padding;
    bool compact_labels = o.compact_labels;
    if (o.compact) {
        margin = padding = 0;
        compact_labels = true;
    }
    std::string xlab = o.xlabel.empty() ? xlabel : o.xlabel;
    return Plot::from_graphics(std::move(g), border, compact_labels, o.compact,
                               o.labels && vis, o.title, xlab, o.ylabel, o.zlabel, margin,
                               padding, o.unicode_exponent, o.thousands_separator, o.colorbar,
                               o.colorbar_border, o.colorbar_lim, o.colormap, MVP{});
}

// Base.alignment(io, x) for the printed representation of `x`
std::pair<int, int> alignment(const std::string& s) {
    std::size_t p = s.find('.');
    if (p == std::string::npos) return {int(s.size()), 0};
    return {int(p), int(s.size() - p - 1)};
}

}  // namespace

// ------------------------------------------------------------------ barplot

Plot barplot(const std::vector<std::string>& text, const std::vector<double>& heights,
             const Options& o) {
    if (text.size() != heights.size())
        throw std::invalid_argument("the given vectors must be of the same length");
    for (double h : heights)
        if (h < 0) throw std::invalid_argument("all values have to be >= 0");

    /* Julia splits multi-line labels into one row per line, padding the
       non-final lines with a height of `-1` (no bar). */
    std::vector<std::string> labels;
    std::vector<double> vals;
    for (std::size_t k = 0; k < text.size(); ++k) {
        if (text[k].find('\n') == std::string::npos) {
            labels.push_back(text[k]);
            vals.push_back(heights[k]);
            continue;
        }
        std::vector<std::string> lines;
        std::size_t b = 0;
        for (;;) {
            std::size_t e = text[k].find('\n', b);
            if (e == std::string::npos) {
                lines.push_back(text[k].substr(b));
                break;
            }
            lines.push_back(text[k].substr(b, e - b));
            b = e + 1;
        }
        for (std::size_t j = 0; j < lines.size(); ++j) {
            labels.push_back(lines[j]);
            vals.push_back(j + 1 == lines.size() ? heights[k] : -1.0);
        }
    }

    BarplotGraphics g;
    g.bars = vals;
    g.visible = o.visible;
    g.symbols = o.symbols;
    g.xscale = o.xscale;
    g.unicode_exponent = o.unicode_exponent;
    g.thousands_separator = o.thousands_separator;
    g.maximum = o.maximum;
    std::size_t imax = 0;
    double best = scale_apply(o.xscale, vals.empty() ? 0.0 : vals[0]);
    for (std::size_t i = 1; i < vals.size(); ++i) {
        double v = scale_apply(o.xscale, vals[i]);
        if (v > best) { best = v; imax = i; }
    }
    int len = vals.empty() ? 0 : int(g.formatter(vals[imax]).size());
    g.char_width = std::max(10, std::max(o.width, len + 7));
    // Julia: `color::Union{UserColorType, AbstractVector} = :green`, and the
    // series label uses `suitable_color(graphics, color)`.
    ColorType col = o.color != INVALID_COLOR
                        ? o.color
                        : (o.series_colors.empty() ? ansi_color(std::string("green"))
                                                   : o.series_colors.front());
    if (!o.series_colors.empty())
        g.colors = o.series_colors;
    else
        g.colors.assign(vals.size(), col);

    Plot p = area_plot(std::make_unique<BarplotGraphics>(std::move(g)), o,
                       o.border_given ? o.border : BorderStyle::Barplot,
                       transform_name(o.xscale));
    if (!o.name.empty()) p.label(Loc::R, o.name, col);
    for (std::size_t i = 0; i < labels.size(); ++i) p.label(Loc::L, int(i) + 1, labels[i]);
    return p;
}

void barplot_addrow(Plot& p, const std::vector<double>& heights,
                    const std::vector<ColorType>& colors) {
    auto* g = dynamic_cast<BarplotGraphics*>(p.graphics.get());
    if (!g) throw std::invalid_argument("not a barplot");
    std::size_t cur = g->bars.size();
    g->bars.insert(g->bars.end(), heights.begin(), heights.end());
    if (!colors.empty())
        g->colors.insert(g->colors.end(), colors.begin(), colors.end());
    else
        g->colors.resize(g->bars.size(), g->colors.empty() ? INVALID_COLOR : g->colors.back());
    (void)cur;
}

// --------------------------------------------------------------- histogram

namespace {

double eps_of(double x) {
    return x >= 0 ? std::nextafter(x, INFINITY) - x : x - std::nextafter(x, -INFINITY);
}

double exp10i(double k) { return std::pow(10.0, k); }

// `StatsBase.histrange(lo, hi, n, closed)` (StatsBase/src/hist.jl:42-104):
// nice 1/2/5 x 10^k bin widths, `start` snapped to a multiple of `step`.
std::vector<double> histrange(double lo, double hi, int n, bool closed_right) {
    double start = 0, step = 0, divisor = 1;
    int len = 0;
    if (hi == lo) {
        start = hi;
        // if step is below the floating-point spacing at `hi`, bump it up
        step = std::max(1.0, eps_of(start));
        divisor = 1.0;
        len = 1;
    } else {
        double bw = (hi - lo) / n;
        // a bin width below the floating-point spacing of the data would
        // stall the endpoint adjustments below
        bw = std::max(bw, std::max(eps_of(hi), eps_of(lo)));
        double lbw = std::log10(bw);
        if (lbw >= 0) {
            step = exp10i(std::floor(lbw));
            double r = bw / step;
            if (r <= 1.1) {
            } else if (r <= 2.2)
                step *= 2;
            else if (r <= 5.5)
                step *= 5;
            else
                step *= 10;
            divisor = 1.0;
            start = step * std::floor(lo / step);
            len = int(std::ceil((hi - start) / step));
        } else {
            divisor = exp10i(-std::floor(lbw));
            double r = bw * divisor;
            if (r <= 1.1) {
            } else if (r <= 2.2)
                divisor /= 2;
            else if (r <= 5.5)
                divisor /= 5;
            else
                divisor /= 10;
            step = 1.0;
            start = std::floor(lo * divisor);
            len = int(std::ceil(hi * divisor - start));
        }
    }
    // fix up endpoints (`len` counts bins; the last edge is `start + len*step`)
    if (closed_right) {  // (,]
        while (lo <= start / divisor) start -= step;
        while ((start + len * step) / divisor < hi) len += 1;
    } else {
        while (lo < start / divisor) start -= step;
        while ((start + len * step) / divisor <= hi) len += 1;
    }
    // `StepRangeLen(TwicePrecision((start, divisor)), TwicePrecision((step, divisor)), len)`
    // is the exactly-rounded `(start + i*step) / divisor`.
    std::vector<double> e(std::size_t(len) + 1);
    for (int i = 0; i <= len; ++i)
        e[std::size_t(i)] = double((long double)start + (long double)i * (long double)step) /
                            (long double)divisor;
    return e;
}

std::vector<double> hist_counts(const std::vector<double>& x, const std::vector<double>& e,
                                bool closed_right) {
    std::vector<double> c(e.size() - 1, 0.0);
    const std::size_t nbin = e.size() - 1;
    for (double v : x) {
        // `_edge_binindex` (StatsBase/src/hist.jl:240-244): `:left` bins are `[a, b)`
        // (`#edges <= x`), `:right` bins are `(a, b]` (`#edges < x`); out-of-range
        // indices are dropped by `checkbounds`.
        std::size_t k = closed_right
                            ? std::size_t(std::lower_bound(e.begin(), e.end(), v) - e.begin())
                            : std::size_t(std::upper_bound(e.begin(), e.end(), v) - e.begin());
        if (k >= 1 && k <= nbin) c[k - 1] += 1.0;
    }
    return c;
}

}  // namespace

Plot histogram(const std::vector<double>& x, bool closed_right, bool vertical, bool stats,
               int nbins, const Options& o) {
    // `nbins = get(kw, :nbins, sturges(len))`; `sturges(0) == 1`
    if (nbins <= 0) nbins = x.empty() ? 1 : int(std::ceil(std::log2(double(x.size())))) + 1;
    double lo = x.empty() ? 0.0 : *std::min_element(x.begin(), x.end());
    double hi = x.empty() ? 0.0 : *std::max_element(x.begin(), x.end());
    std::vector<double> e = histrange(lo, hi, nbins, closed_right);
    std::vector<double> counts = hist_counts(x, e, closed_right);

    if (!vertical) {
        const char* syms[] = {"\u258f", "\u258e", "\u258d", "\u258c",
                              "\u258b", "\u258a", "\u258c", "\u2588"};
        (void)syms;
        std::vector<std::string> labels(counts.size());
        std::vector<double> binwidths(counts.size());
        for (std::size_t i = 0; i < counts.size(); ++i)
            binwidths[i] = e[i + 1] - e[i];
        int pad_left = 0, pad_right = 0;
        std::vector<std::pair<int, int>> al(counts.size() * 2);
        for (std::size_t i = 0; i < counts.size(); ++i) {
            double bw = binwidths[i];
            double v1 = float_round_log10(e[i], bw);
            double v2 = float_round_log10(v1 + bw, bw);
            auto a1 = alignment(compact_repr(v1));
            auto a2 = alignment(compact_repr(v2));
            al[2 * i] = a1;
            al[2 * i + 1] = a2;
            pad_left = std::max(pad_left, std::max(a1.first, a2.first));
            pad_right = std::max(pad_right, std::max(a1.second, a2.second));
        }
        char l_chr = closed_right ? '(' : '[';
        char r_chr = closed_right ? ']' : ')';
        for (std::size_t i = 0; i < counts.size(); ++i) {
            double bw = binwidths[i];
            double v1 = float_round_log10(e[i], bw);
            double v2 = float_round_log10(v1 + bw, bw);
            auto a1 = al[2 * i];
            auto a2 = al[2 * i + 1];
            std::string s;
            s.push_back(l_chr);
            s.append(std::size_t(std::max(0, pad_left - a1.first)), ' ');
            s += compact_repr(v1);
            s.append(std::size_t(std::max(0, pad_right - a1.second)), ' ');
            s += ", ";
            s.append(std::size_t(std::max(0, pad_left - a2.first)), ' ');
            s += compact_repr(v2);
            s.append(std::size_t(std::max(0, pad_right - a2.second)), ' ');
            s.push_back(r_chr);
            labels[i] = s;
        }
        Options h = o;
        if (h.xlabel.empty()) h.xlabel = transform_name(o.xscale, "Frequency");
        // Julia: `symbols = ('▏','▎','▍','▌','▋','▊','▉','█')` (default argument).
        if (!h.symbols_given)
            h.symbols = {char32_t(0x258f), char32_t(0x258e), char32_t(0x258d), char32_t(0x258c),
                         char32_t(0x258b), char32_t(0x258a), char32_t(0x2589), char32_t(0x2588)};
        return barplot(labels, counts, h);
    }

    // vertical
    std::vector<double> centers(counts.size());
    for (std::size_t i = 0; i < counts.size(); ++i) centers[i] = (e[i] + e[i + 1]) / 2;
    Options vo = o;
    vo.canvas = CanvasKind::Block;
    vo.grid = false;
    vo.border = BorderStyle::Corners;
    vo.border_given = true;
    vo.xlim = {e.front(), e.back()};
    vo.ylim = {0.0, counts.empty() ? 1.0 : *std::max_element(counts.begin(), counts.end())};
    vo.width = int(centers.size());
    vo.width_auto = false;
    vo.xlabel = "";
    Plot p = make_plot(centers, counts, nullptr, vo);
    double max_val = vo.ylim[1];
    std::vector<std::string> syms;
    if (!o.symbols_given)
        syms = {"\u2581", "\u2582", "\u2583", "\u2584",
                "\u2585", "\u2586", "\u2587", "\u2588"};
    else
        for (char32_t s : o.symbols) {
            std::string t;
            rich::unicode::encode_utf8(s, t);
            syms.push_back(std::move(t));
        }
    int nsyms = int(syms.size());
    int nr = nrows(*p.canvas);
    ColorType col = ansi_color(std::string("green"));
    double delta = max_val / nr;
    for (std::size_t i = 0; i < centers.size(); ++i) {
        double y = counts[i];
        double frac = max_val > 0 ? std::max(y, 0.0) / max_val : 0.0;
        int n_full = nsyms > 1 ? int(std::floor(frac * nr)) : int(std::floor(frac * nr + 0.5));
        for (int r = 1; r <= n_full; ++r)
            annotate(p.can(), centers[i], (r - 0.5) * delta, syms[nsyms - 1], col, p.can().blend);
        if (nsyms > 1) {
            double rem = frac * nr - n_full;
            if (rem > 0) {
                int I = int(std::nearbyint(rem * nsyms));
                if (1 <= I && I <= nsyms)
                    annotate(p.can(), centers[i], (n_full + 0.5) * delta, syms[I - 1], col,
                             p.can().blend);
            }
        }
    }
    if (stats) {
        double mx = *std::min_element(x.begin(), x.end());
        double Mx = *std::max_element(x.begin(), x.end());
        double mu = 0;
        for (double v : x) mu += v;
        mu /= double(x.size());
        double var = 0;
        for (double v : x) var += (v - mu) * (v - mu);
        var /= double(x.size());
        // Julia: `lpad(round(μ; digits = 2), digits + 1)` -- `round(::Float64, digits)`
        // is ties-to-even, and the value is printed with the shortest round-trip repr.
        std::string mus = compact_repr(std::nearbyint(mu * 100.0) / 100.0);
        std::string sig = compact_repr(std::nearbyint(std::sqrt(var) * 100.0) / 100.0);
        auto lpad = [](std::string s, int n) {
            while (int(s.size()) < n) s.insert(s.begin(), ' ');
            return s;
        };
        p.xlabel = "\u03bc \u00b1 \u03c3: " + lpad(mus, 3) + " \u00b1 " + lpad(sig, 3);
        (void)mx; (void)Mx;
    }
    return p;
}

// ----------------------------------------------------------------- lineplot

Plot lineplot(const std::vector<double>& x, const std::vector<double>& y,
              const std::vector<double>* z, const Options& o) {
    return make_plot(x, y, z, o);
}

void lineplot_add(Plot& p, const std::vector<double>& x, const std::vector<double>& y,
                  const std::vector<double>* z, ColorType color, const std::string& name,
                  int head_tail, double head_tail_frac) {
    if (!name.empty()) p.label(Loc::R, name, color);
    p.lines(x, y, z, color);
    if (head_tail == 0 || x.empty()) {
        p.series += 1;
        return;
    }
    const int nx = int(x.size());
    /* Julia: `n = min(round(Int, frac * nx, RoundToZero), nx - 1)` and
       `callable = n > 0 ? lines! : points!` -- with `n == 0` the head/tail is a
       single point at the series end/start. */
    const int n = std::min(int(head_tail_frac * double(nx)), nx - 1);
    const auto head = [&](bool at_end) {
        const std::size_t first = at_end ? std::size_t(nx - n - 1) : 0;
        const std::size_t last = at_end ? std::size_t(nx) : std::size_t(n + 1);
        std::vector<double> hx(x.begin() + first, x.begin() + last);
        std::vector<double> hy(y.begin() + first, y.begin() + last);
        const std::vector<double>* hz = nullptr;
        std::vector<double> hzbuf;
        if (z && z->size() >= x.size()) {
            hzbuf.assign(z->begin() + first, z->begin() + last);
            hz = &hzbuf;
        }
        const ColorType hc = complement(color);
        if (n > 0) p.lines(hx, hy, hz, hc);
        else p.points(hx, hy, hc, false);
    };
    // Julia: `:head` colours the *end* of the series, `:tail` the beginning.
    if (head_tail == 1 || head_tail == 3) head(true);
    if (head_tail == 2 || head_tail == 3) head(false);
    p.series += 1;
}

// Julia `lineplot!(p, x, y; color = colors)` with `x`/`y` vectors of vectors:
// one polyline per index, coloured `colors[i]`.
void lineplot_add(Plot& p, const std::vector<std::vector<double>>& x,
                  const std::vector<std::vector<double>>& y,
                  const std::vector<ColorType>& colors, const std::string& name) {
    if (!name.empty()) p.label(Loc::R, name, colors.front());
    for (std::size_t i = 0; i < colors.size(); ++i) p.lines(x[i], y[i], nullptr, colors[i]);
    p.series += 1;
}

void vline_add(Plot& p, double x, const std::vector<double>* y, ColorType color) {
    std::vector<double> ys;
    if (y) ys = *y;
    else {
        int nr = nrows(*p.canvas);
        ys.resize(std::size_t(nr));
        for (int i = 0; i < nr; ++i)
            ys[std::size_t(i)] = p.can().origin_y + p.can().height * i / (nr - 1);
    }
    std::vector<double> xs(ys.size(), x);
    p.lines(xs, ys, nullptr, color);
}

void hline_add(Plot& p, double y, const std::vector<double>* x, ColorType color) {
    std::vector<double> xs;
    if (x) xs = *x;
    else {
        int nc = ncols(*p.canvas);
        xs.resize(std::size_t(nc));
        for (int i = 0; i < nc; ++i)
            xs[std::size_t(i)] = p.can().origin_x + p.can().width * i / (nc - 1);
    }
    std::vector<double> ys(xs.size(), y);
    p.lines(xs, ys, nullptr, color);
}

// -------------------------------------------------------------- scatterplot

Plot scatterplot(const std::vector<double>& x, const std::vector<double>& y,
                 const std::vector<double>* z, const Options& o) {
    Plot p = make_plot(x, y, z, o);
    ColorType col = o.color != INVALID_COLOR ? o.color : p.next_color();
    if (!o.name.empty()) p.label(Loc::R, o.name, col);
    bool pixel = o.markers.empty();
    if (!pixel)
        pixel = o.markers.size() == 1 && (o.markers[0] == "pixel" || o.markers[0] == "auto");
    if (pixel) {
        p.points(x, y, col, p.can().blend);
    } else {
        if (z) throw std::invalid_argument("unsupported scatter with 3D data");
        for (std::size_t i = 0; i < x.size(); ++i) {
            const std::string& mn = o.markers[i % o.markers.size()];
            std::optional<Marker> m = marker_from_name(mn);
            if (!m) continue;
            std::string s;
            rich::unicode::encode_utf8(marker_char(*m), s);
            annotate(p.can(), x[i], y[i], s, col, p.can().blend);
        }
    }
    p.series += 1;
    return p;
}

// ------------------------------------------------------------------ stairs

std::pair<std::vector<double>, std::vector<double>> compute_stair_lines(
    const std::vector<double>& X, const std::vector<double>& Y, bool post_style) {
    std::size_t n = X.size();
    std::vector<double> xv(2 * n - 1), yv(2 * n - 1);
    xv[0] = X[0];
    yv[0] = Y[0];
    std::size_t o = 0;
    for (std::size_t i = 1; i < n; ++i) {
        if (post_style) {
            xv[i + o] = X[i];
            xv[i + o + 1] = X[i];
            yv[i + o] = Y[i - 1];
            yv[i + o + 1] = Y[i];
        } else {
            xv[i + o] = X[i - 1];
            xv[i + o + 1] = X[i];
            yv[i + o] = Y[i];
            yv[i + o + 1] = Y[i];
        }
        o += 1;
    }
    return {xv, yv};
}

// ----------------------------------------------------------------- boxplot

namespace {
ColorType boxplot_color(const Options& o, std::size_t i) {
    if (i < o.series_colors.size()) return o.series_colors[i];
    return o.color != INVALID_COLOR ? o.color : ansi_color(std::string("green"));
}
}  // namespace

Plot boxplot(const std::vector<std::string>& text,
             const std::vector<std::vector<double>>& data, const Options& o) {
    if (text.size() != data.size())
        throw std::invalid_argument("wrong number of text");
    if (data.empty()) throw std::invalid_argument("wrong number of text");

    double mi = 0, ma = 0;
    bool any = false;
    for (const auto& d : data)
        for (double v : d) {
            if (!any) {
                mi = ma = v;
                any = true;
            } else {
                mi = std::min(mi, v);
                ma = std::max(ma, v);
            }
        }
    double min_x, max_x;
    if (is_auto(o.xlim)) {
        if (!any) {
            min_x = -1;
            max_x = 1;
        } else {
            Lim r = plotting_range_narrow(mi, ma);
            min_x = r[0];
            max_x = r[1];
        }
    } else {
        min_x = o.xlim[0];
        max_x = o.xlim[1];
    }
    int width = std::max(o.width, 10);
    BoxplotGraphics g;
    g.char_width = width;
    g.visible = o.visible;
    g.min_x = min_x;
    g.max_x = max_x;
    for (std::size_t i = 0; i < data.size(); ++i) {
        const auto& d = data[i];
        double lmi = d.empty() ? 0.0 : *std::min_element(d.begin(), d.end());
        double lma = d.empty() ? 1.0 : *std::max_element(d.begin(), d.end());
        FiveNumberSummary s;
        s.minimum = lmi;
        s.lower_quartile = percentile(d, 25);
        s.median = percentile(d, 50);
        s.upper_quartile = percentile(d, 75);
        s.maximum = lma;
        g.data.push_back(s);
        g.colors.push_back(boxplot_color(o, i));
        g.min_x = std::min(lmi, g.min_x);
        g.max_x = std::max(lma, g.max_x);
    }
    if (g.min_x == g.max_x) {
        g.min_x -= 1;
        g.max_x += 1;
    }

    const double gmin = g.min_x, gmax = g.max_x;
    Plot p = area_plot(std::make_unique<BoxplotGraphics>(std::move(g)), o,
                       o.border_given ? o.border : BorderStyle::Corners, "");
    ColorType bc = ansi_color(std::string("dark_gray"));
    auto nr = [&](double v) { return nice_repr(v, p.unicode_exponent, p.thousands_separator); };
    p.label(Loc::BL, nr(gmin), bc);
    p.label(Loc::B, nr((gmin + gmax) / 2), bc);
    p.label(Loc::BR, nr(gmax), bc);
    for (std::size_t i = 0; i < text.size(); ++i)
        if (!text[i].empty()) p.label(Loc::L, 3 * int(i) + 2, text[i]);
    return p;
}

void boxplot_add(Plot& p, const std::vector<double>& d, const std::string& name,
                 ColorType color) {
    if (d.empty()) throw std::invalid_argument("can't append empty array to boxplot");
    auto* g = dynamic_cast<BoxplotGraphics*>(p.graphics.get());
    if (!g) throw std::invalid_argument("not a boxplot");
    FiveNumberSummary s;
    s.minimum = *std::min_element(d.begin(), d.end());
    s.maximum = *std::max_element(d.begin(), d.end());
    s.lower_quartile = percentile(d, 25);
    s.median = percentile(d, 50);
    s.upper_quartile = percentile(d, 75);
    g->data.push_back(s);
    g->colors.push_back(color != INVALID_COLOR ? color
                                               : ansi_color(std::string("green")));
    g->min_x = std::min(s.minimum, g->min_x);
    g->max_x = std::max(s.maximum, g->max_x);
    if (!name.empty()) p.label(Loc::L, 3 * int(g->data.size()) - 1, name);
    // Julia's `boxplot!` labels the axis without a colour (only the `boxplot`
    // constructor passes `BORDER_COLOR[]`).
    auto nr = [&](double v) { return nice_repr(v, p.unicode_exponent, p.thousands_separator); };
    p.label(Loc::BL, nr(g->min_x));
    p.label(Loc::B, nr((g->min_x + g->max_x) / 2));
    p.label(Loc::BR, nr(g->max_x));
}

// ------------------------------------------------------------- densityplot

Plot densityplot(const std::vector<double>& x, const std::vector<double>& y,
                 const Options& o) {
    Options d = o;
    d.canvas = CanvasKind::Density;
    d.grid = false;
    Plot p = make_plot(x, y, nullptr, d);
    // Julia: `densityplot` ends in `scatterplot!(plot, x, y; okw...)`.
    ColorType col = o.color != INVALID_COLOR ? o.color : p.next_color();
    p.points(x, y, col, p.can().blend);
    if (!o.name.empty()) p.label(Loc::R, o.name, col);
    p.series += 1;
    return p;
}

// --------------------------------------------------------------- polarplot

Plot polarplot(const std::vector<double>& theta, const std::vector<double>& r,
               const Options& o, bool degrees, int num_rad_lab, double ang_rad_lab,
               bool scatter) {
    double mr, Mr;
    if (is_auto(o.rlim)) {
        mr = r.empty() ? 0.0 : *std::min_element(r.begin(), r.end());
        Mr = r.empty() ? 0.0 : *std::max_element(r.begin(), r.end());
    } else {
        mr = o.rlim[0];
        Mr = o.rlim[1];
    }
    Options po = o;
    po.xlim = {-Mr, Mr};
    po.ylim = {-Mr, Mr};
    po.grid = false;
    /* Julia's `border = :none` is a default that user keywords override. */
    if (!o.border_given) {
        po.border = BorderStyle::None;
        po.border_given = true;
    }
    po.xticks = false;
    po.yticks = false;
    po.blend = false;
    Plot p = make_plot(std::vector<double>{-Mr, Mr}, std::vector<double>{-Mr, Mr}, nullptr,
                       po);

    ColorType gc = ansi_color(std::string("dark_gray"));
    /* Julia: `theta = range(0, 2π; length = 360)` (LinRange). */
    std::vector<double> t(360);
    for (int i = 0; i < 360; ++i) {
        const double u = double(i) / 359.0;
        t[std::size_t(i)] = u == 1.0 ? 2 * Pi : u * (2 * Pi);
    }
    std::vector<double> cx(360), cy(360);
    for (int i = 0; i < 360; ++i) {
        cx[std::size_t(i)] = Mr * std::cos(t[std::size_t(i)]);
        cy[std::size_t(i)] = Mr * std::sin(t[std::size_t(i)]);
    }
    p.lines(cx, cy, nullptr, gc);
    for (int k = 0; k <= 8; ++k) {
        double th = Pi / 4 * k;
        std::vector<double> x2{mr * std::cos(th), Mr * std::cos(th)};
        std::vector<double> y2{mr * std::sin(th), Mr * std::sin(th)};
        p.lines(x2, y2, nullptr, gc);
    }
    ColorType col = o.color != INVALID_COLOR ? o.color : p.next_color();
    std::vector<double> px(r.size()), py(r.size());
    for (std::size_t i = 0; i < r.size(); ++i) {
        px[i] = r[i] * std::cos(theta[i]);
        py[i] = r[i] * std::sin(theta[i]);
    }
    if (scatter)
        p.points(px, py, col, p.can().blend);
    else
        p.lines(px, py, nullptr, col);
    int row = int(std::ceil(nrows(*p.canvas) / 2.0));
    p.label(Loc::R, row, degrees ? "0\u00b0" : "0", gc);
    p.label(Loc::T, degrees ? "90\u00b0" : "\u03c0 / 2", gc);
    p.label(Loc::L, row, degrees ? "180\u00b0" : "\u03c0", gc);
    p.label(Loc::B, degrees ? "270\u00b0" : "3\u03c0 / 2", gc);
    /* Julia: `range(mr, Mr; length = num_rad_lab)` (LinRange). */
    const double rr_d = double(num_rad_lab - 1);
    for (int i = 0; i < num_rad_lab; ++i) {
        const double u = num_rad_lab == 1 ? 0.0 : double(i) / rr_d;
        const double rr = num_rad_lab == 1 ? mr : (u == 1.0 ? Mr : mr + u * (Mr - mr));
        char buf[32];
        if (std::floor(rr) == rr)
            std::snprintf(buf, sizeof buf, "%d", int(rr));
        else
            std::snprintf(buf, sizeof buf, "%.1f", rr);
        p.annotate(rr * std::cos(ang_rad_lab), rr * std::sin(ang_rad_lab), buf, gc,
                   p.can().blend);
    }
    return p;
}

// --------------------------------------------------------------------- spy

Plot spy(const SpyData& d, const Options& o, bool show_zeros) {
    const double none = std::numeric_limits<double>::quiet_NaN();
    DimRes dim = canvas_dims(o.canvas, d.nrow, d.ncol, o.maxheight, o.maxwidth,
                             o.height_set ? double(o.height) : none,
                             o.width_set ? double(o.width) : none, o.margin, o.padding,
                             o.fix_ar, 9, 6);

    Options so = o;
    so.ylim = {1.0, double(d.nrow)};
    so.xlim = {1.0, double(d.ncol)};
    so.grid = false;
    so.height = dim.height;
    so.height_auto = false;
    so.height_set = true;
    so.width = dim.width;
    so.width_auto = false;
    so.width_set = true;
    so.canvas_height = 1.0 + double(d.nrow);
    so.canvas_width = 1.0 + double(d.ncol);

    Plot p = make_plot(std::vector<double>{so.xlim[0], so.xlim[1]},
                       std::vector<double>{so.ylim[0], so.ylim[1]}, nullptr, so);

    std::vector<double> xs(d.cols.begin(), d.cols.end());
    std::vector<double> ys(d.rows.begin(), d.rows.end());
    if (o.color != INVALID_COLOR) {
        p.points(xs, ys, o.color, p.can().blend);
        p.label(Loc::R, 1, show_zeros ? "\u2a75 0" : "\u2260 0", o.color);
    } else if (show_zeros) {
        ColorType g = ansi_color(std::string("green"));
        p.points(xs, ys, g, p.can().blend);
        p.label(Loc::R, 1, "\u2a75 0", g);
    } else {
        std::vector<double> pc, pr, nc, nr;
        for (std::size_t i = 0; i < d.vals.size(); ++i) {
            if (d.vals[i] > 0) {
                pc.push_back(double(d.cols[i]));
                pr.push_back(double(d.rows[i]));
            } else {
                nc.push_back(double(d.cols[i]));
                nr.push_back(double(d.rows[i]));
            }
        }
        ColorType red = ansi_color(std::string("red"));
        ColorType blue = ansi_color(std::string("blue"));
        p.points(pc, pr, red, p.can().blend);
        p.points(nc, nr, blue, p.can().blend);
        p.label(Loc::R, 1, "> 0", red);
        p.label(Loc::R, 2, "< 0", blue);
    }
    if (p.xlabel.empty())
        p.xlabel = nice_repr(std::int64_t(d.vals.size()), o.unicode_exponent,
                             o.thousands_separator) +
                   (show_zeros ? " \u2a75 0" : " \u2260 0");
    return p;
}

// ------------------------------------------------------------- imageplot

namespace {

// ImageFiltering.restrict: one 2x2 box average per output pixel.
std::vector<std::uint8_t> restrict2(const std::vector<std::uint8_t>& src, int h, int w, int& oh,
                                    int& ow) {
    oh = (h + 1) / 2;
    ow = (w + 1) / 2;
    std::vector<std::uint8_t> dst(static_cast<std::size_t>(oh) * static_cast<std::size_t>(ow) * 3);
    for (int y = 0; y < oh; ++y) {
        for (int x = 0; x < ow; ++x) {
            for (int c = 0; c < 3; ++c) {
                int sum = 0, n = 0;
                for (int dy = 0; dy < 2; ++dy) {
                    for (int dx = 0; dx < 2; ++dx) {
                        int yy = 2 * y + dy, xx = 2 * x + dx;
                        if (yy >= h || xx >= w) continue;
                        sum += src[(static_cast<std::size_t>(yy) * w + xx) * 3 + c];
                        ++n;
                    }
                }
                dst[(static_cast<std::size_t>(y) * ow + x) * 3 + c] =
                    static_cast<std::uint8_t>((sum + n / 2) / n);
            }
        }
    }
    return dst;
}

}  // namespace

Plot imageplot(const ImageData& img, const Options& o) {
    if (img.h <= 0 || img.w <= 0)
        throw std::invalid_argument("the image must have a positive height and width");
    if (img.rgb.size() != static_cast<std::size_t>(img.h) * static_cast<std::size_t>(img.w) * 3)
        throw std::invalid_argument("rgb must hold h * w * 3 bytes");

    // XTermColors `_downscale_small`: `maxheight, maxwidth = max.(maxsize, 5)`.
    const int maxheight = std::max(o.height, 5);
    const int maxwidth = std::max(o.width, 5);
    int h = img.h, w = img.w;
    std::vector<std::uint8_t> px = img.rgb;
    while ((h + 1) / 2 > maxheight || w > maxwidth) {
        int nh = 0, nw = 0;
        px = restrict2(px, h, w, nh, nw);
        h = nh;
        w = nw;
    }

    // SmallBlocks encoder: one `▀` per cell, fg = upper pixel, bg = lower one.
    const int rows = (h + 1) / 2;
    ImageGraphics g;
    g.encoded_h = rows;
    g.encoded_w = w;
    g.chars.assign(static_cast<std::size_t>(rows), std::vector<char32_t>(w, char32_t(0x2580)));
    g.fgcols.assign(static_cast<std::size_t>(rows), std::vector<ColorType>(w, INVALID_COLOR));
    g.bgcols.assign(static_cast<std::size_t>(rows), std::vector<ColorType>(w, INVALID_COLOR));
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < w; ++c) {
            const std::size_t top = (static_cast<std::size_t>(2 * r) * w + c) * 3;
            g.fgcols[r][c] = (static_cast<std::uint32_t>(px[top]) << 16) |
                             (static_cast<std::uint32_t>(px[top + 1]) << 8) |
                             static_cast<std::uint32_t>(px[top + 2]);
            if (2 * r + 1 >= h) continue;  // last row: upper pixel only
            const std::size_t bot = (static_cast<std::size_t>(2 * r + 1) * w + c) * 3;
            g.bgcols[r][c] = (static_cast<std::uint32_t>(px[bot]) << 16) |
                             (static_cast<std::uint32_t>(px[bot + 1]) << 8) |
                             static_cast<std::uint32_t>(px[bot + 2]);
        }
    }
    return area_plot(std::make_unique<ImageGraphics>(std::move(g)), o, BorderStyle::Corners, "");
}

}  // namespace unicodeplots