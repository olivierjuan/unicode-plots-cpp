#include "cases.hpp"

#include <cmath>
#include <functional>
#include <limits>
#include <string>
#include <vector>

#include "unicodeplots/interface.hpp"

namespace refcases {

namespace {

using namespace unicodeplots;

constexpr double PI = 3.141592653589793;

// Julia `a:step:b` for Float64: n = floor((b - a) / step) + 1, values a + i * step.
std::vector<double> colon(double a, double step, double b) {
    int n = int(std::floor((b - a) / step)) + 1;
    std::vector<double> r(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) r[std::size_t(i)] = a + i * step;
    return r;
}

// Julia `sinc(x) = sinpi(x) / (pi * x)`, `sinc(0) = 1`.
double sinc(double x) { return x == 0.0 ? 1.0 : std::sin(PI * x) / (PI * x); }

double sombrero(double x, double y) {
    return 50.0 * sinc(std::sqrt(x * x + y * y) / PI);
}

// `A.(X, Y)` for a meshgrid: m x n row-major, A[i * n + j] with i <-> x, j <-> y.
std::vector<double> grid_A(const std::vector<double>& x, const std::vector<double>& y,
                           const std::function<double(double, double)>& f) {
    int m = int(x.size()), n = int(y.size());
    std::vector<double> A(std::size_t(m) * std::size_t(n));
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j)
            A[std::size_t(i) * std::size_t(n) + std::size_t(j)] = f(x[std::size_t(i)],
                                                                     y[std::size_t(j)]);
    return A;
}

void nanless_extrema(const std::vector<double>& v, double& mi, double& ma) {
    bool any = false;
    mi = ma = 0.0;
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
}

SurfaceArgs base_args(std::vector<double> x, std::vector<double> y,
                      std::vector<double> A) {
    SurfaceArgs s;
    s.x = std::move(x);
    s.y = std::move(y);
    s.A = std::move(A);
    s.colormap = "viridis";
    return s;
}

}  // namespace

void cases_surfaceplot(std::vector<Case>& out) {
    reg(out, "surfaceplot", "sombrero_aspect", [](bool io_color) {
        std::vector<double> x = colon(-8.0, 0.5, 8.0);
        SurfaceArgs s = base_args(x, x, grid_A(x, x, sombrero));
        Options o;
        o.axes3d = false;
        Plot p = surfaceplot(s, o);
        return show_plot(p, io_color);
    });

    reg(out, "surfaceplot", "sombrero_identity", [](bool io_color) {
        std::vector<double> x = colon(-8.0, 0.5, 8.0);
        SurfaceArgs s = base_args(x, x, grid_A(x, x, sombrero));
        s.zscale_mode = 1;
        Options o;
        o.axes3d = false;
        Plot p = surfaceplot(s, o);
        return show_plot(p, io_color);
    });

    reg(out, "surfaceplot", "sombrero_zscale", [](bool io_color) {
        std::vector<double> x = colon(-8.0, 0.5, 8.0);
        SurfaceArgs s = base_args(x, x, grid_A(x, x, sombrero));
        double mh, Mh;
        nanless_extrema(s.A, mh, Mh);
        s.zscale_mode = 2;
        s.zmin = mh / 2.0;
        s.zmax = Mh / 2.0;
        Options o;
        o.axes3d = false;
        Plot p = surfaceplot(s, o);
        return show_plot(p, io_color);
    });

    reg(out, "surfaceplot", "single_color", [](bool io_color) {
        std::vector<double> x = colon(0.0, 0.5, 2.0 * PI);
        SurfaceArgs s = base_args(
            x, x, grid_A(x, x, [](double X, double Y) { return std::sin(X) + std::cos(Y); }));
        s.cmapped = false;
        s.color = ansi_color(std::string("cyan"));
        Options o;
        Plot p = surfaceplot(s, o);
        return show_plot(p, io_color);
    });

    reg(out, "surfaceplot", "mutate", [](bool io_color) {
        std::vector<double> x = colon(0.0, 0.5, 2.0 * PI);
        SurfaceArgs s = base_args(
            x, x, grid_A(x, x, [](double X, double Y) { return std::sin(X) + std::cos(Y); }));
        s.cmapped = false;
        s.color = ansi_color(std::string("cyan"));
        Options o;
        Plot p = surfaceplot(s, o);
        // surfaceplot!(p, X, Y, zero(X), nothing; color = :white, lines = true)
        // Julia `0:π` and `π:(2π)` are unit-step ranges: 0,1,2,3 and π,π+1,π+2,π+3.
        std::vector<double> mx = colon(0.0, 1.0, PI), my = colon(PI, 1.0, 2.0 * PI);
        std::vector<double> X, Y, Z;
        for (std::size_t j = 0; j < my.size(); ++j)
            for (std::size_t i = 0; i < mx.size(); ++i) {
                X.push_back(mx[i]);
                Y.push_back(my[j]);
                Z.push_back(0.0);
            }
        std::vector<ColorType> colors(X.size(), ansi_color(std::string("white")));
        std::vector<bool> blends(X.size(), false);
        p.points3(X, Y, Z, colors, blends);
        return show_plot(p, io_color);
    });

    reg(out, "surfaceplot", "matrix", [](bool io_color) {
        std::vector<double> y = colon(0.1, 0.1, 1.0);
        int m = 10, n = int(y.size());
        std::vector<double> A(std::size_t(m) * std::size_t(n));
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j)
                A[std::size_t(i) * std::size_t(n) + std::size_t(j)] =
                    double(i + 1) * y[std::size_t(j)];
        std::vector<double> x(m), yy(n);
        for (int i = 0; i < m; ++i) x[std::size_t(i)] = double(i + 1);
        for (int j = 0; j < n; ++j) yy[std::size_t(j)] = double(j + 1);
        SurfaceArgs s = base_args(std::move(x), std::move(yy), std::move(A));
        Options o;
        Plot p = surfaceplot(s, o);
        return show_plot(p, io_color);
    });

    reg(out, "surfaceplot", "matrix_compact", [](bool io_color) {
        std::vector<double> y = colon(0.1, 0.1, 1.0);
        int m = 10, n = int(y.size());
        std::vector<double> A(std::size_t(m) * std::size_t(n));
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j)
                A[std::size_t(i) * std::size_t(n) + std::size_t(j)] =
                    double(i + 1) * y[std::size_t(j)];
        std::vector<double> x(m), yy(n);
        for (int i = 0; i < m; ++i) x[std::size_t(i)] = double(i + 1);
        for (int j = 0; j < n; ++j) yy[std::size_t(j)] = double(j + 1);
        SurfaceArgs s = base_args(std::move(x), std::move(yy), std::move(A));
        Options o;
        o.compact = true;
        Plot p = surfaceplot(s, o);
        return show_plot(p, io_color);
    });

    auto masked = [](bool lines, bool io_color) {
        std::vector<double> x = colon(-4.0, 1.0, 4.0);
        int n = int(x.size());
        std::vector<double> A(std::size_t(n) * std::size_t(n));
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) {
                double v = 1.0 / std::sin(x[std::size_t(i)] * x[std::size_t(j)]);
                A[std::size_t(i) * std::size_t(n) + std::size_t(j)] =
                    std::isinf(v) ? std::numeric_limits<double>::quiet_NaN() : v;
            }
        SurfaceArgs s = base_args(x, x, std::move(A));
        s.lines = lines;
        Options o;
        Plot p = surfaceplot(s, o);
        return show_plot(p, io_color);
    };

    reg(out, "surfaceplot", "masked_values_points",
        [masked](bool io_color) { return masked(false, io_color); });
    reg(out, "surfaceplot", "masked_values_lines",
        [masked](bool io_color) { return masked(true, io_color); });

    reg(out, "surfaceplot", "interpolation", [](bool io_color) {
        std::vector<double> x = colon(-2.0, 1.0, 2.0);
        SurfaceArgs s = base_args(x, x, grid_A(x, x, [](double X, double Y) {
            return 15.0 * sinc(std::sqrt(X * X + Y * Y) / PI);
        }));
        s.lines = true;
        s.colormap = "jet";
        Options o;
        o.colormap = "jet";
        o.elevation = 60.0;
        o.height = 30;
        o.width = 80;
        Plot p = surfaceplot(s, o);
        return show_plot(p, io_color);
    });

    auto slice = [](bool lines, bool io_color) {
        std::vector<double> x(40), y(20);
        for (int i = 0; i < 40; ++i) x[std::size_t(i)] = double(i + 1);
        for (int j = 0; j < 20; ++j) y[std::size_t(j)] = double(j + 1);
        std::vector<double> A(std::size_t(40) * std::size_t(20));
        for (int i = 0; i < 40; ++i)
            for (int j = 0; j < 20; ++j) {
                double dx = (double(i + 1) - 30.0) / 10.0;
                double dy = (double(j + 1) - 8.0) / 6.0;
                A[std::size_t(i) * std::size_t(20) + std::size_t(j)] = dx * dx + dy * dy;
            }
        SurfaceArgs s = base_args(std::move(x), std::move(y), std::move(A));
        s.zscale_mode = 2;
        s.zmin = s.zmax = 8.0;
        s.lines = lines;
        s.colormap = "jet";
        Options o;
        o.colormap = "jet";
        o.azimuth = -90.0;
        o.elevation = 90.0;
        Plot p = surfaceplot(s, o);
        return show_plot(p, io_color);
    };

    reg(out, "surfaceplot", "slice_scatter",
        [slice](bool io_color) { return slice(false, io_color); });
    reg(out, "surfaceplot", "slice_lines",
        [slice](bool io_color) { return slice(true, io_color); });

    reg(out, "surfaceplot", "consistency", [](bool io_color) {
        std::vector<double> x = colon(-2.0, 0.2, 2.0), y = colon(-3.0, 0.2, 1.0);
        SurfaceArgs s = base_args(x, y, grid_A(x, y, [](double X, double Y) {
            return 10.0 * X * std::exp(-X * X - Y * Y);
        }));
        Options o;
        Plot p = surfaceplot(s, o);
        return show_plot(p, io_color);
    });
}

}  // namespace refcases