// histogram: binned sample, optional statistics column.
#include <cmath>
#include <cstddef>
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    Options o;
    o.title = "histogram";
    o.xlabel = "value";

    // Deterministic pseudo-normal sample (Box-Muller).
    std::vector<double> sample;
    unsigned long long state = 88172645463325252ULL;
    auto next = [&state]() {
        state ^= state << 13;
        state ^= state >> 7;
        state ^= state << 17;
        return double(state >> 11) / double(1ULL << 53);
    };
    for (int i = 0; i < 2000; ++i) {
        const double u1 = next(), u2 = next();
        sample.push_back(std::sqrt(-2.0 * std::log(u1 + 1e-300)) *
                         std::cos(2.0 * Pi * u2));
    }

    // histogram(x; closed = :right, vertical = false, stats = true, nbins = 0)
    Plot p = histogram(sample, /*closed_right=*/false, /*vertical=*/false,
                       /*stats=*/true, /*nbins=*/0, o);
    ex::show(p);
    return 0;
}