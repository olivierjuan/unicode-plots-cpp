#include "unicodeplots/plot.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

#include "unicodeplots/options.hpp"

namespace unicodeplots {

namespace {

/* StaticArrays.jl's LU (`src/lu.jl`): the recursion scales the first column by
   the *reciprocal* of the pivot and forms the trailing block as a rank-1
   update, then `F.U \ (F.L \ v[F.p])`.  Its rounding decides which pixel the
   3D triad lands on, so reproduce it operation for operation. */
struct LU4 {
    double L[4][4];
    double U[4][4];
    int p[4];
};

LU4 lu_rec(const double a[4][4], int m, int n) {
    LU4 r{};
    if (m <= 0 || n <= 0) return r;
    int kp = 0;
    double amax = std::abs(a[0][0]);
    for (int i = 1; i < m; ++i) {
        double v = std::abs(a[i][0]);
        if (v > amax) { amax = v; kp = i; }
    }
    int ps[4];
    for (int i = 0; i + 1 < m; ++i) ps[i] = i + 1;
    if (kp != 0) ps[kp - 1] = 0;
    double ufirst[4];
    for (int j = 0; j < n; ++j) ufirst[j] = a[kp][j];
    double akkinv = 1.0 / a[kp][0];
    double ls[4];
    for (int i = 0; i + 1 < m; ++i) ls[i] = a[ps[i]][0] * akkinv;
    double rest[4][4];
    for (int i = 0; i + 1 < m; ++i)
        for (int j = 0; j + 1 < n; ++j)
            rest[i][j] = a[ps[i]][j + 1] - ls[i] * ufirst[j + 1];
    LU4 sub = lu_rec(rest, m - 1, n - 1);
    r.L[0][0] = 1.0;
    r.p[0] = kp;
    for (int j = 0; j < n; ++j) r.U[0][j] = ufirst[j];
    for (int i = 0; i + 1 < m; ++i) {
        r.p[i + 1] = ps[sub.p[i]];
        r.L[i + 1][0] = ls[sub.p[i]];
        for (int j = 0; j + 1 < m; ++j) r.L[i + 1][j + 1] = sub.L[i][j];
        for (int j = 0; j + 1 < n; ++j) r.U[i + 1][j + 1] = sub.U[i][j];
    }
    return r;
}

void mat_solve(const Mat4& m, const double b[4], double out[4]) {
    double a[4][4];
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j) a[i][j] = m[i * 4 + j];
    LU4 f = lu_rec(a, 4, 4);
    double v[4];
    for (int i = 0; i < 4; ++i) v[i] = b[f.p[i]];
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < i; ++j) v[i] -= f.L[i][j] * v[j];
    for (int i = 3; i >= 0; --i) {
        for (int j = i + 1; j < 4; ++j) v[i] -= f.U[i][j] * v[j];
        v[i] /= f.U[i][i];
    }
    for (int i = 0; i < 4; ++i) out[i] = v[i];
}

void draw_axes(Plot& p, double x, double y) {
    double v[4] = {x, y, 0.0, 1.0};
    double s[4];
    mat_solve(p.projection.mvp_ortho_mat, v, s);
    double len = 0.25 * p.projection.dist;
    ColorType red = ansi_color(std::string("red"));
    ColorType green = ansi_color(std::string("green"));
    ColorType blue = ansi_color(std::string("blue"));
    bool blend = p.canvas->blend;
    /* Julia projects both endpoints with the orthographic matrix and draws the
       resulting screen-space segment (`axis_line(tr, :ortho, start, stop)`). */
    auto ax = p.projection.apply_ortho(s[0], s[1], s[2]);
    auto bx = p.projection.apply_ortho(s[0] + len, s[1], s[2]);
    auto by = p.projection.apply_ortho(s[0], s[1] + len, s[2]);
    auto bz = p.projection.apply_ortho(s[0], s[1], s[2] + len);
    ::unicodeplots::lines(*p.canvas, ax.first, ax.second, bx.first, bx.second, red, blend);
    ::unicodeplots::lines(*p.canvas, ax.first, ax.second, by.first, by.second, green, blend);
    ::unicodeplots::lines(*p.canvas, ax.first, ax.second, bz.first, bz.second, blue, blend);
}

}  // namespace

Plot make_plot(const std::vector<double>& x_, const std::vector<double>& y_,
               const std::vector<double>* z_, const Options& o) {
    std::vector<double> x, y, z;
    const bool has_z = z_ != nullptr;
    if (!has_z) {
        if (x_.size() != y_.size())
            throw std::invalid_argument("`x` and `y` must have same length");
        if (x_.empty()) {
            x = x_;
            y = y_;
        } else {
            x.reserve(x_.size());
            y.reserve(y_.size());
            for (std::size_t i = 0; i < x_.size(); ++i)
                if (std::isfinite(x_[i]) && std::isfinite(y_[i])) {
                    x.push_back(x_[i]);
                    y.push_back(y_[i]);
                }
        }
    } else {
        if (x_.size() != y_.size() || y_.size() != z_->size())
            throw std::invalid_argument("`x`, `y` and `z` must have same length");
        if (x_.empty()) {
            x = x_;
            y = y_;
            z = *z_;
        } else {
            x.reserve(x_.size());
            y.reserve(y_.size());
            z.reserve(z_->size());
            for (std::size_t i = 0; i < x_.size(); ++i)
                if (std::isfinite(x_[i]) && std::isfinite(y_[i]) && std::isfinite((*z_)[i])) {
                    x.push_back(x_[i]);
                    y.push_back(y_[i]);
                    z.push_back((*z_)[i]);
                }
        }
    }

    MVP mvp;
    if (o.projection) {
        CenterInfo ci = ctr_len_diag(x, y, z);
        mvp = MVP::create(ci.mini[0], ci.maxi[0], ci.mini[1], ci.maxi[1], ci.mini[2],
                          ci.maxi[2], *o.projection, o.elevation, o.azimuth, o.zoom, o.near_,
                          o.far_, o.up);
    }

    Lim xlim = o.xlim, ylim = o.ylim;
    int max_width_ylims_labels = 0;
    std::string lab_x_bl, lab_x_br, lab_y_lt, lab_y_lb;
    if (o.xticks) {
        auto r = axis_label(mvp, x, xlim, o.xscale, o.xflip, o.unicode_exponent,
                            o.thousands_separator);
        lab_x_bl = r.first;
        lab_x_br = r.second;
    }
    if (o.yticks) {
        auto r = axis_label(mvp, y, ylim, o.yscale, o.yflip, o.unicode_exponent,
                            o.thousands_separator);
        lab_y_lt = r.first;
        lab_y_lb = r.second;
        max_width_ylims_labels =
            int(std::max(utf8_len(lab_y_lt), utf8_len(lab_y_lb)));
    }

    int margin = o.margin, padding = o.padding;
    bool compact_labels = o.compact_labels;
    if (o.compact) {
        margin = padding = 0;
        compact_labels = true;
    }

    auto wh = plot_size(o.height, o.height_auto, o.width, o.width_auto, o.ylabel, o.title,
                        margin, padding, compact_labels, max_width_ylims_labels);
    int height = wh.first, width = wh.second;
    bool visible = width >= 0;
    if (visible) {
        width = std::max(width, o.min_width);
        height = std::max(height, o.min_height);
    }

    bool grid = o.grid, blend = o.blend;
    double mx, Mx, my, My;
    if (mvp.enabled) {
        grid = blend = false;
        Lim a = autolims(xlim), b = autolims(ylim);
        mx = a[0]; Mx = a[1]; my = b[0]; My = b[1];
    } else {
        Lim a = extend_limits(x, xlim, o.xscale);
        Lim b = extend_limits(y, ylim, o.yscale);
        mx = a[0]; Mx = a[1]; my = b[0]; My = b[1];
    }

    double cw = o.canvas_width ? *o.canvas_width : (Mx - mx);
    double ch = o.canvas_height ? *o.canvas_height : (My - my);
    Canvas c = make_canvas(o.canvas, height, width, blend, visible, my, mx, ch, cw, o.yflip,
                           o.xflip, o.yscale, o.xscale);
    if (o.canvas == CanvasKind::Density) {
        Scale s = o.dscale;
        c.dscale = [s](double v) { return scale_apply(s, v); };
    }

    bool area_vis = c.visible;
    Plot p = Plot::from_graphics(std::make_unique<Canvas>(std::move(c)), o.border,
                                 compact_labels, o.compact, o.labels && area_vis,
                                 o.title, o.xlabel, o.ylabel, o.zlabel, margin, padding,
                                 o.unicode_exponent, o.thousands_separator, o.colorbar,
                                 o.colorbar_border, o.colorbar_lim, o.colormap, std::move(mvp));

    ColorType bc = ansi_color(std::string("dark_gray"));
    if (o.xticks) {
        p.label(Loc::BL, lab_x_bl, bc);
        p.label(Loc::BR, lab_x_br, bc);
    }
    if (o.yticks) {
        p.label(Loc::L, nrows(*p.canvas), lab_y_lt, bc);
        p.label(Loc::L, 1, lab_y_lb, bc);
    }
    if (grid && o.xscale == Scale::Identity && o.yscale == Scale::Identity) {
        if (my < 0 && 0 < My) p.lines(mx, 0.0, Mx, 0.0, ansi_color(std::string("normal")), blend);
        if (mx < 0 && 0 < Mx) p.lines(0.0, my, 0.0, My, ansi_color(std::string("normal")), blend);
    }
    if (mvp.enabled && o.axes3d) draw_axes(p, 0.8 * mx, 0.8 * my);
    return p;
}

}  // namespace unicodeplots