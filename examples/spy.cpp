// spy: sparsity pattern of a sparse matrix.
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    Options o;
    o.title = "spy";
    o.compact_labels = true;

    // A 20x50 sparse matrix with positive and negative entries.
    SpyData d;
    d.nrow = 20;
    d.ncol = 50;

    for (int i = 0; i < 20; ++i) {
        d.rows.push_back(i + 1);
        d.cols.push_back(i * 2 + 1);
        d.vals.push_back(1.0);
    }
    for (int i = 0; i < 15; ++i) {
        d.rows.push_back((i * 7) % 20 + 1);
        d.cols.push_back((i * 13) % 50 + 1);
        d.vals.push_back(-1.0);
    }

    Plot p = spy(d, o, /*show_zeros=*/false);
    ex::show(p);
    return 0;
}
