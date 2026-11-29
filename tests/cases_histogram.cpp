// Reference cases for UnicodePlots.jl `test/tst_histogram.jl`.
#include "cases.hpp"
#include <algorithm>
#include <cmath>
#include <string>
#include <utility>
#include <vector>
#include "rng.hpp"
#include "unicodeplots/common.hpp"
#include "unicodeplots/interface.hpp"

namespace refcases {

namespace {

using unicodeplots::BorderStyle;
using unicodeplots::ColorType;
using unicodeplots::Options;
using unicodeplots::Plot;
using unicodeplots::Scale;
using unicodeplots::ansi_color;
using unicodeplots::barplot;
using unicodeplots::compact_repr;
using unicodeplots::float_round_log10;
using unicodeplots::histogram;
using unicodeplots::transform_name;

// `Base.alignment(io, x)` for the printed representation of `x`
std::pair<int, int> alignment(const std::string& s) {
    const std::size_t p = s.find('.');
    if (p == std::string::npos) return {int(s.size()), 0};
    return {int(p), int(s.size() - p - 1)};
}

// `horizontal_histogram(hist)` for a non-uniform `Histogram` (bargraphics.jl)
Plot horizontal_histogram(const std::vector<double>& edges,
                          const std::vector<double>& counts, const Options& o) {
    const std::size_t n = counts.size();
    std::vector<double> binwidths(n);
    int pad_left = 0, pad_right = 0;
    std::vector<std::pair<int, int>> al(2 * n);
    for (std::size_t i = 0; i < n; ++i) {
        const double bw = edges[i + 1] - edges[i];
        const double v1 = float_round_log10(edges[i], bw);
        const double v2 = float_round_log10(v1 + bw, bw);
        const auto a1 = alignment(compact_repr(v1));
        const auto a2 = alignment(compact_repr(v2));
        binwidths[i] = bw;
        al[2 * i] = a1;
        al[2 * i + 1] = a2;
        pad_left = std::max(pad_left, std::max(a1.first, a2.first));
        pad_right = std::max(pad_right, std::max(a1.second, a2.second));
    }
    std::vector<std::string> labels(n);
    for (std::size_t i = 0; i < n; ++i) {
        const double bw = binwidths[i];
        const double v1 = float_round_log10(edges[i], bw);
        const double v2 = float_round_log10(v1 + bw, bw);
        const auto a1 = al[2 * i];
        const auto a2 = al[2 * i + 1];
        std::string s;
        s.push_back('[');
        s.append(std::size_t(std::max(0, pad_left - a1.first)), ' ');
        s += compact_repr(v1);
        s.append(std::size_t(std::max(0, pad_right - a1.second)), ' ');
        s += ", ";
        s.append(std::size_t(std::max(0, pad_left - a2.first)), ' ');
        s += compact_repr(v2);
        s.append(std::size_t(std::max(0, pad_right - a2.second)), ' ');
        s.push_back(')');
        labels[i] = s;
    }
    Options h = o;
    // `horizontal_histogram` defaults to the 8 partial-block symbols
    h.symbols = {char32_t(0x258F), char32_t(0x258E), char32_t(0x258D), char32_t(0x258C),
                 char32_t(0x258B), char32_t(0x258A), char32_t(0x2589), char32_t(0x2588)};
    h.xlabel = transform_name(o.xscale, "Frequency");
    return barplot(labels, counts, h);
}

// `x = randn(StableRNG(1337), 4000)` (runtests.jl seeds the shared RNG with 1337)
const std::vector<double>& sample() {
    static const std::vector<double> x = [] {
        StableRNG rng(1337);
        std::vector<double> v(4000);
        for (double& s : v) s = rng.randn();
        return v;
    }();
    return x;
}

std::vector<double> scaled(double f) {
    std::vector<double> v;
    v.reserve(sample().size());
    for (double s : sample()) v.push_back(s * f);
    return v;
}

}  // namespace

void cases_histogram(std::vector<Case>& out) {
    // ---- default params ---------------------------------------------------
    reg(out, "histogram", "default", [](bool io_color) -> std::string {
        Options o;
        Plot p = histogram(sample(), false, false, true, 0, o);
        return show_plot_str(p, io_color);
    });
    reg(out, "histogram", "default_nocolor", [](bool) -> std::string {
        Options o;
        Plot p = histogram(sample(), false, false, true, 0, o);
        return show_plot_str(p, false);
    });
    reg(out, "histogram", "default_1e2", [](bool io_color) -> std::string {
        Options o;
        Plot p = histogram(scaled(100.0), false, false, true, 0, o);
        return show_plot_str(p, io_color);
    });
    reg(out, "histogram", "default_1e-2", [](bool io_color) -> std::string {
        Options o;
        Plot p = histogram(scaled(0.01), false, false, true, 0, o);
        return show_plot_str(p, io_color);
    });
    reg(out, "histogram", "log10", [](bool io_color) -> std::string {
        Options o;
        o.xscale = Scale::Log10;
        Plot p = histogram(sample(), false, false, true, 0, o);
        return show_plot_str(p, io_color);
    });
    reg(out, "histogram", "log10_label", [](bool io_color) -> std::string {
        Options o;
        o.xlabel = "custom label";
        o.xscale = Scale::Log10;
        Plot p = histogram(sample(), false, false, true, 0, o);
        return show_plot_str(p, io_color);
    });
    reg(out, "histogram", "float32", [](bool io_color) -> std::string {
        Options o;
        Plot p = histogram({0.10000000149011612, 0.10000000149011612, 0.0}, false, false,
                           true, 0, o);
        return show_plot_str(p, io_color);
    });
    reg(out, "histogram", "nonuniformbins", [](bool io_color) -> std::string {
        Options o;
        Plot p = horizontal_histogram({0.0, 0.1, 1.0, 10.0, 100.0}, {1, 2, 3, 4}, o);
        return show_plot_str(p, io_color);
    });
    reg(out, "histogram", "fraction", [](bool io_color) -> std::string {
        Options o;
        std::vector<double> edges(15);
        for (int i = 0; i < 15; ++i) edges[std::size_t(i)] = double(i + 1);
        std::vector<double> counts(14);
        for (int i = 0; i < 13; ++i) counts[std::size_t(i)] = double(i + 1);
        counts[13] = 400;
        Plot p = horizontal_histogram(edges, counts, o);
        return show_plot_str(p, io_color);
    });

    // ---- hist params ------------------------------------------------------
    reg(out, "histogram", "hist_params", [](bool io_color) -> std::string {
        Options o;
        Plot p = histogram(sample(), true, false, true, 5, o);
        return show_plot_str(p, io_color);
    });

    // ---- keyword arguments ------------------------------------------------
    reg(out, "histogram", "parameters1", [](bool io_color) -> std::string {
        Options o;
        o.title = "My Histogram";
        o.xlabel = "Absolute Frequency";
        o.color = ansi_color(std::string("blue"));
        o.margin = 7;
        o.padding = 3;
        Plot p = histogram(sample(), false, false, true, 0, o);
        return show_plot_str(p, io_color);
    });
    reg(out, "histogram", "parameters1_nolabels", [](bool io_color) -> std::string {
        Options o;
        o.title = "My Histogram";
        o.xlabel = "Absolute Frequency";
        o.color = ansi_color(std::string("blue"));
        o.margin = 7;
        o.padding = 3;
        o.labels = false;
        Plot p = histogram(sample(), false, false, true, 0, o);
        return show_plot_str(p, io_color);
    });
    reg(out, "histogram", "parameters2", [](bool io_color) -> std::string {
        Options o;
        o.title = "My Histogram";
        o.xlabel = "Absolute Frequency";
        o.color = ansi_color(std::string("yellow"));
        o.border = BorderStyle::Solid;
        o.border_given = true;
        o.symbols = {char32_t('=')};
        o.symbols_given = true;
        o.width = 50;
        Plot p = histogram(sample(), false, false, true, 0, o);
        return show_plot_str(p, io_color);
    });
    reg(out, "histogram", "col1", [](bool io_color) -> std::string {
        Options o;
        o.title = "Gray color";
        o.color = ansi_color(240);
        Plot p = histogram(sample(), false, false, true, 0, o);
        return show_plot_str(p, io_color);
    });
    reg(out, "histogram", "col2", [](bool io_color) -> std::string {
        Options o;
        o.title = "Green color";
        o.color = ansi_color(std::array<int, 3>{0, 135, 95});
        Plot p = histogram(sample(), false, false, true, 0, o);
        return show_plot_str(p, io_color);
    });

    // ---- vertical ---------------------------------------------------------
    reg(out, "histogram", "vert1", [](bool io_color) -> std::string {
        Options o;
        Plot p = histogram(sample(), false, true, true, 100, o);
        return show_plot_str(p, io_color);
    });
    reg(out, "histogram", "vert2", [](bool io_color) -> std::string {
        Options o;
        std::vector<double> dat;
        for (int i = 1; i <= 30; ++i)
            for (int j = 0; j < i; ++j) dat.push_back(double(i));
        Plot p = histogram(dat, false, true, true, 30, o);
        return show_plot_str(p, io_color);
    });
}

}  // namespace refcases