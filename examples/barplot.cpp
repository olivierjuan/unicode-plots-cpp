// barplot: horizontal bars, appended one row at a time.
#include <string>
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    Options o;
    o.title = "barplot";
    o.xlim = {0.0, 1.0};
    o.color = ansi_color(std::string_view("blue"));

    const std::vector<std::string> names = {"alpha", "beta", "gamma", "delta"};
    const std::vector<double> values = {0.1, 0.5, 0.9, 0.3};

    Plot p = barplot(names, values, o);
    ex::show(p);

    // `barplot!(p, heights, colors)` appends more rows.
    barplot_addrow(p, {0.7, 0.2}, {ansi_color(std::string_view("red")),
                                   ansi_color(std::string_view("green"))});
    ex::show(p);
    return 0;
}