// densityplot: 2-D histogram smoothed onto a density canvas.
#include <cmath>
#include <cstddef>
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    Options o;
    o.title = "densityplot";

    // Correlated gaussian cloud, deterministic.
    std::vector<double> x, y;
    unsigned long long state = 20240917ULL;
    auto next = [&state]() {
        state ^= state << 13;
        state ^= state >> 7;
        state ^= state << 17;
        return double(state >> 11) / double(1ULL << 53);
    };
    for (int i = 0; i < 5000; ++i) {
        const double u1 = next(), u2 = next();
        const double r = std::sqrt(-2.0 * std::log(u1 + 1e-300));
        const double a = std::cos(2.0 * Pi * u2), b = std::sin(2.0 * Pi * u2);
        x.push_back(r * a);
        y.push_back(0.5 * r * a + 0.866 * r * b);
    }

    Plot p = densityplot(x, y, o);
    ex::show(p);
    return 0;
}