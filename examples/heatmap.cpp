// heatmap: a matrix rendered as coloured cells, with a colorbar.
#include <cmath>
#include <cstddef>
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    constexpr int nrow = 24, ncol = 32;

    HeatmapArgs a;
    a.A.resize(std::size_t(nrow) * std::size_t(ncol));
    a.nrow = nrow;
    a.ncol = ncol;
    for (int i = 0; i < nrow; ++i)
        for (int j = 0; j < ncol; ++j)
            a.A[std::size_t(i) * std::size_t(ncol) + std::size_t(j)] =
                std::sin(0.3 * i) * std::cos(0.2 * j) + 0.05 * (i - j);

    Options o;
    o.title = "heatmap";
    o.colormap = "viridis";
    o.colorbar = true;

    Plot p = heatmap(a, o);
    ex::show(p);
    return 0;
}