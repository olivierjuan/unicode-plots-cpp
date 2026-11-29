#include "cases.hpp"

#include <cmath>
#include <functional>
#include <string>
#include <vector>

#include "unicodeplots/canvas.hpp"
#include "unicodeplots/interface.hpp"

namespace refcases {

namespace {

using namespace unicodeplots;

// Julia `a:step:b` for Float64: n = floor((b - a) / step) + 1, values a + i * step.
std::vector<double> colon(double a, double step, double b) {
    int n = int(std::floor((b - a) / step)) + 1;
    std::vector<double> r(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) r[std::size_t(i)] = a + i * step;
    return r;
}

// `A.(x', y)`: ny x nx row-major, A[i * nx + j] with i <-> y, j <-> x.
std::vector<double> grid_A(const std::vector<double>& x, const std::vector<double>& y,
                           const std::function<double(double, double)>& f) {
    int nx = int(x.size()), ny = int(y.size());
    std::vector<double> A(std::size_t(nx) * std::size_t(ny));
    for (int i = 0; i < ny; ++i)
        for (int j = 0; j < nx; ++j)
            A[std::size_t(i) * std::size_t(nx) + std::size_t(j)] = f(x[std::size_t(j)],
                                                                     y[std::size_t(i)]);
    return A;
}

// `contourplot!` draws onto the existing canvas: copy the cells the second plot drew.
void overlay_canvas(Plot& dst, const Plot& src) {
    Canvas& d = *dst.canvas;
    const Canvas& s = *src.canvas;
    if (d.grid.size() != s.grid.size()) return;
    char32_t b = blank(s);
    for (std::size_t i = 0; i < s.grid.size(); ++i)
        if (s.grid[i] != b) {
            d.grid[i] = s.grid[i];
            d.colors[i] = s.colors[i];
        }
}

}  // namespace

void cases_contourplot(std::vector<Case>& out) {
    for (int padding = 0; padding <= 3; ++padding) {
        std::string name = "padding_" + std::to_string(padding);
        reg(out, "contourplot", name, [padding](bool io_color) {
            std::vector<double> x = colon(-1.0, 0.1, 1.0);
            std::vector<double> A = grid_A(
                x, x, [](double X, double Y) { return 1.0e4 * std::sqrt(X * X + Y * Y); });
            Options o;
            o.labels = false;
            o.margin = 0;
            o.padding = padding;
            Plot p = contourplot(x, x, A, int(x.size()), int(x.size()), o, 0.1, 0.1);
            return show_plot(p, io_color);
        });
    }

    reg(out, "contourplot", "gauss_cividis", [](bool io_color) {
        std::vector<double> x = colon(-3.0, 0.01, 3.0), y = colon(-7.0, 0.01, 3.0);
        std::vector<double> A = grid_A(x, y, [](double X, double Y) {
            return std::exp(-std::pow(X / 2.0, 2.0) - std::pow((Y + 2.0) / 4.0, 2.0));
        });
        Options o;
        o.colormap = "cividis";
        Plot p = contourplot(x, y, A, int(x.size()), int(y.size()), o, 0.01, 0.01);
        return show_plot(p, io_color);
    });

    reg(out, "contourplot", "gauss_5levels", [](bool io_color) {
        std::vector<double> x = colon(-3.0, 0.01, 3.0), y = colon(-7.0, 0.01, 3.0);
        std::vector<double> A = grid_A(x, y, [](double X, double Y) {
            return std::exp(-std::pow(X / 2.0, 2.0) - std::pow((Y + 2.0) / 4.0, 2.0));
        });
        Options o;
        o.levels = 5;
        Plot p = contourplot(x, y, A, int(x.size()), int(y.size()), o, 0.01, 0.01);
        return show_plot(p, io_color);
    });

    reg(out, "contourplot", "gauss_nested", [](bool io_color) {
        std::vector<double> x = colon(-3.0, 0.01, 3.0), y = colon(-7.0, 0.01, 3.0);
        std::vector<double> A1 = grid_A(x, y, [](double X, double Y) {
            return std::exp(-std::pow(X / 2.0, 2.0) - std::pow((Y + 2.0) / 4.0, 2.0));
        });
        std::vector<double> A2 = grid_A(x, y, [](double X, double Y) {
            return std::exp(-std::pow(X / 1.0, 2.0) - std::pow((Y + 2.0) / 0.5, 2.0));
        });
        Options o1;
        o1.levels = 2;
        Plot p = contourplot(x, y, A1, int(x.size()), int(y.size()), o1, 0.01, 0.01);
        Options o2;
        o2.levels = 1;
        o2.colormap = "magma";
        Plot q = contourplot(x, y, A2, int(x.size()), int(y.size()), o2, 0.01, 0.01);
        overlay_canvas(p, q);
        p.cmap = q.cmap;
        return show_plot(p, io_color);
    });

    reg(out, "contourplot", "function_contour", [](bool io_color) {
        std::vector<double> x = colon(-3.0, 0.01, 3.0), y = colon(-3.0, 0.01, 4.0);
        std::vector<double> A = grid_A(x, y, [](double X, double Y) {
            double t = std::exp(-X * X - Y * Y) +
                       std::exp(-(X - 1.0) * (X - 1.0) - 2.0 * (Y - 2.0) * (Y - 2.0));
            return t * t;
        });
        Options o;
        Plot p = contourplot(x, y, A, int(x.size()), int(y.size()), o, 0.01, 0.01);
        return show_plot(p, io_color);
    });

    reg(out, "contourplot", "consistency", [](bool io_color) {
        std::vector<double> x = colon(-2.0, 0.2, 2.0), y = colon(-3.0, 0.2, 1.0);
        std::vector<double> A = grid_A(
            x, y, [](double X, double Y) { return 10.0 * X * std::exp(-X * X - Y * Y); });
        Options o;
        o.levels = 10;
        Plot p = contourplot(x, y, A, int(x.size()), int(y.size()), o, 0.2, 0.2);
        return show_plot(p, io_color);
    });
}

}  // namespace refcases