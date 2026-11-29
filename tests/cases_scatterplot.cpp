#include "cases.hpp"

#include <cstddef>
#include <optional>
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

std::string utf8(char32_t cp) {
    std::string s;
    if (cp < 0x80) {
        s += char(cp);
    } else if (cp < 0x800) {
        s += char(0xC0 | (cp >> 6));
        s += char(0x80 | (cp & 0x3F));
    } else if (cp < 0x10000) {
        s += char(0xE0 | (cp >> 12));
        s += char(0x80 | ((cp >> 6) & 0x3F));
        s += char(0x80 | (cp & 0x3F));
    } else {
        s += char(0xF0 | (cp >> 18));
        s += char(0x80 | ((cp >> 12) & 0x3F));
        s += char(0x80 | ((cp >> 6) & 0x3F));
        s += char(0x80 | (cp & 0x3F));
    }
    return s;
}

// `scatterplot!(p, x, y; marker, color, name)`.
void sp_add(Plot& p, const std::vector<double>& x, const std::vector<double>& y,
            const std::vector<std::string>& markers, ColorType color,
            const std::string& name) {
    if (!name.empty()) p.label(Loc::R, name, color);
    if (markers.empty()) {
        p.points(x, y, color, p.can().blend);
        return;
    }
    for (std::size_t i = 0; i < x.size(); ++i) {
        const std::string& mn = markers[i % markers.size()];
        std::string s;
        if (mn.size() == 1) {
            s = mn;  // `marker = '!'` / `marker = '.'`
        } else if (const std::optional<unicodeplots::Marker> m =
                       unicodeplots::marker_from_name(mn)) {
            s = utf8(unicodeplots::marker_char(*m));
        } else {
            continue;
        }
        unicodeplots::annotate(p.can(), x[i], y[i], s, color, p.can().blend);
    }
}

void sp_add(Plot& p, const std::vector<double>& x, const std::vector<double>& y,
            const std::string& name) {
    sp_add(p, x, y, {}, p.next_color(), name);
}

// `scatterplot!(p, x, y; marker, name)` — implicit `:auto` colour.
void sp_add(Plot& p, const std::vector<double>& x, const std::vector<double>& y,
            const std::vector<std::string>& markers, const std::string& name) {
    sp_add(p, x, y, markers, p.next_color(), name);
}

// `UnicodePlots.MARKERS` in order.
const std::vector<std::string>& all_markers() {
    static const std::vector<std::string> m = {
        "circle",  "rect",     "diamond", "hexagon", "cross",  "xcross", "utriangle",
        "dtriangle", "rtriangle", "ltriangle", "pentagon", "star4", "star5", "star6",
        "star8",   "vline",    "hline",   "+",       "x"};
    return m;
}

}  // namespace

void cases_scatterplot(std::vector<Case>& out) {
    // ------------------------------------------------ positional types
    reg(out, "scatterplot", "default", [](bool io_color) -> std::string {
        Options o;
        Plot p = unicodeplots::scatterplot({-1, 1, 3, 3, -1}, {2, 0, -5, 2, -5}, nullptr, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "scatterplot", "y_only", [](bool io_color) -> std::string {
        Options o;
        Plot p = unicodeplots::scatterplot({1, 2, 3, 4, 5}, {2, 0, -5, 2, -5}, nullptr, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "scatterplot", "range1", [](bool io_color) -> std::string {
        Options o;
        Plot p = unicodeplots::scatterplot({1, 2, 3, 4, 5}, {6, 7, 8, 9, 10}, nullptr, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "scatterplot", "range2", [](bool io_color) -> std::string {
        Options o;
        Plot p = unicodeplots::scatterplot({11, 12, 13, 14, 15}, {6, 7, 8, 9, 10}, nullptr, o);
        return unicodeplots::show_plot(p, io_color);
    });

    // ----------------------------------------------------------- scale 1:3
    reg(out, "scatterplot", "scale1", [](bool io_color) -> std::string {
        Options o;
        Plot p = unicodeplots::scatterplot({-1000 + 15, 1000 + 15, 3000 + 15, 3000 + 15, -1000 + 15},
                                           {0.002 - 15, 0 - 15, -0.005 - 15, 0.002 - 15,
                                            -0.005 - 15},
                                           nullptr, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "scatterplot", "scale2", [](bool io_color) -> std::string {
        Options o;
        Plot p = unicodeplots::scatterplot({-0.001 + 15, 0.001 + 15, 0.003 + 15, 0.003 + 15,
                                            -0.001 + 15},
                                           {2000 - 15, 0 - 15, -5000 - 15, 2000 - 15, -5000 - 15},
                                           nullptr, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "scatterplot", "scale3", [](bool io_color) -> std::string {
        const double miny = -1.2796649117521434e218;
        Options o;
        o.xlim = {1, 1};
        o.ylim = {miny, -miny};
        Plot p = unicodeplots::scatterplot({1}, {miny}, nullptr, o);
        return unicodeplots::show_plot(p, io_color);
    });

    // ------------------------------------------------------------ keywords
    reg(out, "scatterplot", "limits", [](bool io_color) -> std::string {
        Options o;
        o.xlim = {-1.5, 3.5};
        o.ylim = {-5.5, 2.5};
        Plot p = unicodeplots::scatterplot({-1, 1, 3, 3, -1}, {2, 0, -5, 2, -5}, nullptr, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "scatterplot", "nogrid", [](bool io_color) -> std::string {
        Options o;
        o.grid = false;
        Plot p = unicodeplots::scatterplot({-1, 1, 3, 3, -1}, {2, 0, -5, 2, -5}, nullptr, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "scatterplot", "blue", [](bool io_color) -> std::string {
        Options o;
        o.color = col("blue");
        o.name = "points1";
        Plot p = unicodeplots::scatterplot({-1, 1, 3, 3, -1}, {2, 0, -5, 2, -5}, nullptr, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "scatterplot", "parameters1", [](bool io_color) -> std::string {
        Options o;
        o.name = "points1";
        o.title = "Scatter";
        o.xlabel = "x";
        o.ylabel = "y";
        Plot p = unicodeplots::scatterplot({-1, 1, 3, 3, -1}, {2, 0, -5, 2, -5}, nullptr, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "scatterplot", "parameters2", [](bool io_color) -> std::string {
        Options o;
        o.name = "points1";
        o.title = "Scatter";
        o.xlabel = "x";
        o.ylabel = "y";
        Plot p = unicodeplots::scatterplot({-1, 1, 3, 3, -1}, {2, 0, -5, 2, -5}, nullptr, o);
        sp_add(p, {1, 2, 3}, {0.5, 1, 1.5}, "points2");
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "scatterplot", "parameters3", [](bool io_color) -> std::string {
        Options o;
        o.name = "points1";
        o.title = "Scatter";
        o.xlabel = "x";
        o.ylabel = "y";
        Plot p = unicodeplots::scatterplot({-1, 1, 3, 3, -1}, {2, 0, -5, 2, -5}, nullptr, o);
        sp_add(p, {1, 2, 3}, {0.5, 1, 1.5}, "points2");
        sp_add(p, {-0.5, 0.5, 1.5}, {0.5, 1, 1.5}, "points3");
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "scatterplot", "nocolor", [](bool io_color) -> std::string {
        Options o;
        o.name = "points1";
        o.title = "Scatter";
        o.xlabel = "x";
        o.ylabel = "y";
        Plot p = unicodeplots::scatterplot({-1, 1, 3, 3, -1}, {2, 0, -5, 2, -5}, nullptr, o);
        sp_add(p, {1, 2, 3}, {0.5, 1, 1.5}, "points2");
        sp_add(p, {-0.5, 0.5, 1.5}, {0.5, 1, 1.5}, "points3");
        return unicodeplots::show_plot(p, false);
    });

    reg(out, "scatterplot", "canvassize", [](bool io_color) -> std::string {
        Options o;
        o.title = "Scatter";
        o.canvas = unicodeplots::CanvasKind::Dot;
        o.height = 5;
        o.width = 10;
        Plot p = unicodeplots::scatterplot({-1, 1, 3, 3, -1}, {2, 0, -5, 2, -5}, nullptr, o);
        return unicodeplots::show_plot(p, io_color);
    });

    // ------------------------------------------------------------- markers
    reg(out, "scatterplot", "markers_vector", [](bool io_color) -> std::string {
        Options o;
        o.title = "Vector of markers";
        Plot p = unicodeplots::make_plot({-1, 1, 3, 3, -1}, {2, 0, -5, 2, -5}, nullptr, o);
        const std::vector<std::string> mk = {"circle", "!", ".", "star5", "vline"};
        const std::vector<ColorType> cs = {col("red"), col("green"), col("yellow"), col("blue"),
                                           col("cyan")};
        const std::vector<double> xs{-1, 1, 3, 3, -1};
        const std::vector<double> ys{2, 0, -5, 2, -5};
        for (std::size_t i = 0; i < xs.size(); ++i)
            sp_add(p, {xs[i]}, {ys[i]}, {mk[i]}, cs[i], "");
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "scatterplot", "markers_BrailleCanvas", [](bool io_color) -> std::string {
        Options o;
        o.title = "Supported markers";
        o.markers = all_markers();
        std::vector<double> n(std::size_t(19));
        for (std::size_t i = 0; i < n.size(); ++i) n[i] = double(i + 1);
        Plot p = unicodeplots::scatterplot(n, n, nullptr, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "scatterplot", "markers_OctantCanvas", [](bool io_color) -> std::string {
        Options o;
        o.title = "Supported markers";
        /* Julia's loop variable is unused: every markers_* reference is Braille. */
        o.markers = all_markers();
        std::vector<double> n(std::size_t(19));
        for (std::size_t i = 0; i < n.size(); ++i) n[i] = double(i + 1);
        Plot p = unicodeplots::scatterplot(n, n, nullptr, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "scatterplot", "markers_DotCanvas", [](bool io_color) -> std::string {
        Options o;
        o.title = "Supported markers";
        /* Julia's loop variable is unused: every markers_* reference is Braille. */
        o.markers = all_markers();
        std::vector<double> n(std::size_t(19));
        for (std::size_t i = 0; i < n.size(); ++i) n[i] = double(i + 1);
        Plot p = unicodeplots::scatterplot(n, n, nullptr, o);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "scatterplot", "markers_AsciiCanvas", [](bool io_color) -> std::string {
        Options o;
        o.title = "Supported markers";
        /* Julia's loop variable is unused: every markers_* reference is Braille. */
        o.markers = all_markers();
        std::vector<double> n(std::size_t(19));
        for (std::size_t i = 0; i < n.size(); ++i) n[i] = double(i + 1);
        Plot p = unicodeplots::scatterplot(n, n, nullptr, o);
        return unicodeplots::show_plot(p, io_color);
    });

    // --------------------------------------------------------------- units
    reg(out, "scatterplot", "units_temp", [](bool io_color) -> std::string {
        Options o;
        o.ylabel = "\u00B0C";
        o.markers = {"circle"};
        Plot p = unicodeplots::scatterplot({1, 2, 3}, {22, 23, 24}, nullptr, o);
        sp_add(p, {1, 2, 3}, {23.5, 22.5, 23.0}, {"cross"}, col("red"), "");
        return unicodeplots::show_plot(p, io_color);
    });

    // ------------------------------------------------ multiple series (matrix)
    reg(out, "scatterplot", "matrix_auto", [](bool io_color) -> std::string {
        Options o;
        /* Julia passes the whole `3x2` matrix, so the limits see every column. */
        o.ylim = {0, 8};
        o.name = "y1";
        Plot p = unicodeplots::scatterplot({1, 2, 3}, {0, 2, 4}, nullptr, o);
        sp_add(p, {1, 2, 3}, {4, 6, 8}, "y2");
        sp_add(p, {1, 2, 3}, {3, 3, 3}, {"pentagon"}, "y3");
        sp_add(p, {1, 2, 3}, {5, 5, 5}, {"pentagon"}, "y4");
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "scatterplot", "matrix_parameters", [](bool io_color) -> std::string {
        Options o;
        /* Julia passes the whole `3x2` matrix, so the limits see every column. */
        o.ylim = {0, 8};
        o.color = col("red");
        o.name = "1";
        o.markers = {"utriangle"};
        Plot p = unicodeplots::scatterplot({1, 2, 3}, {0, 2, 4}, nullptr, o);
        sp_add(p, {1, 2, 3}, {4, 6, 8}, {"rect"}, col("green"), "2");
        sp_add(p, {1, 2, 3}, {3, 3, 3}, {"circle"}, col("yellow"), "3");
        sp_add(p, {1, 2, 3}, {5, 5, 5}, {"cross"}, col("cyan"), "4");
        return unicodeplots::show_plot(p, io_color);
    });
}

}  // namespace refcases