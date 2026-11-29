// Unit tests for common.jl: colours, numbers, scales, markers, borders.
// No reference fixtures are needed, so these run in any checkout.
#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <array>
#include <stdexcept>
#include <string>
#include <vector>

#include "unicodeplots/common.hpp"

namespace up = unicodeplots;

TEST_CASE("ansi_color maps 8-bit indexes and rejects out-of-range", "[common][color]") {
    up::colors256();
    REQUIRE(up::ansi_color(0) == up::THRESHOLD);
    REQUIRE(up::ansi_color(255) == up::THRESHOLD + 255);
    REQUIRE_THROWS_AS(up::ansi_color(256), std::invalid_argument);
    REQUIRE_THROWS_AS(up::ansi_color(-1), std::invalid_argument);
}

TEST_CASE("named colours resolve to their 4-bit palette index", "[common][color]") {
    up::colors256();
    REQUIRE(up::ansi_color(std::string_view("red")) == up::THRESHOLD + 1);
    REQUIRE(up::ansi_color(std::string_view("green")) == up::THRESHOLD + 2);
    REQUIRE(up::ignored_color("normal"));
    REQUIRE(up::ansi_color(std::string_view("normal")) == up::INVALID_COLOR);
    REQUIRE_THROWS_AS(up::ansi_color(std::string_view("not_a_colour")), std::invalid_argument);
}

TEST_CASE("truecolor keeps exact rgb components", "[common][color]") {
    up::truecolors();
    const up::ColorType c = up::ansi_color(std::array<int, 3>{10, 20, 30});
    REQUIRE(c == ((up::ColorType(10) << 16) | (up::ColorType(20) << 8) | up::ColorType(30)));
    REQUIRE(up::red(c) == 10);
    REQUIRE(up::grn(c) == 20);
    REQUIRE(up::blu(c) == 30);
    up::colors256();
}

TEST_CASE("8-bit mode quantises rgb into the 256-colour palette", "[common][color]") {
    up::colors256();
    const up::ColorType c = up::ansi_color(std::array<int, 3>{255, 0, 0});
    REQUIRE(c >= up::THRESHOLD);
    REQUIRE(c < up::THRESHOLD + 256);
}

TEST_CASE("complement is an involution on palette colours", "[common][color]") {
    up::colors256();
    for (int i = 0; i < 256; i += 17) {
        const up::ColorType c = up::THRESHOLD + up::ColorType(i);
        REQUIRE(up::complement(up::complement(c)) == c);
    }
    REQUIRE(up::complement(up::INVALID_COLOR) == up::INVALID_COLOR);
}

TEST_CASE("blend_colors keeps identity and propagates missing colours", "[common][color]") {
    up::colors256();
    const up::ColorType a = up::THRESHOLD + 3;
    const up::ColorType b = up::THRESHOLD + 200;
    REQUIRE(up::blend_colors(a, a) == a);
    REQUIRE(up::blend_colors(a, b) == up::THRESHOLD + up::ColorType(3 | 200));
    REQUIRE(up::blend_colors(up::INVALID_COLOR, b) == up::INVALID_COLOR);
}

TEST_CASE("c256 rounds a unit interval to a byte", "[common][color]") {
    REQUIRE(up::c256(0.0) == 0);
    REQUIRE(up::c256(1.0) == 255);
    REQUIRE(up::c256(0.5) == 128);
}

TEST_CASE("colormode rejects unsupported modes", "[common][color]") {
    const up::ColorMode previous = up::colormode();
    REQUIRE_THROWS_AS(up::colormode(static_cast<up::ColorMode>(7)), std::invalid_argument);
    REQUIRE(up::colormode() == previous);
}

TEST_CASE("superscript maps digits and signs to unicode", "[common][text]") {
    REQUIRE(up::superscript("-12") ==
            std::string("\xE2\x81\xBB\xC2\xB9\xC2\xB2"));  // U+207B U+00B9 U+00B2
    REQUIRE(up::superscript("e7") ==
            up::u8(char32_t(0x1D49)) + up::u8(char32_t(0x2077)));
}

TEST_CASE("cell_len counts terminal cells, not bytes", "[common][text]") {
    REQUIRE(up::cell_len("abc") == 3);
    REQUIRE(up::cell_len("\xE6\x97\xA5\xE6\x9C\xAC") == 4);  // 日本: two wide chars
    REQUIRE(up::cell_len("a\xCC\x81") == 1);                 // a + combining acute
}

TEST_CASE("compact_repr matches Julia's repr", "[common][text]") {
    REQUIRE(up::compact_repr(1.0) == "1.0");
    REQUIRE(up::compact_repr(1e21) == "1e21");
    REQUIRE(up::compact_repr(1e-7) == "1e-7");
    REQUIRE(up::compact_repr(-0.5) == "-0.5");
}

TEST_CASE("nice_repr rounds and groups digits", "[common][text]") {
    REQUIRE(up::nice_repr(std::int64_t(1234567), false, ' ') == "1 234 567");
    REQUIRE(up::nice_repr(std::int64_t(-1234567), false, ' ') == "-1 234 567");
    REQUIRE(up::nice_repr(std::int64_t(1234567), false, '\0') == "1234567");
    REQUIRE(up::nice_repr(1234.0, false, ' ') == "1 234");
    REQUIRE(up::nice_repr(1234.5, false, ' ') == "1234.5");  // not an integer: no grouping
    REQUIRE(up::nice_repr(1.5, false, '\0') == "1.5");
    REQUIRE(up::nice_repr(0.0, false, ' ') == "0");
    REQUIRE(up::nice_repr(up::NaN, false, ' ') == "NaN");
    REQUIRE(up::nice_repr(up::Inf, false, ' ') == "Inf");
    REQUIRE(up::nice_repr(-up::Inf, false, ' ') == "-Inf");
    REQUIRE(up::nice_repr(1e21, false, '\0') == "1e21");
}

TEST_CASE("scale_apply and scale_inverse are inverse", "[common][scale]") {
    for (const up::Scale s : {up::Scale::Ln, up::Scale::Log2, up::Scale::Log10}) {
        for (const double x : {0.5, 1.0, 7.0, 1000.0}) {
            REQUIRE(up::scale_inverse(s, up::scale_apply(s, x)) == Catch::Approx(x));
        }
    }
    REQUIRE(up::scale_apply(up::Scale::Log10, 100.0) == Catch::Approx(2.0));
    REQUIRE(up::scale_apply(up::Scale::Log2, 8.0) == Catch::Approx(3.0));
    REQUIRE(up::scale_apply(up::Scale::Identity, 42.0) == Catch::Approx(42.0));
}

TEST_CASE("scale_base names the base of a log scale", "[common][scale]") {
    REQUIRE(up::scale_base(up::Scale::Log10).value_or("") == "10");
    REQUIRE(up::scale_base(up::Scale::Log2).value_or("") == "2");
    REQUIRE_FALSE(up::scale_base(up::Scale::Identity).has_value());
}

TEST_CASE("scale_callback parses names and rejects unknown ones", "[common][scale]") {
    REQUIRE(up::scale_callback("log10") == up::Scale::Log10);
    REQUIRE(up::scale_callback("log2") == up::Scale::Log2);
    REQUIRE(up::scale_callback("ln") == up::Scale::Ln);
    REQUIRE(up::scale_callback("identity") == up::Scale::Identity);
    REQUIRE_THROWS_AS(up::scale_callback("sqrt"), std::invalid_argument);
}

TEST_CASE("markers round-trip through their names", "[common][marker]") {
    for (const up::Marker m : {up::Marker::Circle, up::Marker::Star5, up::Marker::Cross,
                               up::Marker::HLine, up::Marker::X}) {
        REQUIRE(up::marker_from_name(up::marker_name(m)).value_or(up::Marker::Circle) == m);
    }
    REQUIRE(up::marker_from_name("not_a_marker") == std::nullopt);
    REQUIRE(up::marker_name(up::Marker::Plus) == "+");
}

TEST_CASE("borders resolve by name", "[common][border]") {
    REQUIRE(up::border_from_name("none").value_or(up::BorderStyle::Solid) == up::BorderStyle::None);
    REQUIRE(up::border_from_name("corners").value_or(up::BorderStyle::Solid) ==
            up::BorderStyle::Corners);
    REQUIRE(up::border_from_name("bold").value_or(up::BorderStyle::Solid) == up::BorderStyle::Bold);
    REQUIRE(up::border_from_name("nope") == std::nullopt);
    const up::Border& b = up::border(up::BorderStyle::Solid);
    REQUIRE(b.tl == 0x250c);  // ┌
    REQUIRE(b.tr == 0x2510);  // ┐
    REQUIRE(b.bl == 0x2514);  // └
    REQUIRE(b.br == 0x2518);  // ┘
    REQUIRE(b.t == b.b);      // ─
    REQUIRE(b.l == b.r);      // │
    const up::Border& n = up::border(up::BorderStyle::None);
    REQUIRE((n.tl == 0x20 && n.tr == 0x20 && n.bl == 0x20 && n.br == 0x20));
    REQUIRE((n.t == 0x20 && n.l == 0x20));
}

TEST_CASE("no_ansi_escape strips colour sequences", "[common][text]") {
    REQUIRE(up::no_ansi_escape("\x1b[31mred\x1b[0m") == "red");
    REQUIRE(up::no_ansi_escape("plain") == "plain");
}