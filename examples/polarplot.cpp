// polarplot: theta/r data on a polar grid.
#include <cmath>
#include <cstddef>
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    Options o;
    o.title = "polarplot";
    o.border = BorderStyle::Solid;
    o.color = ansi_color(std::string_view("cyan"));

    const std::vector<double> theta = ex::linspace(0.0, 4.0 * Pi, 40);
    std::vector<double> r(theta.size());
    for (std::size_t i = 0; i < theta.size(); ++i) r[i] = theta[i] / (2.0 * Pi);

    // polarplot(theta, r; degrees, num_rad_lab, ang_rad_lab, scatter)
    Plot p = polarplot(theta, r, o, /*degrees=*/true, /*num_rad_lab=*/3, Pi / 4,
                       /*scatter=*/false);
    ex::show(p);
    return 0;
}