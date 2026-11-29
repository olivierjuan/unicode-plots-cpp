# Colors and text

## Colour modes

```cpp
colormode();                       // current mode
colormode(ColorMode::EightBit);    // 256-colour output
colormode(ColorMode::TrueColor);   // 24-bit output
colors256();                       // shorthand
truecolors();                      // shorthand
```

`colormode` throws `std::invalid_argument` for an unsupported mode.
`use_lut(bool)` toggles the 8-bit lookup table used to approximate 24-bit
colours.

## Named colours

`ansi_color(std::string_view)` accepts the CSS/X11 names Julia's
`Crayons.jl` accepts, plus `normal` (which resets the foreground):

```cpp
ansi_color(std::string_view("red"));
ansi_color(std::string_view("light_blue"));
ansi_color(std::string_view("normal"));
```

`ignored_color(name)` reports whether a name is a no-op (background keywords,
`normal`, `default`, …).

## Building colours

```cpp
ColorType c = ansi_color(std::array<int, 3>{255, 128, 0});
std::uint8_t r = red(c), g = grn(c), b = blu(c);
ColorType d = complement(c);              // 8-bit complement
ColorType m = blend_colors(a, b);         // average of two colours
std::uint32_t i = c256(0.5);              // double in 0..1 -> 8-bit index
```

`ansi_4bit_to_8bit(std::uint8_t)` expands a 4-bit ANSI colour.

## Colour cycle

`color_cycle()` returns the six colours used by `:auto`:

```cpp
const auto& cycle = color_cycle();   // std::array<std::string_view, 6>
ColorType c = ansi_color(cycle[0]);
```

`brightcolors()` / `faintcolors()` switch the cycle to its bright/faint
variants. `Plot::next_color()` walks the cycle for you.

## Text helpers

```cpp
std::string s = superscript("-12");        // "⁻¹²"
std::string a = compact_repr(1e-9);        // "1.0e-9"
std::string b = nice_repr(1234567.0, /*unicode_exponent=*/true, /*thousands_separator=*/' ');
std::string c = no_ansi_escape(coloured);  // strip escapes
std::size_t n = cell_len(s);               // terminal cell width
std::size_t m = utf8_len(s);               // code point count
std::vector<char32_t> cps = utf8_chars(s);
bool r = roundable(0.1);                   // is x a "nice" tick value
```

`cell_len` uses rich-cpp's Unicode width tables, so CJK and emoji count as two
cells and combining marks as zero.

## Markers and borders

```cpp
std::string_view name = marker_name(Marker::Circle);   // "circle"
std::uint32_t cp = marker_char(Marker::Circle);
std::optional<Marker> m = marker_from_name("diamond");
```

```cpp
enum class BorderStyle { Solid, Corners, Barplot, Bold, None, BNone, Dashed, Dotted, Ascii };

const Border& b = border(BorderStyle::Double);   // tl, tr, bl, br, t, l, b, r
std::optional<BorderStyle> s = border_from_name("bold");
```

`BorderStyle::None` and `BNone` both drop the frame; `BNone` additionally
suppresses the blank padding row.

## ANSI emission

```cpp
print_nocol(out, "text");
print_color(out, ansi_color(std::string_view("red")), "text");
print_color(out, color, "text", /*bgcol=*/ansi_color(std::string_view("black")));
```

The `io_color` / `nocol` overloads are what the renderer uses: `nocol`
suppresses every escape sequence, which is how `show_plot(p, false)` produces
plain text.