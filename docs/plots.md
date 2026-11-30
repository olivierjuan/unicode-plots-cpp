# Plots

Every constructor lives in `unicodeplots/interface.hpp` and returns a `Plot`.
All of them take a trailing `const Options&`; see the
[API reference](api.md#options) for the fields.

```cpp
using namespace unicodeplots;
```

## lineplot

```cpp
Plot lineplot(const std::vector<double>& x, const std::vector<double>& y,
              const std::vector<double>* z, const Options& o);

void lineplot_add(Plot& p, const std::vector<double>& x, const std::vector<double>& y,
                  const std::vector<double>* z, ColorType color,
                  const std::string& name, int head_tail, double head_tail_frac);

void lineplot_add(Plot& p, const std::vector<std::vector<double>>& x,
                  const std::vector<std::vector<double>>& y,
                  const std::vector<ColorType>& colors, const std::string& name);

void vline_add(Plot& p, double x, const std::vector<double>* y, ColorType color);
void hline_add(Plot& p, double y, const std::vector<double>* x, ColorType color);
```

`z` may be `nullptr` for 2-D. `head_tail` is `0` (none), `1` (head), `2`
(tail), `3` (both); `head_tail_frac` is the fraction of the series the dots
cover.

```cpp
Plot p = lineplot(x, s, nullptr, o);
lineplot_add(p, x, s, nullptr, p.next_color(), "sin", 0, 0.05);
```

Stair-stepped lines:

```cpp
auto [sx, sy] = compute_stair_lines(X, Y, /*post_style=*/false);
Plot p = lineplot(sx, sy, nullptr, o);
```

## scatterplot

```cpp
Plot scatterplot(const std::vector<double>& x, const std::vector<double>& y,
                 const std::vector<double>* z, const Options& o);
```

Markers are per-point annotations, so a scatter plot is built by drawing
points and then annotating them:

```cpp
Plot p = scatterplot(x, y, nullptr, o);
for (std::size_t i = 0; i < x.size(); ++i)
    annotate(p.can(), x[i], y[i], u8(marker_char(Marker::Circle)),
             p.next_color(), p.can().blend);
```

Marker names (as used by Julia's `marker = ...`): `circle`, `rect`, `diamond`,
`hexagon`, `cross`, `xcross`, `utriangle`, `dtriangle`, `rtriangle`,
`ltriangle`, `pentagon`, `star4`, `star5`, `star6`, `star8`, `vline`, `hline`,
`+`, `x`. Use `marker_from_name` to map a name to a `Marker`.

## barplot

```cpp
Plot barplot(const std::vector<std::string>& text,
             const std::vector<double>& heights, const Options& o);

void barplot_addrow(Plot& p, const std::vector<double>& heights,
                    const std::vector<ColorType>& colors);
```

Horizontal bars. `o.maximum` fixes the scale maximum; `o.color` sets the bar
colour when it is not `INVALID_COLOR`.

## histogram

```cpp
Plot histogram(const std::vector<double>& x, bool closed_right, bool vertical,
               bool stats, int nbins, const Options& o);
```

`closed_right` selects which bin edge is inclusive, `vertical` flips the
orientation, `stats` appends a mean/median/… column, `nbins = 0` lets the
implementation choose.

## boxplot

```cpp
Plot boxplot(const std::vector<std::string>& text,
             const std::vector<std::vector<double>>& data, const Options& o);

void boxplot_add(Plot& p, const std::vector<double>& d,
                 const std::string& name, ColorType color = INVALID_COLOR);
```

`o.series_colors` colours the boxes; otherwise `color` / the colour cycle is
used.

## densityplot

```cpp
Plot densityplot(const std::vector<double>& x, const std::vector<double>& y,
                 const Options& o);
```

2-D histogram smoothed onto a `Density` canvas.

## heatmap

```cpp
struct HeatmapArgs {
    std::vector<double> A;   // row-major nrow x ncol
    std::vector<double> rgb; // planar 3 x nrow x ncol, for RGB input
    int nrow = 0, ncol = 0;
    Lim zlim{0, 0};
    double yoffset = 0.0, xoffset = 0.0;
    std::optional<double> yfact, xfact;
    bool array = false;
};

Plot heatmap(const HeatmapArgs& a, const Options& o);
```

```cpp
HeatmapArgs a;
a.A = A;
a.nrow = nrow;
a.ncol = ncol;

Options o;
o.colormap = "viridis";
o.colorbar = true;
Plot p = heatmap(a, o);
```

## contourplot

```cpp
Plot contourplot(const std::vector<double>& x, const std::vector<double>& y,
                 const std::vector<double>& A, int nx, int ny, const Options& o,
                 double xstep = 0.0, double ystep = 0.0);
```

`A` is `nx * ny` row-major. `o.levels` sets the number of iso-lines;
`xstep`/`ystep` give the sampling step (0 = derive from the axes).

## surfaceplot

```cpp
struct SurfaceArgs {
    std::vector<double> x, y;  // meshgrid inputs (empty -> use A's axes)
    std::vector<double> A;     // m x n row-major, m = x.size(), n = y.size()
    int zscale_mode = 0;       // 0 = :aspect, 1 = :identity, 2 = explicit
    double zmin = 0.0, zmax = 1.0;
    bool cmapped = true;
    ColorType color = INVALID_COLOR;
    bool lines = false;
    std::string colormap;
};

Plot surfaceplot(const SurfaceArgs& s, const Options& o);
```

`zscale_mode`: `0` scales the z axis to the aspect ratio, `1` keeps it
identity, `2` uses `zmin`/`zmax`. `lines = true` draws the wireframe instead of
the shaded surface.

## isosurface

```cpp
Plot isosurface(const std::vector<double>& x, const std::vector<double>& y,
                const std::vector<double>& z, const std::vector<double>& V,
                int nx, int ny, int nz, const Options& o);
```

`V` is `nx * ny * nz` row-major with `i` fastest. Marching cubes;
`o.centroid` plots triangle centroids, `o.cull` hides back faces, `o.legacy`
selects the legacy lookup table.

## polarplot

```cpp
Plot polarplot(const std::vector<double>& theta, const std::vector<double>& r,
               const Options& o, bool degrees, int num_rad_lab,
               double ang_rad_lab, bool scatter);
```

`degrees` labels the angular axis in degrees, `num_rad_lab` is the number of
radial labels, `ang_rad_lab` their angular offset, `scatter` draws points
instead of a line.

## spy

```cpp
struct SpyData {
    int nrow = 0, ncol = 0;
    std::vector<int> rows, cols;
    std::vector<double> vals;
};

Plot spy(const SpyData& d, const Options& o, bool show_zeros);
```

Sparsity pattern of a matrix; `o.maxwidth` / `o.maxheight` cap the canvas.

## imageplot

```cpp
struct ImageData { int h, w; std::vector<std::uint8_t> rgb; };  // row-major RGB

Plot imageplot(const ImageData& img, const Options& o);
```

Encodes the image as `▀` cells with the upper pixel as foreground and the
lower one as background (XTermColors' `SmallBlocks` encoder), framed with
`border = :corners`. `o.width` / `o.height` cap the encoded grid in cells
(minimum 5, as in XTermColors); the image is repeatedly halved with a 2×2
average until it fits. A trailing odd row keeps only the upper pixel.

Julia's version delegates to `ImageInTerminal` (sixel when available); this
port always uses the half-block encoding, so no terminal protocol is needed.