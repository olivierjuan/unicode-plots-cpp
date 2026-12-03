# Tutorial

Everything is configured through one struct, `unicodeplots::Options`, and
rendered through one function, `unicodeplots::show_plot`.

## The Options struct

`Options` (from `unicodeplots/options.hpp`) is a plain aggregate: set the
fields you care about, leave the rest at their defaults.

```cpp
Options o;
o.title  = "response";
o.xlabel = "time [s]";
o.ylabel = "amplitude";
o.width  = 60;              // canvas width in characters
o.height = 15;              // canvas height in characters
o.border = BorderStyle::None;
```

The full field list is in the [API reference](api.md#unicodeplotsoptionshpp).

### Canvas and size

| Field | Default | Meaning |
| --- | --- | --- |
| `canvas` | `CanvasKind::Braille` | rasteriser (see [Canvases](canvases.md)) |
| `width`, `height` | `DEFAULT_WIDTH`, `DEFAULT_HEIGHT` | size in characters |
| `width_auto`, `height_auto` | `false` | size to the terminal (`displaysize`) |
| `margin` | `3` | blank columns between canvas and labels |
| `padding` | `1` | blank rows/columns inside the frame |
| `min_width`, `min_height` | `5`, `2` | lower bounds for auto sizing |
| `border` | `BorderStyle::Solid` | frame style |
| `compact` / `compact_labels` | `false` | drop the frame / shorten tick labels |

### Scales and limits

| Field | Default | Meaning |
| --- | --- | --- |
| `xscale`, `yscale`, `zscale` | `Scale::Identity` | `Identity`, `Ln`, `Log2`, `Log10` |
| `xlim`, `ylim`, `zlim` | `{0, 0}` | `{0, 0}` means *automatic* |
| `xflip`, `yflip` | `false` | mirror an axis |
| `thousands_separator` | `' '` | digit grouping in tick labels |
| `unicode_exponent` | `true` | use `⁻¹²³` instead of `1e-3` |

### Labels and decoration

| Field | Default | Meaning |
| --- | --- | --- |
| `labels` | `true` | draw axis labels |
| `grid` | `true` | draw grid lines |
| `xticks`, `yticks` | `true` | draw tick labels |
| `colorbar` | `false` | draw a colorbar (colormapped plots) |
| `colorbar_border` | `BorderStyle::Solid` | colorbar frame |
| `colorbar_lim` | `{0, 1}` | colorbar range |
| `colormap` | `"viridis"` | see [Colormaps](colormaps.md) |
| `name` | `""` | legend entry for the implicit series |

## Series

A `Plot` owns a canvas and a list of drawing operations. Add data with the
`*_add` functions:

```cpp
Plot p = lineplot(x, s, nullptr, o);                   // canvas + axes
lineplot_add(p, x, s, nullptr, p.next_color(), "sin", 0, 0.05);
lineplot_add(p, x, c, nullptr, p.next_color(), "cos", 0, 0.05);
```

* `p.next_color()` returns the next colour of the colour cycle — the same
  sequence Julia's `:auto` uses.
* `head_tail` / `head_tail_frac` draw a dotted tail behind the series
  (`head_tail = 1` head, `2` tail, `3` both).
* Pass an explicit `ColorType` instead of `p.next_color()` to fix a colour.

`lineplot_add` also has a batch overload taking
`std::vector<std::vector<double>>` plus a colour per series.

Vertical and horizontal reference lines:

```cpp
vline_add(p, 0.0, nullptr, ansi_color(std::string_view("red")));
hline_add(p, 0.0, nullptr, ansi_color(std::string_view("red")));
```

## Labels and decorations

```cpp
p.label(Loc::R, "peak", ansi_color(std::string_view("yellow")));
p.label(Loc::TL, "first");
p.label(Loc::B, 3, "third from the bottom");
```

`Loc` is one of `TL, T, TR, BL, B, BR, L, R`. The integer overload places a
label on the *n*-th row of that edge.

## 3-D

Any plot can be projected. Set `projection` to `"ortho"` or `"persp"` and the
MVP matrix is built from `elevation`, `azimuth`, `zoom`, `near_`, `far_` and
`up`:

```cpp
o.projection = std::string("persp");
o.elevation  = 35.264389682754654;   // atand(inv(sqrt(2)))
o.azimuth    = 45.0;
o.zoom       = 1.2;
```

`surfaceplot`, `isosurface` and `lineplot`/`scatterplot` with a `z` vector all
honour it.

## Rendering and saving

```cpp
std::string s = show_plot(p, /*io_color=*/true);   // ANSI escapes
std::string t = show_plot(p, /*io_color=*/false);  // plain text
std::cout << s << '\n';

savefig(p, "plot.txt", true);    // writes show_plot(p, true) to disk
savefig(p, "plot.svg", true);    // vector: <text> runs plus <rect>/<line>
savefig(p, "plot.pdf", false);   // vector: base-14 Courier, no font embedding
```

`savefig` accepts `""`, `".txt"`, `".svg"` and `".pdf"`. `.png` throws — PNG
output needs a font rasterizer, which this port does not bundle. Any other
extension throws `std::invalid_argument` with Julia's message.

The vector backends do not re-implement the renderer: they run `show_plot(p,
true)` and parse the ANSI back into a per-cell colour grid, so an SVG or PDF
cannot drift from the text output. Braille dots, box-drawing rules and block
glyphs become geometry (rects and lines); everything else stays text. The PDF
uses base-14 Courier with WinAnsiEncoding, so non-ASCII labels are escaped
octally and render as Courier's approximation — the geometry is unaffected.

## Drawing on the canvas directly

For full control, build a `Canvas` and draw into it — see
[Canvases](canvases.md).

```cpp
Canvas c = make_canvas(CanvasKind::Braille, 12, 40, true, true,
                       0.0, 0.0, 1.0, 1.0, false, false,
                       Scale::Identity, Scale::Identity);
lines(c, 0.0, 0.5, 1.0, 0.5, ansi_color(std::string_view("red")), c.blend);
std::cout << show_graphics(c, true) << '\n';
```