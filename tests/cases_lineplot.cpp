#include "cases.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

#include "unicodeplots/common.hpp"
#include "unicodeplots/interface.hpp"

namespace refcases {

namespace {

using unicodeplots::ColorType;
using unicodeplots::Loc;
using unicodeplots::Options;
using unicodeplots::Plot;

ColorType col(const char* name) { return unicodeplots::ansi_color(std::string_view(name)); }

// `a` .. `b` in `n` steps (Julia `range(a, b; length = n)` / `LinRange`).
std::vector<double> linspace(double a, double b, int n) {
    std::vector<double> v(static_cast<std::size_t>(n));
    const double step = (b - a) / double(n - 1);
    for (int i = 0; i < n; ++i) v[std::size_t(i)] = std::fma(step, double(i), a);
    return v;
}

// `startx:(abs(endx - startx) / 3width):endx` (`lineplot(startx, endx, f)` and
// `lineplot!(p, startx, endx, f)`); `width` is the canvas width in characters.
std::vector<double> fun_x(double startx, double endx, int width) {
    return linspace(startx, endx, 3 * width + 1);
}

// `first:first+n-1`
std::vector<double> col_range(double first, int n) {
    std::vector<double> v(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) v[std::size_t(i)] = first + double(i);
    return v;
}

// `lineplot(x, y; kw...)`: canvas/axes plus the single implicit series
// (`color = :auto`, `name = kw.name`, `head_tail = nothing`).
Plot lp(const std::vector<double>& x, const std::vector<double>& y, const Options& o) {
    Plot p = unicodeplots::lineplot(x, y, nullptr, o);
    unicodeplots::lineplot_add(p, x, y, nullptr, p.next_color(), o.name, 0, 0.05);
    return p;
}

// `lineplot!(p, x, y; name)` — implicit `:auto` colour.
void lp_add(Plot& p, const std::vector<double>& x, const std::vector<double>& y,
            const std::string& name) {
    unicodeplots::lineplot_add(p, x, y, nullptr, p.next_color(), name, 0, 0.05);
}

// `lineplot!(p, x, y; color, name, head_tail, head_tail_frac)`.
void lp_add(Plot& p, const std::vector<double>& x, const std::vector<double>& y, ColorType color,
            const std::string& name, int head_tail, double head_tail_frac) {
    unicodeplots::lineplot_add(p, x, y, nullptr, color, name, head_tail, head_tail_frac);
}

Plot stairs_plot(const std::vector<double>& X, const std::vector<double>& Y, bool post,
                 const Options& o) {
    const auto s = unicodeplots::compute_stair_lines(X, Y, post);
    return lp(s.first, s.second, o);
}

void stairs_add(Plot& p, const std::vector<double>& X, const std::vector<double>& Y, bool post,
                const std::string& name) {
    const auto s = unicodeplots::compute_stair_lines(X, Y, post);
    lp_add(p, s.first, s.second, name);
}

}  // namespace

void cases_lineplot(std::vector<Case>& out) {
    // ---------------------------------------------------------------- input
    reg(out, "lineplot", "default", [](bool io_color) -> std::string {
        Options o;
        Plot p = lp({-1, 1, 3, 3, -1}, {2, 0, -5, 2, -5}, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "y_only", [](bool io_color) -> std::string {
        Options o;
        Plot p = lp({1, 2, 3, 4, 5}, {2, 0, -5, 2, -5}, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "range1", [](bool io_color) -> std::string {
        Options o;
        Plot p = lp({1, 2, 3, 4, 5}, {6, 7, 8, 9, 10}, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "range2", [](bool io_color) -> std::string {
        Options o;
        Plot p = lp({11, 12, 13, 14, 15}, {6, 7, 8, 9, 10}, o);
        return unicodeplots::show_plot(p, io_color);
    });

    // ----------------------------------------------------------- scale 1:3
    reg(out, "lineplot", "scale1", [](bool io_color) -> std::string {
        Options o;
        Plot p = lp({-1000 + 15, 1000 + 15, 3000 + 15, 3000 + 15, -1000 + 15},
                    {0.002 - 15, 0 - 15, -0.005 - 15, 0.002 - 15, -0.005 - 15}, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "scale2", [](bool io_color) -> std::string {
        Options o;
        Plot p = lp({-0.001 + 15, 0.001 + 15, 0.003 + 15, 0.003 + 15, -0.001 + 15},
                    {2000 - 15, 0 - 15, -5000 - 15, 2000 - 15, -5000 - 15}, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "scale3", [](bool io_color) -> std::string {
        Options o;
        Plot p = lp({-1, 2, 3, 700000}, {1, 2, 9, 4000000}, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "scale3_small", [](bool io_color) -> std::string {
        Options o;
        o.height = 5;
        o.width = 18;
        Plot p = lp({-1, 2, 3, 700000}, {1, 2, 9, 4000000}, o);
        return unicodeplots::show_plot(p, io_color);
    });

    // --------------------------------------------------------------- dates
    reg(out, "lineplot", "dates1", [](bool io_color) -> std::string {
        Options o;
        o.height = 5;
        o.xlabel = "date";
        o.name = "sin";
        const std::vector<double> x = linspace(0, 30, 31);
        std::vector<double> y(std::size_t(31));
        for (std::size_t i = 0; i < y.size(); ++i)
            y[i] = std::sin(3.0 * unicodeplots::Pi * double(i) / 30.0);
        Plot p = lp(x, y, o);
        p.label(Loc::BL, "1999-12-31", col("dark_gray"));
        p.label(Loc::BR, "2000-01-30", col("dark_gray"));
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "dates2", [](bool io_color) -> std::string {
        Options o;
        o.height = 5;
        o.xlabel = "date";
        o.name = "sin";
        const std::vector<double> x = linspace(0, 30, 31);
        std::vector<double> y1(std::size_t(31));
        std::vector<double> y2(std::size_t(31));
        /* Julia: `v = range(0, stop = 3pi, length = 31)` is a `LinRange`, whose
           elements are `start + i * step` with `step = (stop - start) / 30`. */
        const double step = 3.0 * unicodeplots::Pi / 30.0;
        for (std::size_t i = 0; i < y1.size(); ++i) {
            const double v = step * double(i);
            y1[i] = std::sin(v);
            y2[i] = std::cos(v);
        }
        Plot p = lp(x, y1, o);
        lp_add(p, x, y2, "cos");
        p.label(Loc::BL, "1999-12-31", col("dark_gray"));
        p.label(Loc::BR, "2000-01-30", col("dark_gray"));
        return unicodeplots::show_plot(p, io_color);
    });

    // ------------------------------------------------------------ dataframes
    reg(out, "lineplot", "df1", [](bool io_color) -> std::string {
        Options o;
        o.xticks = false;
        Plot p = lp({0, 1, 2}, {0, 1, -1}, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "df2", [](bool io_color) -> std::string {
        Options o;
        o.xticks = false;
        o.xlim = {0, 2};
        Plot p = lp({0, 1, 2}, {0, 1, -1}, o);
        p.label(Loc::BL, "2:3:0", col("dark_gray"));
        p.label(Loc::BR, "8:9:0", col("dark_gray"));
        return unicodeplots::show_plot(p, io_color);
    });

    // --------------------------------------------------------------- slopes
    reg(out, "lineplot", "slope1", [](bool io_color) -> std::string {
        Options o;
        Plot p = lp({1, 2, 3, 4, 5}, {2, 0, -5, 2, -5}, o);
        // `lineplot!(p, intercept, slope)`: x = [origin_x, origin_x + width]
        const double ox = double(p.can().origin_x);
        const double w = double(p.can().width);
        lp_add(p, {ox, ox + w}, {-3 + ox, -3 + (ox + w)}, "");
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "slope2", [](bool io_color) -> std::string {
        Options o;
        Plot p = lp({1, 2, 3, 4, 5}, {2, 0, -5, 2, -5}, o);
        const double ox = double(p.can().origin_x);
        const double w = double(p.can().width);
        lp_add(p, {ox, ox + w}, {-3 + ox, -3 + (ox + w)}, "");
        lp_add(p, {ox, ox + w}, {-4 + ox * 0.5, -4 + (ox + w) * 0.5}, col("cyan"), "foo", 0,
               0.05);
        return unicodeplots::show_plot(p, io_color);
    });

    // ----------------------------------------------------------- functions
    reg(out, "lineplot", "sin", [](bool io_color) -> std::string {
        Options o;
        o.name = "sin(x)";
        o.xlabel = "x";
        o.ylabel = "f(x)";
        const std::vector<double> x = fun_x(-10, 10, 40);
        std::vector<double> y(x.size());
        for (std::size_t i = 0; i < x.size(); ++i) y[i] = std::sin(x[i]);
        Plot p = lp(x, y, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "sincos", [](bool io_color) -> std::string {
        Options o;
        o.name = "sin(x)";
        o.xlabel = "x";
        o.ylabel = "f(x)";
        const std::vector<double> x = fun_x(-10, 10, 40);
        std::vector<double> sy(x.size()), cy(x.size());
        for (std::size_t i = 0; i < x.size(); ++i) {
            sy[i] = std::sin(x[i]);
            cy[i] = std::cos(x[i]);
        }
        Plot p = lp(x, sy, o);
        lp_add(p, x, cy, "cos(x)");
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "sin2", [](bool io_color) -> std::string {
        Options o;
        o.name = "sin(x)";
        o.xlabel = "x";
        o.ylabel = "f(x)";
        const std::vector<double> x = fun_x(-0.5, 6, 40);
        std::vector<double> y(x.size());
        for (std::size_t i = 0; i < x.size(); ++i) y[i] = std::sin(x[i]);
        Plot p = lp(x, y, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "sincos2", [](bool io_color) -> std::string {
        Options o;
        o.name = "sin(x)";
        o.xlabel = "x";
        o.ylabel = "f(x)";
        const std::vector<double> x = fun_x(-0.5, 6, 40);
        std::vector<double> sy(x.size());
        for (std::size_t i = 0; i < x.size(); ++i) sy[i] = std::sin(x[i]);
        Plot p = lp(x, sy, o);
        const double ox = double(p.can().origin_x);
        const double w = double(p.can().width);
        const std::vector<double> x2 = fun_x(ox, ox + w, p.can().char_width);
        std::vector<double> cy2(x2.size());
        for (std::size_t i = 0; i < x2.size(); ++i) cy2[i] = std::cos(x2[i]);
        lp_add(p, x2, cy2, "cos(x)");
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "sincostan2", [](bool io_color) -> std::string {
        Options o;
        o.name = "sin(x)";
        o.xlabel = "x";
        o.ylabel = "f(x)";
        const std::vector<double> x = fun_x(-0.5, 6, 40);
        std::vector<double> sy(x.size());
        for (std::size_t i = 0; i < x.size(); ++i) sy[i] = std::sin(x[i]);
        Plot p = lp(x, sy, o);
        const double ox = double(p.can().origin_x);
        const double w = double(p.can().width);
        const std::vector<double> x2 = fun_x(ox, ox + w, p.can().char_width);
        std::vector<double> cy2(x2.size());
        for (std::size_t i = 0; i < x2.size(); ++i) cy2[i] = std::cos(x2[i]);
        lp_add(p, x2, cy2, "cos(x)");
        const std::vector<double> x3 = fun_x(2.5, 3.5, 40);
        std::vector<double> ty(x3.size());
        for (std::size_t i = 0; i < x3.size(); ++i) ty[i] = std::tan(x3[i]);
        lp_add(p, x3, ty, "tan(x)");
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "sincos3", [](bool io_color) -> std::string {
        Options o;
        o.name = "sin(x)";
        o.xlabel = "x";
        o.ylabel = "f(x)";
        const std::vector<double> x = fun_x(-0.5, 3, 40);
        std::vector<double> sy(x.size()), cy(x.size());
        for (std::size_t i = 0; i < x.size(); ++i) {
            sy[i] = std::sin(x[i]);
            cy[i] = std::cos(x[i]);
        }
        Plot p = lp(x, sy, o);
        lp_add(p, x, cy, "cos(x)");
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "sin4", [](bool io_color) -> std::string {
        Options o;
        o.name = "sin(x)";
        o.xlabel = "x";
        o.ylabel = "f(x)";
        const std::vector<double> x{-0.5, 0.6, 1.4, 2.5};
        std::vector<double> y(x.size());
        for (std::size_t i = 0; i < x.size(); ++i) y[i] = std::sin(x[i]);
        Plot p = lp(x, y, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "sincos4", [](bool io_color) -> std::string {
        Options o;
        o.name = "sin(x)";
        o.xlabel = "x";
        o.ylabel = "f(x)";
        const std::vector<double> x{-0.5, 0.6, 1.4, 2.5};
        std::vector<double> sy(x.size()), cy(x.size());
        for (std::size_t i = 0; i < x.size(); ++i) {
            sy[i] = std::sin(x[i]);
            cy[i] = std::cos(x[i]);
        }
        Plot p = lp(x, sy, o);
        lp_add(p, x, cy, "cos(x)");
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "sincos_parameters", [](bool io_color) -> std::string {
        Options o;
        o.title = "Funs";
        o.xlabel = "num";
        o.ylabel = "f";
        o.xlim = {-0.5, 2.5};
        o.ylim = {-0.9, 1.2};
        const std::vector<double> x = fun_x(-0.5, 3, 40);
        std::vector<double> sy(x.size()), cy(x.size());
        for (std::size_t i = 0; i < x.size(); ++i) {
            sy[i] = std::sin(x[i]);
            cy[i] = std::cos(x[i]);
        }
        Plot p = unicodeplots::lineplot(x, sy, nullptr, o);
        unicodeplots::lineplot_add(p, x, sy, nullptr, col("red"), "s", 0, 0.05);
        lp_add(p, x, cy, col("yellow"), "c", 0, 0.05);
        return unicodeplots::show_plot(p, io_color);
    });

    // ------------------------------------------------------------- keywords
    reg(out, "lineplot", "limits", [](bool io_color) -> std::string {
        Options o;
        o.xlim = {-1.5, 3.5};
        o.ylim = {-5.5, 2.5};
        Plot p = lp({-1, 1, 3, 3, -1}, {2, 0, -5, 2, -5}, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "nogrid", [](bool io_color) -> std::string {
        Options o;
        o.grid = false;
        Plot p = lp({-1, 1, 3, 3, -1}, {2, 0, -5, 2, -5}, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "blue", [](bool io_color) -> std::string {
        Options o;
        o.name = "points1";
        Plot p = unicodeplots::lineplot({-1, 1, 3, 3, -1}, {2, 0, -5, 2, -5}, nullptr, o);
        unicodeplots::lineplot_add(p, {-1, 1, 3, 3, -1}, {2, 0, -5, 2, -5}, nullptr,
                                   unicodeplots::ansi_color(20), "points1", 0, 0.05);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "parameters1", [](bool io_color) -> std::string {
        Options o;
        o.title = "Scatter";
        o.xlabel = "x";
        o.ylabel = "y";
        o.name = "points1";
        Plot p = lp({-1, 1, 3, 3, -1}, {2, 0, -5, 2, -5}, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "parameters2", [](bool io_color) -> std::string {
        Options o;
        o.title = "Scatter";
        o.xlabel = "x";
        o.ylabel = "y";
        o.name = "points1";
        Plot p = lp({-1, 1, 3, 3, -1}, {2, 0, -5, 2, -5}, o);
        lp_add(p, {1, 2, 3}, {0.5, 1, 1.5}, "points2");
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "parameters3", [](bool io_color) -> std::string {
        Options o;
        o.title = "Scatter";
        o.xlabel = "x";
        o.ylabel = "y";
        o.name = "points1";
        Plot p = lp({-1, 1, 3, 3, -1}, {2, 0, -5, 2, -5}, o);
        lp_add(p, {1, 2, 3}, {0.5, 1, 1.5}, "points2");
        lp_add(p, {-0.5, 0.5, 1.5}, {0.5, 1, 1.5}, "points3");
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "nocolor", [](bool io_color) -> std::string {
        Options o;
        o.title = "Scatter";
        o.xlabel = "x";
        o.ylabel = "y";
        o.name = "points1";
        Plot p = lp({-1, 1, 3, 3, -1}, {2, 0, -5, 2, -5}, o);
        lp_add(p, {1, 2, 3}, {0.5, 1, 1.5}, "points2");
        lp_add(p, {-0.5, 0.5, 1.5}, {0.5, 1, 1.5}, "points3");
        return unicodeplots::show_plot(p, false);
    });

    reg(out, "lineplot", "canvassize", [](bool io_color) -> std::string {
        Options o;
        o.canvas = unicodeplots::CanvasKind::Dot;
        o.title = "Scatter";
        o.height = 5;
        o.width = 10;
        Plot p = lp({-1, 1, 3, 3, -1}, {2, 0, -5, 2, -5}, o);
        return unicodeplots::show_plot(p, io_color);
    });

    // --------------------------------------------------------------- stairs
    reg(out, "lineplot", "stairs_pre", [](bool io_color) -> std::string {
        Options o;
        Plot p = stairs_plot({1, 2, 4, 7, 8}, {1, 3, 4, 2, 7}, false, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "stairs_post", [](bool io_color) -> std::string {
        Options o;
        Plot p = stairs_plot({1, 2, 4, 7, 8}, {1, 3, 4, 2, 7}, true, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "stairs_parameters", [](bool io_color) -> std::string {
        Options o;
        o.title = "Foo";
        o.xlabel = "x";
        o.name = "1";
        Plot p = unicodeplots::lineplot({1, 2, 4, 7, 8}, {1, 3, 4, 2, 7}, nullptr, o);
        const auto s = unicodeplots::compute_stair_lines({1, 2, 4, 7, 8}, {1, 3, 4, 2, 7}, true);
        unicodeplots::lineplot_add(p, s.first, s.second, nullptr, col("red"), "1", 0, 0.05);
        stairs_add(p, {0.8, 1.8, 3.8, 6.8, 7.8}, {2.5, 4.5, 5.5, 3.5, 8.5}, true, "2");
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "stairs_parameters2", [](bool io_color) -> std::string {
        Options o;
        o.title = "Foo";
        o.xlabel = "x";
        o.name = "1";
        Plot p = unicodeplots::lineplot({1, 2, 4, 7, 8}, {1, 3, 4, 2, 7}, nullptr, o);
        const auto s = unicodeplots::compute_stair_lines({1, 2, 4, 7, 8}, {1, 3, 4, 2, 7}, true);
        unicodeplots::lineplot_add(p, s.first, s.second, nullptr, col("red"), "1", 0, 0.05);
        stairs_add(p, {0.8, 1.8, 3.8, 6.8, 7.8}, {2.5, 4.5, 5.5, 3.5, 8.5}, true, "2");
        stairs_add(p, {1, 2, 4, 7, 8}, {1, 3, 4, 2, 7}, false, "3");
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "stairs_parameters2_nocolor", [](bool io_color) -> std::string {
        Options o;
        o.title = "Foo";
        o.xlabel = "x";
        o.name = "1";
        Plot p = unicodeplots::lineplot({1, 2, 4, 7, 8}, {1, 3, 4, 2, 7}, nullptr, o);
        const auto s = unicodeplots::compute_stair_lines({1, 2, 4, 7, 8}, {1, 3, 4, 2, 7}, true);
        unicodeplots::lineplot_add(p, s.first, s.second, nullptr, col("red"), "1", 0, 0.05);
        stairs_add(p, {0.8, 1.8, 3.8, 6.8, 7.8}, {2.5, 4.5, 5.5, 3.5, 8.5}, true, "2");
        stairs_add(p, {1, 2, 4, 7, 8}, {1, 3, 4, 2, 7}, false, "3");
        return unicodeplots::show_plot(p, false);
    });

    reg(out, "lineplot", "stairs_edgecase", [](bool io_color) -> std::string {
        Options o;
        Plot p = stairs_plot({1, 2, 4, 7, 8}, {1, 3, 4, 2, 7000}, true, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "squeeze_annotations", [](bool io_color) -> std::string {
        Options o;
        o.width = 20;
        Plot p = stairs_plot({1, 2, 4, 7, 8}, {1, 3, 4, 2, 7}, true, o);
        p.label(Loc::TL, "Hello");
        p.label(Loc::T, "how are");
        p.label(Loc::TR, "you?");
        p.label(Loc::BL, "Hello");
        p.label(Loc::B, "how are");
        p.label(Loc::BR, "you?");
        const double ox = double(p.can().origin_x);
        const double w = double(p.can().width);
        lp_add(p, {ox, ox + w}, {1 + ox * 0.5, 1 + (ox + w) * 0.5}, "");
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "stairs_date", [](bool io_color) -> std::string {
        Options o;
        o.xlim = {1, 15};
        const std::vector<double> x = col_range(1, 10);
        const std::vector<double> y = col_range(1, 10);
        Plot p = stairs_plot(x, y, true, o);
        p.label(Loc::BL, "2020-08-01", col("dark_gray"));
        p.label(Loc::BR, "2020-08-15", col("dark_gray"));
        return unicodeplots::show_plot(p, io_color);
    });

    // ---------------------------------------------------------- custom scale
    reg(out, "lineplot", "ln_scale", [](bool io_color) -> std::string {
        Options o;
        o.xscale = unicodeplots::Scale::Ln;
        o.yscale = unicodeplots::Scale::Ln;
        std::vector<double> v = col_range(1, 100);
        for (double& e : v) e *= 10.0;
        Plot p = lp(v, v, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "log2_scale", [](bool io_color) -> std::string {
        Options o;
        o.xscale = unicodeplots::Scale::Log2;
        o.yscale = unicodeplots::Scale::Log2;
        std::vector<double> v = col_range(1, 100);
        for (double& e : v) e *= 10.0;
        Plot p = lp(v, v, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "log10_scale", [](bool io_color) -> std::string {
        Options o;
        o.xscale = unicodeplots::Scale::Log10;
        o.yscale = unicodeplots::Scale::Log10;
        std::vector<double> v = col_range(1, 100);
        for (double& e : v) e *= 10.0;
        Plot p = lp(v, v, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "custom_xscale_x^3", [](bool io_color) -> std::string {
        Options o;
        o.xlim = {1, 1000};
        Plot p = lp({1, 8, 27, 64, 125, 216, 343, 512, 729, 1000}, col_range(1, 10), o);
        p.label(Loc::BL, "1", col("dark_gray"));
        p.label(Loc::BR, "10", col("dark_gray"));
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "custom_yscale_x^3", [](bool io_color) -> std::string {
        Options o;
        o.ylim = {1, 1000};
        Plot p = lp(col_range(1, 10), {1, 8, 27, 64, 125, 216, 343, 512, 729, 1000}, o);
        p.label(Loc::L, 1, "10", col("dark_gray"));
        p.label(Loc::L, 15, "1", col("dark_gray"));
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "custom_xyscale_log10", [](bool io_color) -> std::string {
        Options o;
        o.xlim = {0, 1};
        o.ylim = {0, 1};
        std::vector<double> v = col_range(1, 10);
        for (double& t : v) t = std::log10(t);
        Plot p = lp(v, v, o);
        p.label(Loc::BL, "1", col("dark_gray"));
        p.label(Loc::BR, "10", col("dark_gray"));
        p.label(Loc::L, 1, "10", col("dark_gray"));
        p.label(Loc::L, 15, "1", col("dark_gray"));
        return unicodeplots::show_plot(p, io_color);
    });

    // --------------------------------------------------------------- arrows
    reg(out, "lineplot", "arrows", [](bool io_color) -> std::string {
        Options o;
        Plot p = unicodeplots::make_plot({0, 1}, {0, 1}, nullptr, o);
        unicodeplots::lineplot_add(p, {0, 1}, {0, 1}, nullptr, col("red"), "head", 1, 0.05);
        lp_add(p, {0, 1}, {1, 0}, col("green"), "tail", 2, 0.05);
        lp_add(p, {0, 1}, {0.5, 0.5}, col("blue"), "both", 3, 0.05);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "arrows_fractions", [](bool io_color) -> std::string {
        Options o;
        o.ylim = {-1, 5};
        const int n = 20;
        const std::vector<double> x = linspace(1, 2, n);
        const std::vector<double> y0(std::size_t(n), 0.0);
        Plot p = unicodeplots::lineplot(x, y0, nullptr, o);
        unicodeplots::lineplot_add(p, x, y0, nullptr, p.next_color(), "5%", 1, 0.05);
        const double fracs[4] = {0.1, 0.15, 0.2, 0.25};
        const char* names[4] = {"10%", "15%", "20%", "25%"};
        for (int i = 0; i < 4; ++i) {
            const std::vector<double> yi(std::size_t(n), double(i + 1));
            unicodeplots::lineplot_add(p, x, yi, nullptr, p.next_color(), names[i], 1, fracs[i]);
        }
        return unicodeplots::show_plot(p, io_color);
    });

    // --------------------------------------------------------- color vector
    reg(out, "lineplot", "color_vector", [](bool io_color) -> std::string {
        Options o;
        Plot p = unicodeplots::make_plot({-1, 7}, {-1, 9}, nullptr, o);
        // `lineplot!(p, [[-1, 2], [2, 3], [3, 7]], [[-1, 2], [2, 9], [9, 4]];
        //             color = [:red, :green, :blue])`
        unicodeplots::lineplot_add(p, {{-1, 2}, {2, 3}, {3, 7}}, {{-1, 2}, {2, 9}, {9, 4}},
                                   {col("red"), col("green"), col("blue")}, "");
        return unicodeplots::show_plot(p, io_color);
    });

    // ---------------------------------------------------------------- units
    reg(out, "lineplot", "units_pos_vel", [](bool io_color) -> std::string {
        Options o;
        o.xlabel = "position (m)";
        o.ylabel = "speed (m s\u207B\u00B9)";
        std::vector<double> x(std::size_t(101)), v(std::size_t(101));
        for (int i = 0; i <= 100; ++i) {
            x[std::size_t(i)] = 0.5 * double(i) * double(i);
            v[std::size_t(i)] = double(i);
        }
        Plot p = lp(x, v, o);
        lp_add(p, {x.front(), x.back()}, {v.back(), v.back()}, col("red"), "", 0, 0.05);
        return unicodeplots::show_plot(p, io_color);
    });

    // ------------------------------------------------------ matrix (columns)
    reg(out, "lineplot", "matrix_auto", [](bool io_color) -> std::string {
        Options o;
        o.ylim = {-2, 16};
        const std::vector<double> x = col_range(0, 11);
        Plot p = unicodeplots::lineplot(x, col_range(-2, 11), nullptr, o);
        unicodeplots::lineplot_add(p, x, col_range(-2, 11), nullptr, p.next_color(), "y1", 0,
                                   0.05);
        unicodeplots::lineplot_add(p, x, col_range(2, 11), nullptr, p.next_color(), "y2", 0,
                                   0.05);
        unicodeplots::lineplot_add(p, x, col_range(6, 11), nullptr, p.next_color(), "y3", 0,
                                   0.05);
        std::vector<double> c1 = col_range(-4, 11);
        std::vector<double> c2 = col_range(8, 11);
        std::reverse(c1.begin(), c1.end());
        std::reverse(c2.begin(), c2.end());
        // the reference labels restart at `y1` for the second matrix call
        unicodeplots::lineplot_add(p, x, c1, nullptr, p.next_color(), "y1", 0, 0.05);
        unicodeplots::lineplot_add(p, x, c2, nullptr, p.next_color(), "y2", 0, 0.05);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "matrix_parameters", [](bool io_color) -> std::string {
        Options o;
        o.ylim = {-2, 16};
        const std::vector<double> x = col_range(0, 11);
        Plot p = unicodeplots::lineplot(x, col_range(-2, 11), nullptr, o);
        unicodeplots::lineplot_add(p, x, col_range(-2, 11), nullptr, col("red"), "1", 0, 0.05);
        unicodeplots::lineplot_add(p, x, col_range(2, 11), nullptr, col("green"), "2", 0, 0.05);
        unicodeplots::lineplot_add(p, x, col_range(6, 11), nullptr, col("blue"), "3", 0, 0.05);
        std::vector<double> c1 = col_range(-4, 11);
        std::vector<double> c2 = col_range(8, 11);
        std::reverse(c1.begin(), c1.end());
        std::reverse(c2.begin(), c2.end());
        unicodeplots::lineplot_add(p, x, c1, nullptr, col("yellow"), "4", 0, 0.05);
        unicodeplots::lineplot_add(p, x, c2, nullptr, col("cyan"), "5", 0, 0.05);
        return unicodeplots::show_plot(p, io_color);
    });

    // -------------------------------------------------------------- v/hline
    reg(out, "lineplot", "hvline", [](bool io_color) -> std::string {
        Options o;
        o.xlim = {0, 8};
        o.ylim = {0, 8};
        Plot p = unicodeplots::make_plot({unicodeplots::NaN}, {unicodeplots::NaN}, nullptr, o);
        const std::vector<double> yy{2, 6};
        unicodeplots::vline_add(p, 2, &yy, col("red"));
        unicodeplots::vline_add(p, 6, &yy, col("red"));
        const std::vector<double> xx{2, 6};
        unicodeplots::hline_add(p, 2, &xx, col("white"));
        unicodeplots::hline_add(p, 6, &xx, col("white"));
        unicodeplots::hline_add(p, 7, nullptr, p.next_color());
        unicodeplots::vline_add(p, 1, nullptr, p.next_color());
        return unicodeplots::show_plot(p, io_color);
    });

    // ---------------------------------------------------------- intervalsets
    reg(out, "lineplot", "intervalsets1", [](bool io_color) -> std::string {
        Options o;
        o.name = "identity(x)";
        o.xlabel = "x";
        o.ylabel = "f(x)";
        const std::vector<double> x = linspace(0, 2, unicodeplots::DEFAULT_WIDTH);
        std::vector<double> r(x.size());
        for (std::size_t i = 0; i < x.size(); ++i) r[i] = std::sqrt(x[i]);
        Plot p = lp(x, x, o);
        lp_add(p, x, r, "sqrt(x)");
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "lineplot", "intervalsets2", [](bool io_color) -> std::string {
        Options o;
        o.name = "sqrt(x)";
        o.xlabel = "x";
        o.ylabel = "f(x)";
        const std::vector<double> x = linspace(0, 1, unicodeplots::DEFAULT_WIDTH);
        std::vector<double> r(x.size()), c(x.size());
        for (std::size_t i = 0; i < x.size(); ++i) {
            r[i] = std::sqrt(x[i]);
            c[i] = std::cbrt(x[i]);
        }
        Plot p = lp(x, r, o);
        lp_add(p, x, c, "cbrt(x)");
        return unicodeplots::show_plot(p, io_color);
    });
}

}  // namespace refcases