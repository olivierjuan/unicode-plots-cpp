#include "cases.hpp"

#include <cmath>
#include <limits>
#include <string>
#include <vector>

#include "unicodeplots/interface.hpp"
#include "unicodeplots/options.hpp"
#include "unicodeplots/plot.hpp"

namespace {

constexpr double kPi = 3.141592653589793;

// `lineplot(startx, endx, F::Vector{Function})`: `x = startx:(abs(endx-startx)/3width):endx`
std::vector<double> function_range(double startx, double endx, int width) {
    const double step = std::abs(endx - startx) / (3 * width);
    const int n = int(std::ceil(std::abs(endx - startx) / step));
    std::vector<double> x(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) x[std::size_t(i)] = startx + double(i) * step;
    return x;
}

}  // namespace

namespace refcases {

void cases_issues(std::vector<Case>& out) {
    reg(out, "issues", "barplot_nl", [](bool io_color) -> std::string {
        unicodeplots::Options o;
        unicodeplots::Plot p = unicodeplots::barplot(
            {"I need a\nbreak", "I don't but could", "Hello", "Again"}, {30, 40, 20, 10}, o);
        return show_plot_str(p, io_color);
    });

    reg(out, "issues", "cos_sin_tan", [](bool io_color) -> std::string {
        constexpr int width = 40;  // KEYWORDS.width
        const std::vector<double> x = function_range(-kPi / 2.0, 2.0 * kPi, width);
        std::vector<double> cy(x.size()), sy(x.size()), ty(x.size());
        for (std::size_t i = 0; i < x.size(); ++i) {
            cy[i] = std::cos(x[i]);
            sy[i] = std::sin(x[i]);
            ty[i] = std::tan(x[i]);
        }
        unicodeplots::Options o;
        o.width = width;
        o.xlabel = "x";
        o.ylabel = "f(x)";
        unicodeplots::Plot p = unicodeplots::make_plot(x, cy, nullptr, o);
        const char* names[3] = {"cos(x)", "sin(x)", "tan(x)"};
        std::vector<double>* ys[3] = {&cy, &sy, &ty};
        for (int i = 0; i < 3; ++i) {
            unicodeplots::ColorType col = p.next_color();
            unicodeplots::lineplot_add(p, x, *ys[i], nullptr, col, names[i], 0, 0.0);
        }
        return show_plot_str(p, io_color);
    });

    reg(out, "issues", "isolated_colorbar", [](bool io_color) -> std::string {
        unicodeplots::Options o;
        o.colorbar = true;
        o.colorbar_given = true;
        o.colormap = "cividis";
        o.width = -1;
        o.margin = 0;
        o.padding = 0;
        unicodeplots::Plot p = unicodeplots::make_plot({0.0}, {0.0}, nullptr, o);
        return show_plot_str(p, io_color);
    });

    reg(out, "issues", "steps", [](bool io_color) -> std::string {
        unicodeplots::Options o;
        o.markers = {"circle"};
        const std::vector<double> sx{1, 2, 3, 4, 5};
        const std::vector<double> sy{1.0, 2.0, 3.0, 2.0, 1.0};
        unicodeplots::Plot p = unicodeplots::scatterplot(sx, sy, nullptr, o);
        const std::vector<double> lx{1.0, 1.0, 2.0, 2.0, 3.0, 3.0, 4.0, 4.0, 5.0};
        const std::vector<double> ly{1.0, 2.0, 2.0, 3.0, 3.0, 2.0, 2.0, 1.0, 1.0};
        unicodeplots::lineplot_add(p, lx, ly, nullptr, p.next_color(), "", 0, 0.0);
        return show_plot_str(p, io_color);
    });

    reg(out, "issues", "signed_zero", [](bool io_color) -> std::string {
        unicodeplots::Options o;
        unicodeplots::Plot p =
            unicodeplots::histogram({-1.0, -0.0, 1.0}, false, false, true, 0, o);
        return show_plot_str(p, io_color);
    });

    const double nan = std::numeric_limits<double>::quiet_NaN();
    reg(out, "issues", "heatmap_nans", [nan](bool io_color) -> std::string {
        unicodeplots::HeatmapArgs a;
        a.nrow = a.ncol = 5;
        a.A.assign(25, 0.0);
        for (int i = 0; i < 5; ++i) a.A[std::size_t(i) * 5 + std::size_t(i)] = 1.0;
        a.A[0] = nan;
        a.A[24] = nan;
        unicodeplots::Options o;
        o.colorbar = true;
        o.colorbar_given = true;
        unicodeplots::Plot p = unicodeplots::heatmap(a, o);
        return show_plot_str(p, io_color);
    });

    reg(out, "issues", "heatmap_all_nans", [nan](bool io_color) -> std::string {
        unicodeplots::HeatmapArgs a;
        a.nrow = a.ncol = 5;
        a.A.assign(25, nan);
        unicodeplots::Options o;
        o.colorbar = true;
        o.colorbar_given = true;
        unicodeplots::Plot p = unicodeplots::heatmap(a, o);
        return show_plot_str(p, io_color);
    });

    reg(out, "issues", "heatmap_identity_array", [](bool io_color) -> std::string {
        unicodeplots::HeatmapArgs a;
        a.nrow = a.ncol = 4;
        a.A.assign(16, 0.0);
        for (int i = 0; i < 4; ++i) a.A[std::size_t(i) * 4 + std::size_t(i)] = 1.0;
        a.array = true;
        unicodeplots::Options o;
        unicodeplots::Plot p = unicodeplots::heatmap(a, o);
        return show_plot_str(p, io_color);
    });

    reg(out, "issues", "heatmap_identity", [](bool io_color) -> std::string {
        unicodeplots::HeatmapArgs a;
        a.nrow = a.ncol = 4;
        a.A.assign(16, 0.0);
        for (int i = 0; i < 4; ++i) a.A[std::size_t(i) * 4 + std::size_t(i)] = 1.0;
        unicodeplots::Options o;
        unicodeplots::Plot p = unicodeplots::heatmap(a, o);
        return show_plot_str(p, io_color);
    });
}

}  // namespace refcases