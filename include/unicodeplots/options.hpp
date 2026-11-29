#pragma once

#include <optional>
#include <string>
#include <vector>

#include "unicodeplots/canvas.hpp"
#include "unicodeplots/common.hpp"

namespace unicodeplots {

// PLOT_KEYWORDS + KEYWORDS (description.jl) as a plain struct.
struct Options {
    CanvasKind canvas = CanvasKind::Braille;
    std::string title, xlabel, ylabel, zlabel;
    Scale xscale = Scale::Identity;
    Scale yscale = Scale::Identity;
    int height = DEFAULT_HEIGHT;
    int width = DEFAULT_WIDTH;
    bool height_auto = false;  // `height = :auto`
    bool width_auto = false;   // `width  = :auto`
    BorderStyle border = BorderStyle::Solid;
    bool compact_labels = false;
    bool compact = false;
    bool blend = true;
    Lim xlim{0, 0};
    Lim ylim{0, 0};
    int margin = 3;
    int padding = 1;
    bool labels = true;
    bool unicode_exponent = true;
    char thousands_separator = ' ';
    bool colorbar = false;
    BorderStyle colorbar_border = BorderStyle::Solid;
    Lim colorbar_lim{0, 1};
    std::string colormap = "viridis";
    bool grid = true;
    bool yticks = true;
    bool xticks = true;
    int min_height = 2;
    int min_width = 5;
    bool yflip = false;
    bool xflip = false;
    std::optional<std::string> projection;  // `nothing` -> disabled MVP
    double elevation = 35.264389682754654;  // atand(inv(sqrt(2)))
    double azimuth = 45.0;
    bool axes3d = true;
    double near_ = 1.0;
    double far_ = 100.0;
    double zoom = 1.0;
    std::string up = "z";
    bool centroid = true;  // isosurface: plot triangle centroids
    bool cull = false;     // isosurface: hide back faces
    bool legacy = false;   // isosurface: use legacy marching cubes
    // propagated keywords
    std::vector<char32_t> symbols{char32_t(0x25A0)};
    bool symbols_given = false;  // `symbols` explicitly passed
    std::string name;
    Scale zscale = Scale::Identity;
    Lim zlim{0, 0};
    bool visible = true;
    bool border_given = false;    // `border` explicitly passed
    bool colorbar_given = false;  // `colorbar` explicitly passed
    bool height_set = false;  // `height` explicitly passed (heatmap/spy)
    bool width_set = false;   // `width` explicitly passed
    bool fix_ar = false;
    int levels = 3;           // contourplot
    ColorType color = INVALID_COLOR;  // series color (:auto -> next_color)
    std::vector<ColorType> series_colors;  // per-series colors (non-empty overrides `color`)
    std::vector<std::string> markers;      // scatterplot marker names (empty -> :pixel)
    double maximum = -Inf;                 // barplot `maximum`
    int maxwidth = 0;                      // spy
    int maxheight = 0;                     // spy
    Lim rlim{0, 0};                        // polarplot `rlim` (:auto -> zeros)
    // canvas_kw
    std::optional<double> canvas_height, canvas_width;
    Scale dscale = Scale::Identity;
};

}  // namespace unicodeplots