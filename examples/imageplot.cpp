// imageplot: RGB image rendered using half-block characters.
#include <cmath>
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    constexpr int h = 32, w = 48;
    ImageData img;
    img.h = h;
    img.w = w;
    img.rgb.resize(std::size_t(h) * w * 3);

    // Color gradient test pattern.
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            std::size_t idx = (std::size_t(y) * w + x) * 3;
            img.rgb[idx + 0] = static_cast<std::uint8_t>(x * 255 / (w - 1));
            img.rgb[idx + 1] = static_cast<std::uint8_t>(y * 255 / (h - 1));
            img.rgb[idx + 2] = static_cast<std::uint8_t>((w - 1 - x) * 255 / (w - 1));
        }
    }

    Options o;
    o.title = "imageplot";
    o.width = 40;
    o.height = 15;
    Plot p = imageplot(img, o);
    ex::show(p);
    return 0;
}
