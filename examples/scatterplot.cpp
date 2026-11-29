// scatterplot: markers, per-point colours and a marker legend.
#include <cmath>
#include <cstddef>
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    Options o;
    o.title = "scatterplot";
    o.border = BorderStyle::Solid;
    o.width = 60;

    // Two series; `markers` cycles over the names it is given.
    const std::vector<double> x = ex::linspace(0.0, 4.0 * Pi, 41);
    std::vector<double> a(x.size()), b(x.size());
    for (std::size_t i = 0; i < x.size(); ++i) {
        a[i] = std::sin(x[i]);
        b[i] = std::cos(x[i]) * 0.5;
    }

    Plot p = scatterplot(x, a, nullptr, o);
    p.label(Loc::R, "sin", ansi_color(std::string_view("red")));
    for (std::size_t i = 0; i < x.size(); ++i) {
        annotate(p.can(), x[i], a[i], u8(marker_char(Marker::Circle)),
                 ansi_color(std::string_view("red")), p.can().blend);
    }
    p.label(Loc::R, "cos/2", ansi_color(std::string_view("blue")));
    for (std::size_t i = 0; i < x.size(); ++i) {
        annotate(p.can(), x[i], b[i], u8(marker_char(Marker::Diamond)),
                 ansi_color(std::string_view("blue")), p.can().blend);
    }

    ex::show(p);
    return 0;
}