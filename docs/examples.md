# Examples

Every program in `examples/` is built as `example_<name>` and links only
`unicodeplots_core`.

```bash
cmake -S . -B build
cmake --build build --config Release
./build/Release/example_lineplot
```

| Program | Shows |
| --- | --- |
| [`lineplot`](#lineplot) | two series over a shared x axis, with legend entries, title and axis labels |
| [`scatterplot`](#scatterplot) | per-point marker annotations, two colours, and right-side legend |
| [`barplot`](#barplot) | horizontal bars with data labels, appended one row at a time |
| [`histogram`](#histogram) | binned continuous sample with an optional statistics column |
| [`boxplot`](#boxplot) | multiple distributions displayed side by side |
| [`densityplot`](#densityplot) | 2-D density of a correlated gaussian cloud smoothed on a Density canvas |
| [`heatmap`](#heatmap) | 2-D matrix rendered as coloured cells with a colorbar and viridis colormap |
| [`contourplot`](#contourplot) | iso-lines of a 2-D scalar field with levels and a colorbar |
| [`surfaceplot`](#surfaceplot) | 3-D surface with a perspective projection and height colormap |
| [`isosurface`](#isosurface) | marching cubes over a 3-D scalar volume with back-face culling |
| [`polarplot`](#polarplot) | theta/r data on a polar grid with degree labels |
| [`spy`](#spy) | sparsity pattern of a sparse matrix showing positive and negative entries |
| [`imageplot`](#imageplot) | RGB image rendered using half-block characters in a corners border |
| [`canvas_braille`](#canvas_braille) | drawing straight onto a Braille Canvas without a Plot |
| [`savefig`](#savefig) | writing a plot to disk as text, svg or pdf |

## `examples/example_util.hpp`

Shared helpers, so each program stays short:

```cpp
namespace ex {
std::vector<double> linspace(double a, double b, int n);
std::vector<double> colon(double a, double step, double b);
void show(unicodeplots::Plot& p);   // std::cout << show_plot(p, true) << '\n'
}
```

## A minimal program

```cpp
#include <cmath>
#include <iostream>
#include <vector>

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    std::vector<double> x, y;
    for (int i = 0; i <= 120; ++i) {
        const double t = i / 60.0 * Pi;
        x.push_back(t);
        y.push_back(std::sin(t));
    }

    Options o;
    o.title = "sin(x)";

    Plot p = lineplot(x, y, nullptr, o);
    lineplot_add(p, x, y, nullptr, p.next_color(), "sin", 0, 0.05);

    std::cout << show_plot(p, true) << '\n';
}
```

Output:

```
      ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀sin(x)⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
      ┌────────────────────────────────────────┐
    1 │⠀⠀⠀⠀⠀⠀⡰⠊⠉⠉⠓⢆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ sin
      │⠀⠀⠀⠀⢀⠎⠀⠀⠀⠀⠀⠈⠱⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│
      │⠀⠀⠀⢀⠇⠀⠀⠀⠀⠀⠀⠀⠀⠑⡄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│
      │⠀⠀⢀⠎⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢱⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│
      │⠀⢀⡎⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢳⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│
      │⠀⡜⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│
      │⡰⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⢆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│
      │⠧⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠼⡤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⢤⠤⠤⠤⠤│
      │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠱⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⠇⠀⠀⠀⠀│
      │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢣⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡎⠀⠀⠀⠀⠀│
      │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⢇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡼⠀⠀⠀⠀⠀⠀│
      │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠘⣄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡰⠁⠀⠀⠀⠀⠀⠀│
      │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀��⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⡆⠀⠀⠀⠀⠀⠀⠀⠀⡰⠁⠀⠀⠀⠀⠀⠀⠀│
      │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⢆⠀⠀⠀⠀⠀⢀⡰⠁⠀⠀⠀⠀⠀⠀⠀⠀│
   -1 │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠱⢄⣀⣀⡤⠎⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│
      └────────────────────────────────────────┘
      ⠀0⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀7⠀
```

## lineplot

```cpp
// lineplot: two series over a shared x axis, with a legend.
#include <cmath>
#include <cstddef>
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    Options o;
    o.title = "lineplot";
    o.xlabel = "x";
    o.ylabel = "y";

    const std::vector<double> x = ex::linspace(0.0, 2.0 * Pi, 121);
    std::vector<double> s(x.size()), c(x.size());
    for (std::size_t i = 0; i < x.size(); ++i) {
        s[i] = std::sin(x[i]);
        c[i] = std::cos(x[i]);
    }

    // The first call builds the canvas and the axes; `lineplot_add` draws.
    Plot p = lineplot(x, s, nullptr, o);
    lineplot_add(p, x, s, nullptr, p.next_color(), "sin(x)", 0, 0.05);
    lineplot_add(p, x, c, nullptr, p.next_color(), "cos(x)", 0, 0.05);

    ex::show(p);
    return 0;
}
```

Output:

```
        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀lineplot⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀       
        ┌────────────────────────────────────────┐       
      1 │⠉⠓⢆⠀⠀⠀⡰⠊⠉⠉⠓⢆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡰⠊⠉⠀⠀⠀⠀│ sin(x)
        │⠀⠀⠈⠱⣀⠎⠀⠀⠀⠀⠀⠈⠱⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⠎⠀⠀⠀⠀⠀⠀⠀│ cos(x)
        │⠀⠀⠀⢀⠗⡄⠀⠀⠀⠀⠀⠀⠀⠑⡄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⠇⠀⠀⠀⠀⠀⠀⠀⠀│       
        │⠀⠀⢀⠎⠀⢱⠀⠀⠀⠀⠀⠀⠀⠀⠱⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⠏⠀⠀⠀⠀⠀⠀⠀⠀⠀│       
        │⠀⢀⡎⠀⠀⠀⢳⠀⠀⠀⠀⠀⠀⠀⠀⢳⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⡎⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│       
        │⠀⡜⠀⠀⠀⠀⠀⢇⠀⠀⠀⠀⠀⠀⠀⠀⢇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡜⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│       
        │⡰⠁⠀⠀⠀⠀⠀⠈⢆⠀⠀⠀⠀⠀⠀⠀⠈⢆⠀⠀⠀⠀⠀⠀⠀⠀⠀⡰⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│       
   y    │⠧⠤⠤⠤⠤⠤⠤⠤⠼⡤⠤⠤⠤⠤⠤⠤⠤⠼⡤⠤⠤⠤⠤⠤⠤⠤⢤⠧⠤⠤⠤⠤⠤⠤⠤⢤⠤⠤⠤⠤│       
        │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠱⡀⠀⠀⠀⠀⠀⠀⠀⠱⡀⠀⠀⠀⠀⠀⢀⠎⠀⠀⠀⠀⠀⠀⠀⢀⠇⠀⠀⠀⠀│       
        │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢣⠀⠀⠀⠀⠀⠀⠀⠀⢣⠀⠀⠀⠀⠀⡎⠀⠀⠀⠀⠀⠀⠀⠀⡎⠀⠀⠀⠀⠀│       
        │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⢇⠀⠀⠀⠀⠀⠀⠀⠈⢇⠀⠀⠀⡼⠀⠀⠀⠀⠀⠀⠀⠀⡼⠀⠀⠀⠀⠀⠀│       
        │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⣆⠀⠀⠀⠀⠀⠀⠀⠈⣆⠀⡰⠁⠀⠀⠀⠀⠀⠀⠀⡰⠁⠀⠀⠀⠀⠀⠀│       
        │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⡆⠀⠀⠀⠀⠀⠀⠀⠈⡶⠁⠀⠀⠀⠀⠀⠀⠀⡰⠁⠀⠀⠀⠀⠀⠀⠀│       
        │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⢆⠀⠀⠀⠀⠀⢀⡰⠉⢆⠀⠀⠀⠀⠀⢀⡰⠁⠀⠀⠀⠀⠀⠀⠀⠀│       
     -1 │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠱⢄⣀⣀⡤⠎⠀⠀⠀⠱⢄⣀⣀⡤⠎⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│       
        └────────────────────────────────────────┘       
        ⠀0⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀7⠀       
        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀x⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
```

*See [Plots: lineplot](plots.md#lineplot) for the API reference.*

## scatterplot

```cpp
// scatterplot: markers, per-point colours and a marker legend.
#include <cmath>
#include <cstddef>
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    Options o;
    o.title = "scatterplot";
    o.border = BorderStyle::Solid;
    o.width = 60;

    // Two series; `markers` cycles over the names it is given.
    const std::vector<double> x = ex::linspace(0.0, 4.0 * Pi, 41);
    std::vector<double> a(x.size()), b(x.size());
    for (std::size_t i = 0; i < x.size(); ++i) {
        a[i] = std::sin(x[i]);
        b[i] = std::cos(x[i]) * 0.5;
    }

    Plot p = scatterplot(x, a, nullptr, o);
    p.label(Loc::R, "sin", ansi_color(std::string_view("red")));
    for (std::size_t i = 0; i < x.size(); ++i) {
        annotate(p.can(), x[i], a[i], u8(marker_char(Marker::Circle)),
                 ansi_color(std::string_view("red")), p.can().blend);
    }
    p.label(Loc::R, "cos/2", ansi_color(std::string_view("blue")));
    for (std::size_t i = 0; i < x.size(); ++i) {
        annotate(p.can(), x[i], b[i], u8(marker_char(Marker::Diamond)),
                 ansi_color(std::string_view("blue")), p.can().blend);
    }

    ex::show(p);
    return 0;
}
```

Output:

```
      ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀scatterplot⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀      
      ┌────────────────────────────────────────────────────────────┐      
    1 │⠀⠀⠀⚬⚬⚬⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⚬⚬⚬⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ sin  
      │⠀⠀⚬⠀⠀⠀⚬⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⚬⠀⠀⠀⚬⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ cos/2
      │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│      
      │◇⚬⠀⠀⠀⠀⠀⚬⠀⠀⠀⠀⠀⠀⠀⠀⠀◇◇◇⚬⠀⠀⠀⠀⠀⚬⠀⠀⠀⠀⠀⠀⠀⠀⠀◇◇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│      
      │⠀◇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀◇⠀⠀⠀◇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀◇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│      
      │⚬⠀◇⠀⠀⠀⠀⠀⚬⠀⠀⠀⠀⠀⠀⠀◇⠀⠀⚬⠀◇⠀⠀⠀⠀⠀⚬⠀⠀⠀⠀⠀⠀◇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│      
      │⠀⠀⠀◇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀◇⠀⠀⠀⠀⠀⠀◇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀◇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│      
      │⚬⠤⠤⠤◇⠤⠤⠤⠤⚬⠤⠤⠤⠤◇⠤⠤⠤⚬⠤⠤⠤⠤◇⠤⠤⠤⠤⚬⠤⠤⠤◇⠤⠤⠤⠤⚬⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤│      
      │⠀⠀⠀⠀⠀◇⠀⠀⠀⠀⠀⠀⠀◇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀◇⠀⠀⠀⠀⠀⠀⠀◇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│      
      │⠀⠀⠀⠀⠀⠀◇⠀⠀⠀⚬⠀◇⠀⠀⠀⠀⚬⠀⠀⠀⠀⠀⠀⠀◇⠀⠀⠀⚬⠀◇⠀⠀⠀⠀⚬⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│      
      │⠀⠀⠀⠀⠀⠀⠀◇⠀⠀⠀◇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀◇⠀⠀⠀◇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│      
      │⠀⠀⠀⠀⠀⠀⠀⠀◇◇◇⚬⠀⠀⠀⠀⚬⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀◇◇◇⚬⠀⠀⠀⠀⚬⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│      
      │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│      
      │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⚬⠀⠀⠀⚬⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⚬⠀⠀⚬⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│      
   -1 │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⚬⚬⚬⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⚬⚬⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│      
      └────────────────────────────────────────────────────────────┘      
      ⠀0⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀20⠀
```

*See [Plots: scatterplot](plots.md#scatterplot) for the API reference.*

## barplot

```cpp
// barplot: horizontal bars, appended one row at a time.
#include <string>
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    Options o;
    o.title = "barplot";
    o.xlim = {0.0, 1.0};
    o.color = ansi_color(std::string_view("blue"));

    const std::vector<std::string> names = {"alpha", "beta", "gamma", "delta"};
    const std::vector<double> values = {0.1, 0.5, 0.9, 0.3};

    Plot p = barplot(names, values, o);
    ex::show(p);

    // `barplot!(p, heights, colors)` appends more rows.
    barplot_addrow(p, {0.7, 0.2}, {ansi_color(std::string_view("red")),
                                   ansi_color(std::string_view("green"))});
    ex::show(p);
    return 0;
}
```

Output:

```
                           barplot                  
         ┌                                        ┐ 
   alpha ┤■■■■ 0.1                                  
    beta ┤■■■■■■■■■■■■■■■■■■■ 0.5                   
   gamma ┤■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■ 0.9   
   delta ┤■■■■■■■■■■■■ 0.3                          
         └                                        ┘ 
                           barplot                  
         ┌                                        ┐ 
   alpha ┤■■■■ 0.1                                  
    beta ┤■■■■■■■■■■■■■■■■■■■ 0.5                   
   gamma ┤■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■ 0.9   
   delta ┤■■■■■■■■■■■■ 0.3                          
         ┤■■■■■■■■■■■■■■■■■■■■■■■■■■■ 0.7           
         ┤■■■■■■■■ 0.2                              
         └                                        ┘
```

*See [Plots: barplot](plots.md#barplot) for the API reference.*

## histogram

```cpp
// histogram: binned sample, optional statistics column.
#include <cmath>
#include <cstddef>
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    Options o;
    o.title = "histogram";
    o.xlabel = "value";

    // Deterministic pseudo-normal sample (Box-Muller).
    std::vector<double> sample;
    unsigned long long state = 88172645463325252ULL;
    auto next = [&state]() {
        state ^= state << 13;
        state ^= state >> 7;
        state ^= state << 17;
        return double(state >> 11) / double(1ULL << 53);
    };
    for (int i = 0; i < 2000; ++i) {
        const double u1 = next(), u2 = next();
        sample.push_back(std::sqrt(-2.0 * std::log(u1 + 1e-300)) *
                         std::cos(2.0 * Pi * u2));
    }

    // histogram(x; closed = :right, vertical = false, stats = true, nbins = 0)
    Plot p = histogram(sample, /*closed_right=*/false, /*vertical=*/false,
                       /*stats=*/true, /*nbins=*/0, o);
    ex::show(p);
    return 0;
}
```

Output:

```
                                 histogram                 
                ┌                                        ┐ 
   [-3.5, -3.0) ┤▎ 2                                       
   [-3.0, -2.5) ┤▍ 4                                       
   [-2.5, -2.0) ┤██▍ 26                                    
   [-2.0, -1.5) ┤███████▋ 87                               
   [-1.5, -1.0) ┤██████████████▊ 170                       
   [-1.0, -0.5) ┤██████████████████████████▌ 303           
   [-0.5,  0.0) ┤████████████████████████████████▊ 375     
   [ 0.0,  0.5) ┤███████████████████████████████████  399  
   [ 0.5,  1.0) ┤█████████████████████████▎ 287            
   [ 1.0,  1.5) ┤██████████████████▌ 211                   
   [ 1.5,  2.0) ┤███████▉ 91                               
   [ 2.0,  2.5) ┤██▊ 33                                    
   [ 2.5,  3.0) ┤▊ 10                                      
   [ 3.0,  3.5) ┤▎ 2                                       
                └                                        ┘ 
                                   value
```

*See [Plots: histogram](plots.md#histogram) for the API reference.*

## boxplot

```cpp
// boxplot: several distributions side by side.
#include <cmath>
#include <string>
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    Options o;
    o.title = "boxplot";
    o.xlim = {-4.0, 4.0};

    std::vector<std::vector<double>> data(3);
    for (int s = 0; s < 3; ++s)
        for (int i = 0; i < 50; ++i)
            data[std::size_t(s)].push_back(std::sin(0.7 * i + s) + 0.1 * std::cos(3.1 * i));

    Plot p = boxplot({"series1", "series2", "series3"}, data, o);
    ex::show(p);
    return 0;
}
```

Output:

```
                             boxplot                  
           ┌                                        ┐ 
                          ╷ ┌───┬──┐╷                 
   series1                ├─┤   │  ├┤                 
                          ╵ └───┴──┘╵                 
                          ╷ ┌──┬───┐╷                 
   series2                ├─┤  │   ├┤                 
                          ╵ └──┴───┘╵                 
                          ╷┌───┬──┐ ╷                 
   series3                ├┤   │  ├─┤                 
                          ╵└───┴──┘ ╵                 
           └                                        ┘ 
            -4                 0                   4
```

*See [Plots: boxplot](plots.md#boxplot) for the API reference.*

## densityplot

```cpp
// densityplot: 2-D histogram smoothed onto a density canvas.
#include <cmath>
#include <cstddef>
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    Options o;
    o.title = "densityplot";

    // Correlated gaussian cloud, deterministic.
    std::vector<double> x, y;
    unsigned long long state = 20240917ULL;
    auto next = [&state]() {
        state ^= state << 13;
        state ^= state >> 7;
        state ^= state << 17;
        return double(state >> 11) / double(1ULL << 53);
    };
    for (int i = 0; i < 5000; ++i) {
        const double u1 = next(), u2 = next();
        const double r = std::sqrt(-2.0 * std::log(u1 + 1e-300));
        const double a = std::cos(2.0 * Pi * u2), b = std::sin(2.0 * Pi * u2);
        x.push_back(r * a);
        y.push_back(0.5 * r * a + 0.866 * r * b);
    }

    Plot p = densityplot(x, y, o);
    ex::show(p);
    return 0;
}
```

Output:

```
                      densityplot                
      ┌────────────────────────────────────────┐ 
    4 │                                        │ 
      │                                        │ 
      │                                        │ 
      │                       ░    ░           │ 
      │                  ░░░░░░░░░░            │ 
      │                ░░░░▒▒▒░▒▒░░░           │ 
      │             ░░░░▒▓▓█▓▓▒▒▒▒░░░          │ 
      │            ░░▒▒▓▓▓█▓█▓▒░░░░░           │ 
      │          ░░░▒▒▒▒▒█▓▓▓▓▒░░░░            │ 
      │         ░░░░░▒▒▒▒▒▒░░░░░               │ 
      │            ░░░░░░░░░░                  │ 
      │               ░                        │ 
      │                                        │ 
      │                                        │ 
   -4 │                                        │ 
      └────────────────────────────────────────┘ 
       -4                                     4
```

*See [Plots: densityplot](plots.md#densityplot) for the API reference.*

## heatmap

```cpp
// heatmap: a matrix rendered as coloured cells, with a colorbar.
#include <cmath>
#include <cstddef>
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    constexpr int nrow = 24, ncol = 32;

    HeatmapArgs a;
    a.A.resize(std::size_t(nrow) * std::size_t(ncol));
    a.nrow = nrow;
    a.ncol = ncol;
    for (int i = 0; i < nrow; ++i)
        for (int j = 0; j < ncol; ++j)
            a.A[std::size_t(i) * std::size_t(ncol) + std::size_t(j)] =
                std::sin(0.3 * i) * std::cos(0.2 * j) + 0.05 * (i - j);

    Options o;
    o.title = "heatmap";
    o.colormap = "viridis";
    o.colorbar = true;

    Plot p = heatmap(a, o);
    ex::show(p);
    return 0;
}
```

Output:

```
                    heatmap                  
      ┌────────────────────────────────┐  2  
   24 │▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄│ ┌──┐
      │▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄│ │▄▄│
      │▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄│ │▄▄│
      │▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄│ │▄▄│
      │▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄│ │▄▄│
      │▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄│ │▄▄│
      │▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄│ │▄▄│
      │▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄│ │▄▄│
      │▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄│ │▄▄│
      │▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄│ │▄▄│
      │▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄│ │▄▄│
    1 │▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄│ └──┘
      └────────────────────────────────┘ -2  
       1                             32
```

*See [Plots: heatmap](plots.md#heatmap) for the API reference.*

## contourplot

```cpp
// contourplot: iso-lines of a 2-D field.
#include <cmath>
#include <cstddef>
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    const std::vector<double> x = ex::linspace(-2.0, 2.0, 41);
    const std::vector<double> y = ex::linspace(-2.0, 2.0, 41);
    const int n = int(x.size());

    std::vector<double> A(std::size_t(n) * std::size_t(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            A[std::size_t(i) * std::size_t(n) + std::size_t(j)] =
                std::sin(2.0 * x[std::size_t(i)]) * std::cos(2.0 * y[std::size_t(j)]);

    Options o;
    o.title = "contourplot";
    o.levels = 4;
    o.colormap = "inferno";
    o.colorbar = true;

    Plot p = contourplot(x, y, A, n, n, o, 0.1, 0.1);
    ex::show(p);
    return 0;
}
```

Output:

```
      ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀contourplot⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀     
      ┌────────────────────────────────────────┐  1  
    2 │⠀⠉⠑⠒⠒⠒⠊⠉⠀⡠⠞⠀⠀⠘⠤⣀⠈⠉⠒⠒⠒⠒⠊⠁⢀⡤⠎⠀⠀⠳⢄⡀⠉⠉⠒⠒⠒⠒⠉⠀│ ┌──┐
      │⠉⠉⠉⣉⣉⡉⠉⠉⠉⠀⠀⠀⠀⠀⠀⠀⠉⠉⠉⣉⣉⡉⠉⠉⠁⠀⠀⠀⠀⠀⠀⠈⠉⠉⠉⣉⣉⠉⠉⠉│ │▄▄│
      │⠉⢉⣉⣁⣀⣈⣉⠉⠉⠒⢄⠀⠀⢠⠔⠋⠉⢉⣉⣀⣀⣈⡉⠉⠉⠲⡄⠀⠀⡠⠔⠋⠉⣉⣉⣀⣀⣉⡉⠉│ │▄▄│
      │⡔⠁⠀⠀⠀⠀⠀⠑⢆⠀⠘⡄⠀⡎⠀⢀⠖⠁⠀⠀⠀⠀⠈⠑⡄⠀⢸⠀⢀⠇⠀⡠⠊⠁⠀⠀⠀⠀⠈⢣│ │▄▄│
      │⠀⠀⠀⠀⠀⠀⠀⠀⢸⠀⠀⡇⠀⡇⠀⡏⠀⠀⠀⠀⠀⠀⠀⠀⢸⠀⢸⠀⢸⠀⠀⡇⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
      │⢆⡀⠀⠀⠀⠀⠀⣀⠞⠀⢠⠃⠀⢇⠀⠸⢄⡀⠀⠀⠀⠀⢀⣠⠇⠀⣸⠀⠘⡆⠀⠣⢄⠀⠀⠀⠀⠀⢀⡰│ │▄▄│
      │⣀⠈⠉⠑⠒⠊⠉⠁⣀⡤⠎⠀⠀⠘⠦⣀⣀⠈⠉⠒⠒⠊⠉⢀⣀⡤⠃⠀⠀⠑⠤⣀⡀⠉⠉⠒⠒⠉⠉⢀│ │▄▄│
      │⠀⣉⣉⣉⣉⣉⣉⣉⠀⠀⠀⠀⠀⠀⠀⠀⠀⣉⣉⣉⣉⣉⣉⡁⠀⠀⠀⠀⠀⠀⠀⠀⢈⣉⣉⣉⣉⣉⣉⡁│ │▄▄│
      │⠉⣀⣀⡤⠤⢄⣀⡀⠉⠓⢆⠀⠀⢠⠖⠉⠉⢀⣀⠤⠤⢄⡀⠈⠉⠓⡄⠀⠀⢠⠒⠉⠁⣀⣀⠤⠤⣀⣀⠈│ │▄▄│
      │⠖⠁⠀⠀⠀⠀⠀⠉⢢⠀⠘⡄⠀⡎⠀⢠⠊⠁⠀⠀⠀⠀⠈⠑⡆⠀⢹⠀⢠⠇⠀⡔⠊⠀⠀⠀⠀⠀⠈⠱│ │▄▄│
      │⠀⠀⠀⠀⠀⠀⠀⠀⢸⠀⠀⡇⠀⡇⠀⡇⠀⠀⠀⠀⠀⠀⠀⠀⢸⠀⢸⠀⢸⠀⠀⡇⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
      │⠧⣀⠀⠀⠀⠀⠀⣠⠞⠀⢠⠃⠀⢇⠀⠘⢆⣀⠀⠀⠀⠀⢀⡠⠃⠀⢸⠀⠘⡆⠀⠓⢄⡀⠀⠀⠀⠀⢀⡼│ │▄▄│
      │⣀⣈⣉⡉⠉⢉⣉⣀⣀⠤⠊⠀⠀⠘⠢⣄⣀⣈⣉⠉⠉⢉⣁⣀⣀⠴⠃⠀⠀⠙⠢⣄⣀⣉⣉⠉⠉⣉⣁⣀│ │▄▄│
      │⣀⣀⣀⣉⣉⣁⣀⣀⣀⠀⠀⠀⠀⠀⠀⠀⣀⣀⣀⣉⣉⣁⣀⣀⡀⠀⠀⠀⠀⠀⠀⢀⣀⣀⣀⣉⣉⣀⣀⣀│ │▄▄│
   -2 │⠀⣀⠤⠤⠤⠤⢄⣀⠀⠙⢆⠀⠀⣠⠒⠉⢀⣀⠤⠤⠤⠤⢄⡀⠈⠓⡆⠀⠀⡰⠊⠁⣀⣀⠤⠤⠤⠤⣀⠀│ └──┘
      └────────────────────────────────────────┘ -1  
      ⠀-2⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀2⠀
```

*See [Plots: contourplot](plots.md#contourplot) for the API reference.*

## surfaceplot

```cpp
// surfaceplot: a 3-D surface with a perspective projection.
#include <cmath>
#include <cstddef>
#include <functional>
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    const std::vector<double> x = ex::linspace(-3.0, 3.0, 41);
    const std::vector<double> y = ex::linspace(-3.0, 3.0, 31);
    const int m = int(x.size()), n = int(y.size());

    // sinc(x) = sin(pi x) / (pi x)
    auto sinc = [](double v) {
        return v == 0.0 ? 1.0 : std::sin(Pi * v) / (Pi * v);
    };

    SurfaceArgs s;
    s.x = x;
    s.y = y;
    s.A.resize(std::size_t(m) * std::size_t(n));
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j)
            s.A[std::size_t(i) * std::size_t(n) + std::size_t(j)] =
                20.0 * sinc(std::hypot(x[std::size_t(i)], y[std::size_t(j)]) / Pi);
    s.colormap = "viridis";

    Options o;
    o.title = "surfaceplot";
    o.projection = std::string("persp");
    o.elevation = 35.264389682754654;
    o.azimuth = 45.0;
    o.zoom = 1.2;

    Plot p = surfaceplot(s, o);
    ex::show(p);
    return 0;
}
```

Output:

```
    ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀surfaceplot⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀     
    ┌────────────────────────────────────────┐  20 
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ ┌──┐
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣠⡾⣿⡿⣷⣄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣴⣿⣾⣷⣽⣿⣿⣧⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣸⣿⣿⣾⣿⣿⣿⣿⣿⣇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣿⡿⡿⡿⠿⣿⠟⡿⢿⣿⡄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⣼⣫⠳⣌⢌⢌⠔⣨⠔⡣⣻⣧⣀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠸⣿⢽⡳⣔⢦⠢⢊⢔⢎⢎⢽⣾⠇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠹⣿⢏⢣⡡⡣⡗⡡⡗⣳⣽⠏⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠯⣗⢝⢎⢜⢮⢺⡺⠃⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
    │⠀⠀⠀⠀⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠪⡗⡩⣗⠝⡕⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
    │⠀⠀⣀⠤⠧⢄⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠘⡮⢊⠎⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ │▄▄│
    │⠐⠉⠀⠀⠀⠀⠈⠑⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠃⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ └──┘
    └────────────────────────────────────────┘ -4
```

*See [Plots: surfaceplot](plots.md#surfaceplot) for the API reference.*

## isosurface

```cpp
// isosurface: marching cubes over a scalar volume.
#include <cmath>
#include <cstddef>
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    constexpr int n = 20;
    const std::vector<double> x = ex::linspace(-3.0, 3.0, n);

    // V(i,j,k) = x² + y² + z² - 2  →  sphere of radius sqrt(2)
    std::vector<double> V(std::size_t(n) * std::size_t(n) * std::size_t(n));
    for (int k = 0; k < n; ++k)
        for (int j = 0; j < n; ++j)
            for (int i = 0; i < n; ++i) {
                const double X = x[std::size_t(i)], Y = x[std::size_t(j)],
                             Z = x[std::size_t(k)];
                V[(std::size_t(k) * std::size_t(n) + std::size_t(j)) * std::size_t(n) +
                  std::size_t(i)] = X * X + Y * Y + Z * Z - 2.0;
            }

    Options o;
    o.title = "isosurface";
    o.zoom = 2.0;
    o.centroid = false;
    o.cull = true;

    Plot p = isosurface(x, x, x, V, n, n, n, o);
    ex::show(p);
    return 0;
}
```

Output:

```
    ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀isosurface⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀ 
    ┌────────────────────────────────────────┐ 
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⢀⠤⠠⠔⠀⡂⠢⠄⡤⡀⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⡐⠖⠩⠀⢈⠀⠁⠀⠄⠈⠀⡁⠀⠍⠲⢂⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⠐⠇⠀⠓⠤⠀⢀⠀⠁⠀⠄⠈⠀⡀⠀⠤⠚⠀⠸⠂⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⣼⠀⠔⢄⠄⢀⠀⠁⠐⠒⠀⠀⠒⠂⠈⠀⡀⠠⡠⠢⠀⣧⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠎⠐⠠⠀⠀⠈⠐⠰⠀⠀⠠⠆⠀⠀⠆⠂⠁⠀⠀⠄⠂⠱⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⢳⡁⠠⠀⡈⠀⠐⠀⠠⡄⠀⠀⢠⠄⠀⠂⠀⢁⠀⠄⢈⠜⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠠⣐⠀⠄⠀⡁⠀⠀⠒⠀⠀⠒⠀⠀⢈⠀⠠⠀⣂⠄⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠡⠔⣀⠠⠀⢀⡍⠀⠀⢩⡀⠀⠄⣀⠢⠌⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    │⠀⠀⠀⢀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠈⠚⠐⠤⠐⠆⠤⠂⠓⠁⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    │⠀⠀⠀⢸⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    │⠀⢀⡠⠜⠤⣀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    │⠊⠁⠀⠀⠀⠀⠉⠂⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│ 
    └────────────────────────────────────────┘
```

*See [Plots: isosurface](plots.md#isosurface) for the API reference.*

## polarplot

```cpp
// polarplot: theta/r data on a polar grid.
#include <cmath>
#include <cstddef>
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    Options o;
    o.title = "polarplot";
    o.border = BorderStyle::Solid;

    const std::vector<double> theta = ex::linspace(0.0, 4.0 * Pi, 40);
    std::vector<double> r(theta.size());
    for (std::size_t i = 0; i < theta.size(); ++i) r[i] = theta[i] / (2.0 * Pi);

    // polarplot(theta, r; degrees, num_rad_lab, ang_rad_lab, scatter)
    Plot p = polarplot(theta, r, o, /*degrees=*/true, /*num_rad_lab=*/3, Pi / 4,
                       /*scatter=*/false);
    ex::show(p);
    return 0;
}
```

Output:

```
        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀polarplot⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀   
        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀90°⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀   
        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀   
        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⡤⠤⠒⠒⠉⠉⠉⠉⠉⡏⠉⠉⠉⠉⠓⠒⠦⠤⣀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀   
        ⠀⠀⠀⠀⠀⠀⠀⢀⡤⠒⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠉⠒⠤⡀⠀⠀⠀⠀⠀⠀⠀   
        ⠀⠀⠀⠀⠀⡠⠞⠓⢄⠀⠀⠀⠀⠀⠀⠀⣀⣀⣀⣀⣀⣇⣀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⠜2⢄⠀⠀⠀⠀⠀   
        ⠀⠀⠀⣠⠊⠀⠀⠀⠀⠉⠢⣀⠤⠒⠉⠉⠀⠀⠀⠀⠀⡇⠀⠉⠑⠒⢄⡀⠀⠀⢀⡠⠊⠁⠀⠀⠀⠱⣄⠀⠀⠀   
        ⠀⠀⡴⠁⠀⠀⠀⠀⢀⡠⠊⠀⠑⠤⡀⠀⠀⠀⠀⠀⠀⡇⠀⠀⠀⠀⠀⠈1⡔⠁⠀⠀⠀⠀⠀⠀⠀⠈⢦⠀⠀   
        ⠀⡸⠁⠀⠀⠀⠀⡰⠁⠀⠀⠀⠀⠀⠈⠒⢄⠀⠀⠀⠀⡇⠀⠀⠀⢀⠔⠊⠀⠈⢢⠀⠀⠀⠀⠀⠀⠀⠀⠈⣇⠀   
        ⠀⡇⠀⠀⠀⠀⡰⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⡩⠶⣒⠢⣇⢀⡠⠊⠁⠀⠀⠀⠀⠘⡄⠀⠀⠀⠀⠀⠀⠀⠀⢸⠀   
   180° ⠀⡧⠤⠤⠤⠤⡧⠤⠤⠤⠤⠤⠤⠤⠤⢤⠮⠤⠤⠤⡵0⡥⠤⠤⠤⠤⠤⠤⠤⢴⠥⠤⠤⠤⠤⠤⠤⠤⠤⢼⠀ 0°
        ⠀⡇⠀⠀⠀⠀⡇⠀⠀⠀⠀⠀⠀⠀⠀⠘⡄⢀⠔⠊⠀⡇⠈⠒⢄⠀⠀⠀⠀⢠⠊⠀⠀⠀⠀⠀⠀⠀⠀⠀⣾⠀   
        ⠀⢱⡀⠀⠀⠀⢣⠀⠀⠀⠀⠀⠀⠀⢀⡠⠛⠥⣀⠀⠀⡇⠀⠀⠀⠉⢢⣠⠔⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⣸⡏⠀   
        ⠀⠀⠳⡀⠀⠀⠀⠣⡀⠀⠀⠀⡠⠔⠁⠀⠀⠀⠀⠉⠉⡗⠒⠒⠒⠉⠁⠀⠑⠤⡀⠀⠀⠀⠀⠀⠀⢀⢔⠟⠀⠀   
        ⠀⠀⠀⠙⢄⠀⠀⠀⠈⢆⠔⠊⠀⠀⠀⠀⠀⠀⠀⠀⠀⡇⠀⠀⠀⠀⠀⠀⠀⠀⠈⠒⢄⠀⠀⣀⡠⡳⠋⠀⠀⠀   
        ⠀⠀⠀⠀⠀⠑⢦⡠⠊⠁⠑⠢⢄⡀⠀⠀⠀⠀⠀⠀⠀⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡠⠝⢪⡤⠊⠀⠀⠀⠀⠀   
        ⠀⠀⠀⠀⠀⠀⠀⠈⠓⠤⣀⠀⠀⠈⠑⠢⠤⢄⣀⣀⠀⡇⠀⣀⣀⣀⣀⡠⠤⠒⠒⣉⠤⠒⠁⠀⠀⠀⠀⠀⠀⠀   
        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠉⠓⠒⠤⠤⣀⣀⣀⣀⣉⣏⣉⣀⣀⣀⡤⠤⠖⠒⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀   
        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀   
        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀270°⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
```

*See [Plots: polarplot](plots.md#polarplot) for the API reference.*

## spy

```cpp
// spy: sparsity pattern of a sparse matrix.
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    Options o;
    o.title = "spy";
    o.compact_labels = true;

    // A 20x50 sparse matrix with positive and negative entries.
    SpyData d;
    d.nrow = 20;
    d.ncol = 50;

    for (int i = 0; i < 20; ++i) {
        d.rows.push_back(i + 1);
        d.cols.push_back(i * 2 + 1);
        d.vals.push_back(1.0);
    }
    for (int i = 0; i < 15; ++i) {
        d.rows.push_back((i * 7) % 20 + 1);
        d.cols.push_back((i * 13) % 50 + 1);
        d.vals.push_back(-1.0);
    }

    Plot p = spy(d, o, /*show_zeros=*/false);
    ex::show(p);
    return 0;
}
```

Output:

```
      ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀spy⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀    
      ┌─────────────────────────┐    
   20 │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠠⢀⠠⠐⠀⠀⡀⠀⠀⠀│ > 0
      │⠀⠈⠀⠀⠀⠀⠀⠂⠀⠀⠀⠀⢠⠠⠐⠈⠀⠀⠀⠀⠀⠀⠀⠀⠀│ < 0
      │⠀⠀⠀⠀⠀⠀⠀⠀⢀⠢⠐⠈⠀⠀⠠⠀⠀⠀⠀⠀⡀⠀⠀⠀⠀│    
      │⠈⠀⠀⠀⢀⠠⠒⠈⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│    
    1 │⣀⠠⠘⠈⠀⠀⠀⠀⠂⠀⠀⠀⠀⠠⠀⠀⠀⠀⠀⡀⠀⠀⠀⠀⠀│    
      └─────────────────────────┘    
      ⠀1⠀⠀⠀⠀⠀⠀⠀⠀35 ≠ 0⠀⠀⠀⠀⠀⠀⠀⠀50⠀
```

*See [Plots: spy](plots.md#spy) for the API reference.*

## imageplot

```cpp
// imageplot: RGB image rendered using half-block characters.
#include <cmath>
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    constexpr int h = 32, w = 48;
    ImageData img;
    img.h = h;
    img.w = w;
    img.rgb.resize(std::size_t(h) * w * 3);

    // Color gradient test pattern.
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            std::size_t idx = (std::size_t(y) * w + x) * 3;
            img.rgb[idx + 0] = static_cast<std::uint8_t>(x * 255 / (w - 1));
            img.rgb[idx + 1] = static_cast<std::uint8_t>(y * 255 / (h - 1));
            img.rgb[idx + 2] = static_cast<std::uint8_t>((w - 1 - x) * 255 / (w - 1));
        }
    }

    Options o;
    o.title = "imageplot";
    o.width = 40;
    o.height = 15;
    Plot p = imageplot(img, o);
    ex::show(p);
    return 0;
}
```

Output:

```
             imageplot         
    ┌                        ┐ 
     ▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀  
     ▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀  
     ▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀  
     ▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀  
     ▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀  
     ▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀  
     ▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀  
     ▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀  
    └                        ┘
```

*See [Plots: imageplot](plots.md#imageplot) for the API reference.*

## canvas_braille

```cpp
// canvas_braille: drawing straight onto a Canvas, without a Plot.
#include <cmath>
#include <cstddef>
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/canvas.hpp"
#include "unicodeplots/graphics.hpp"

int main() {
    using namespace unicodeplots;

    const int char_height = 12, char_width = 40;
    Canvas c = make_canvas(CanvasKind::Braille, char_height, char_width,
                           /*blend=*/true, /*visible=*/true,
                           /*origin_y=*/0.0, /*origin_x=*/0.0,
                           /*height=*/1.0, /*width=*/1.0,
                           /*yflip=*/false, /*xflip=*/false,
                           Scale::Identity, Scale::Identity);

    const ColorType red = ansi_color(std::string_view("red"));
    const ColorType blue = ansi_color(std::string_view("blue"));

    // DDA line, then a sampled curve.
    lines(c, 0.0, 0.5, 1.0, 0.5, red, c.blend);

    std::vector<double> xs, ys;
    for (int i = 0; i <= 200; ++i) {
        const double t = double(i) / 200.0;
        xs.push_back(t);
        ys.push_back(0.5 + 0.35 * std::sin(2.0 * Pi * t));
    }
    lines(c, xs, ys, nullptr, blue, c.blend);

    annotate(c, 0.5, 0.92, "canvas", ansi_color(std::string_view("green")), c.blend,
             HAlign::Center, VAlign::Center);

    std::cout << show_graphics(c, true) << '\n';
    return 0;
}
```

Output:

```
[38;5;8m┌────────────────────────────────────────┐[0m
[38;5;8m│[0m⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀[38;5;2mc[0m[38;5;2ma[0m[38;5;2mn[0m[38;5;2mv[0m[38;5;2ma[0m[38;5;2ms[0m⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀[38;5;8m│[0m
[38;5;8m│[0m⠀⠀⠀⠀⠀⠀⠀⠀[38;5;4m⣀[0m[38;5;4m⣀[0m[38;5;4m⣀[0m[38;5;4m⣀[0m⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀[38;5;8m│[0m
[38;5;8m│[0m⠀⠀⠀⠀⠀[38;5;4m⣠[0m[38;5;4m⠖[0m[38;5;4m⠋[0m[38;5;4m⠁[0m⠀⠀⠀[38;5;4m⠉[0m[38;5;4m⠲[0m[38;5;4m⣄[0m⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀[38;5;8m│[0m
[38;5;8m│[0m⠀⠀⠀[38;5;4m⡠[0m[38;5;4m⠎[0m[38;5;4m⠁[0m⠀⠀⠀⠀⠀⠀⠀⠀⠀[38;5;4m⠑[0m[38;5;4m⢄[0m⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀[38;5;8m│[0m
[38;5;8m│[0m⠀[38;5;4m⢀[0m[38;5;4m⠞[0m[38;5;4m⠁[0m⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀[38;5;4m⠳[0m[38;5;4m⡄[0m⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀[38;5;8m│[0m
[38;5;8m│[0m[38;5;4m⡴[0m[38;5;4m⠃[0m⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀[38;5;4m⠈[0m[38;5;4m⢦[0m⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀[38;5;8m│[0m
[38;5;8m│[0m[38;5;5m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;5m⠻[0m[38;5;5m⡍[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;1m⠉[0m[38;5;5m⢉[0m[38;5;5m⠟[0m[38;5;8m│[0m
[38;5;8m│[0m⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀[38;5;4m⠈[0m[38;5;4m⢦[0m[38;5;4m⡀[0m⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀[38;5;4m⡴[0m[38;5;4m⠃[0m⠀[38;5;8m│[0m
[38;5;8m│[0m⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀[38;5;4m⠑[0m[38;5;4m⢆[0m[38;5;4m⡀[0m⠀⠀⠀⠀⠀⠀⠀⠀⠀[38;5;4m⡠[0m[38;5;4m⠊[0m⠀⠀⠀[38;5;8m│[0m
[38;5;8m│[0m⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀[38;5;4m⠙[0m[38;5;4m⠦[0m[38;5;4m⣄[0m[38;5;4m⡀[0m⠀⠀⠀[38;5;4m⣀[0m[38;5;4m⠴[0m[38;5;4m⠋[0m⠀⠀⠀⠀⠀[38;5;8m│[0m
[38;5;8m│[0m⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀[38;5;4m⠉[0m[38;5;4m⠉[0m[38;5;4m⠉[0m[38;5;4m⠉[0m⠀⠀⠀⠀⠀⠀⠀⠀[38;5;8m│[0m
[38;5;8m│[0m⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀[38;5;8m│[0m
[38;5;8m└────────────────────────────────────────┘[0m
```

*See [Canvases](canvases.md) for low-level drawing details.*

## savefig

```cpp
// savefig: write a plot to disk as text, svg or pdf (png needs a font rasterizer).
#include <cmath>
#include <cstddef>
#include <iostream>
#include <vector>

#include "example_util.hpp"

#include "unicodeplots/interface.hpp"

int main() {
    using namespace unicodeplots;

    Options o;
    o.title = "savefig";
    o.xlabel = "x";

    const std::vector<double> x = ex::linspace(0.0, 2.0 * Pi, 121);
    std::vector<double> y(x.size());
    for (std::size_t i = 0; i < x.size(); ++i) y[i] = std::sin(x[i]);

    Plot p = lineplot(x, y, nullptr, o);
    lineplot_add(p, x, y, nullptr, p.next_color(), "sin(x)", 0, 0.05);

    // `""` and `".txt"` both write the ANSI-coloured text rendering.
    savefig(p, "lineplot.txt", /*color=*/true);
    std::cout << "wrote lineplot.txt\n";

    // `.svg` and `.pdf` write the vector backends; both reuse the text
    // renderer, so they cannot drift from the txt output.
    savefig(p, "lineplot.svg", /*color=*/true);
    savefig(p, "lineplot.pdf", /*color=*/false);
    std::cout << "wrote lineplot.svg and lineplot.pdf\n";

    // `savefig(p, "lineplot.png", true)` throws: png output needs a font
    // rasterizer, which this port does not bundle.
    return 0;
}
```

Output:

```
wrote lineplot.txt
wrote lineplot.svg and lineplot.pdf
```

*See [Tutorial: saving plots](tutorial.md#rendering-and-saving) for details.*

## Notes

* Programs write ANSI colour to `std::cout`; redirect to a file to keep the
  escapes, or pass `false` to `show_plot` for plain text.
* `example_savefig` writes `lineplot.txt`, `lineplot.svg` and `lineplot.pdf` in
  the working directory.
* `surfaceplot`, `isosurface` and `contourplot` are the slowest; they are pure
  CPU rasterisation with no allocation in the inner loops.
