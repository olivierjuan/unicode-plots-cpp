# Canvases

A canvas is the character grid a plot is rasterised into. `CanvasKind` selects
the rasteriser:

| Kind | Cell | Pixel grid per cell | Notes |
| --- | --- | --- | --- |
| `Braille` | `⠀`–`⣿` | 2 × 4 | highest resolution, default |
| `Block` | `▀▄█` | 1 × 2 | half blocks |
| `Ascii` | ` ▁▂▃▄▅▆▇█` | 1 × 8 | pure ASCII |
| `Dot` | ` ⠁⠂⠄⡀` | 1 × 2 | four dots |
| `Density` | ` ░▒▓█` | 1 × 1 | grayscale by density |
| `Heatmap` | ` ░▒▓█` | 1 × 1 | colour-mapped cells |
| `Octant` | `▘▝▀▖▌▞▛…` | 1 × 2 | octant blocks |

Set it per plot:

```cpp
o.canvas = CanvasKind::Block;
```

!!! note
    `Heatmap` is what `heatmap()` uses internally; `Density` is what
    `densityplot()` uses. Both map a scalar per cell to a shade or colour.

## The Canvas struct

```cpp
struct Canvas : GraphicsArea {
    CanvasKind kind;
    int char_height, char_width;      // rows / columns of characters
    int pixel_height, pixel_width;    // device pixels
    bool visible, blend, yflip, xflip;
    double origin_y, origin_x;        // data coordinate of the bottom-left
    double height, width;             // data extent covered
    Scale yscale, xscale;
    std::vector<std::uint32_t> grid;  // char_height * char_width
    std::vector<ColorType> colors;    // char_height * char_width
    ...
};
```

`grid` holds one code point per character cell, `colors` one colour per cell.
`idx(row, col)`, `at(row, col)` and `color_at(row, col)` access them (0-based,
row 0 = top).

## Constructing one

```cpp
Canvas c = make_canvas(CanvasKind::Braille,
                       /*char_height=*/12, /*char_width=*/40,
                       /*blend=*/true, /*visible=*/true,
                       /*origin_y=*/0.0, /*origin_x=*/0.0,
                       /*height=*/1.0, /*width=*/1.0,
                       /*yflip=*/false, /*xflip=*/false,
                       Scale::Identity, Scale::Identity);
```

`height` and `width` are the **data** extents; `pixel_height`/`pixel_width` are
derived from the kind (Braille: `4 * char_height` by `2 * char_width`).

Coordinate mapping:

```cpp
c.y_to_pixel(y);   c.x_to_pixel(x);
c.scale_y_to_pixel(y);  c.scale_x_to_pixel(x);
c.valid_y(y);      c.valid_x(x);
```

## Drawing

```cpp
// DDA line
lines(c, x1, y1, x2, y2, color, blend);

// line with a per-vertex colour callback: (v, v1, v2) -> ColorType
lines(c, x1, y1, x2, y2, v1, blend, v2, col_cb);

// polyline / point cloud
lines(c, X, Y, /*Z=*/nullptr, color, blend);
points(c, X, Y, color, blend);
points(c, X, Y, colors, blend_flags);

// single device pixel
pixel(c, px, py, color, blend);

// text
annotate(c, x, y, "text", color, blend);
annotate(c, x, y, "text", color, blend, HAlign::Center, VAlign::Bottom);
```

`HAlign` is `Left | Center | Right`; `VAlign` is `Top | Center | Bottom`.

## Rendering

```cpp
std::string s = show_graphics(c, /*io_color=*/true);
std::string t = print_graphics(c, /*io_color=*/true);
```

`show_graphics` is what a bare canvas prints; `print_graphics` is the
row-by-row form used by `Plot`.

## Example

`examples/canvas_braille.cpp` draws a line, a sampled sine and a label onto a
Braille canvas with no `Plot` involved:

```cpp
Canvas c = make_canvas(CanvasKind::Braille, 12, 40, true, true,
                       0.0, 0.0, 1.0, 1.0, false, false,
                       Scale::Identity, Scale::Identity);
lines(c, 0.0, 0.5, 1.0, 0.5, ansi_color(std::string_view("red")), c.blend);
std::cout << show_graphics(c, true) << '\n';
```