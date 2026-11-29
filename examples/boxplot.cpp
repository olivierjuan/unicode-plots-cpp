// boxplot: several distributions side by side.
#include <cmath>
#include <string>
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    Options o;
    o.title = "boxplot";
    o.xlim = {-4.0, 4.0};

    std::vector<std::vector<double>> data(3);
    for (int s = 0; s < 3; ++s)
        for (int i = 0; i < 50; ++i)
            data[std::size_t(s)].push_back(std::sin(0.7 * i + s) + 0.1 * std::cos(3.1 * i));

    Plot p = boxplot({"series1", "series2", "series3"}, data, o);
    ex::show(p);
    return 0;
}