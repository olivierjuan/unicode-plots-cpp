// surfaceplot: a 3-D surface with a perspective projection.
#include <cmath>
#include <cstddef>
#include <functional>
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    const std::vector<double> x = ex::linspace(-3.0, 3.0, 41);
    const std::vector<double> y = ex::linspace(-3.0, 3.0, 31);
    const int m = int(x.size()), n = int(y.size());

    // sinc(x) = sin(pi x) / (pi x)
    auto sinc = [](double v) {
        return v == 0.0 ? 1.0 : std::sin(Pi * v) / (Pi * v);
    };

    SurfaceArgs s;
    s.x = x;
    s.y = y;
    s.A.resize(std::size_t(m) * std::size_t(n));
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j)
            s.A[std::size_t(i) * std::size_t(n) + std::size_t(j)] =
                20.0 * sinc(std::hypot(x[std::size_t(i)], y[std::size_t(j)]) / Pi);
    s.colormap = "viridis";

    Options o;
    o.title = "surfaceplot";
    o.projection = std::string("persp");
    o.elevation = 35.264389682754654;
    o.azimuth = 45.0;
    o.zoom = 1.2;

    Plot p = surfaceplot(s, o);
    ex::show(p);
    return 0;
}