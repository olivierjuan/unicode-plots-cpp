#include "cases.hpp"

#include <array>
#include <string>
#include <vector>

#include "unicodeplots/interface.hpp"

namespace refcases {

namespace {

using unicodeplots::ColorType;
using unicodeplots::Options;
using unicodeplots::Plot;

Options box_opts() {
    Options o;
    o.xlim = {0, 0};  // :auto
    o.ylim = {0, 0};
    o.margin = 3;
    o.padding = 1;
    o.xticks = true;
    o.yticks = true;
    return o;
}

ColorType col(const char* name) { return unicodeplots::ansi_color(std::string(name)); }

}  // namespace

void cases_boxplot(std::vector<Case>& out) {
    // boxplot("" , [1, 2, 3, 4, 5])
    reg(out, "boxplot", "default", [](bool io_color) {
        Options o = box_opts();
        Plot p = unicodeplots::boxplot({""}, {{1, 2, 3, 4, 5}}, o);
        return unicodeplots::show_plot(p, io_color);
    });

    // boxplot("series1", [1, 2, 3, 4, 5])
    reg(out, "boxplot", "default_name", [](bool io_color) {
        Options o = box_opts();
        Plot p = unicodeplots::boxplot({"series1"}, {{1, 2, 3, 4, 5}}, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "boxplot", "default_parameters", [](bool io_color) {
        Options o = box_opts();
        o.xlim = {-1, 8};
        o.title = "Test";
        o.color = col("blue");
        o.width = 50;
        o.border = unicodeplots::BorderStyle::Solid;
        o.border_given = true;
        o.xlabel = "foo";
        Plot p = unicodeplots::boxplot({"series1"}, {{1, 2, 3, 4, 5}}, o);
        return unicodeplots::show_plot(p, io_color);
    });

    // same, but rendered with `show(..., color = false)`
    reg(out, "boxplot", "default_parameters_nocolor", [](bool) {
        Options o = box_opts();
        o.xlim = {-1, 8};
        o.title = "Test";
        o.color = col("blue");
        o.width = 50;
        o.border = unicodeplots::BorderStyle::Solid;
        o.border_given = true;
        o.xlabel = "foo";
        Plot p = unicodeplots::boxplot({"series1"}, {{1, 2, 3, 4, 5}}, o);
        return unicodeplots::show_plot(p, false);
    });

    // boxplot([1, 2, 3, 4, 5]; xlim = (0, max_x))
    for (int i = 1; i <= 5; ++i) {
        int max_x = i == 1 ? 5 : (i == 2 ? 6 : (i == 3 ? 10 : (i == 4 ? 20 : 40)));
        reg(out, "boxplot", "scale" + std::to_string(i), [max_x](bool io_color) {
            Options o = box_opts();
            o.xlim = {0, double(max_x)};
            Plot p = unicodeplots::boxplot({""}, {{1, 2, 3, 4, 5}}, o);
            return unicodeplots::show_plot(p, io_color);
        });
    }

    // multi-series boxplots
    reg(out, "boxplot", "multi1", [](bool io_color) {
        Options o = box_opts();
        o.title = "Multi-series";
        o.xlabel = "foo";
        o.color = col("yellow");
        Plot p = unicodeplots::boxplot({"one", "two"},
                                       {{1, 2, 3, 4, 5}, {2, 3, 4, 5, 6, 7, 8, 9}}, o);
        return unicodeplots::show_plot(p, io_color);
    });
    reg(out, "boxplot", "multi2", [](bool io_color) {
        Options o = box_opts();
        o.title = "Multi-series";
        o.xlabel = "foo";
        o.color = col("yellow");
        Plot p = unicodeplots::boxplot({"one", "two"},
                                       {{1, 2, 3, 4, 5}, {2, 3, 4, 5, 6, 7, 8, 9}}, o);
        unicodeplots::boxplot_add(p, {-1, 2, 3, 4, 11}, "one more", o.color);
        return unicodeplots::show_plot(p, io_color);
    });
    reg(out, "boxplot", "multi3", [](bool io_color) {
        Options o = box_opts();
        o.title = "Multi-series";
        o.xlabel = "foo";
        o.color = col("yellow");
        Plot p = unicodeplots::boxplot({"one", "two"},
                                       {{1, 2, 3, 4, 5}, {2, 3, 4, 5, 6, 7, 8, 9}}, o);
        unicodeplots::boxplot_add(p, {-1, 2, 3, 4, 11}, "one more", o.color);
        unicodeplots::boxplot_add(p, {4, 2, 2.5, 4, 14}, "last one", o.color);
        return unicodeplots::show_plot(p, io_color);
    });
    reg(out, "boxplot", "multi4", [](bool io_color) {
        Options o = box_opts();
        Plot p = unicodeplots::boxplot({"", ""}, {{1, 2, 3, 4, 5}, {2, 3, 4, 5, 6, 7, 8, 9}}, o);
        return unicodeplots::show_plot(p, io_color);
    });

    // colors
    reg(out, "boxplot", "col1", [](bool io_color) {
        Options o = box_opts();
        o.color = unicodeplots::ansi_color(int(214));
        Plot p = unicodeplots::boxplot({"one", "two"}, {{1, 2, 3}, {4, 5, 6}}, o);
        return unicodeplots::show_plot(p, io_color);
    });
    reg(out, "boxplot", "col2", [](bool io_color) {
        Options o = box_opts();
        o.color = unicodeplots::ansi_color(std::array<int, 3>{187, 0, 187});
        Plot p = unicodeplots::boxplot({"one", "two"}, {{1, 2, 3}, {4, 5, 6}}, o);
        return unicodeplots::show_plot(p, io_color);
    });
    reg(out, "boxplot", "colors", [](bool io_color) {
        Options o = box_opts();
        o.series_colors = {col("red"), col("green")};
        Plot p = unicodeplots::boxplot({"one", "two"}, {{1, 2, 3}, {4, 5, 6}}, o);
        return unicodeplots::show_plot(p, io_color);
    });
}

}  // namespace refcases