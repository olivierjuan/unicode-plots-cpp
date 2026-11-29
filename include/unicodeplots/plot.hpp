#pragma once

#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "unicodeplots/canvas.hpp"
#include "unicodeplots/common.hpp"
#include "unicodeplots/graphics.hpp"
#include "unicodeplots/volume.hpp"

namespace unicodeplots {

struct Options;

// ------------------------------------------------------------------ ColorMap

struct ColorMap {
    BorderStyle border = BorderStyle::Solid;
    bool bar = false;
    Lim lim{0.0, 1.0};
    // (z, minz, maxz) -> color
    std::function<ColorType(double, double, double)> callback;
};

ColorMap make_colormap(BorderStyle border, bool bar, Lim lim,
                       const std::string& colormap);

// ---------------------------------------------------------------------- Plot

enum class Loc { TL, T, TR, BL, B, BR, L, R };

struct Plot {
    std::unique_ptr<GraphicsArea> graphics;
    Canvas* canvas = nullptr;  // non-owning; set when graphics is a Canvas

    MVP projection;
    int autocolor = 0;
    int series = 0;

    std::string title, xlabel, ylabel, zlabel;
    int margin = 3;
    int padding = 1;
    bool unicode_exponent = true;
    char thousands_separator = ' ';
    BorderStyle border = BorderStyle::Solid;
    bool compact_labels = false;
    bool compact = false;
    bool labels = true;

    std::map<int, std::string> labels_left, labels_right;
    std::map<int, ColorType> colors_left, colors_right;
    std::map<int, std::string> decorations;
    std::map<int, ColorType> colors_deco;

    ColorMap cmap;

    // ---- construction ----
    static Plot from_graphics(std::unique_ptr<GraphicsArea> g, BorderStyle border,
                              bool compact_labels, bool compact, bool labels,
                              const std::string& title, const std::string& xlabel,
                              const std::string& ylabel, const std::string& zlabel,
                              int margin, int padding, bool unicode_exponent,
                              char thousands_separator, bool colorbar,
                              BorderStyle colorbar_border, Lim colorbar_lim,
                              const std::string& colormap, MVP mvp);

    // ---- labels ----
    void label(Loc loc, const std::string& value, ColorType color);
    void label(Loc loc, int row, const std::string& value, ColorType color);
    void label(Loc loc, const std::string& value) {
        label(loc, value, ansi_color(std::string("normal")));
    }
    void label(Loc loc, int row, const std::string& value) {
        label(loc, row, value, ansi_color(std::string("normal")));
    }

    ColorType next_color();

    // ---- drawing (transform through the MVP) ----
    void lines(double x1, double y1, double x2, double y2, ColorType color, bool blend);
    void lines(double x1, double y1, double x2, double y2, ColorType color);
    void lines(const std::vector<double>& X, const std::vector<double>& Y,
               const std::vector<double>* Z, ColorType color);
    void lines(double x1, double y1, double x2, double y2, double v1, bool blend, double v2,
               const std::function<ColorType(double)>& cb);
    void points(const std::vector<double>& X, const std::vector<double>& Y, ColorType color,
                bool blend);
    void points(const std::vector<double>& X, const std::vector<double>& Y,
                const std::vector<ColorType>& color, const std::vector<bool>& blend);
    void points3(const std::vector<double>& X, const std::vector<double>& Y,
                 const std::vector<double>& Z, const std::vector<ColorType>& color,
                 const std::vector<bool>& blend);
    void pixel(int px, int py, ColorType color, bool blend);
    void annotate(double x, double y, const std::string& text, ColorType color, bool blend);
    void annotate(double x, double y, const std::string& text, ColorType color, bool blend,
                  HAlign halign, VAlign valign);

    Canvas& can() { return *canvas; }
    const Canvas& can() const { return *canvas; }
};

// Plot constructor (plot.jl)
Plot make_plot(const std::vector<double>& x, const std::vector<double>& y,
               const std::vector<double>* z, const Options& o);

// axis_label (plot.jl)
std::pair<std::string, std::string> axis_label(const MVP& mvp, const std::vector<double>& dat,
                                               Lim lim, Scale scale, bool flip,
                                               bool unicode_exponent, char thousands_separator);

// plot_size (plot.jl); `auto` flags select `displaysize`
std::pair<int, int> plot_size(int height, bool height_auto, int width, bool width_auto,
                              const std::string& ylabel, const std::string& title, int margin,
                              int padding, bool compact_labels, int max_width_ylims_labels);

// show.jl `_show`
std::string show_plot(Plot& p, bool io_color);

// show.jl `savefig`: txt, plus vector svg/pdf (png needs a font rasterizer)
void savefig(Plot& p, const std::string& filename, bool color);

}  // namespace unicodeplots