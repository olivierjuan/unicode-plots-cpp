# Colormaps

Colormaps map a scalar to a colour. They are used by `heatmap`, `contourplot`,
`surfaceplot` (when `cmapped`) and by the colorbar.

## Built-in colormaps

| Name | Notes |
| --- | --- |
| `viridis` | default; perceptually uniform, colour-blind safe |
| `inferno` | dark → bright, high contrast |
| `plasma` | purple → yellow |
| `magma` | black → white through purple |
| `cividis` | blue → yellow, colour-vision-deficiency optimised |
| `grays` | linear grayscale |
| `jet` | classic rainbow |
| `jet1` | `jet` variant |

Select one per plot:

```cpp
Options o;
o.colormap  = "inferno";
o.colorbar  = true;
o.colorbar_lim = {0.0, 1.0};
```

`surfaceplot` takes the name on the args struct instead:

```cpp
SurfaceArgs s;
s.colormap = "viridis";
```

An unknown name falls back to `viridis`.

## The colorbar

`o.colorbar = true` draws a vertical bar annotated with the limits in
`o.colorbar_lim`, framed by `o.colorbar_border`.

```cpp
o.colorbar        = true;
o.colorbar_border = BorderStyle::Bold;
o.colorbar_lim    = {-1.0, 1.0};
```

## The ColorMap struct

For full control, build the map yourself. `callback` receives
`(z, minz, maxz)` and returns a `ColorType`:

```cpp
ColorMap cm;
cm.border = BorderStyle::Solid;
cm.bar    = true;
cm.lim    = {0.0, 1.0};
cm.callback = [](double z, double, double) {
    return ansi_color(std::array<int, 3>{255, 0, 0});
};

Plot p = ...;
p.cmap = cm;
```

`make_colormap(border, bar, lim, name)` builds the same thing from a name:

```cpp
p.cmap = make_colormap(BorderStyle::Solid, true, {0.0, 1.0}, "plasma");
```

## Colour representation

A `ColorType` is a `std::uint32_t`:

| Form | Encoding |
| --- | --- |
| 8-bit | `THRESHOLD + n`, `n` in `0..255` (`THRESHOLD == 256³`) |
| 24-bit | `r << 16 | g << 8 | b` |
| missing | `INVALID_COLOR` (`UINT32_MAX`) |

Construct one with `ansi_color`:

```cpp
ansi_color(std::string_view("red"));        // named
ansi_color(196);                            // 8-bit index
ansi_color(std::array<int, 3>{255, 0, 0});  // 0-255 components
ansi_color(std::array<double, 3>{1.0, 0, 0});  // 0-1 components
```

`colormode()` / `colormode(ColorMode::EightBit)` switch the terminal between
8-bit and 24-bit output; `colors256()` and `truecolors()` are shorthands.

See [Colors and text](colors.md) for the rest.