#include "unicodeplots/common.hpp"

#include <algorithm>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <stdexcept>

#include "unicodeplots/tables.hpp"

#include "unicode/unicode.h"

namespace unicodeplots {

int DEFAULT_HEIGHT = 15;
int DEFAULT_WIDTH = 40;
double ASPECT_RATIO = 4.0 / 3.0;

namespace {

ColorMode g_colormode = ColorMode::EightBit;
bool g_use_lut = false;
const std::array<std::string_view, 6> CYCLE_FAINT = {"green", "blue", "red", "magenta", "yellow", "cyan"};
const std::array<std::string_view, 6> CYCLE_BRIGHT = {"light_green", "light_blue", "light_red", "light_magenta", "light_yellow", "light_cyan"};
const std::array<std::string_view, 6>* g_cycle = &CYCLE_FAINT;

const std::array<std::uint32_t, 19> MARKER_ORDER = {
    0x26ac, 0x25ab, 0x25c7, 0x2b21, 0x271a, 0x2716, 0x25b3, 0x25bd,
    0x25b7, 0x25c1, 0x2b20, 0x2726, 0x2605, 0x2736, 0x2734, 0x007c,
    0x2015, 0x002b, 0x2a2f,
};

struct NamedColor {
  std::string_view name;
  std::uint8_t ansi256;
  std::array<std::uint8_t, 3> rgb;
};

// Crayons' named colors: 16-color index plus true-color value.
const NamedColor NAMED_COLORS[] = {
    {"black", 0, {0, 0, 0}},
    {"red", 1, {128, 0, 0}},
    {"green", 2, {0, 128, 0}},
    {"yellow", 3, {128, 128, 0}},
    {"blue", 4, {0, 0, 128}},
    {"magenta", 5, {128, 0, 128}},
    {"cyan", 6, {0, 128, 128}},
    {"white", 15, {255, 255, 255}},
    {"bright_black", 8, {128, 128, 128}},
    {"bright_red", 9, {255, 0, 0}},
    {"bright_green", 10, {0, 255, 0}},
    {"bright_yellow", 11, {255, 255, 0}},
    {"bright_blue", 12, {0, 0, 255}},
    {"bright_magenta", 13, {255, 0, 255}},
    {"bright_cyan", 14, {0, 255, 255}},
    {"bright_white", 15, {255, 255, 255}},
    {"dark_gray", 8, {128, 128, 128}},
    {"light_red", 9, {255, 0, 0}},
    {"light_green", 10, {0, 255, 0}},
    {"light_yellow", 11, {255, 255, 0}},
    {"light_blue", 12, {0, 0, 255}},
    {"light_magenta", 13, {255, 0, 255}},
    {"light_cyan", 14, {0, 255, 255}},
    {"light_gray", 7, {192, 192, 192}},
    {"default", 7, {192, 192, 192}},
};

// 256-color palette (rich._palettes.EIGHT_BIT_PALETTE)
std::array<std::array<int, 3>, 256> eight_bit_palette() {
  std::array<std::array<int, 3>, 256> p{};
  const int base[16][3] = {{0, 0, 0}, {128, 0, 0}, {0, 128, 0}, {128, 128, 0},
                           {0, 0, 128}, {128, 0, 128}, {0, 128, 128}, {192, 192, 192},
                           {128, 128, 128}, {255, 0, 0}, {0, 255, 0}, {255, 255, 0},
                           {0, 0, 255}, {255, 0, 255}, {0, 255, 255}, {255, 255, 255}};
  for (int i = 0; i < 16; ++i) p[i] = {base[i][0], base[i][1], base[i][2]};
  const int levels[6] = {0, 95, 135, 175, 215, 255};
  for (int i = 16; i < 232; ++i) {
    const int j = i - 16;
    p[i] = {levels[j / 36], levels[(j / 6) % 6], levels[j % 6]};
  }
  for (int i = 232; i < 256; ++i) {
    const int v = 8 + 10 * (i - 232);
    p[i] = {v, v, v};
  }
  return p;
}

const auto EIGHT_BIT_PALETTE = eight_bit_palette();

/* Crayons.jl src/downcasts.jl `to_256_colors(::ANSIColor)` for COLORS_24BIT.
   The 8-bit references follow this (cube level + gray ramp, nearest of the two),
   not rich's `rgb_to_charcoal` HLS heuristic. */
std::uint8_t rgb_to_charcoal(int r, int g, int b) {
  static constexpr int sys[8][3] = {{0x00, 0x00, 0x00}, {0x80, 0x00, 0x00}, {0x00, 0x80, 0x00},
                                    {0x80, 0x80, 0x00}, {0x00, 0x00, 0x80}, {0x80, 0x00, 0x80},
                                    {0x00, 0x80, 0x80}, {0xc0, 0xc0, 0xc0}};
  for (int i = 0; i < 8; ++i)
    if (r == sys[i][0] && g == sys[i][1] && b == sys[i][2])
      return static_cast<std::uint8_t>(i);
  static constexpr int levels[6] = {0, 95, 135, 175, 215, 255};
  auto cube_level = [](int c) {
    return c < 48 ? 0 : (c < 115 ? 1 : std::min((c - 35) / 40, 5));
  };
  const int r6 = cube_level(r), g6 = cube_level(g), b6 = cube_level(b);
  const int cube = 16 + 36 * r6 + 6 * g6 + b6;
  const int gray_level =
      std::clamp(static_cast<int>(std::nearbyint((r + g + b - 24) / 30.0)), 0, 23);
  const int gray = 8 + 10 * gray_level;
  auto dist = [](int a0, int a1, int a2, int b0, int b1, int b2) {
    const int d0 = a0 - b0, d1 = a1 - b1, d2 = a2 - b2;
    return d0 * d0 + d1 * d1 + d2 * d2;
  };
  const bool gray_nearer =
      dist(r, g, b, gray, gray, gray) < dist(r, g, b, levels[r6], levels[g6], levels[b6]);
  return static_cast<std::uint8_t>(gray_nearer ? 232 + gray_level : cube);
}

// Crayons.COLORS_16 -> 256 index (base16 then bright)
struct ParsedColor {
  enum class Style { Color256, Color24Bit, Color16 } style;
  std::uint8_t value;
  std::uint8_t r = 0, g = 0, b = 0;
};

ParsedColor parse_named(std::string_view name) {
  for (const auto& nc : NAMED_COLORS) {
    if (nc.name == name) {
      // Crayons maps the 16 basic colors by name; dark_gray/light_* are 8-bit indexes
      ParsedColor pc{ParsedColor::Style::Color16, nc.ansi256, nc.rgb[0], nc.rgb[1], nc.rgb[2]};
      return pc;
    }
  }
  throw std::invalid_argument("unknown color name: " + std::string(name));
}

std::string lower(std::string_view s) {
  std::string r(s);
  std::transform(r.begin(), r.end(), r.begin(), [](unsigned char c) { return char(std::tolower(c)); });
  return r;
}

const char* env_or_null(const char* name) {
  const char* v = std::getenv(name);
  return v ? v : "";
}

}  // namespace

ColorMode colormode() { return g_colormode; }

void colormode(ColorMode mode) {
  if (mode != ColorMode::EightBit && mode != ColorMode::TrueColor)
    throw std::invalid_argument("color mode is unsupported, choose 8 or 24");
  g_colormode = mode;
}
void colors256() { g_colormode = ColorMode::EightBit; }
void truecolors() { g_colormode = ColorMode::TrueColor; }
bool use_lut() { return g_use_lut; }
void use_lut(bool v) { g_use_lut = v; }
const std::array<std::string_view, 6>& color_cycle() { return *g_cycle; }
void brightcolors() { g_cycle = &CYCLE_BRIGHT; }
void faintcolors() { g_cycle = &CYCLE_FAINT; }

std::uint8_t red(ColorType c) { return std::uint8_t((c >> 16) & 0xff); }
std::uint8_t grn(ColorType c) { return std::uint8_t((c >> 8) & 0xff); }
std::uint8_t blu(ColorType c) { return std::uint8_t(c & 0xff); }

ColorType ansi_color(ColorType color) { return color; }
ColorType ansi_color(std::nullptr_t) { return INVALID_COLOR; }

ColorType ansi_color(int value) {
  if (value < 0 || value > 255) throw std::invalid_argument("ansi color out of range");
  if (g_colormode == ColorMode::TrueColor)
    return g_use_lut ? tables::LUT_8BIT[value] : ColorType(THRESHOLD + std::uint8_t(value));
  return ColorType(THRESHOLD + std::uint8_t(value));
}

namespace {
ColorType ansi_color_parsed(const ParsedColor& c);
}  // namespace

ColorType ansi_color(std::string_view name) {
  if (ignored_color(name)) return INVALID_COLOR;
  ParsedColor c = parse_named(name);
  return ansi_color_parsed(c);
}

ColorType ansi_color(std::array<int, 3> rgb) {
  ParsedColor pc{ParsedColor::Style::Color24Bit, 0,
                 static_cast<std::uint8_t>(rgb[0]), static_cast<std::uint8_t>(rgb[1]),
                 static_cast<std::uint8_t>(rgb[2])};
  return ansi_color_parsed(pc);
}

ColorType ansi_color(std::array<double, 3> rgb) {
  const std::array<std::uint32_t, 3> c = {c256(rgb[0]), c256(rgb[1]), c256(rgb[2])};
  return ansi_color(std::array<int, 3>{int(c[0]), int(c[1]), int(c[2])});
}

namespace {
ColorType ansi_color_parsed(const ParsedColor& c) {
  if (g_colormode == ColorMode::TrueColor) {
    if (c.style == ParsedColor::Style::Color24Bit)
      return (ColorType(c.r) << 16) | (ColorType(c.g) << 8) | ColorType(c.b);
    if (c.style == ParsedColor::Style::Color256)
      return g_use_lut ? tables::LUT_8BIT[c.value] : ColorType(THRESHOLD + c.value);
    const std::uint8_t c8 = ansi_4bit_to_8bit(c.value);
    return g_use_lut ? tables::LUT_8BIT[c8] : ColorType(THRESHOLD + c8);
  }
  if (c.style == ParsedColor::Style::Color24Bit)
    return ColorType(THRESHOLD + rgb_to_charcoal(c.r, c.g, c.b));
  if (c.style == ParsedColor::Style::Color256) return ColorType(THRESHOLD + c.value);
  return ColorType(THRESHOLD + ansi_4bit_to_8bit(c.value));
}
}  // namespace

ColorType ansi_4bit_to_8bit(std::uint8_t c) {
  const auto q = std::uint8_t(c / 0x3c);
  const auto r = std::uint8_t(c % 0x3c);
  return std::uint8_t(r + (q > 0x00 ? 0x08 : 0x00));
}

ColorType complement(ColorType color) {
  if (color == INVALID_COLOR) return INVALID_COLOR;
  if (color < THRESHOLD)
    return (ColorType(std::uint8_t(~red(color))) << 16) | (ColorType(std::uint8_t(~grn(color))) << 8) |
           ColorType(std::uint8_t(~blu(color)));
  /* Julia: `THRESHOLD + ~UInt8(color - THRESHOLD)`. */
  return ColorType(THRESHOLD + std::uint8_t(~std::uint8_t(color - THRESHOLD)));
}

std::uint32_t c256(double c) { return static_cast<std::uint32_t>(std::nearbyint(255.0 * c)); }

bool ignored_color(std::string_view name) {
  return name == "normal" || name == "default" || name == "nothing";
}

ColorType blend_colors(ColorType a, ColorType b) {
  if (a == b) return a;
  if (a < THRESHOLD && b < THRESHOLD) {
    auto avg = [](std::uint8_t x, std::uint8_t y) {
      return static_cast<std::uint32_t>(std::floor(std::sqrt((double(x) * x + double(y) * y) / 2.0)));
    };
    return (avg(red(a), red(b)) << 16) | (avg(grn(a), grn(b)) << 8) | avg(blu(a), blu(b));
  }
  if (THRESHOLD <= a && a < INVALID_COLOR && THRESHOLD <= b && b < INVALID_COLOR)
    return ColorType(THRESHOLD + std::uint8_t(std::uint8_t(a - THRESHOLD) | std::uint8_t(b - THRESHOLD)));
  if (a != INVALID_COLOR && b != INVALID_COLOR) return std::max(a, b);
  return INVALID_COLOR;
}

// ------------------------------------------------------------------ text ----
std::string superscript(std::string_view s) {
  static const std::array<std::pair<char, std::uint32_t>, 14> MAP = {
      {{'.', 0x2e31}, {'-', 0x207b}, {'+', 0x207a}, {'0', 0x2070}, {'1', 0x00b9}, {'2', 0x00b2}, {'3', 0x00b3},
       {'4', 0x2074}, {'5', 0x2075}, {'6', 0x2076}, {'7', 0x2077}, {'8', 0x2078}, {'9', 0x2079}, {'e', 0x1d49}}};
  std::string out;
  for (const char c : s) {
    std::uint32_t cp = static_cast<unsigned char>(c);
    for (const auto& [k, v] : MAP)
      if (k == c) { cp = v; break; }
    std::string piece;
    rich::unicode::encode_utf8(static_cast<char32_t>(cp), piece);
    out += piece;
  }
  return out;
}

bool roundable(double x) {
  return std::isfinite(x) && std::trunc(x) == x && x >= -2147483648.0 && x <= 2147483647.0;
}

std::string compact_repr(double x) {
  char buf[64];
  std::snprintf(buf, sizeof(buf), "%g", x);
  std::string s(buf);
  // Julia's `repr` writes exponents as `e218` / `e-7` (no `+`, no zero padding).
  const std::size_t e = s.find('e');
  if (e != std::string::npos) {
    std::size_t d = e + 1;
    const bool neg = d < s.size() && s[d] == '-';
    if (d < s.size() && (s[d] == '-' || s[d] == '+')) ++d;
    std::size_t z = d;
    while (z + 1 < s.size() && s[z] == '0') ++z;
    s = s.substr(0, e) + "e" + (neg ? "-" : "") + s.substr(z);
  }
  // Julia's :compact repr drops a trailing ".0"
  if (s.find('.') == std::string::npos && s.find('e') == std::string::npos &&
      s.find("inf") == std::string::npos && s.find("nan") == std::string::npos)
    s += ".0";
  return s;
}

std::string nice_repr(std::int64_t x, bool, char thousands_separator) {
  if (thousands_separator == '\0') return std::to_string(x);
  const bool neg = x < 0;
  std::string digits = std::to_string(neg ? std::uint64_t(-(x + 1)) + 1 : std::uint64_t(x));
  std::string out;
  out.reserve(digits.size() + digits.size() / 3);
  const int n = int(digits.size());
  int first = n % 3;
  if (first == 0) first = 3;
  for (int i = 0; i < n; ++i) {
    out += digits[std::size_t(i)];
    if (i + 1 < n && (i + 1 - first) % 3 == 0) out += thousands_separator;
  }
  return neg ? "-" + out : out;
}

std::string nice_repr(double x, bool unicode_exponent, char thousands_separator) {
  // Julia: `xr = roundable(x) ? round(Int, x, RoundNearestTiesUp) : x`, then
  // `compact_repr(xr)`. For an `Int` that repr never contains 'e', so the whole
  // `pseudo_int` branch reduces to `nice_repr(::Integer, ...)`.
  if (roundable(x)) {
    const std::int64_t xr = std::int64_t(std::floor(x + 0.5));
    return xr == 0 ? std::string("0") : nice_repr(xr, unicode_exponent, thousands_separator);
  }
  /* Julia's `repr` spells these out; `%.6g` would give `nan`/`inf`. */
  if (std::isnan(x)) return "NaN";
  if (std::isinf(x)) return x < 0 ? "-Inf" : "Inf";
  if (x == 0.0) return "0";
  std::string str = compact_repr(x);
  const auto epos = str.find('e');
  if (epos != std::string::npos) {
    std::string left = str.substr(0, epos);
    std::string right = str.substr(epos + 1);
    if (left.size() >= 2 && left[left.size() - 2] == '.' && left.back() == '0') left.erase(left.size() - 2);
    str = left + "e" + (unicode_exponent ? superscript(right) : right);
  }
  return str;
}

std::string no_ansi_escape(std::string_view str) {
  std::string out;
  out.reserve(str.size());
  for (std::size_t i = 0; i < str.size();) {
    if (str[i] == '\x1b' && i + 1 < str.size() && str[i + 1] == '[') {
      std::size_t j = i + 2;
      while (j < str.size() && ((str[j] >= '0' && str[j] <= '9') || str[j] == ';')) ++j;
      if (j < str.size() && std::isalpha(static_cast<unsigned char>(str[j]))) {
        i = j + 1;
        continue;
      }
    }
    out += str[i++];
  }
  return out;
}

std::size_t cell_len(std::string_view s) { return rich::unicode::string_cell_len(s); }

// ---------------------------------------------------------------- scales ----
Scale scale_callback(std::string_view name) {
  if (name == "identity") return Scale::Identity;
  if (name == "ln") return Scale::Ln;
  if (name == "log2") return Scale::Log2;
  if (name == "log10") return Scale::Log10;
  throw std::invalid_argument("unknown scale: " + std::string(name));
}

double scale_apply(Scale s, double x) {
  switch (s) {
    case Scale::Identity: return x;
    case Scale::Ln: return std::log(x);
    case Scale::Log2: return std::log2(x);
    case Scale::Log10: return std::log10(x);
  }
  return x;
}

double scale_inverse(Scale s, double x) {
  switch (s) {
    case Scale::Identity: return x;
    case Scale::Ln: return std::exp(x);
    case Scale::Log2: return std::exp2(x);
    case Scale::Log10: return std::pow(10.0, x);
  }
  return x;
}

std::optional<std::string_view> scale_base(Scale s) {
  switch (s) {
    case Scale::Identity: return std::nullopt;
    case Scale::Ln: return std::string_view("ℯ");
    case Scale::Log2: return std::string_view("2");
    case Scale::Log10: return std::string_view("10");
  }
  return std::nullopt;
}

std::string transform_name(Scale s, std::string_view basename) {
  switch (s) {
    case Scale::Identity: return std::string(basename);
    case Scale::Ln: return std::string(basename) + " [ln]";
    case Scale::Log2: return std::string(basename) + " [log2]";
    case Scale::Log10: return std::string(basename) + " [log10]";
  }
  return std::string(basename);
}

// ---------------------------------------------------------------- limits ----
double ceil_neg_log10(double x) {
  const double val = -std::log10(x);
  if (!std::isfinite(val)) return std::numeric_limits<int>::min();
  return roundable(val) ? std::ceil(val) : std::floor(val);
}

/* Julia `round(x; digits)` scales by `10^digits` for digits >= 0 and divides by
   `10^-digits` otherwise; the division form keeps `700000` exact where
   `700000 * 1e-5` would round up to the next multiple. */
double round_up_subtick(double x, double m) {
  if (x == 0.0) return x;
  const int digits = int(ceil_neg_log10(m)) + 1;
  const double p = std::pow(10.0, digits < 0 ? -digits : digits);
  if (digits < 0) {
    if (x > 0) return std::ceil(x / p) * p;
    return -std::floor(-x / p) * p;
  }
  if (x > 0) return std::ceil(x * p) / p;
  return -std::floor(-x * p) / p;
}

double round_down_subtick(double x, double m) {
  if (x == 0.0) return x;
  const int digits = int(ceil_neg_log10(m)) + 1;
  const double p = std::pow(10.0, digits < 0 ? -digits : digits);
  if (digits < 0) {
    if (x > 0) return std::floor(x / p) * p;
    return -std::ceil(-x / p) * p;
  }
  if (x > 0) return std::floor(x * p) / p;
  return -std::ceil(-x * p) / p;
}

double float_round_log10(double x, double m) {
  if (x == 0.0) return x;
  const int digits = int(ceil_neg_log10(m)) + 1;
  const double p = std::pow(10.0, digits < 0 ? -digits : digits);
  if (digits < 0) {
    if (x > 0) return std::nearbyint(x / p) * p;
    return -std::nearbyint(-x / p) * p;
  }
  if (x > 0) return std::nearbyint(x * p) / p;
  return -std::nearbyint(-x * p) / p;
}

double float_round_log10(double x) { return x > 0 ? float_round_log10(x, x) : float_round_log10(x, -x); }

double floor_base(double x, double b) { return std::pow(b, std::floor(std::log(x) / std::log(b))); }
double ceil_base(double x, double b) { return std::pow(b, std::ceil(std::log(x) / std::log(b))); }

Lim plotting_range_narrow(double xmin, double xmax) {
  double d = xmax - xmin;
  if (d == 0.0 || !std::isfinite(d)) {
    d = double(xmax) - double(xmin);
    if (d == 0.0 || !std::isfinite(d)) return {-std::numeric_limits<double>::infinity(),
                                               std::numeric_limits<double>::infinity()};
  }
  return {round_down_subtick(xmin, d), round_up_subtick(xmax, d)};
}

bool is_auto(Lim lim) { return lim[0] == 0.0 && lim[1] == 0.0; }
Lim autolims(Lim lim) { return is_auto(lim) ? Lim{-1.0, 1.0} : lim; }

Lim autolims(Lim lim, const std::vector<double>& vec) {
  if (is_auto(lim) && !vec.empty()) {
    const auto [mi, ma] = std::minmax_element(vec.begin(), vec.end());
    return {*mi, *ma};
  }
  return lim;
}

Lim extend_limits(const std::vector<double>& vec, Lim lim, Scale scale) {
  double mi = std::min(lim[0], lim[1]), ma = std::max(lim[0], lim[1]);
  if (mi == 0.0 && ma == 0.0) {
    if (vec.empty()) return is_auto(lim) ? autolims(lim) : lim;
    const auto [a, b] = std::minmax_element(vec.begin(), vec.end());
    mi = *a;
    ma = *b;
  }
  if (mi == ma) {
    mi -= 1;
    ma += 1;
  }
  if (scale == Scale::Identity) return is_auto(lim) ? plotting_range_narrow(mi, ma) : Lim{mi, ma};
  return {scale_apply(scale, mi), scale_apply(scale, ma)};
}

// -------------------------------------------------------------- defaults ----
std::pair<int, int> default_size(std::optional<int> height, std::optional<int> width) {
  if (height && width) throw std::invalid_argument("`height` and `width` are mutually exclusive");
  if (height) {
    DEFAULT_HEIGHT = *height;
    DEFAULT_WIDTH = int(std::nearbyint(*height * 2 * ASPECT_RATIO));
  } else if (width) {
    DEFAULT_WIDTH = *width;
    DEFAULT_HEIGHT = int(std::nearbyint(*width / (2 * ASPECT_RATIO)));
  } else {
    default_size(15, std::nullopt);
  }
  return {DEFAULT_HEIGHT, DEFAULT_WIDTH};
}

std::pair<int, int> out_stream_size(std::nullptr_t) { return {24, 80}; }
std::pair<int, int> out_stream_size(int rows, int cols) { return {rows, cols}; }

// -------------------------------------------------------------- markers -----
std::string_view marker_name(Marker m) {
  static const std::array<std::string_view, 19> NAMES = {
      "circle", "rect", "diamond", "hexagon", "cross", "xcross", "utriangle", "dtriangle",
      "rtriangle", "ltriangle", "pentagon", "star4", "star5", "star6", "star8", "vline",
      "hline", "+", "x"};
  return NAMES[static_cast<std::size_t>(m)];
}

std::uint32_t marker_char(Marker m) { return MARKER_ORDER[static_cast<std::size_t>(m)]; }

std::optional<Marker> marker_from_name(std::string_view name) {
  for (std::size_t i = 0; i < 19; ++i)
    if (marker_name(static_cast<Marker>(i)) == name) return static_cast<Marker>(i);
  return std::nullopt;
}

const Border& border(BorderStyle style) {
  static const Border SOLID = {0x250c, 0x2510, 0x2514, 0x2518, 0x2500, 0x2502, 0x2500, 0x2502};
  static const Border CORNERS = {0x250c, 0x2510, 0x2514, 0x2518, 0x20, 0x20, 0x20, 0x20};
  static const Border BARPLOT = {0x250c, 0x2510, 0x2514, 0x2518, 0x20, 0x2524, 0x20, 0x20};
  static const Border BOLD = {0x250f, 0x2513, 0x2517, 0x251b, 0x2501, 0x2503, 0x2501, 0x2503};
  static const Border NONE = {0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20};
  static const Border BNONE = {BLANK_BRAILLE, BLANK_BRAILLE, BLANK_BRAILLE, BLANK_BRAILLE,
                               BLANK_BRAILLE, BLANK_BRAILLE, BLANK_BRAILLE, BLANK_BRAILLE};
  static const Border DASHED = {0x250c, 0x2510, 0x2514, 0x2518, 0x254c, 0x250a, 0x254c, 0x250a};
  static const Border DOTTED = {0x2864, 0x28a4, 0x2813, 0x281a, 0x2824, 0x2847, 0x2812, 0x28b8};
  static const Border ASCII = {'+', '+', '+', '+', '-', '|', '-', '|'};
  switch (style) {
    case BorderStyle::Solid: return SOLID;
    case BorderStyle::Corners: return CORNERS;
    case BorderStyle::Barplot: return BARPLOT;
    case BorderStyle::Bold: return BOLD;
    case BorderStyle::None: return NONE;
    case BorderStyle::BNone: return BNONE;
    case BorderStyle::Dashed: return DASHED;
    case BorderStyle::Dotted: return DOTTED;
    case BorderStyle::Ascii: return ASCII;
  }
  return SOLID;
}

std::optional<BorderStyle> border_from_name(std::string_view name) {
  if (name == "solid") return BorderStyle::Solid;
  if (name == "corners") return BorderStyle::Corners;
  if (name == "barplot") return BorderStyle::Barplot;
  if (name == "bold") return BorderStyle::Bold;
  if (name == "none") return BorderStyle::None;
  if (name == "bnone") return BorderStyle::BNone;
  if (name == "dashed") return BorderStyle::Dashed;
  if (name == "dotted") return BorderStyle::Dotted;
  if (name == "ascii") return BorderStyle::Ascii;
  return std::nullopt;
}

// ------------------------------------------------------------------ ANSI ----
void print_nocol(std::string& out, std::string_view s) { out.append(s); }

void print_color(std::string& out, ColorType color, std::string_view s, std::optional<ColorType> bgcol) {
  const bool has_fg = color != INVALID_COLOR;
  const bool has_bg = bgcol && *bgcol != INVALID_COLOR;
  if (!has_fg && !has_bg) {
    out.append(s);
    return;
  }
  out += "\x1b[";
  bool first = true;
  auto sep = [&] {
    if (!first) out += ';';
    first = false;
  };
  if (has_fg) {
    if (color < THRESHOLD) {
      sep();
      out += "38;2;";
      out += std::to_string(red(color));
      out += ';';
      out += std::to_string(grn(color));
      out += ';';
      out += std::to_string(blu(color));
    } else {
      sep();
      out += "38;5;";
      out += std::to_string(color - THRESHOLD);
    }
  }
  if (has_bg) {
    if (*bgcol < THRESHOLD) {
      sep();
      out += "48;2;";
      out += std::to_string(red(*bgcol));
      out += ';';
      out += std::to_string(grn(*bgcol));
      out += ';';
      out += std::to_string(blu(*bgcol));
    } else {
      sep();
      out += "48;5;";
      out += std::to_string(*bgcol - THRESHOLD);
    }
  }
  out += 'm';
  out.append(s);
  out += "\x1b[0m";
}

void print_nocol(std::string& out, bool io_color, bool nocol, std::string_view s) {
    (void)io_color;
    (void)nocol;
    out.append(s);
}

void print_color(std::string& out, bool io_color, bool nocol, ColorType color,
                 std::string_view s, std::optional<ColorType> bgcol) {
    if (!io_color || nocol) {
        out.append(s);
        return;
    }
    print_color(out, color, s, bgcol);
}

std::size_t utf8_len(std::string_view s) {
    std::size_t i = 0, n = 0;
    while (i < s.size()) {
        rich::unicode::decode_utf8(s, i);
        ++n;
    }
    return n;
}

std::vector<char32_t> utf8_chars(std::string_view s) {
    std::vector<char32_t> r;
    r.reserve(s.size());
    std::size_t i = 0;
    while (i < s.size()) r.push_back(rich::unicode::decode_utf8(s, i));
    return r;
}

}  // namespace unicodeplots