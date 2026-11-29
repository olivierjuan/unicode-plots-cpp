#pragma once

#include <functional>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "unicodeplots/canvas.hpp"
#include "unicodeplots/graphics.hpp"
#include "unicodeplots/options.hpp"
#include "unicodeplots/plot.hpp"

namespace unicodeplots {
struct Plot;
struct GraphicsArea;
}  // namespace unicodeplots

namespace refcases {

// `render(io_color)` must produce the exact bytes the reference file holds
// (LF line endings, no trailing newline).
struct Case {
    std::string dir;
    std::string name;
    std::function<std::string(bool)> render;
};

void reg(std::vector<Case>& out, std::string dir, std::string name,
         std::function<std::string(bool)> fn);

inline unicodeplots::Plot plot_from_canvas(unicodeplots::Canvas c,
                                           const unicodeplots::Options& o) {
    bool vis = c.visible;
    return unicodeplots::Plot::from_graphics(
        std::make_unique<unicodeplots::Canvas>(std::move(c)), o.border, o.compact_labels,
        o.compact, o.labels && vis, o.title, o.xlabel, o.ylabel, o.zlabel, o.margin, o.padding,
        o.unicode_exponent, o.thousands_separator, o.colorbar, o.colorbar_border, o.colorbar_lim,
        o.colormap, unicodeplots::MVP{});
}

// Renderers shared by the case files.
std::string show_plot_str(unicodeplots::Plot& p, bool io_color);
std::string show_graphics_str(unicodeplots::GraphicsArea& g, bool io_color);
std::string print_graphics_str(unicodeplots::GraphicsArea& g, bool io_color);

void cases_plot(std::vector<Case>&);
void cases_canvas(std::vector<Case>&);
void cases_graphics(std::vector<Case>&);
void cases_lineplot(std::vector<Case>&);
void cases_scatterplot(std::vector<Case>&);
void cases_barplot(std::vector<Case>&);
void cases_histogram(std::vector<Case>&);
void cases_boxplot(std::vector<Case>&);
void cases_heatmap(std::vector<Case>&);
void cases_densityplot(std::vector<Case>&);
void cases_polarplot(std::vector<Case>&);
void cases_spy(std::vector<Case>&);
void cases_contourplot(std::vector<Case>&);
void cases_surfaceplot(std::vector<Case>&);
void cases_isosurface(std::vector<Case>&);
void cases_volume(std::vector<Case>&);
void cases_issues(std::vector<Case>&);
void cases_geoplot(std::vector<Case>&);
void cases_imageplot(std::vector<Case>&);

}  // namespace refcases