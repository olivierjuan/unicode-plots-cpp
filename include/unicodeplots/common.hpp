// Port of UnicodePlots.jl `common.jl` (colors, numbers, limits, scales).
#pragma once

#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "unicode/unicode.h"

namespace unicodeplots {

using ColorType = std::uint32_t;   // 8bit (THRESHOLD + n) or 24bit (r<<16|g<<8|b)
using UnicodeType = std::uint32_t; // grid cell type

inline constexpr ColorType THRESHOLD = ColorType(256) * 256 * 256;
inline constexpr ColorType INVALID_COLOR = UINT32_MAX;
inline constexpr std::uint32_t BLANK = 0x0020;
inline constexpr std::uint32_t BLANK_BRAILLE = 0x2800;
inline constexpr std::uint32_t FULL_BRAILLE = 0x28ff;
inline constexpr double Inf = std::numeric_limits<double>::infinity();
inline constexpr double Pi = 3.14159265358979323846264338327950288;
inline constexpr double NaN = std::numeric_limits<double>::quiet_NaN();

// UTF-8 encoding of a single code point (Julia `string(c)`).
inline std::string u8(char32_t c) {
    std::string s;
    rich::unicode::encode_utf8(c, s);
    return s;
}


// ---------------------------------------------------------------- colors ----
enum class ColorMode { EightBit = 8, TrueColor = 24 };

ColorMode colormode();
void colormode(ColorMode mode); // throws std::invalid_argument on unsupported
void colors256();
void truecolors();
bool use_lut();
void use_lut(bool);
const std::array<std::string_view, 6>& color_cycle();
void brightcolors();
void faintcolors();

// `ansi_color` overloads mirroring common.jl
ColorType ansi_color(ColorType color); // no-op
ColorType ansi_color(std::nullptr_t);  // missing -> INVALID_COLOR
ColorType ansi_color(int value);       // 0-255 ansi index
ColorType ansi_color(std::string_view name);
ColorType ansi_color(std::array<int, 3> rgb);       // 0-255 components
ColorType ansi_color(std::array<double, 3> rgb);    // 0-1 float components
ColorType ansi_4bit_to_8bit(std::uint8_t c);
ColorType complement(ColorType color);

std::uint8_t red(ColorType c);
std::uint8_t grn(ColorType c);
std::uint8_t blu(ColorType c);

ColorType blend_colors(ColorType a, ColorType b);
ColorType complement(ColorType color);
std::uint32_t c256(double c);
inline std::uint32_t c256(std::uint32_t c) { return c; }

bool ignored_color(std::string_view name);
inline bool ignored_color(std::nullptr_t) { return true; }

// ----------------------------------------------------------------- text -----
std::string superscript(std::string_view s);
bool roundable(double x);
std::string compact_repr(double x);
std::string nice_repr(std::int64_t x, bool unicode_exponent, char thousands_separator);
std::string nice_repr(double x, bool unicode_exponent, char thousands_separator);
std::string no_ansi_escape(std::string_view str);
std::size_t cell_len(std::string_view s); // rich::unicode::string_cell_len

// --------------------------------------------------------------- scales -----
enum class Scale { Identity, Ln, Log2, Log10 };
Scale scale_callback(std::string_view name);
double scale_apply(Scale s, double x);
double scale_inverse(Scale s, double x);
std::optional<std::string_view> scale_base(Scale s); // BASES
std::string transform_name(Scale s, std::string_view basename = "");

// --------------------------------------------------------------- limits -----
double ceil_neg_log10(double x);
double round_up_subtick(double x, double m);
double round_down_subtick(double x, double m);
double float_round_log10(double x);
double float_round_log10(double x, double m);
double floor_base(double x, double b);
double ceil_base(double x, double b);

using Lim = std::array<double, 2>;
Lim plotting_range_narrow(double xmin, double xmax);
bool is_auto(Lim lim);
Lim autolims(Lim lim);
Lim autolims(Lim lim, const std::vector<double>& vec);
Lim extend_limits(const std::vector<double>& vec, Lim lim, Scale scale = Scale::Identity);

// ------------------------------------------------------------ defaults ------
extern int DEFAULT_HEIGHT;
extern int DEFAULT_WIDTH;
extern double ASPECT_RATIO;
std::pair<int, int> default_size(std::optional<int> height, std::optional<int> width);
std::pair<int, int> out_stream_size(std::nullptr_t);
std::pair<int, int> out_stream_size(int rows, int cols);

// -------------------------------------------------------------- markers -----
enum class Marker {
  Circle, Rect, Diamond, Hexagon, Cross, XCross, UTriangle, DTriangle,
  RTriangle, LTriangle, Pentagon, Star4, Star5, Star6, Star8,
  VLine, HLine, Plus, X
};
std::string_view marker_name(Marker m);
std::uint32_t marker_char(Marker m);
std::optional<Marker> marker_from_name(std::string_view name);

// border styles
struct Border {
  std::uint32_t tl, tr, bl, br, t, l, b, r;
};
enum class BorderStyle { Solid, Corners, Barplot, Bold, None, BNone, Dashed, Dotted, Ascii };
const Border& border(BorderStyle style);
std::optional<BorderStyle> border_from_name(std::string_view name);

// ANSI emission (Crayons-compatible)
void print_nocol(std::string& out, std::string_view s);
void print_color(std::string& out, ColorType color, std::string_view s,
                 std::optional<ColorType> bgcol = std::nullopt);

// io-aware variants used by the renderer: `nocol` suppresses all escape sequences.
void print_nocol(std::string& out, bool io_color, bool nocol, std::string_view s);
void print_color(std::string& out, bool io_color, bool nocol, ColorType color,
                 std::string_view s, std::optional<ColorType> bgcol = std::nullopt);

std::size_t utf8_len(std::string_view s);
std::vector<char32_t> utf8_chars(std::string_view s);

}  // namespace unicodeplots