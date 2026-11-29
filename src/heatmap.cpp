#include "unicodeplots/interface.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <string>

namespace unicodeplots {

namespace {

constexpr double NONE = std::numeric_limits<double>::quiet_NaN();

int y_ppc(CanvasKind k) {
    switch (k) {
        case CanvasKind::Braille:
        case CanvasKind::Octant: return 4;
        case CanvasKind::Ascii: return 3;
        default: return 2;
    }
}
int x_ppc(CanvasKind k) {
    switch (k) {
        case CanvasKind::Braille:
        case CanvasKind::Octant:
        case CanvasKind::Ascii: return 2;
        default: return 1;
    }
}
}  // namespace

DimRes canvas_dims(CanvasKind kind, int nrow, int ncol, int max_height, int max_width,
                   double height, double width, int margin, int padding, bool fix_ar,
                   int extra_rows, int extra_cols) {
    double canv_height = double(nrow) / y_ppc(kind);
    double canv_width = double(ncol) / x_ppc(kind);
    double canv_ar = canv_width / canv_height;
    int min_canv_height = int(std::ceil(canv_height));
    int min_canv_width = int(std::ceil(canv_width));
    int height_diff = extra_rows;
    int width_diff = margin + padding + int(std::to_string(ncol).size()) + extra_cols;
    auto ts = out_stream_size(nullptr);
    int term_height = ts.first, term_width = ts.second;
    max_height = max_height > 0 ? max_height : term_height - height_diff;
    max_width = max_width > 0 ? max_width : term_width - width_diff;
    if (nrow == 0 && ncol == 0) return {0, 0, max_width, max_height};
    if (std::isnan(height) && std::isnan(width)) {
        if (min_canv_height > min_canv_width) {
            width = std::min(min_canv_height * canv_ar, double(max_width));
            height = std::min(width / canv_ar, double(max_height));
            width = std::min(height * canv_ar, double(max_width));
        } else {
            height = std::min(min_canv_width / canv_ar, double(max_height));
            width = std::min(height * canv_ar, double(max_width));
            height = std::min(width / canv_ar, double(max_height));
        }
    }
    if (std::isnan(width) && height > 0)
        width = std::min(height * canv_ar, double(max_width));
    else if (std::isnan(height) && width > 0)
        height = std::min(width / canv_ar, double(max_height));
    height = std::nearbyint(height / (fix_ar ? ASPECT_RATIO : 1.0));
    width = std::nearbyint(width);
    return {int(height), int(width), max_height, max_width};
}

/* `nanless_extrema(x) = any(isnan, x) ? NaNMath.extrema(x) : extrema(x)`:
   an all-NaN array yields `(NaN, NaN)` rather than throwing. */
bool nanless_extrema(const std::vector<double>& A, double& mi, double& ma) {
    bool any_nan = false, any = false;
    mi = 0;
    ma = 0;
    for (double v : A) {
        if (std::isnan(v)) {
            any_nan = true;
            continue;
        }
        if (!any) {
            mi = ma = v;
            any = true;
        } else {
            mi = std::min(mi, v);
            ma = std::max(ma, v);
        }
    }
    if (!any) {
        if (!any_nan) return false;
        mi = ma = std::numeric_limits<double>::quiet_NaN();
    }
    return true;
}

Plot heatmap(const HeatmapArgs& a, const Options& o) {
    int nrows = a.nrow, ncols = a.ncol;
    std::vector<double> Y(nrows), X(ncols);
    for (int i = 0; i < nrows; ++i)
        Y[std::size_t(i)] = (a.yfact ? double(i) * *a.yfact : double(i + 1)) + a.yoffset;
    for (int j = 0; j < ncols; ++j)
        X[std::size_t(j)] = (a.xfact ? double(j) * *a.xfact : double(j + 1)) + a.xoffset;

    Lim ylim = autolims(o.ylim, Y);
    Lim xlim = autolims(o.xlim, X);
    auto subset = [](Lim lims, const std::vector<double>& vec) {
        int first = -1, last = -1;
        for (int i = 0; i < int(vec.size()); ++i)
            if (vec[std::size_t(i)] >= lims[0]) { first = i; break; }
        for (int i = int(vec.size()) - 1; i >= 0; --i)
            if (vec[std::size_t(i)] <= lims[1]) { last = i; break; }
        if (first < 0 || last < 0) return std::make_pair(1, 0);
        return std::make_pair(first + 1, last + 1);
    };
    auto yr = subset(ylim, Y);
    auto xr = subset(xlim, X);
    std::vector<double> Ys, Xs;
    for (int i = yr.first; i <= yr.second; ++i) Ys.push_back(Y[std::size_t(i - 1)]);
    for (int j = xr.first; j <= xr.second; ++j) Xs.push_back(X[std::size_t(j - 1)]);
    const bool rgb_mode = !a.rgb.empty();
    std::vector<double> As;
    if (!rgb_mode) {
        As.reserve(std::size_t(yr.second - yr.first + 1) * std::size_t(xr.second - xr.first + 1));
        for (int i = yr.first; i <= yr.second; ++i)
            for (int j = xr.first; j <= xr.second; ++j)
                As.push_back(a.A[std::size_t(i - 1) * a.ncol + std::size_t(j - 1)]);
    }

    nrows = int(std::ceil((ylim[1] - ylim[0]) / (a.yfact ? *a.yfact : 1.0))) + 1;
    ncols = int(std::ceil((xlim[1] - xlim[0]) / (a.xfact ? *a.xfact : 1.0))) + 1;

    double mi = 0, ma = 0;
    // `nanless_extrema` fails on `RGB` (no `isless`), so `has_extrema` is false
    bool has_extrema = !rgb_mode && nanless_extrema(As, mi, ma);
    if (!is_auto(o.zlim)) {
        if (!has_extrema)
            throw std::invalid_argument("`zlim` cannot be set when the element type is empty");
        mi = o.zlim[0];
        ma = o.zlim[1];
    }
    auto callback = rgb_mode ? std::function<ColorType(double, double, double)>()
                             : make_colormap(o.colorbar_border, false, {mi, ma}, o.colormap).callback;

    double data_ar = double(ncols) / double(nrows);
    double h_in = o.height_set ? double(o.height) : NONE;
    double w_in = o.width_set ? double(o.width) : NONE;
    double max_width = std::isnan(w_in) ? (std::isnan(h_in) ? 0.0 : std::ceil(h_in * data_ar))
                                        : w_in;
    double max_height = std::isnan(h_in) ? (std::isnan(w_in) ? 0.0 : std::ceil(w_in / data_ar))
                                         : h_in;
    DimRes dim = canvas_dims(CanvasKind::Heatmap, 2 * nrows, ncols, int(max_height),
                             int(max_width), h_in, w_in, o.margin, o.padding, o.fix_ar);
    int height = dim.height, width = dim.width;

    bool colorbar;
    if (has_extrema)
        colorbar = height < 7 ? (o.colorbar_given ? o.colorbar : false)
                              : (o.colorbar_given ? o.colorbar : o.labels);
    else
        colorbar = false;

    std::vector<double> xs = Xs.empty() ? std::vector<double>{0.0, 0.0}
                                        : std::vector<double>{Xs.front(), Xs.back()};
    std::vector<double> ys = Ys.empty() ? std::vector<double>{0.0, 0.0}
                                        : std::vector<double>{Ys.front(), Ys.back()};

    Options po = o;
    po.canvas = CanvasKind::Heatmap;
    po.height = height;
    po.width = width;
    po.height_auto = po.width_auto = false;
    po.height_set = po.width_set = true;
    po.ylim = ylim;
    po.xlim = xlim;
    po.labels = o.labels;
    po.colorbar = colorbar;
    po.colorbar_lim = {mi, ma};
    po.min_height = 1;
    po.min_width = 1;
    po.yflip = a.array;
    po.grid = false;
    Plot p = make_plot(xs, ys, nullptr, po);
    p.cmap.callback = callback;
    p.cmap.bar = colorbar;

    for (std::size_t row = 0; row < Ys.size(); ++row) {
        std::vector<ColorType> color(Xs.size());
        // `blend_colors(c::LookupCanvas, ::UserColorType) = false` (lookupcanvas.jl:54)
        std::vector<bool> blend(Xs.size(), false);
        for (std::size_t j = 0; j < Xs.size(); ++j) {
            if (rgb_mode) {
                const std::size_t k = std::size_t(yr.first + int(row) - 1) * std::size_t(a.ncol) +
                                      std::size_t(xr.first + int(j) - 1);
                const std::size_t plane = std::size_t(a.nrow) * std::size_t(a.ncol);
                color[j] = ansi_color(std::array<int, 3>{int(c256(a.rgb[k])),
                                                         int(c256(a.rgb[plane + k])),
                                                         int(c256(a.rgb[2 * plane + k]))});
            } else {
                color[j] = ansi_color(callback(As[row * Xs.size() + j], mi, ma));
            }
        }
        std::vector<double> yy(Xs.size(), Ys[row]);
        p.points(Xs, yy, color, blend);
    }
    return p;
}

}  // namespace unicodeplots