// contourplot: iso-lines of a 2-D field.
#include <cmath>
#include <cstddef>
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    const std::vector<double> x = ex::linspace(-2.0, 2.0, 41);
    const std::vector<double> y = ex::linspace(-2.0, 2.0, 41);
    const int n = int(x.size());

    std::vector<double> A(std::size_t(n) * std::size_t(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            A[std::size_t(i) * std::size_t(n) + std::size_t(j)] =
                std::sin(2.0 * x[std::size_t(i)]) * std::cos(2.0 * y[std::size_t(j)]);

    Options o;
    o.title = "contourplot";
    o.levels = 4;
    o.colormap = "inferno";
    o.colorbar = true;

    Plot p = contourplot(x, y, A, n, n, o, 0.1, 0.1);
    ex::show(p);
    return 0;
}