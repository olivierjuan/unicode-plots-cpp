# API reference

All symbols live in `namespace unicodeplots` unless stated otherwise.

## `unicodeplots/common.hpp`

### Constants

```cpp
using ColorType   = std::uint32_t;
using UnicodeType = std::uint32_t;

inline constexpr ColorType THRESHOLD     = 256 * 256 * 256;
inline constexpr ColorType INVALID_COLOR = UINT32_MAX;
inline constexpr std::uint32_t BLANK          = 0x0020;
inline constexpr std::uint32_t BLANK_BRAILLE  = 0x2800;
inline constexpr std::uint32_t FULL_BRAILLE   = 0x28ff;
inline constexpr double Inf, Pi, NaN;
```

### Colours

```cpp
enum class ColorMode { EightBit = 8, TrueColor = 24 };

ColorMode colormode();
void colormode(ColorMode);
void colors256();
void truecolors();
bool use_lut();
void use_lut(bool);
const std::array<std::string_view, 6>& color_cycle();
void brightcolors();
void faintcolors();

ColorType ansi_color(ColorType);
ColorType ansi_color(std::nullptr_t);
ColorType ansi_color(int);                       // 0-255
ColorType ansi_color(std::string_view name);
ColorType ansi_color(std::array<int, 3>);        // 0-255
ColorType ansi_color(std::array<double, 3>);     // 0-1
ColorType ansi_4bit_to_8bit(std::uint8_t);
ColorType complement(ColorType);
std::uint8_t red(ColorType), grn(ColorType), blu(ColorType);
ColorType blend_colors(ColorType, ColorType);
std::uint32_t c256(double);
bool ignored_color(std::string_view);
```

### Text

```cpp
std::string superscript(std::string_view);
bool roundable(double);
std::string compact_repr(double);
std::string nice_repr(std::int64_t, bool unicode_exponent, char thousands_separator);
std::string nice_repr(double, bool unicode_exponent, char thousands_separator);
std::string no_ansi_escape(std::string_view);
std::size_t cell_len(std::string_view);
std::size_t utf8_len(std::string_view);
std::vector<char32_t> utf8_chars(std::string_view);
```

### Scales

```cpp
enum class Scale { Identity, Ln, Log2, Log10 };

Scale scale_callback(std::string_view name);
double scale_apply(Scale, double);
double scale_inverse(Scale, double);
std::optional<std::string_view> scale_base(Scale);
std::string transform_name(Scale, std::string_view basename = "");
```

### Limits

```cpp
using Lim = std::array<double, 2>;

double ceil_neg_log10(double);
double round_up_subtick(double, double m);
double round_down_subtick(double, double m);
double float_round_log10(double);
double float_round_log10(double, double m);
double floor_base(double, double b);
double ceil_base(double, double b);
Lim plotting_range_narrow(double xmin, double xmax);
bool is_auto(Lim);
Lim autolims(Lim);
Lim autolims(Lim, const std::vector<double>&);
Lim extend_limits(const std::vector<double>&, Lim, Scale = Scale::Identity);
```

### Defaults

```cpp
extern int DEFAULT_HEIGHT;
extern int DEFAULT_WIDTH;
extern double ASPECT_RATIO;
std::pair<int, int> default_size(std::optional<int> height, std::optional<int> width);
std::pair<int, int> out_stream_size(std::nullptr_t);
std::pair<int, int> out_stream_size(int rows, int cols);
```

### Markers and borders

```cpp
enum class Marker { Circle, Rect, Diamond, Hexagon, Cross, XCross, UTriangle,
                    DTriangle, RTriangle, LTriangle, Pentagon, Star4, Star5,
                    Star6, Star8, VLine, HLine, Plus, X };
std::string_view marker_name(Marker);
std::uint32_t marker_char(Marker);
std::optional<Marker> marker_from_name(std::string_view);

struct Border { std::uint32_t tl, tr, bl, br, t, l, b, r; };
enum class BorderStyle { Solid, Corners, Barplot, Bold, None, BNone, Dashed, Dotted, Ascii };
const Border& border(BorderStyle);
std::optional<BorderStyle> border_from_name(std::string_view);
```

### ANSI output

```cpp
void print_nocol(std::string& out, std::string_view s);
void print_color(std::string& out, ColorType color, std::string_view s,
                 std::optional<ColorType> bgcol = std::nullopt);
void print_nocol(std::string& out, bool io_color, bool nocol, std::string_view s);
void print_color(std::string& out, bool io_color, bool nocol, ColorType color,
                 std::string_view s, std::optional<ColorType> bgcol = std::nullopt);
```

## `unicodeplots/graphics.hpp`

```cpp
struct GraphicsArea {
    virtual std::pair<int, int> nrows_ncols() const = 0;
    virtual void preprocess();
    virtual void postprocess();
    virtual int print_height() const;
    virtual std::string print_row(int row, bool io_color, bool nocol) const = 0;
    virtual std::string print_border(bool io_color, bool nocol) const;
    virtual bool shown() const;
};

int nrows(const GraphicsArea&);
int ncols(const GraphicsArea&);
std::string show_graphics(GraphicsArea&, bool io_color);
std::string print_graphics(GraphicsArea&, bool io_color);

struct BarplotGraphics : GraphicsArea {
    std::vector<double> bars;
    std::vector<ColorType> colors;
    int char_width = 10;
    double maximum = -Inf;
    std::vector<char32_t> symbols{char32_t(0x25A0)};
    Scale xscale = Scale::Identity;
    void addrow(double bar, ColorType color);
    void addrow(const std::vector<double>&, const std::vector<ColorType>&);
    std::string formatter(double) const;
};

struct FiveNumberSummary {
    double minimum, lower_quartile, median, upper_quartile, maximum;
};

struct BoxplotGraphics : GraphicsArea {
    std::vector<FiveNumberSummary> data;
    std::vector<ColorType> colors;
    int char_width = 10;
    double min_x = 0, max_x = 0;
    void addseries(const std::vector<double>&);
};

struct ImageGraphics : GraphicsArea {
    int encoded_h = 0, encoded_w = 0;
    std::vector<std::vector<char32_t>> chars;
    std::vector<std::vector<ColorType>> fgcols, bgcols;
};

double percentile(std::vector<double> v, double p);
```

## `unicodeplots/canvas.hpp`

```cpp
enum class CanvasKind { Braille, Block, Ascii, Dot, Density, Heatmap, Octant };
enum class HAlign { Left, Center, Right };
enum class VAlign { Top, Center, Bottom };

struct Canvas : GraphicsArea {
    CanvasKind kind;
    int char_height, char_width, pixel_height, pixel_width;
    bool visible, blend, yflip, xflip;
    double origin_y, origin_x, height, width;
    Scale yscale, xscale;
    std::vector<std::uint32_t> grid;
    std::vector<ColorType> colors;
    std::uint32_t min_max_lo, min_max_hi;
    std::function<double(double)> dscale;
    double max_density;

    std::size_t idx(int row, int col) const;
    std::uint32_t at(int row, int col) const;
    ColorType color_at(int row, int col) const;
    int nrows() const;
    int ncols() const;
    std::pair<int, int> pixel_size() const;
    std::string print_row(int row, bool io_color, bool nocol) const;

    double y_to_pixel(double) const;
    double x_to_pixel(double) const;
    double scale_y_to_pixel(double) const;
    double scale_x_to_pixel(double) const;
    bool valid_y(double) const;
    bool valid_x(double) const;
    bool valid_y_pixel(int) const;
    bool valid_x_pixel(int) const;
};

Canvas make_canvas(CanvasKind, int char_height, int char_width, bool blend,
                   bool visible, double origin_y, double origin_x,
                   double height, double width, bool yflip, bool xflip,
                   Scale yscale, Scale xscale,
                   double dscale_min_density = -Inf);

char32_t blank(const Canvas&);
std::pair<int, int> pixel_size(const Canvas&);
int nrows(const Canvas&);
int ncols(const Canvas&);

void lines(Canvas&, double x1, double y1, double x2, double y2,
           ColorType color, bool blend,
           std::optional<double> v2 = std::nullopt,
           const std::function<ColorType(double)>& col_cb = {});
void lines(Canvas&, double x1, double y1, double x2, double y2, double v1,
           bool blend, double v2, const std::function<ColorType(double)>& col_cb);
void lines(Canvas&, const std::vector<double>& X, const std::vector<double>& Y,
           const std::vector<double>* Z, ColorType color, bool blend);
void points(Canvas&, const std::vector<double>& X, const std::vector<double>& Y,
            ColorType color, bool blend);
void points(Canvas&, const std::vector<double>& X, const std::vector<double>& Y,
            const std::vector<ColorType>& color, const std::vector<bool>& blend);
void pixel(Canvas&, int px, int py, ColorType color, bool blend);
void annotate(Canvas&, double x, double y, const std::string& text,
              ColorType color, bool blend);
void annotate(Canvas&, double x, double y, const std::string& text,
              ColorType color, bool blend, HAlign, VAlign);
```

## `unicodeplots/plot.hpp`

```cpp
struct ColorMap {
    BorderStyle border = BorderStyle::Solid;
    bool bar = false;
    Lim lim{0.0, 1.0};
    std::function<ColorType(double z, double minz, double maxz)> callback;
};

ColorMap make_colormap(BorderStyle border, bool bar, Lim lim,
                       const std::string& colormap);

enum class Loc { TL, T, TR, BL, B, BR, L, R };

struct Plot {
    std::unique_ptr<GraphicsArea> graphics;
    Canvas* canvas;                       // non-owning
    MVP projection;
    int autocolor, series;
    std::string title, xlabel, ylabel, zlabel;
    int margin = 3, padding = 1;
    bool unicode_exponent = true, compact_labels = false, compact = false;
    bool labels = true;
    char thousands_separator = ' ';
    BorderStyle border = BorderStyle::Solid;
    std::map<int, std::string> labels_left, labels_right;
    std::map<int, ColorType> colors_left, colors_right;
    std::map<int, std::string> decorations;
    std::map<int, ColorType> colors_deco;
    ColorMap cmap;

    static Plot from_graphics(std::unique_ptr<GraphicsArea>, BorderStyle,
                              bool compact_labels, bool compact, bool labels,
                              const std::string& title, const std::string& xlabel,
                              const std::string& ylabel, const std::string& zlabel,
                              int margin, int padding, bool unicode_exponent,
                              char thousands_separator, bool colorbar,
                              BorderStyle colorbar_border, Lim colorbar_lim,
                              const std::string& colormap, MVP mvp);

    void label(Loc, const std::string& value, ColorType color);
    void label(Loc, int row, const std::string& value, ColorType color);
    void label(Loc, const std::string& value);
    void label(Loc, int row, const std::string& value);
    ColorType next_color();

    void lines(double x1, double y1, double x2, double y2, ColorType, bool blend);
    void lines(double x1, double y1, double x2, double y2, ColorType);
    void lines(const std::vector<double>& X, const std::vector<double>& Y,
               const std::vector<double>* Z, ColorType);
    void lines(double x1, double y1, double x2, double y2, double v1, bool blend,
               double v2, const std::function<ColorType(double)>& cb);
    void points(const std::vector<double>& X, const std::vector<double>& Y,
                ColorType, bool blend);
    void points(const std::vector<double>& X, const std::vector<double>& Y,
                const std::vector<ColorType>&, const std::vector<bool>&);
    void points3(const std::vector<double>& X, const std::vector<double>& Y,
                 const std::vector<double>& Z,
                 const std::vector<ColorType>&, const std::vector<bool>&);
    void pixel(int px, int py, ColorType, bool blend);
    void annotate(double x, double y, const std::string& text, ColorType, bool blend);
    void annotate(double x, double y, const std::string& text, ColorType, bool blend,
                  HAlign, VAlign);
    Canvas& can();
    const Canvas& can() const;
};

Plot make_plot(const std::vector<double>& x, const std::vector<double>& y,
               const std::vector<double>* z, const Options& o);
std::pair<std::string, std::string> axis_label(const MVP&, const std::vector<double>&,
                                               Lim, Scale, bool flip,
                                               bool unicode_exponent,
                                               char thousands_separator);
std::pair<int, int> plot_size(int height, bool height_auto, int width, bool width_auto,
                              const std::string& ylabel, const std::string& title,
                              int margin, int padding, bool compact_labels,
                              int max_width_ylims_labels);
std::string show_plot(Plot&, bool io_color);
void savefig(Plot&, const std::string& filename, bool color);
```

## `unicodeplots/vector.hpp`

```cpp
struct VectorOptions {
    int cell_width = 10, cell_height = 20, margin = 10;
    bool color = true;
    std::string font_family = "DejaVu Sans Mono, Liberation Mono, monospace";
    double font_scale = 0.8;
};
struct VectorCell { char32_t glyph; ColorType fg, bg; };
using VectorGrid = std::vector<std::vector<VectorCell>>;
enum class VectorOpKind { Rect, Line, Text };
struct VectorOp { VectorOpKind kind; double x, y, w, h; ColorType color; std::string text; };

VectorGrid vector_cells(Plot&);
std::vector<VectorOp> vector_ops(const VectorGrid&, const VectorOptions&);
std::string to_svg(Plot&, const VectorOptions& = {});
std::string to_pdf(Plot&, const VectorOptions& = {});
bool vector_rgb(ColorType, int& r, int& g, int& b);
```

`vector_cells` is `show_plot(p, true)` parsed back into a colour grid;
`vector_ops` classifies each cell (braille dots, box rules and blocks become
geometry, the rest stays text); `to_svg`/`to_pdf` serialise that op list.
`vector_rgb` resolves a `ColorType` (24-bit or `THRESHOLD + n` palette index)
to 0-255 components, `false` for `INVALID_COLOR`.

## `unicodeplots/options.hpp`

```cpp
struct Options {
    CanvasKind canvas = CanvasKind::Braille;
    std::string title, xlabel, ylabel, zlabel;
    Scale xscale = Scale::Identity, yscale = Scale::Identity;
    int height = DEFAULT_HEIGHT, width = DEFAULT_WIDTH;
    bool height_auto = false, width_auto = false;
    BorderStyle border = BorderStyle::Solid;
    bool compact_labels = false, compact = false, blend = true;
    Lim xlim{0, 0}, ylim{0, 0};
    int margin = 3, padding = 1;
    bool labels = true, unicode_exponent = true;
    char thousands_separator = ' ';
    bool colorbar = false;
    BorderStyle colorbar_border = BorderStyle::Solid;
    Lim colorbar_lim{0, 1};
    std::string colormap = "viridis";
    bool grid = true, yticks = true, xticks = true;
    int min_height = 2, min_width = 5;
    bool yflip = false, xflip = false;
    std::optional<std::string> projection;   // nullopt -> 2-D
    double elevation = 35.264389682754654, azimuth = 45.0;
    bool axes3d = true;
    double near_ = 1.0, far_ = 100.0, zoom = 1.0;
    std::string up = "z";
    bool centroid = true, cull = false, legacy = false;
    std::vector<char32_t> symbols{char32_t(0x25A0)};
    bool symbols_given = false;
    std::string name;
    Scale zscale = Scale::Identity;
    Lim zlim{0, 0};
    bool visible = true;
    bool border_given = false, colorbar_given = false;
    bool height_set = false, width_set = false;
    bool fix_ar = false;
    int levels = 3;
    ColorType color = INVALID_COLOR;
    std::vector<ColorType> series_colors;
    std::vector<std::string> markers;
    double maximum = -Inf;
    int maxwidth = 0, maxheight = 0;
    Lim rlim{0, 0};
    std::optional<double> canvas_height, canvas_width;
    Scale dscale = Scale::Identity;
};
```

The `*_given` / `*_set` flags record whether the user passed a value; the
constructors use them to decide whether to override a default.

## `unicodeplots/volume.hpp`

```cpp
using Mat4 = std::array<double, 16>;   // row-major

Mat4 mat_identity();
Mat4 mat_mul(const Mat4&, const Mat4&);
Mat4 lookat(const std::array<double, 3>& eye, const std::array<double, 3>& target,
            const std::array<double, 3>& up_vector,
            std::array<double, 3>* out_dir = nullptr);
Mat4 frustum(double l, double r, double b, double t, double n, double f);
Mat4 ortho(double l, double r, double b, double t, double n, double f);

struct CenterInfo {
    std::array<double, 3> ctr, mini, maxi, len;
    double diag;
};
CenterInfo ctr_len_diag(const std::vector<double>& x, const std::vector<double>& y,
                        const std::vector<double>& z);

struct MVP {
    bool enabled = false, ortho = true;
    double dist = 0;
    Mat4 mvp_mat, mvp_ortho_mat, mvp_persp_mat;
    std::array<double, 3> view_dir{0, 0, 0};

    static MVP disabled();
    static MVP create(double xmin, double xmax, double ymin, double ymax,
                      double zmin, double zmax, const std::string& projection,
                      double elevation, double azimuth, double zoom,
                      double near_, double far_, const std::string& up);
    std::pair<double, double> apply(double x, double y, double z) const;
    std::pair<double, double> apply_ortho(double x, double y, double z) const;
};
```

## `unicodeplots/interface.hpp`

See [Plots](plots.md) for the signatures and semantics of `barplot`,
`barplot_addrow`, `histogram`, `lineplot`, `lineplot_add`, `vline_add`,
`hline_add`, `compute_stair_lines`, `scatterplot`, `boxplot`, `boxplot_add`,
`densityplot`, `polarplot`, `spy`, `canvas_dims`, `heatmap`, `surfaceplot`,
`contourplot`, `isosurface` and `imageplot_unavailable`.

```cpp
struct SpyData { int nrow, ncol; std::vector<int> rows, cols; std::vector<double> vals; };
struct DimRes { int height, width, max_height, max_width; };
DimRes canvas_dims(CanvasKind, int nrow, int ncol, int max_height, int max_width,
                   double height, double width, int margin, int padding, bool fix_ar,
                   int extra_rows = 0, int extra_cols = 0);
```