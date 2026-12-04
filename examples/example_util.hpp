// Shared helpers for the examples/ programs.
#pragma once

#include <cmath>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

#include "unicodeplots/plot.hpp"

namespace ex {
struct InitTrueColor {
    InitTrueColor() { unicodeplots::truecolors(); }
};
inline InitTrueColor init_true_color;


// `range(a, b; length = n)` / `LinRange`.
inline std::vector<double> linspace(double a, double b, int n) {
    std::vector<double> v(static_cast<std::size_t>(n));
    const double step = (n > 1) ? (b - a) / double(n - 1) : 0.0;
    for (int i = 0; i < n; ++i) v[std::size_t(i)] = a + step * double(i);
    return v;
}

// `a:step:b` (inclusive of `b` when it lands on the grid).
inline std::vector<double> colon(double a, double step, double b) {
    const int n = int(std::floor((b - a) / step + 1e-12)) + 1;
    std::vector<double> v(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) v[std::size_t(i)] = a + step * double(i);
    return v;
}

// `show(p, color = true)` then a trailing newline.
inline void show(unicodeplots::Plot& p) {
    std::cout << unicodeplots::show_plot(p, true) << '\n';
}

}  // namespace ex