#pragma once

#include <string>
#include <vector>

#include "unicodeplots/options.hpp"
#include "unicodeplots/plot.hpp"

namespace unicodeplots {

// ------------------------------------------------------------------ barplot
Plot barplot(const std::vector<std::string>& text, const std::vector<double>& heights,
             const Options& o);
void barplot_addrow(Plot& p, const std::vector<double>& heights,
                    const std::vector<ColorType>& colors);

// --------------------------------------------------------------- histogram
Plot histogram(const std::vector<double>& x, bool closed_right, bool vertical, bool stats,
               int nbins, const Options& o);

// --------------------------------------------------------------- lineplot
Plot lineplot(const std::vector<double>& x, const std::vector<double>& y,
              const std::vector<double>* z, const Options& o);
void lineplot_add(Plot& p, const std::vector<double>& x, const std::vector<double>& y,
                  const std::vector<double>* z, ColorType color, const std::string& name,
                  int head_tail, double head_tail_frac);
void lineplot_add(Plot& p, const std::vector<std::vector<double>>& x,
                  const std::vector<std::vector<double>>& y,
                  const std::vector<ColorType>& colors, const std::string& name);
void vline_add(Plot& p, double x, const std::vector<double>* y, ColorType color);
void hline_add(Plot& p, double y, const std::vector<double>* x, ColorType color);

// ------------------------------------------------------------- scatterplot
Plot scatterplot(const std::vector<double>& x, const std::vector<double>& y,
                 const std::vector<double>* z, const Options& o);

// ------------------------------------------------------------------ stairs
std::pair<std::vector<double>, std::vector<double>> compute_stair_lines(
    const std::vector<double>& X, const std::vector<double>& Y, bool post_style);

// ----------------------------------------------------------------- boxplot
Plot boxplot(const std::vector<std::string>& text,
             const std::vector<std::vector<double>>& data, const Options& o);
void boxplot_add(Plot& p, const std::vector<double>& d, const std::string& name,
                 ColorType color = INVALID_COLOR);

// ------------------------------------------------------------ densityplot
Plot densityplot(const std::vector<double>& x, const std::vector<double>& y,
                 const Options& o);

// --------------------------------------------------------------- polarplot
Plot polarplot(const std::vector<double>& theta, const std::vector<double>& r,
               const Options& o, bool degrees, int num_rad_lab, double ang_rad_lab,
               bool scatter);

// --------------------------------------------------------------------- spy
struct SpyData {
    int nrow = 0, ncol = 0;
    std::vector<int> rows, cols;
    std::vector<double> vals;
};
Plot spy(const SpyData& d, const Options& o, bool show_zeros);

struct DimRes {
    int height, width, max_height, max_width;
};
// `get_canvas_dimensions_for_matrix` (heatmap.jl), shared by heatmap and spy.
DimRes canvas_dims(CanvasKind kind, int nrow, int ncol, int max_height, int max_width,
                   double height, double width, int margin, int padding, bool fix_ar,
                   int extra_rows = 0, int extra_cols = 0);

// -------------------------------------------------------------- heatmap
struct HeatmapArgs {
    std::vector<double> A;  // row-major nrow x ncol
    std::vector<double> rgb;  // planar 3 x nrow x ncol (RGB matrix, `heatmap(img)`)
    int nrow = 0, ncol = 0;
    Lim zlim{0, 0};
    double yoffset = 0.0, xoffset = 0.0;
    std::optional<double> yfact, xfact;
    bool array = false;
};
Plot heatmap(const HeatmapArgs& a, const Options& o);

// ----------------------------------------------------------- surfaceplot
struct SurfaceArgs {
    std::vector<double> x, y;  // meshgrid inputs (empty -> use A's axes)
    std::vector<double> A;     // m x n row-major, m = x.size(), n = y.size()
    int zscale_mode = 0;       // 0 = :aspect, 1 = :identity, 2 = explicit (zmin, zmax)
    double zmin = 0.0, zmax = 1.0;
    bool cmapped = true;
    ColorType color = INVALID_COLOR;
    bool lines = false;
    std::string colormap = "viridis";
};
Plot surfaceplot(const SurfaceArgs& s, const Options& o);

// ---------------------------------------------------------- contourplot
Plot contourplot(const std::vector<double>& x, const std::vector<double>& y,
                 const std::vector<double>& A, int nx, int ny, const Options& o,
                 double xstep = 0.0, double ystep = 0.0);

// ----------------------------------------------------------- isosurface
Plot isosurface(const std::vector<double>& x, const std::vector<double>& y,
                const std::vector<double>& z, const std::vector<double>& V, int nx, int ny,
                int nz, const Options& o);

// ------------------------------------------------------------- imageplot
// Julia: `imageplot(img; kw...)` = `Plot(ImageGraphics(img); border=:corners, kw...)`.
// `o.width`/`o.height` cap the encoded grid in cells (min 5, as in XTermColors);
// the image is halved (2x2 average) until it fits.
Plot imageplot(const ImageData& img, const Options& o);

}  // namespace unicodeplots