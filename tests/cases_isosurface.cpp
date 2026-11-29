#include "cases.hpp"

#include <cmath>
#include <string>
#include <vector>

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

}  // namespace

void cases_isosurface(std::vector<Case>& out) {
    reg(out, "isosurface", "sphere", [](bool io_color) {
        std::vector<double> x = colon(-3.0, 0.2, 3.0);
        int n = int(x.size());
        std::vector<double> V(std::size_t(n) * std::size_t(n) * std::size_t(n));
        for (int k = 0; k < n; ++k)
            for (int j = 0; j < n; ++j)
                for (int i = 0; i < n; ++i) {
                    double X = x[std::size_t(i)], Y = x[std::size_t(j)],
                           Z = x[std::size_t(k)];
                    V[(std::size_t(k) * std::size_t(n) + std::size_t(j)) * std::size_t(n) +
                      std::size_t(i)] = X * X + Y * Y + Z * Z - 2.0;
                }
        Options o;
        o.zoom = 2.0;
        o.centroid = false;
        o.cull = true;
        Plot p = isosurface(x, x, x, V, n, n, n, o);
        return show_plot(p, io_color);
    });

    reg(out, "isosurface", "torus", [](bool io_color) {
        std::vector<double> x = colon(-1.0, 0.1, 1.0);
        int n = int(x.size());
        std::vector<double> V(std::size_t(n) * std::size_t(n) * std::size_t(n));
        for (int k = 0; k < n; ++k)
            for (int j = 0; j < n; ++j)
                for (int i = 0; i < n; ++i) {
                    double X = x[std::size_t(i)], Y = x[std::size_t(j)],
                           Z = x[std::size_t(k)];
                    double r = std::sqrt(X * X + Y * Y) - 0.5;
                    V[(std::size_t(k) * std::size_t(n) + std::size_t(j)) * std::size_t(n) +
                      std::size_t(i)] = r * r + Z * Z - 0.04;
                }
        Options o;
        o.zoom = 2.0;
        o.cull = true;
        Plot p = isosurface(x, x, x, V, n, n, n, o);
        return show_plot(p, io_color);
    });

    reg(out, "isosurface", "hyperboloid", [](bool io_color) {
        std::vector<double> x = colon(-3.0, 0.8, 3.0);
        int n = int(x.size());
        std::vector<double> V(std::size_t(n) * std::size_t(n) * std::size_t(n));
        for (int k = 0; k < n; ++k)
            for (int j = 0; j < n; ++j)
                for (int i = 0; i < n; ++i) {
                    double X = x[std::size_t(i)], Y = x[std::size_t(j)],
                           Z = x[std::size_t(k)];
                    V[(std::size_t(k) * std::size_t(n) + std::size_t(j)) * std::size_t(n) +
                      std::size_t(i)] = X * X + Y * Y - Z * Z - 1.0;
                }
        Options o;
        Plot p = isosurface(x, x, x, V, n, n, n, o);
        return show_plot(p, io_color);
    });

    reg(out, "isosurface", "legacy", [](bool io_color) {
        std::vector<double> x = colon(-3.0, 0.25, 3.0);
        int n = int(x.size());
        std::vector<double> V(std::size_t(n) * std::size_t(n) * std::size_t(n));
        for (int k = 0; k < n; ++k)
            for (int j = 0; j < n; ++j)
                for (int i = 0; i < n; ++i) {
                    double X = x[std::size_t(i)], Y = x[std::size_t(j)],
                           Z = x[std::size_t(k)];
                    V[(std::size_t(k) * std::size_t(n) + std::size_t(j)) * std::size_t(n) +
                      std::size_t(i)] =
                        X * std::exp(-X * X - Y * Y - Z * Z) - 1.0e-4;
                }
        Options o;
        o.legacy = true;
        Plot p = isosurface(x, x, x, V, n, n, n, o);
        return show_plot(p, io_color);
    });
}

}  // namespace refcases