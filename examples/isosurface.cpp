// isosurface: marching cubes over a scalar volume.
#include <cmath>
#include <cstddef>
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    constexpr int n = 20;
    const std::vector<double> x = ex::linspace(-3.0, 3.0, n);

    // V(i,j,k) = x² + y² + z² - 2  →  sphere of radius sqrt(2)
    std::vector<double> V(std::size_t(n) * std::size_t(n) * std::size_t(n));
    for (int k = 0; k < n; ++k)
        for (int j = 0; j < n; ++j)
            for (int i = 0; i < n; ++i) {
                const double X = x[std::size_t(i)], Y = x[std::size_t(j)],
                             Z = x[std::size_t(k)];
                V[(std::size_t(k) * std::size_t(n) + std::size_t(j)) * std::size_t(n) +
                  std::size_t(i)] = X * X + Y * Y + Z * Z - 2.0;
            }

    Options o;
    o.title = "isosurface";
    o.zoom = 2.0;
    o.centroid = false;
    o.cull = true;
    o.color = ansi_color(std::string_view("cyan"));

    Plot p = isosurface(x, x, x, V, n, n, n, o);
    ex::show(p);
    return 0;
}