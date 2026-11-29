// lineplot: two series over a shared x axis, with a legend.
#include <cmath>
#include <cstddef>
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    Options o;
    o.title = "lineplot";
    o.xlabel = "x";
    o.ylabel = "y";

    const std::vector<double> x = ex::linspace(0.0, 2.0 * Pi, 121);
    std::vector<double> s(x.size()), c(x.size());
    for (std::size_t i = 0; i < x.size(); ++i) {
        s[i] = std::sin(x[i]);
        c[i] = std::cos(x[i]);
    }

    // The first call builds the canvas and the axes; `lineplot_add` draws.
    Plot p = lineplot(x, s, nullptr, o);
    lineplot_add(p, x, s, nullptr, p.next_color(), "sin(x)", 0, 0.05);
    lineplot_add(p, x, c, nullptr, p.next_color(), "cos(x)", 0, 0.05);

    ex::show(p);
    return 0;
}