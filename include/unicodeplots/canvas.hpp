#pragma once

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <utility>
#include <vector>

#include "unicodeplots/common.hpp"
#include "unicodeplots/graphics.hpp"

namespace unicodeplots {

enum class CanvasKind { Braille, Block, Ascii, Dot, Density, Heatmap, Octant };

// Julia `Canvas`: character grid (char_height x char_width) plus per-cell colors
// and a device-pixel resolution (pixel_height x pixel_width).
struct Canvas : GraphicsArea {
    CanvasKind kind = CanvasKind::Braille;

    int char_height = 0;  // nrows(c) (Heatmap: (char_height + 1) / 2)
    int char_width = 0;   // ncols(c)
    int pixel_height = 0;
    int pixel_width = 0;

    bool visible = true;
    bool shown() const override { return visible; }
    bool blend = true;
    bool yflip = false;
    bool xflip = false;

    double origin_y = 0.0;
    double origin_x = 0.0;
    double height = 1.0;  // data height covered by the canvas
    double width = 1.0;

    Scale yscale = Scale::Identity;
    Scale xscale = Scale::Identity;

    std::vector<std::uint32_t> grid;    // char_height * char_width
    std::vector<ColorType> colors;      // char_height * char_width

    // LookupCanvas
    std::uint32_t min_max_lo = 0;
    std::uint32_t min_max_hi = 0;

    // DensityCanvas
    std::function<double(double)> dscale;
    double max_density = -Inf;

    std::size_t idx(int row, int col) const {  // 0-based
        return std::size_t(row) * std::size_t(char_width) + std::size_t(col);
    }
    std::uint32_t at(int row, int col) const { return grid[idx(row, col)]; }
    ColorType color_at(int row, int col) const { return colors[idx(row, col)]; }

    int nrows() const;
    int ncols() const;
    std::pair<int, int> nrows_ncols() const override { return {nrows(), ncols()}; }
    std::pair<int, int> pixel_size() const { return {pixel_height, pixel_width}; }

    std::string print_row(int row, bool io_color, bool nocol) const override;
    std::string print_border(bool io_color, bool nocol) const override { return {}; }
    void preprocess() override;  // DensityCanvas: max_density = max(eps, max(dscale(grid)))

    // ---- coordinate mapping (canvas.jl) ----
    double y_to_pixel(double y) const {
        return yflip ? (y - origin_y) / height * pixel_height
                     : (1 - (y - origin_y) / height) * pixel_height;
    }
    double x_to_pixel(double x) const {
        return xflip ? (1 - (x - origin_x) / width) * pixel_width
                     : (x - origin_x) / width * pixel_width;
    }
    double scale_y_to_pixel(double y) const { return y_to_pixel(scale_apply(yscale, y)); }
    double scale_x_to_pixel(double x) const { return x_to_pixel(scale_apply(xscale, x)); }

    bool valid_y(double y) const {
        return std::isfinite(y) && origin_y <= scale_apply(yscale, y) &&
               scale_apply(yscale, y) <= origin_y + height;
    }
    bool valid_x(double x) const {
        return std::isfinite(x) && origin_x <= scale_apply(xscale, x) &&
               scale_apply(xscale, x) <= origin_x + width;
    }
    bool valid_y_pixel(int py) const { return 0 <= py && py <= pixel_height; }
    bool valid_x_pixel(int px) const { return 0 <= px && px <= pixel_width; }
};

// Factory mirroring `CreateLookupCanvas` / the concrete canvas constructors.
Canvas make_canvas(CanvasKind kind, int char_height, int char_width, bool blend, bool visible,
                   double origin_y, double origin_x, double height, double width, bool yflip,
                   bool xflip, Scale yscale, Scale xscale, double dscale_min_density = -Inf);

// canvas.jl free functions
char32_t blank(const Canvas& c);
std::pair<int, int> pixel_size(const Canvas& c);
int nrows(const Canvas& c);
int ncols(const Canvas& c);
// DDA line rasterisation (canvas.jl `lines!`).
void lines(Canvas& c, double x1, double y1, double x2, double y2, ColorType color, bool blend,
           std::optional<double> v2 = std::nullopt,
           const std::function<ColorType(double)>& col_cb = {});
void lines(Canvas& c, double x1, double y1, double x2, double y2, double v1, bool blend,
           double v2, const std::function<ColorType(double)>& col_cb);
void lines(Canvas& c, const std::vector<double>& X, const std::vector<double>& Y,
           const std::vector<double>* Z, ColorType color, bool blend);
void points(Canvas& c, const std::vector<double>& X, const std::vector<double>& Y,
            ColorType color, bool blend);
void points(Canvas& c, const std::vector<double>& X, const std::vector<double>& Y,
            const std::vector<ColorType>& color, const std::vector<bool>& blend);
void pixel(Canvas& c, int px, int py, ColorType color, bool blend);
enum class HAlign { Left, Center, Right };
enum class VAlign { Top, Center, Bottom };
void annotate(Canvas& c, double x, double y, const std::string& text, ColorType color,
              bool blend);
void annotate(Canvas& c, double x, double y, const std::string& text, ColorType color,
              bool blend, HAlign halign, VAlign valign);

}  // namespace unicodeplots