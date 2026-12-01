#include "unicodeplots/interface.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace unicodeplots {

namespace {

bool nanless_extrema(const std::vector<double>& v, double& mi, double& ma) {
    bool any = false;
    mi = 0;
    ma = 0;
    for (double x : v) {
        if (std::isnan(x)) continue;
        if (!any) {
            mi = ma = x;
            any = true;
        } else {
            mi = std::min(mi, x);
            ma = std::max(ma, x);
        }
    }
    return any;
}

}  // namespace

Plot surfaceplot(const SurfaceArgs& s, const Options& o) {
    int m = int(s.x.size()), n = int(s.y.size());
    std::size_t npts = s.A.size();
    std::vector<double> X(npts), Y(npts), H = s.A, Z(npts);
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j) {
            X[std::size_t(i) * n + std::size_t(j)] = s.x[std::size_t(i)];
            Y[std::size_t(i) * n + std::size_t(j)] = s.y[std::size_t(j)];
        }

    double ex0 = *std::min_element(s.x.begin(), s.x.end());
    double ex1 = *std::max_element(s.x.begin(), s.x.end());
    double ey0 = *std::min_element(s.y.begin(), s.y.end());
    double ey1 = *std::max_element(s.y.begin(), s.y.end());
    double mh, Mh;
    nanless_extrema(H, mh, Mh);
    double mz, Mz;
    if (s.zscale_mode == 1) {
        mz = mh;
        Mz = Mh;
        Z = H;
    } else {
        if (s.zscale_mode == 0)
            (ex1 - ex0) > (ey1 - ey0) ? (mz = ex0, Mz = ex1) : (mz = ey0, Mz = ey1);
        else {
            mz = s.zmin;
            Mz = s.zmax;
        }
        double k = (Mh - mh) != 0 ? (Mz - mz) / (Mh - mh) : 0.0;
        for (std::size_t i = 0; i < npts; ++i) Z[i] = (H[i] - mh) * k + mz;
    }

    Options po = o;
    po.projection = o.projection ? *o.projection : std::string("orthographic");
    po.labels = false;
    std::vector<double> ex{ex0, ex1}, ey{ey0, ey1}, ez{mz, Mz};
    Plot p = make_plot(ex, ey, &ez, po);

    bool cmapped = s.cmapped;
    ColorType color = (s.color == INVALID_COLOR) ? p.next_color() : ansi_color(s.color);
    double cmh, cMh;
    if (is_auto(o.zlim))
        nanless_extrema(H, cmh, cMh);
    else {
        cmh = o.zlim[0];
        cMh = o.zlim[1];
    }
    const std::string cmap_name = !s.colormap.empty() ? s.colormap : (!o.colormap.empty() ? o.colormap : "viridis");
    auto callback = make_colormap(o.colorbar_border, false, {cmh, cMh}, cmap_name).callback;
    p.cmap.lim = {cmh, cMh};
    p.cmap.callback = callback;
    p.cmap.bar = p.cmap.bar || cmapped;

    if (s.lines && cmapped) {
        auto col_cb = [&](double h) { return callback(h, cmh, cMh); };
        int incs[4][4] = {{0, 0, 1, 0}, {0, 0, 0, 1}, {0, 0, 1, 1}, {1, 0, 0, 1}};
        for (int j = 0; j < n; ++j) {
            for (int i = 0; i < m; ++i) {
                for (auto& inc : incs) {
                    int i1 = i + inc[0], j1 = j + inc[1];
                    int i2 = i + inc[2], j2 = j + inc[3];
                    if (i1 >= m || j1 >= n || i2 >= m || j2 >= n) continue;
                    auto a = p.projection.apply(X[std::size_t(i1) * n + std::size_t(j1)],
                                                Y[std::size_t(i1) * n + std::size_t(j1)],
                                                Z[std::size_t(i1) * n + std::size_t(j1)]);
                    auto b = p.projection.apply(X[std::size_t(i2) * n + std::size_t(j2)],
                                                Y[std::size_t(i2) * n + std::size_t(j2)],
                                                Z[std::size_t(i2) * n + std::size_t(j2)]);
                    ::unicodeplots::lines(*p.canvas, a.first, a.second, b.first, b.second,
                                          H[std::size_t(i1) * n + std::size_t(j1)], false,
                                          H[std::size_t(i2) * n + std::size_t(j2)], col_cb);
                }
                if (i == m - 1 || j == n - 1) {
                    std::size_t k = std::size_t(i) * n + std::size_t(j);
                    ColorType c = cmapped ? col_cb(H[k]) : color;
                    p.points3(std::vector<double>{X[k]}, std::vector<double>{Y[k]},
                              std::vector<double>{Z[k]}, std::vector<ColorType>{c},
                              std::vector<bool>{false});
                }
            }
        }
    } else {
        std::vector<ColorType> colors(npts);
        for (std::size_t i = 0; i < npts; ++i)
            colors[i] = cmapped ? callback(H[i], cmh, cMh) : color;
        std::vector<bool> blends(npts, false);
        p.points3(X, Y, Z, colors, blends);
    }
    return p;
}

}  // namespace unicodeplots