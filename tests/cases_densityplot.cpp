#include "cases.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

#include "rng.hpp"
#include "unicodeplots/interface.hpp"

namespace refcases {

namespace {

using unicodeplots::CanvasKind;
using unicodeplots::ColorType;
using unicodeplots::Loc;
using unicodeplots::Options;
using unicodeplots::Plot;

constexpr int kNumPoints = 4000;

// `densityplot`'s canvas keyword setup (interface/densityplot.jl).
Options density_options(const Options& o) {
    Options d = o;
    d.canvas = CanvasKind::Density;
    d.grid = false;
    return d;
}

// One `scatterplot!` call on an existing density plot: color `:auto` advances the color
// cycle, a non-empty name adds a right-hand label in the series color.
void density_add(Plot& p, const std::vector<double>& x, const std::vector<double>& y,
                 const std::string& name,
                 ColorType color = unicodeplots::INVALID_COLOR) {
    ColorType c = color == unicodeplots::INVALID_COLOR ? p.next_color() : color;
    p.points(x, y, c, p.can().blend);
    if (!name.empty()) p.label(Loc::R, name, c);
}

using Sample = std::pair<std::vector<double>, std::vector<double>>;

// `x, y = randn(1337, 4000)` (x is drawn first, then y).
Sample sample() {
    StableRNG rng(1337);
    std::vector<double> x(kNumPoints), y(kNumPoints);
    for (int i = 0; i < kNumPoints; ++i) x[std::size_t(i)] = rng.randn();
    for (int i = 0; i < kNumPoints; ++i) y[std::size_t(i)] = rng.randn();
    return {x, y};
}

// `x′ = copy(x); x′[round(Int, 0.1n):round(Int, 0.6n)] .= 0.5 * maximum(x)`
Sample with_zero_block() {
    Sample d = sample();
    double mx = *std::max_element(d.first.begin(), d.first.end());
    for (std::size_t i = 399; i < 2400; ++i) d.first[i] = 0.5 * mx;
    return d;
}

std::vector<double> shifted(const std::vector<double>& v, double d) {
    std::vector<double> r(v.size());
    for (std::size_t i = 0; i < v.size(); ++i) r[i] = v[i] + d;
    return r;
}

}  // namespace

void cases_densityplot(std::vector<Case>& out) {
    // `densityplot`, `densityplot_parameters` and the `dscale` variants share the same
    // `randn(1337, 4000)` sample: x is drawn first, then y.
    reg(out, "densityplot", "densityplot", [](bool io_color) {
        Sample d = sample();
        Options o = density_options(Options{});
        Plot p = unicodeplots::densityplot(d.first, d.second, o);
        density_add(p, shifted(d.first, 2), shifted(d.second, 2), "");
        return unicodeplots::show_plot(p, io_color);
    });
    reg(out, "densityplot", "densityplot_parameters", [](bool io_color) {
        Sample d = sample();
        Options o = density_options(Options{});
        o.title = "Title";
        o.xlabel = "x";
        o.color = unicodeplots::ansi_color(std::string("red"));
        Plot p = unicodeplots::make_plot(d.first, d.second, nullptr, o);
        density_add(p, d.first, d.second, "foo", o.color);
        density_add(p, shifted(d.first, 2), shifted(d.second, 2), "bar");
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "densityplot", "densityplot_dscale_identity", [](bool io_color) {
        Sample d = with_zero_block();
        Options o = density_options(Options{});
        Plot p = unicodeplots::densityplot(d.first, d.second, o);
        return unicodeplots::show_plot(p, io_color);
    });
    reg(out, "densityplot", "densityplot_dscale_sqrt", [](bool io_color) {
        Sample d = with_zero_block();
        Options o = density_options(Options{});
        Plot p = unicodeplots::densityplot(d.first, d.second, o);
        p.can().dscale = [](double v) { return std::sqrt(v); };
        return unicodeplots::show_plot(p, io_color);
    });
    reg(out, "densityplot", "densityplot_dscale_log", [](bool io_color) {
        Sample d = with_zero_block();
        Options o = density_options(Options{});
        Plot p = unicodeplots::densityplot(d.first, d.second, o);
        p.can().dscale = [](double v) { return std::log(1 + v); };
        return unicodeplots::show_plot(p, io_color);
    });
    reg(out, "densityplot", "densityplot_dscale_custom", [](bool io_color) {
        Sample d = with_zero_block();
        Options o = density_options(Options{});
        Plot p = unicodeplots::densityplot(d.first, d.second, o);
        p.can().dscale = [](double v) { return v / (v + 1); };
        return unicodeplots::show_plot(p, io_color);
    });
}

}  // namespace refcases