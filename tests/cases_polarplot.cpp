#include "cases.hpp"

#include <cmath>
#include <string>
#include <vector>

#include "unicodeplots/interface.hpp"

namespace refcases {

namespace {

using unicodeplots::Options;
using unicodeplots::Plot;

constexpr double kPi = 3.14159265358979323846;

/* `range(a, b; length = n)` (`LinRange`): `a + (i/(n-1))*(b-a)`, exact `b` at the end. */
std::vector<double> linspace(double a, double b, int n) {
    std::vector<double> v(static_cast<std::size_t>(n));
    if (n == 1) {
        v[0] = a;
        return v;
    }
    const double d = double(n - 1), delta = b - a;
    for (int i = 0; i < n; ++i) {
        const double t = double(i) / d;
        v[std::size_t(i)] = t == 1.0 ? b : a + t * delta;
    }
    return v;
}

}  // namespace

void cases_polarplot(std::vector<Case>& out) {
    reg(out, "polarplot", "simple", [](bool io_color) {
        Options o;
        std::vector<double> theta = linspace(0, 2 * kPi, 20);
        std::vector<double> r = linspace(0, 2, 20);
        Plot p = unicodeplots::polarplot(theta, r, o, true, 3, kPi / 4, false);
        return unicodeplots::show_plot(p, io_color);
    });

    reg(out, "polarplot", "simple_with_rlim", [](bool io_color) {
        Options o;
        o.rlim = {0, 3};
        std::vector<double> theta = linspace(0, 2 * kPi, 20);
        std::vector<double> r = linspace(0, 2, 20);
        Plot p = unicodeplots::polarplot(theta, r, o, true, 3, kPi / 4, false);
        return unicodeplots::show_plot(p, io_color);
    });

    /* `polarplot(range(0, 4π, length = 40), θ -> θ ./ 2π)` */
    reg(out, "polarplot", "callable", [](bool io_color) {
        Options o;
        std::vector<double> theta = linspace(0, 4 * kPi, 40);
        std::vector<double> r(40);
        for (int i = 0; i < 40; ++i) r[std::size_t(i)] = theta[std::size_t(i)] / (2 * kPi);
        Plot p = unicodeplots::polarplot(theta, r, o, true, 3, kPi / 4, false);
        return unicodeplots::show_plot(p, io_color);
    });

    /* `h, w = map(x -> round(Int, 1.5x), default_size!())` -> 22, 60 */
    reg(out, "polarplot", "kwargs", [](bool io_color) {
        Options o;
        o.height = 22;
        o.width = 60;
        o.border = unicodeplots::BorderStyle::Solid;
        o.border_given = true;
        o.color = unicodeplots::ansi_color(std::string("red"));
        std::vector<double> theta = linspace(0, 2 * kPi, 20);
        std::vector<double> r = linspace(0, 1, 20);
        Plot p = unicodeplots::polarplot(theta, r, o, true, 3, kPi / 4, true);
        return unicodeplots::show_plot(p, io_color);
    });
}

}  // namespace refcases