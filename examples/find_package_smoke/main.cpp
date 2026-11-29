// Downstream consumer of an installed unicodeplots package.
#include <iostream>
#include <vector>

#include "unicodeplots/interface.hpp"

int main() {
    unicodeplots::Options o;
    o.title = "smoke";
    o.width = 30;
    o.height = 8;
    unicodeplots::Plot p = unicodeplots::lineplot({0, 1, 2, 3}, {0, 1, 0, 1}, nullptr, o);
    std::cout << unicodeplots::show_plot(p, false) << '\n';
    return 0;
}