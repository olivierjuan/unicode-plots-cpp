// Unit tests for plot.jl: construction, limits, labels and colour cycling.
#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <stdexcept>
#include <string>
#include <vector>

#include "unicodeplots/interface.hpp"

namespace up = unicodeplots;

namespace {
up::Options base_options() {
    up::Options o;
    o.width = 40;
    o.height = 10;
    o.title = "unit";
    return o;
}
}  // namespace

TEST_CASE("lineplot builds a braille canvas of the requested kind", "[plot]") {
    up::Options o = base_options();
    o.canvas = up::CanvasKind::Ascii;
    const up::Plot p = up::lineplot({0, 1, 2}, {0, 1, 0}, nullptr, o);
    REQUIRE(p.canvas != nullptr);
    REQUIRE(p.canvas->kind == up::CanvasKind::Ascii);
}

TEST_CASE("lineplot rejects mismatched coordinate lengths", "[plot]") {
    up::Options o = base_options();
    REQUIRE_THROWS_AS(up::lineplot({0, 1, 2}, {0, 1}, nullptr, o), std::invalid_argument);
}

TEST_CASE("explicit limits become the canvas data range", "[plot]") {
    up::Options o = base_options();
    o.xlim = {0, 10};
    o.ylim = {-5, 5};
    const up::Plot p = up::lineplot({1, 2, 3}, {1, 2, 3}, nullptr, o);
    REQUIRE(p.can().origin_x == Catch::Approx(0.0));
    REQUIRE(p.can().width == Catch::Approx(10.0));
    REQUIRE(p.can().origin_y == Catch::Approx(-5.0));
    REQUIRE(p.can().height == Catch::Approx(10.0));
}

TEST_CASE("title and axis labels reach the rendered output", "[plot]") {
    up::Options o = base_options();
    o.xlabel = "time";
    o.ylabel = "value";
    up::Plot p = up::lineplot({0, 1, 2}, {0, 1, 0}, nullptr, o);
    const std::string out = up::show_plot(p, false);
    REQUIRE(out.find("unit") != std::string::npos);
    REQUIRE(out.find("time") != std::string::npos);
    REQUIRE(out.find("value") != std::string::npos);
}

TEST_CASE("next_color walks the colour cycle", "[plot]") {
    up::Plot p = up::lineplot({0, 1}, {0, 1}, nullptr, base_options());
    const up::ColorType first = p.next_color();
    const up::ColorType second = p.next_color();
    REQUIRE(first == up::ansi_color(up::color_cycle()[0]));
    REQUIRE(second == up::ansi_color(up::color_cycle()[1]));
    REQUIRE(first != second);
}

TEST_CASE("border = none drops the frame", "[plot]") {
    up::Options o = base_options();
    o.border = up::BorderStyle::None;
    up::Plot p = up::lineplot({0, 1, 2}, {0, 1, 0}, nullptr, o);
    const std::string out = up::show_plot(p, false);
    REQUIRE(out.find(up::u8(char32_t(0x250c))) == std::string::npos);  // ┌
}

TEST_CASE("scatterplot honours per-point marker names", "[plot]") {
    up::Options o = base_options();
    o.markers = {"circle", "star5"};
    up::Plot p = up::scatterplot({0, 1}, {0, 1}, nullptr, o);
    REQUIRE(p.canvas != nullptr);
    REQUIRE(up::show_plot(p, false).size() > 0);
}

TEST_CASE("imageplot encodes half blocks with fg/bg per pixel", "[plot]") {
    up::ImageData img;
    img.h = 2;
    img.w = 2;
    // top row red / green, bottom row blue / white
    img.rgb = {255, 0, 0, 0, 255, 0, 0, 0, 255, 255, 255, 255};
    up::Options o = base_options();
    o.width = 10;
    o.height = 10;
    up::Plot p = up::imageplot(img, o);
    const std::string out = up::show_plot(p, false);
    // ┌ ┐ └ ┘ corners (border = :corners) and one ▀ per pixel column
    REQUIRE(out.find(up::u8(char32_t(0x250c))) != std::string::npos);
    REQUIRE(out.find(up::u8(char32_t(0x2580))) != std::string::npos);
    // 2x2 image -> 1 encoded row of 2 cells
    REQUIRE(p.graphics->nrows_ncols() == std::make_pair(1, 2));
}

TEST_CASE("imageplot halves the image until it fits the requested grid", "[plot]") {
    up::ImageData img;
    img.h = 16;
    img.w = 16;
    img.rgb.assign(static_cast<std::size_t>(16) * 16 * 3, 0x40);
    up::Options o = base_options();
    o.width = 6;   // 16 -> 8 -> 4 columns
    o.height = 6;  // 16 -> 8 -> 4 rows -> 2 encoded rows
    up::Plot p = up::imageplot(img, o);
    REQUIRE(p.graphics->nrows_ncols() == std::make_pair(2, 4));
}

TEST_CASE("imageplot rejects malformed input", "[plot]") {
    up::ImageData empty;
    up::Options o = base_options();
    REQUIRE_THROWS(up::imageplot(empty, o));
    up::ImageData short_rgb;
    short_rgb.h = 2;
    short_rgb.w = 2;
    short_rgb.rgb = {1, 2, 3};
    REQUIRE_THROWS(up::imageplot(short_rgb, o));
}