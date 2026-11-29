// canvas_braille: drawing straight onto a Canvas, without a Plot.
#include <cmath>
#include <cstddef>
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/canvas.hpp"
#include "unicodeplots/graphics.hpp"

int main() {
    using namespace unicodeplots;

    const int char_height = 12, char_width = 40;
    Canvas c = make_canvas(CanvasKind::Braille, char_height, char_width,
                           /*blend=*/true, /*visible=*/true,
                           /*origin_y=*/0.0, /*origin_x=*/0.0,
                           /*height=*/1.0, /*width=*/1.0,
                           /*yflip=*/false, /*xflip=*/false,
                           Scale::Identity, Scale::Identity);

    const ColorType red = ansi_color(std::string_view("red"));
    const ColorType blue = ansi_color(std::string_view("blue"));

    // DDA line, then a sampled curve.
    lines(c, 0.0, 0.5, 1.0, 0.5, red, c.blend);

    std::vector<double> xs, ys;
    for (int i = 0; i <= 200; ++i) {
        const double t = double(i) / 200.0;
        xs.push_back(t);
        ys.push_back(0.5 + 0.35 * std::sin(2.0 * Pi * t));
    }
    lines(c, xs, ys, nullptr, blue, c.blend);

    annotate(c, 0.5, 0.92, "canvas", ansi_color(std::string_view("green")), c.blend,
             HAlign::Center, VAlign::Center);

    std::cout << show_graphics(c, true) << '\n';
    return 0;
}