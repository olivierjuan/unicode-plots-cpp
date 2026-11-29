// Reference cases for UnicodePlots.jl `test/tst_barplot.jl`.
#include "cases.hpp"

#include <array>
#include <string>
#include <vector>

#include "unicodeplots/graphics.hpp"
#include "unicodeplots/interface.hpp"

namespace refcases {

namespace {

using unicodeplots::BarplotGraphics;
using unicodeplots::BorderStyle;
using unicodeplots::ColorType;
using unicodeplots::Loc;
using unicodeplots::Options;
using unicodeplots::Plot;
using unicodeplots::Scale;
using unicodeplots::ansi_color;
using unicodeplots::barplot;
using unicodeplots::barplot_addrow;

// `barplot!(p, text, heights, color, name)` from bargraphics.jl
void add_series(Plot& p, const std::vector<std::string>& text,
                const std::vector<double>& heights, ColorType color,
                const std::string& name) {
    barplot_addrow(p, heights, std::vector<ColorType>(heights.size(), color));
    const int first = int(p.graphics->nrows_ncols().first) - int(heights.size()) + 1;
    for (std::size_t i = 0; i < text.size(); ++i)
        p.label(Loc::L, first + int(i), text[i]);
    if (!name.empty()) p.label(Loc::R, name, color);
}

}  // namespace

void cases_barplot(std::vector<Case>& out) {
    // ---- positional types -------------------------------------------------
    reg(out, "barplot", "default", [](bool io_color) -> std::string {
        Options o;
        Plot p = barplot({"bar", "foo"}, {23, 37}, o);
        return show_plot_str(p, io_color);
    });
    reg(out, "barplot", "nocolor", [](bool) -> std::string {
        Options o;
        Plot p = barplot({"bar", "foo"}, {23, 37}, o);
        return show_plot_str(p, false);
    });
    reg(out, "barplot", "default_mixed", [](bool io_color) -> std::string {
        Options o;
        Plot p = barplot({"2.1", "bar", "foo"}, {10, 23, 37}, o);
        return show_plot_str(p, io_color);
    });
    reg(out, "barplot", "default2", [](bool io_color) -> std::string {
        Options o;
        Plot p = barplot({"bar", "foo"}, {23, 37}, o);
        add_series(p, {"zoom"}, {90}, ansi_color(std::string("green")), "");
        return show_plot_str(p, io_color);
    });
    reg(out, "barplot", "ranges", [](bool io_color) -> std::string {
        Options o;
        Plot p = barplot({"2", "3", "4", "5", "6"}, {11, 12, 13, 14, 15}, o);
        return show_plot_str(p, io_color);
    });
    reg(out, "barplot", "ranges2", [](bool io_color) -> std::string {
        Options o;
        Plot p = barplot({"2", "3", "4", "5", "6"}, {11, 12, 13, 14, 15}, o);
        add_series(p, {"9", "10"}, {20, 21}, ansi_color(std::string("green")), "");
        return show_plot_str(p, io_color);
    });

    // ---- keyword arguments ------------------------------------------------
    reg(out, "barplot", "log10", [](bool io_color) -> std::string {
        Options o;
        o.title = "Logscale Plot";
        o.xscale = Scale::Log10;
        Plot p = barplot({"a", "b", "c", "d", "e"}, {0, 1, 10, 100, 1000}, o);
        return show_plot_str(p, io_color);
    });
    reg(out, "barplot", "log10_label", [](bool io_color) -> std::string {
        Options o;
        o.title = "Logscale Plot";
        o.xlabel = "custom label";
        o.xscale = Scale::Log10;
        Plot p = barplot({"a", "b", "c", "d", "e"}, {0, 1, 10, 100, 1000}, o);
        return show_plot_str(p, io_color);
    });
    reg(out, "barplot", "parameters1", [](bool io_color) -> std::string {
        Options o;
        o.title = "Relative sizes of cities";
        o.xlabel = "population [in mil]";
        o.color = ansi_color(std::string("blue"));
        o.margin = 7;
        o.padding = 3;
        Plot p = barplot({"Paris", "New York", "Moskau", "Madrid"},
                         {2.244, 8.406, 11.92, 3.165}, o);
        return show_plot_str(p, io_color);
    });
    reg(out, "barplot", "parameters1_nolabels", [](bool io_color) -> std::string {
        Options o;
        o.title = "Relative sizes of cities";
        o.xlabel = "population [in mil]";
        o.color = ansi_color(std::array<int, 3>{0, 0, 255});
        o.margin = 7;
        o.padding = 3;
        o.labels = false;
        Plot p = barplot({"Paris", "New York", "Moskau", "Madrid"},
                         {2.244, 8.406, 11.92, 3.165}, o);
        return show_plot_str(p, io_color);
    });
    reg(out, "barplot", "parameters2", [](bool io_color) -> std::string {
        Options o;
        o.title = "Relative sizes of cities";
        o.xlabel = "population [in mil]";
        o.color = ansi_color(std::string("yellow"));
        o.border = BorderStyle::Solid;
        o.border_given = true;
        o.symbols = {char32_t('=')};
        o.width = 60;
        Plot p = barplot({"Paris", "New York", "Moskau", "Madrid"},
                         {2.244, 8.406, 11.92, 3.165}, o);
        return show_plot_str(p, io_color);
    });

    // ---- edge cases -------------------------------------------------------
    reg(out, "barplot", "edgecase_zeros", [](bool io_color) -> std::string {
        Options o;
        Plot p = barplot({"5", "4", "3", "2", "1"}, {0, 0, 0, 0, 0}, o);
        return show_plot_str(p, io_color);
    });
    reg(out, "barplot", "edgecase_onelarge", [](bool io_color) -> std::string {
        Options o;
        Plot p = barplot({"a", "b", "c", "d"}, {1, 1, 1, 1000000}, o);
        return show_plot_str(p, io_color);
    });

    // ---- colors -----------------------------------------------------------
    reg(out, "barplot", "col1", [](bool io_color) -> std::string {
        Options o;
        o.color = ansi_color(9);
        Plot p = barplot({"B", "A"}, {2, 1}, o);
        return show_plot_str(p, io_color);
    });
    reg(out, "barplot", "col2", [](bool io_color) -> std::string {
        Options o;
        o.color = ansi_color(std::array<int, 3>{200, 50, 0});
        Plot p = barplot({"B", "A"}, {2, 1}, o);
        return show_plot_str(p, io_color);
    });
    reg(out, "barplot", "colors", [](bool io_color) -> std::string {
        Options o;
        Plot p = barplot({"a", "b", "c", "d", "e"}, {20, 30, 60, 50, 40}, o);
        auto* g = dynamic_cast<BarplotGraphics*>(p.graphics.get());
        g->colors = {ansi_color(std::string("red")), ansi_color(std::string("green")),
                     ansi_color(std::string("blue")), ansi_color(std::string("yellow")),
                     ansi_color(std::string("normal"))};
        return show_plot_str(p, io_color);
    });

    reg(out, "barplot", "maximum_series1", [](bool io_color) -> std::string {
        Options o;
        o.color = ansi_color(std::string("blue"));
        o.name = "1\u02e2\u1d57 series";
        o.maximum = 10;
        Plot p = barplot({"1", "2", "3"}, {1, 2, 3}, o);
        return show_plot_str(p, io_color);
    });
    reg(out, "barplot", "maximum_series2", [](bool io_color) -> std::string {
        Options o;
        o.color = ansi_color(std::string("blue"));
        o.name = "1\u02e2\u1d57 series";
        o.maximum = 10;
        Plot p = barplot({"1", "2", "3"}, {1, 2, 3}, o);
        add_series(p, {"4", "5", "6"}, {6, 1, 10}, ansi_color(std::string("red")),
                   "2\u207f\u1d48 series");
        return show_plot_str(p, io_color);
    });
}

}  // namespace refcases