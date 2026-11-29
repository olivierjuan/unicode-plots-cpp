// Unit tests for canvas.jl: per-kind resolution, coordinate mapping, pixels.
#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <string>

#include "unicodeplots/canvas.hpp"

namespace up = unicodeplots;

namespace {
up::Canvas make(up::CanvasKind kind, int char_height = 10, int char_width = 20) {
    return up::make_canvas(kind, char_height, char_width, /*blend=*/true, /*visible=*/true,
                           /*origin_y=*/0.0, /*origin_x=*/0.0, /*height=*/1.0, /*width=*/1.0,
                           /*yflip=*/false, /*xflip=*/false, up::Scale::Identity,
                           up::Scale::Identity);
}
}  // namespace

TEST_CASE("braille canvas has 2x4 device pixels per cell", "[canvas]") {
    const up::Canvas c = make(up::CanvasKind::Braille);
    REQUIRE(c.nrows() == 10);
    REQUIRE(c.ncols() == 20);
    REQUIRE(c.pixel_size() == std::make_pair(40, 40));
    REQUIRE(up::blank(c) == up::BLANK_BRAILLE);
    REQUIRE(c.grid.size() == std::size_t(10 * 20));
}

TEST_CASE("ascii canvas has 3x3 device pixels per cell", "[canvas]") {
    const up::Canvas c = make(up::CanvasKind::Ascii);
    REQUIRE(c.pixel_size() == std::make_pair(30, 60));
    REQUIRE(up::blank(c) == up::BLANK);
}

TEST_CASE("heatmap canvas halves the character rows", "[canvas]") {
    const up::Canvas c = make(up::CanvasKind::Heatmap, 10, 20);
    REQUIRE(c.nrows() == 5);
    REQUIRE(c.ncols() == 20);
    REQUIRE(c.pixel_size() == std::make_pair(20, 20));
}

TEST_CASE("canvas clamps to the minimum character grid", "[canvas]") {
    const up::Canvas c = make(up::CanvasKind::Braille, 1, 1);
    REQUIRE(c.nrows() == 2);
    REQUIRE(c.ncols() == 5);
}

TEST_CASE("coordinate mapping covers the canvas and flips on request", "[canvas]") {
    up::Canvas c = make(up::CanvasKind::Braille);
    REQUIRE(c.x_to_pixel(0.0) == Catch::Approx(0.0));
    REQUIRE(c.x_to_pixel(1.0) == Catch::Approx(double(c.pixel_width)));
    REQUIRE(c.y_to_pixel(0.0) == Catch::Approx(double(c.pixel_height)));
    REQUIRE(c.y_to_pixel(1.0) == Catch::Approx(0.0));

    c.yflip = true;
    c.xflip = true;
    REQUIRE(c.y_to_pixel(0.0) == Catch::Approx(0.0));
    REQUIRE(c.x_to_pixel(1.0) == Catch::Approx(0.0));
}

TEST_CASE("valid_x and valid_y bound the data range", "[canvas]") {
    const up::Canvas c = make(up::CanvasKind::Braille);
    REQUIRE(c.valid_x(0.0));
    REQUIRE(c.valid_x(1.0));
    REQUIRE_FALSE(c.valid_x(-0.001));
    REQUIRE_FALSE(c.valid_x(1.001));
    REQUIRE_FALSE(c.valid_x(up::Inf));
    REQUIRE(c.valid_y(0.5));
    REQUIRE_FALSE(c.valid_y(up::NaN));
}

TEST_CASE("pixel sets a braille dot and ignores out-of-range coordinates", "[canvas]") {
    up::Canvas c = make(up::CanvasKind::Braille);
    up::pixel(c, 0, 0, up::THRESHOLD + 1, false);
    REQUIRE(c.at(0, 0) == (up::BLANK_BRAILLE | 0x01));

    const std::uint32_t before = c.grid[0];
    up::pixel(c, -1, 0, up::THRESHOLD + 2, false);
    up::pixel(c, 0, c.pixel_height + 5, up::THRESHOLD + 2, false);
    REQUIRE(c.grid[0] == before);
}

TEST_CASE("pixel blends colours when blending is enabled", "[canvas]") {
    up::Canvas c = make(up::CanvasKind::Braille);
    const up::ColorType first = up::THRESHOLD + 1;
    const up::ColorType second = up::THRESHOLD + 200;
    up::pixel(c, 0, 0, first, true);
    up::pixel(c, 0, 0, second, true);
    REQUIRE(c.color_at(0, 0) == up::blend_colors(first, second));
    REQUIRE(c.color_at(0, 0) != second);
}

TEST_CASE("print_row emits one terminal cell per column", "[canvas]") {
    up::Canvas c = make(up::CanvasKind::Braille);
    up::pixel(c, 0, 0, up::THRESHOLD + 1, false);
    const std::string row = c.print_row(1, false, false);
    REQUIRE(up::cell_len(row) == std::size_t(c.char_width));
    REQUIRE(row.starts_with(up::u8(char32_t(up::BLANK_BRAILLE | 0x01))));
}