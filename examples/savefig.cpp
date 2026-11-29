// savefig: write a plot to disk as text, svg or pdf (png needs a font rasterizer).
#include <cmath>
#include <cstddef>
#include <iostream>
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    Options o;
    o.title = "savefig";
    o.xlabel = "x";

    const std::vector<double> x = ex::linspace(0.0, 2.0 * Pi, 121);
    std::vector<double> y(x.size());
    for (std::size_t i = 0; i < x.size(); ++i) y[i] = std::sin(x[i]);

    Plot p = lineplot(x, y, nullptr, o);
    lineplot_add(p, x, y, nullptr, p.next_color(), "sin(x)", 0, 0.05);

    // `""` and `".txt"` both write the ANSI-coloured text rendering.
    savefig(p, "lineplot.txt", /*color=*/true);
    std::cout << "wrote lineplot.txt\n";

    // `.svg` and `.pdf` write the vector backends; both reuse the text
    // renderer, so they cannot drift from the txt output.
    savefig(p, "lineplot.svg", /*color=*/true);
    savefig(p, "lineplot.pdf", /*color=*/false);
    std::cout << "wrote lineplot.svg and lineplot.pdf\n";

    // `savefig(p, "lineplot.png", true)` throws: png output needs a font
    // rasterizer, which this port does not bundle.
    return 0;
}