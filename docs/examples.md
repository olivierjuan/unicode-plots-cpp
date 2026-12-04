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

<pre class="ansi-plot">        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(255,255,255)">lineplot</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀       
        <span style="color:rgb(128,128,128)">┌────────────────────────────────────────┐</span>       
      <span style="color:rgb(128,128,128)">1</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(0,0,128)">⠉</span><span style="color:rgb(0,0,128)">⠓</span><span style="color:rgb(0,0,128)">⢆</span>⠀⠀⠀<span style="color:rgb(0,128,0)">⡰</span><span style="color:rgb(0,128,0)">⠊</span><span style="color:rgb(0,128,0)">⠉</span><span style="color:rgb(0,128,0)">⠉</span><span style="color:rgb(0,128,0)">⠓</span><span style="color:rgb(0,128,0)">⢆</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⡰</span><span style="color:rgb(0,0,128)">⠊</span><span style="color:rgb(0,0,128)">⠉</span>⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(0,128,0)">sin(x)</span>
        <span style="color:rgb(128,128,128)">│</span>⠀⠀<span style="color:rgb(0,0,128)">⠈</span><span style="color:rgb(0,0,128)">⠱</span><span style="color:rgb(0,128,128)">⣀</span><span style="color:rgb(0,128,0)">⠎</span>⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⠈</span><span style="color:rgb(0,128,0)">⠱</span><span style="color:rgb(0,128,0)">⡀</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⢀</span><span style="color:rgb(0,0,128)">⠎</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(0,0,128)">cos(x)</span>
        <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀<span style="color:rgb(0,128,0)">⢀</span><span style="color:rgb(0,128,128)">⠗</span><span style="color:rgb(0,0,128)">⡄</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⠑</span><span style="color:rgb(0,128,0)">⡄</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⢀</span><span style="color:rgb(0,0,128)">⠇</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>       
        <span style="color:rgb(128,128,128)">│</span>⠀⠀<span style="color:rgb(0,128,0)">⢀</span><span style="color:rgb(0,128,0)">⠎</span>⠀<span style="color:rgb(0,0,128)">⢱</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⠱</span><span style="color:rgb(0,128,0)">⡀</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⢀</span><span style="color:rgb(0,0,128)">⠏</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>       
        <span style="color:rgb(128,128,128)">│</span>⠀<span style="color:rgb(0,128,0)">⢀</span><span style="color:rgb(0,128,0)">⡎</span>⠀⠀⠀<span style="color:rgb(0,0,128)">⢳</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⢳</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⢀</span><span style="color:rgb(0,0,128)">⡎</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>       
        <span style="color:rgb(128,128,128)">│</span>⠀<span style="color:rgb(0,128,0)">⡜</span>⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⢇</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⢇</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⡜</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>       
        <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(0,128,0)">⡰</span><span style="color:rgb(0,128,0)">⠁</span>⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⠈</span><span style="color:rgb(0,0,128)">⢆</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⠈</span><span style="color:rgb(0,128,0)">⢆</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⡰</span><span style="color:rgb(0,0,128)">⠁</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>       
   y    <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(0,128,0)">⠧</span>⠤⠤⠤⠤⠤⠤⠤<span style="color:rgb(0,0,128)">⠼</span><span style="color:rgb(0,0,128)">⡤</span>⠤⠤⠤⠤⠤⠤⠤<span style="color:rgb(0,128,0)">⠼</span><span style="color:rgb(0,128,0)">⡤</span>⠤⠤⠤⠤⠤⠤⠤<span style="color:rgb(0,0,128)">⢤</span><span style="color:rgb(0,0,128)">⠧</span>⠤⠤⠤⠤⠤⠤⠤<span style="color:rgb(0,128,0)">⢤</span>⠤⠤⠤⠤<span style="color:rgb(128,128,128)">│</span>       
        <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⠱</span><span style="color:rgb(0,0,128)">⡀</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⠱</span><span style="color:rgb(0,128,0)">⡀</span>⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⢀</span><span style="color:rgb(0,0,128)">⠎</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⢀</span><span style="color:rgb(0,128,0)">⠇</span>⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>       
        <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⢣</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⢣</span>⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⡎</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⡎</span>⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>       
        <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⠈</span><span style="color:rgb(0,0,128)">⢇</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⠈</span><span style="color:rgb(0,128,0)">⢇</span>⠀⠀⠀<span style="color:rgb(0,0,128)">⡼</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⡼</span>⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>       
        <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⠈</span><span style="color:rgb(0,0,128)">⣆</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⠈</span><span style="color:rgb(0,128,0)">⣆</span>⠀<span style="color:rgb(0,0,128)">⡰</span><span style="color:rgb(0,0,128)">⠁</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⡰</span><span style="color:rgb(0,128,0)">⠁</span>⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>       
        <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⠈</span><span style="color:rgb(0,0,128)">⡆</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⠈</span><span style="color:rgb(0,128,128)">⡶</span><span style="color:rgb(0,0,128)">⠁</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⡰</span><span style="color:rgb(0,128,0)">⠁</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>       
        <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⠈</span><span style="color:rgb(0,0,128)">⢆</span>⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⢀</span><span style="color:rgb(0,0,128)">⡰</span><span style="color:rgb(0,128,128)">⠉</span><span style="color:rgb(0,128,0)">⢆</span>⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⢀</span><span style="color:rgb(0,128,0)">⡰</span><span style="color:rgb(0,128,0)">⠁</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>       
     <span style="color:rgb(128,128,128)">-1</span> <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⠱</span><span style="color:rgb(0,0,128)">⢄</span><span style="color:rgb(0,0,128)">⣀</span><span style="color:rgb(0,0,128)">⣀</span><span style="color:rgb(0,0,128)">⡤</span><span style="color:rgb(0,0,128)">⠎</span>⠀⠀⠀<span style="color:rgb(0,128,0)">⠱</span><span style="color:rgb(0,128,0)">⢄</span><span style="color:rgb(0,128,0)">⣀</span><span style="color:rgb(0,128,0)">⣀</span><span style="color:rgb(0,128,0)">⡤</span><span style="color:rgb(0,128,0)">⠎</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>       
        <span style="color:rgb(128,128,128)">└────────────────────────────────────────┘</span>       
        ⠀<span style="color:rgb(128,128,128)">0</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">7</span>⠀       
        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀x⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀</pre>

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

<pre class="ansi-plot">        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(255,255,255)">lineplot</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀       
        <span style="color:rgb(128,128,128)">┌────────────────────────────────────────┐</span>       
      <span style="color:rgb(128,128,128)">1</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(0,0,128)">⠉</span><span style="color:rgb(0,0,128)">⠓</span><span style="color:rgb(0,0,128)">⢆</span>⠀⠀⠀<span style="color:rgb(0,128,0)">⡰</span><span style="color:rgb(0,128,0)">⠊</span><span style="color:rgb(0,128,0)">⠉</span><span style="color:rgb(0,128,0)">⠉</span><span style="color:rgb(0,128,0)">⠓</span><span style="color:rgb(0,128,0)">⢆</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⡰</span><span style="color:rgb(0,0,128)">⠊</span><span style="color:rgb(0,0,128)">⠉</span>⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(0,128,0)">sin(x)</span>
        <span style="color:rgb(128,128,128)">│</span>⠀⠀<span style="color:rgb(0,0,128)">⠈</span><span style="color:rgb(0,0,128)">⠱</span><span style="color:rgb(0,128,128)">⣀</span><span style="color:rgb(0,128,0)">⠎</span>⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⠈</span><span style="color:rgb(0,128,0)">⠱</span><span style="color:rgb(0,128,0)">⡀</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⢀</span><span style="color:rgb(0,0,128)">⠎</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(0,0,128)">cos(x)</span>
        <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀<span style="color:rgb(0,128,0)">⢀</span><span style="color:rgb(0,128,128)">⠗</span><span style="color:rgb(0,0,128)">⡄</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⠑</span><span style="color:rgb(0,128,0)">⡄</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⢀</span><span style="color:rgb(0,0,128)">⠇</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>       
        <span style="color:rgb(128,128,128)">│</span>⠀⠀<span style="color:rgb(0,128,0)">⢀</span><span style="color:rgb(0,128,0)">⠎</span>⠀<span style="color:rgb(0,0,128)">⢱</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⠱</span><span style="color:rgb(0,128,0)">⡀</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⢀</span><span style="color:rgb(0,0,128)">⠏</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>       
        <span style="color:rgb(128,128,128)">│</span>⠀<span style="color:rgb(0,128,0)">⢀</span><span style="color:rgb(0,128,0)">⡎</span>⠀⠀⠀<span style="color:rgb(0,0,128)">⢳</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⢳</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⢀</span><span style="color:rgb(0,0,128)">⡎</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>       
        <span style="color:rgb(128,128,128)">│</span>⠀<span style="color:rgb(0,128,0)">⡜</span>⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⢇</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⢇</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⡜</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>       
        <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(0,128,0)">⡰</span><span style="color:rgb(0,128,0)">⠁</span>⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⠈</span><span style="color:rgb(0,0,128)">⢆</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⠈</span><span style="color:rgb(0,128,0)">⢆</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⡰</span><span style="color:rgb(0,0,128)">⠁</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>       
   y    <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(0,128,0)">⠧</span>⠤⠤⠤⠤⠤⠤⠤<span style="color:rgb(0,0,128)">⠼</span><span style="color:rgb(0,0,128)">⡤</span>⠤⠤⠤⠤⠤⠤⠤<span style="color:rgb(0,128,0)">⠼</span><span style="color:rgb(0,128,0)">⡤</span>⠤⠤⠤⠤⠤⠤⠤<span style="color:rgb(0,0,128)">⢤</span><span style="color:rgb(0,0,128)">⠧</span>⠤⠤⠤⠤⠤⠤⠤<span style="color:rgb(0,128,0)">⢤</span>⠤⠤⠤⠤<span style="color:rgb(128,128,128)">│</span>       
        <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⠱</span><span style="color:rgb(0,0,128)">⡀</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⠱</span><span style="color:rgb(0,128,0)">⡀</span>⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⢀</span><span style="color:rgb(0,0,128)">⠎</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⢀</span><span style="color:rgb(0,128,0)">⠇</span>⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>       
        <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⢣</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⢣</span>⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⡎</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⡎</span>⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>       
        <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⠈</span><span style="color:rgb(0,0,128)">⢇</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⠈</span><span style="color:rgb(0,128,0)">⢇</span>⠀⠀⠀<span style="color:rgb(0,0,128)">⡼</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⡼</span>⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>       
        <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⠈</span><span style="color:rgb(0,0,128)">⣆</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⠈</span><span style="color:rgb(0,128,0)">⣆</span>⠀<span style="color:rgb(0,0,128)">⡰</span><span style="color:rgb(0,0,128)">⠁</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⡰</span><span style="color:rgb(0,128,0)">⠁</span>⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>       
        <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⠈</span><span style="color:rgb(0,0,128)">⡆</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⠈</span><span style="color:rgb(0,128,128)">⡶</span><span style="color:rgb(0,0,128)">⠁</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⡰</span><span style="color:rgb(0,128,0)">⠁</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>       
        <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⠈</span><span style="color:rgb(0,0,128)">⢆</span>⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⢀</span><span style="color:rgb(0,0,128)">⡰</span><span style="color:rgb(0,128,128)">⠉</span><span style="color:rgb(0,128,0)">⢆</span>⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⢀</span><span style="color:rgb(0,128,0)">⡰</span><span style="color:rgb(0,128,0)">⠁</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>       
     <span style="color:rgb(128,128,128)">-1</span> <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⠱</span><span style="color:rgb(0,0,128)">⢄</span><span style="color:rgb(0,0,128)">⣀</span><span style="color:rgb(0,0,128)">⣀</span><span style="color:rgb(0,0,128)">⡤</span><span style="color:rgb(0,0,128)">⠎</span>⠀⠀⠀<span style="color:rgb(0,128,0)">⠱</span><span style="color:rgb(0,128,0)">⢄</span><span style="color:rgb(0,128,0)">⣀</span><span style="color:rgb(0,128,0)">⣀</span><span style="color:rgb(0,128,0)">⡤</span><span style="color:rgb(0,128,0)">⠎</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>       
        <span style="color:rgb(128,128,128)">└────────────────────────────────────────┘</span>       
        ⠀<span style="color:rgb(128,128,128)">0</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">7</span>⠀       
        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀x⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀</pre>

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

<pre class="ansi-plot">      ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(255,255,255)">scatterplot</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀      
      <span style="color:rgb(128,128,128)">┌────────────────────────────────────────────────────────────┐</span>      
    <span style="color:rgb(128,128,128)">1</span> <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀<span style="color:rgb(128,128,0)">⚬</span><span style="color:rgb(128,128,0)">⚬</span><span style="color:rgb(128,128,0)">⚬</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,0)">⚬</span><span style="color:rgb(128,128,0)">⚬</span><span style="color:rgb(128,128,0)">⚬</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,0,0)">sin</span>  
      <span style="color:rgb(128,128,128)">│</span>⠀⠀<span style="color:rgb(128,128,0)">⚬</span>⠀⠀⠀<span style="color:rgb(128,128,0)">⚬</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,0)">⚬</span>⠀⠀⠀<span style="color:rgb(128,128,0)">⚬</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(0,0,128)">cos/2</span>
      <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>      
      <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(0,0,128)">◇</span><span style="color:rgb(128,128,0)">⚬</span>⠀⠀⠀⠀⠀<span style="color:rgb(128,128,0)">⚬</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">◇</span><span style="color:rgb(0,0,128)">◇</span><span style="color:rgb(0,0,128)">◇</span><span style="color:rgb(128,128,0)">⚬</span>⠀⠀⠀⠀⠀<span style="color:rgb(128,128,0)">⚬</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">◇</span><span style="color:rgb(0,0,128)">◇</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>      
      <span style="color:rgb(128,128,128)">│</span>⠀<span style="color:rgb(0,0,128)">◇</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">◇</span>⠀⠀⠀<span style="color:rgb(0,0,128)">◇</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">◇</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>      
      <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(128,128,0)">⚬</span>⠀<span style="color:rgb(0,0,128)">◇</span>⠀⠀⠀⠀⠀<span style="color:rgb(128,128,0)">⚬</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">◇</span>⠀⠀<span style="color:rgb(128,128,0)">⚬</span>⠀<span style="color:rgb(0,0,128)">◇</span>⠀⠀⠀⠀⠀<span style="color:rgb(128,128,0)">⚬</span>⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">◇</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>      
      <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀<span style="color:rgb(0,0,128)">◇</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">◇</span>⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">◇</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">◇</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>      
      <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(128,128,0)">⚬</span>⠤⠤⠤<span style="color:rgb(0,0,128)">◇</span>⠤⠤⠤⠤<span style="color:rgb(128,128,0)">⚬</span>⠤⠤⠤⠤<span style="color:rgb(0,0,128)">◇</span>⠤⠤⠤<span style="color:rgb(128,128,0)">⚬</span>⠤⠤⠤⠤<span style="color:rgb(0,0,128)">◇</span>⠤⠤⠤⠤<span style="color:rgb(128,128,0)">⚬</span>⠤⠤⠤<span style="color:rgb(0,0,128)">◇</span>⠤⠤⠤⠤<span style="color:rgb(128,128,0)">⚬</span>⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤<span style="color:rgb(128,128,128)">│</span>      
      <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">◇</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">◇</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">◇</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">◇</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>      
      <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">◇</span>⠀⠀⠀<span style="color:rgb(128,128,0)">⚬</span>⠀<span style="color:rgb(0,0,128)">◇</span>⠀⠀⠀⠀<span style="color:rgb(128,128,0)">⚬</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">◇</span>⠀⠀⠀<span style="color:rgb(128,128,0)">⚬</span>⠀<span style="color:rgb(0,0,128)">◇</span>⠀⠀⠀⠀<span style="color:rgb(128,128,0)">⚬</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>      
      <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">◇</span>⠀⠀⠀<span style="color:rgb(0,0,128)">◇</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">◇</span>⠀⠀⠀<span style="color:rgb(0,0,128)">◇</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>      
      <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">◇</span><span style="color:rgb(0,0,128)">◇</span><span style="color:rgb(0,0,128)">◇</span><span style="color:rgb(128,128,0)">⚬</span>⠀⠀⠀⠀<span style="color:rgb(128,128,0)">⚬</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">◇</span><span style="color:rgb(0,0,128)">◇</span><span style="color:rgb(0,0,128)">◇</span><span style="color:rgb(128,128,0)">⚬</span>⠀⠀⠀⠀<span style="color:rgb(128,128,0)">⚬</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>      
      <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>      
      <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,0)">⚬</span>⠀⠀⠀<span style="color:rgb(128,128,0)">⚬</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,0)">⚬</span>⠀⠀<span style="color:rgb(128,128,0)">⚬</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>      
   <span style="color:rgb(128,128,128)">-1</span> <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,0)">⚬</span><span style="color:rgb(128,128,0)">⚬</span><span style="color:rgb(128,128,0)">⚬</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,0)">⚬</span><span style="color:rgb(128,128,0)">⚬</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>      
      <span style="color:rgb(128,128,128)">└────────────────────────────────────────────────────────────┘</span>      
      ⠀<span style="color:rgb(128,128,128)">0</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">20</span>⠀</pre>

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

<pre class="ansi-plot">                           <span style="color:rgb(255,255,255)">barplot</span>                  
         <span style="color:rgb(128,128,128)">┌                                        ┐</span> 
   alpha <span style="color:rgb(128,128,128)">┤</span><span style="color:rgb(0,0,128)">■■■■</span> 0.1                                <span style="color:rgb(128,128,128)"> </span> 
    beta <span style="color:rgb(128,128,128)">┤</span><span style="color:rgb(0,0,128)">■■■■■■■■■■■■■■■■■■■</span> 0.5                 <span style="color:rgb(128,128,128)"> </span> 
   gamma <span style="color:rgb(128,128,128)">┤</span><span style="color:rgb(0,0,128)">■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■</span> 0.9 <span style="color:rgb(128,128,128)"> </span> 
   delta <span style="color:rgb(128,128,128)">┤</span><span style="color:rgb(0,0,128)">■■■■■■■■■■■■</span> 0.3                        <span style="color:rgb(128,128,128)"> </span> 
         <span style="color:rgb(128,128,128)">└                                        ┘</span> 
                           <span style="color:rgb(255,255,255)">barplot</span>                  
         <span style="color:rgb(128,128,128)">┌                                        ┐</span> 
   alpha <span style="color:rgb(128,128,128)">┤</span><span style="color:rgb(0,0,128)">■■■■</span> 0.1                                <span style="color:rgb(128,128,128)"> </span> 
    beta <span style="color:rgb(128,128,128)">┤</span><span style="color:rgb(0,0,128)">■■■■■■■■■■■■■■■■■■■</span> 0.5                 <span style="color:rgb(128,128,128)"> </span> 
   gamma <span style="color:rgb(128,128,128)">┤</span><span style="color:rgb(0,0,128)">■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■</span> 0.9 <span style="color:rgb(128,128,128)"> </span> 
   delta <span style="color:rgb(128,128,128)">┤</span><span style="color:rgb(0,0,128)">■■■■■■■■■■■■</span> 0.3                        <span style="color:rgb(128,128,128)"> </span> 
         <span style="color:rgb(128,128,128)">┤</span><span style="color:rgb(128,0,0)">■■■■■■■■■■■■■■■■■■■■■■■■■■■</span> 0.7         <span style="color:rgb(128,128,128)"> </span> 
         <span style="color:rgb(128,128,128)">┤</span><span style="color:rgb(0,128,0)">■■■■■■■■</span> 0.2                            <span style="color:rgb(128,128,128)"> </span> 
         <span style="color:rgb(128,128,128)">└                                        ┘</span></pre>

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

<pre class="ansi-plot">                                 <span style="color:rgb(255,255,255)">histogram</span>                 
                <span style="color:rgb(128,128,128)">┌                                        ┐</span> 
   [-3.5, -3.0) <span style="color:rgb(128,128,128)">┤</span><span style="color:rgb(0,128,0)">▎</span> 2                                     <span style="color:rgb(128,128,128)"> </span> 
   [-3.0, -2.5) <span style="color:rgb(128,128,128)">┤</span><span style="color:rgb(0,128,0)">▍</span> 4                                     <span style="color:rgb(128,128,128)"> </span> 
   [-2.5, -2.0) <span style="color:rgb(128,128,128)">┤</span><span style="color:rgb(0,128,0)">██</span><span style="color:rgb(0,128,0)">▍</span> 26                                  <span style="color:rgb(128,128,128)"> </span> 
   [-2.0, -1.5) <span style="color:rgb(128,128,128)">┤</span><span style="color:rgb(0,128,0)">███████</span><span style="color:rgb(0,128,0)">▋</span> 87                             <span style="color:rgb(128,128,128)"> </span> 
   [-1.5, -1.0) <span style="color:rgb(128,128,128)">┤</span><span style="color:rgb(0,128,0)">██████████████</span><span style="color:rgb(0,128,0)">▊</span> 170                     <span style="color:rgb(128,128,128)"> </span> 
   [-1.0, -0.5) <span style="color:rgb(128,128,128)">┤</span><span style="color:rgb(0,128,0)">██████████████████████████</span><span style="color:rgb(0,128,0)">▌</span> 303         <span style="color:rgb(128,128,128)"> </span> 
   [-0.5,  0.0) <span style="color:rgb(128,128,128)">┤</span><span style="color:rgb(0,128,0)">████████████████████████████████</span><span style="color:rgb(0,128,0)">▊</span> 375   <span style="color:rgb(128,128,128)"> </span> 
   [ 0.0,  0.5) <span style="color:rgb(128,128,128)">┤</span><span style="color:rgb(0,128,0)">███████████████████████████████████</span><span style="color:rgb(0,128,0)"> </span> 399<span style="color:rgb(128,128,128)"> </span> 
   [ 0.5,  1.0) <span style="color:rgb(128,128,128)">┤</span><span style="color:rgb(0,128,0)">█████████████████████████</span><span style="color:rgb(0,128,0)">▎</span> 287          <span style="color:rgb(128,128,128)"> </span> 
   [ 1.0,  1.5) <span style="color:rgb(128,128,128)">┤</span><span style="color:rgb(0,128,0)">██████████████████</span><span style="color:rgb(0,128,0)">▌</span> 211                 <span style="color:rgb(128,128,128)"> </span> 
   [ 1.5,  2.0) <span style="color:rgb(128,128,128)">┤</span><span style="color:rgb(0,128,0)">███████</span><span style="color:rgb(0,128,0)">▉</span> 91                             <span style="color:rgb(128,128,128)"> </span> 
   [ 2.0,  2.5) <span style="color:rgb(128,128,128)">┤</span><span style="color:rgb(0,128,0)">██</span><span style="color:rgb(0,128,0)">▊</span> 33                                  <span style="color:rgb(128,128,128)"> </span> 
   [ 2.5,  3.0) <span style="color:rgb(128,128,128)">┤</span><span style="color:rgb(0,128,0)">▊</span> 10                                    <span style="color:rgb(128,128,128)"> </span> 
   [ 3.0,  3.5) <span style="color:rgb(128,128,128)">┤</span><span style="color:rgb(0,128,0)">▎</span> 2                                     <span style="color:rgb(128,128,128)"> </span> 
                <span style="color:rgb(128,128,128)">└                                        ┘</span> 
                                   value</pre>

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

<pre class="ansi-plot">                             <span style="color:rgb(255,255,255)">boxplot</span>                  
           <span style="color:rgb(128,128,128)">┌                                        ┐</span> 
           <span style="color:rgb(128,128,128)"> </span><span style="color:rgb(0,128,0)">              ╷ ┌───┬──┐╷               </span><span style="color:rgb(128,128,128)"> </span> 
   series1 <span style="color:rgb(128,128,128)"> </span><span style="color:rgb(0,128,0)">              ├─┤   │  ├┤               </span><span style="color:rgb(128,128,128)"> </span> 
           <span style="color:rgb(128,128,128)"> </span><span style="color:rgb(0,128,0)">              ╵ └───┴──┘╵               </span><span style="color:rgb(128,128,128)"> </span> 
           <span style="color:rgb(128,128,128)"> </span><span style="color:rgb(0,128,0)">              ╷ ┌──┬───┐╷               </span><span style="color:rgb(128,128,128)"> </span> 
   series2 <span style="color:rgb(128,128,128)"> </span><span style="color:rgb(0,128,0)">              ├─┤  │   ├┤               </span><span style="color:rgb(128,128,128)"> </span> 
           <span style="color:rgb(128,128,128)"> </span><span style="color:rgb(0,128,0)">              ╵ └──┴───┘╵               </span><span style="color:rgb(128,128,128)"> </span> 
           <span style="color:rgb(128,128,128)"> </span><span style="color:rgb(0,128,0)">              ╷┌───┬──┐ ╷               </span><span style="color:rgb(128,128,128)"> </span> 
   series3 <span style="color:rgb(128,128,128)"> </span><span style="color:rgb(0,128,0)">              ├┤   │  ├─┤               </span><span style="color:rgb(128,128,128)"> </span> 
           <span style="color:rgb(128,128,128)"> </span><span style="color:rgb(0,128,0)">              ╵└───┴──┘ ╵               </span><span style="color:rgb(128,128,128)"> </span> 
           <span style="color:rgb(128,128,128)">└                                        ┘</span> 
            <span style="color:rgb(128,128,128)">-4</span>                 <span style="color:rgb(128,128,128)">0</span>                   <span style="color:rgb(128,128,128)">4</span></pre>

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

<pre class="ansi-plot">                      <span style="color:rgb(255,255,255)">densityplot</span>                
      <span style="color:rgb(128,128,128)">┌────────────────────────────────────────┐</span> 
    <span style="color:rgb(128,128,128)">4</span> <span style="color:rgb(128,128,128)">│</span>                                        <span style="color:rgb(128,128,128)">│</span> 
      <span style="color:rgb(128,128,128)">│</span>                   <span style="color:rgb(0,128,0)"> </span>  <span style="color:rgb(0,128,0)"> </span>   <span style="color:rgb(0,128,0)"> </span> <span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span> <span style="color:rgb(0,128,0)"> </span>        <span style="color:rgb(128,128,128)">│</span> 
      <span style="color:rgb(128,128,128)">│</span>                    <span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span> <span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span> <span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span>       <span style="color:rgb(128,128,128)">│</span> 
      <span style="color:rgb(128,128,128)">│</span>              <span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span> <span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span>     <span style="color:rgb(128,128,128)">│</span> 
      <span style="color:rgb(128,128,128)">│</span>        <span style="color:rgb(0,128,0)"> </span>     <span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span>   <span style="color:rgb(128,128,128)">│</span> 
      <span style="color:rgb(128,128,128)">│</span>      <span style="color:rgb(0,128,0)"> </span>  <span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span> <span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">▒</span><span style="color:rgb(0,128,0)">▒</span><span style="color:rgb(0,128,0)">▒</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">▒</span><span style="color:rgb(0,128,0)">▒</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span>     <span style="color:rgb(128,128,128)">│</span> 
      <span style="color:rgb(128,128,128)">│</span>        <span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">▒</span><span style="color:rgb(0,128,0)">▓</span><span style="color:rgb(0,128,0)">▓</span><span style="color:rgb(0,128,0)">█</span><span style="color:rgb(0,128,0)">▓</span><span style="color:rgb(0,128,0)">▓</span><span style="color:rgb(0,128,0)">▒</span><span style="color:rgb(0,128,0)">▒</span><span style="color:rgb(0,128,0)">▒</span><span style="color:rgb(0,128,0)">▒</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span>  <span style="color:rgb(0,128,0)"> </span>  <span style="color:rgb(128,128,128)">│</span> 
      <span style="color:rgb(128,128,128)">│</span>       <span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">▒</span><span style="color:rgb(0,128,0)">▒</span><span style="color:rgb(0,128,0)">▓</span><span style="color:rgb(0,128,0)">▓</span><span style="color:rgb(0,128,0)">▓</span><span style="color:rgb(0,128,0)">█</span><span style="color:rgb(0,128,0)">▓</span><span style="color:rgb(0,128,0)">█</span><span style="color:rgb(0,128,0)">▓</span><span style="color:rgb(0,128,0)">▒</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span> <span style="color:rgb(0,128,0)"> </span>     <span style="color:rgb(128,128,128)">│</span> 
      <span style="color:rgb(128,128,128)">│</span>  <span style="color:rgb(0,128,0)"> </span>   <span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">▒</span><span style="color:rgb(0,128,0)">▒</span><span style="color:rgb(0,128,0)">▒</span><span style="color:rgb(0,128,0)">▒</span><span style="color:rgb(0,128,0)">▒</span><span style="color:rgb(0,128,0)">█</span><span style="color:rgb(0,128,0)">▓</span><span style="color:rgb(0,128,0)">▓</span><span style="color:rgb(0,128,0)">▓</span><span style="color:rgb(0,128,0)">▓</span><span style="color:rgb(0,128,0)">▒</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span>   <span style="color:rgb(0,128,0)"> </span>     <span style="color:rgb(128,128,128)">│</span> 
      <span style="color:rgb(128,128,128)">│</span>     <span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">▒</span><span style="color:rgb(0,128,0)">▒</span><span style="color:rgb(0,128,0)">▒</span><span style="color:rgb(0,128,0)">▒</span><span style="color:rgb(0,128,0)">▒</span><span style="color:rgb(0,128,0)">▒</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span>          <span style="color:rgb(128,128,128)">│</span> 
      <span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span> <span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span>           <span style="color:rgb(128,128,128)">│</span> 
      <span style="color:rgb(128,128,128)">│</span>        <span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)">░</span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span>  <span style="color:rgb(0,128,0)"> </span>             <span style="color:rgb(128,128,128)">│</span> 
      <span style="color:rgb(128,128,128)">│</span>     <span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span>                   <span style="color:rgb(128,128,128)">│</span> 
      <span style="color:rgb(128,128,128)">│</span>       <span style="color:rgb(0,128,0)"> </span><span style="color:rgb(0,128,0)"> </span> <span style="color:rgb(0,128,0)"> </span>         <span style="color:rgb(0,128,0)"> </span>                   <span style="color:rgb(128,128,128)">│</span> 
   <span style="color:rgb(128,128,128)">-4</span> <span style="color:rgb(128,128,128)">│</span>              <span style="color:rgb(0,128,0)"> </span>                         <span style="color:rgb(128,128,128)">│</span> 
      <span style="color:rgb(128,128,128)">└────────────────────────────────────────┘</span> 
       <span style="color:rgb(128,128,128)">-4</span>                                     <span style="color:rgb(128,128,128)">4</span></pre>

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

<pre class="ansi-plot">                    <span style="color:rgb(255,255,255)">heatmap</span>                  
      <span style="color:rgb(128,128,128)">┌────────────────────────────────┐</span>  <span style="color:rgb(128,128,128)">2</span>  
   <span style="color:rgb(128,128,128)">24</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(194,223,35);background-color:rgb(253,231,37)">▄</span><span style="color:rgb(183,222,42);background-color:rgb(242,230,29)">▄</span><span style="color:rgb(170,220,50);background-color:rgb(227,228,24)">▄</span><span style="color:rgb(155,217,60);background-color:rgb(207,225,28)">▄</span><span style="color:rgb(138,213,71);background-color:rgb(183,222,42)">▄</span><span style="color:rgb(120,209,82);background-color:rgb(156,217,60)">▄</span><span style="color:rgb(102,204,93);background-color:rgb(127,211,78)">▄</span><span style="color:rgb(85,198,103);background-color:rgb(100,203,94)">▄</span><span style="color:rgb(69,191,112);background-color:rgb(75,194,109)">▄</span><span style="color:rgb(55,184,119);background-color:rgb(54,184,120)">▄</span><span style="color:rgb(44,177,126);background-color:rgb(39,173,129)">▄</span><span style="color:rgb(36,171,130);background-color:rgb(32,163,134)">▄</span><span style="color:rgb(32,164,134);background-color:rgb(31,154,138)">▄</span><span style="color:rgb(31,158,137);background-color:rgb(32,146,140)">▄</span><span style="color:rgb(31,153,138);background-color:rgb(34,139,141)">▄</span><span style="color:rgb(31,149,140);background-color:rgb(36,134,142)">▄</span><span style="color:rgb(32,145,140);background-color:rgb(38,130,142)">▄</span><span style="color:rgb(33,142,141);background-color:rgb(39,128,142)">▄</span><span style="color:rgb(34,140,141);background-color:rgb(39,127,142)">▄</span><span style="color:rgb(34,139,141);background-color:rgb(39,128,142)">▄</span><span style="color:rgb(35,139,141);background-color:rgb(38,130,142)">▄</span><span style="color:rgb(35,139,141);background-color:rgb(37,133,142)">▄</span><span style="color:rgb(34,139,141);background-color:rgb(35,137,142)">▄</span><span style="color:rgb(34,140,141);background-color:rgb(34,141,141)">▄</span><span style="color:rgb(34,141,141);background-color:rgb(32,146,140)">▄</span><span style="color:rgb(34,141,141);background-color:rgb(31,150,139)">▄</span><span style="color:rgb(33,142,141);background-color:rgb(31,154,138)">▄</span><span style="color:rgb(33,142,141);background-color:rgb(30,157,137)">▄</span><span style="color:rgb(33,142,141);background-color:rgb(31,159,136)">▄</span><span style="color:rgb(34,141,141);background-color:rgb(31,160,136)">▄</span><span style="color:rgb(35,139,141);background-color:rgb(31,160,136)">▄</span><span style="color:rgb(35,136,142);background-color:rgb(31,158,137)">▄</span><span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">┌──┐</span>
      <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(73,193,110);background-color:rgb(129,211,77)">▄</span><span style="color:rgb(67,190,113);background-color:rgb(120,209,82)">▄</span><span style="color:rgb(63,188,115);background-color:rgb(111,206,88)">▄</span><span style="color:rgb(60,187,117);background-color:rgb(102,204,93)">▄</span><span style="color:rgb(58,186,118);background-color:rgb(94,201,98)">▄</span><span style="color:rgb(57,186,118);background-color:rgb(86,198,102)">▄</span><span style="color:rgb(57,186,118);background-color:rgb(78,195,107)">▄</span><span style="color:rgb(58,186,118);background-color:rgb(71,192,111)">▄</span><span style="color:rgb(58,186,118);background-color:rgb(64,189,115)">▄</span><span style="color:rgb(59,187,117);background-color:rgb(57,185,118)">▄</span><span style="color:rgb(59,187,117);background-color:rgb(51,182,122)">▄</span><span style="color:rgb(59,187,117);background-color:rgb(46,179,125)">▄</span><span style="color:rgb(58,186,118);background-color:rgb(41,175,127)">▄</span><span style="color:rgb(56,185,119);background-color:rgb(38,172,130)">▄</span><span style="color:rgb(53,183,120);background-color:rgb(35,168,132)">▄</span><span style="color:rgb(49,181,123);background-color:rgb(33,165,134)">▄</span><span style="color:rgb(45,178,125);background-color:rgb(31,162,135)">▄</span><span style="color:rgb(40,174,128);background-color:rgb(31,158,137)">▄</span><span style="color:rgb(36,170,131);background-color:rgb(30,155,138)">▄</span><span style="color:rgb(32,164,134);background-color:rgb(31,152,139)">▄</span><span style="color:rgb(31,158,137);background-color:rgb(31,148,140)">▄</span><span style="color:rgb(31,152,139);background-color:rgb(32,145,140)">▄</span><span style="color:rgb(32,145,140);background-color:rgb(33,142,141)">▄</span><span style="color:rgb(35,138,141);background-color:rgb(35,139,141)">▄</span><span style="color:rgb(38,130,142);background-color:rgb(36,136,142)">▄</span><span style="color:rgb(41,123,142);background-color:rgb(37,132,142)">▄</span><span style="color:rgb(43,116,142);background-color:rgb(38,129,142)">▄</span><span style="color:rgb(46,109,142);background-color:rgb(39,126,142)">▄</span><span style="color:rgb(49,103,142);background-color:rgb(41,123,142)">▄</span><span style="color:rgb(52,97,141);background-color:rgb(42,119,142)">▄</span><span style="color:rgb(54,92,141);background-color:rgb(43,116,142)">▄</span><span style="color:rgb(56,87,140);background-color:rgb(45,113,142)">▄</span><span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(220,227,25);background-color:rgb(253,231,37)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
      <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(31,154,138);background-color:rgb(39,173,129)">▄</span><span style="color:rgb(31,152,139);background-color:rgb(36,170,131)">▄</span><span style="color:rgb(31,152,139);background-color:rgb(35,169,131)">▄</span><span style="color:rgb(31,153,138);background-color:rgb(35,169,131)">▄</span><span style="color:rgb(30,157,137);background-color:rgb(36,171,130)">▄</span><span style="color:rgb(31,162,135);background-color:rgb(39,173,129)">▄</span><span style="color:rgb(34,167,132);background-color:rgb(42,176,127)">▄</span><span style="color:rgb(40,174,128);background-color:rgb(47,180,124)">▄</span><span style="color:rgb(49,181,123);background-color:rgb(54,184,120)">▄</span><span style="color:rgb(61,187,116);background-color:rgb(60,187,116)">▄</span><span style="color:rgb(73,193,110);background-color:rgb(67,191,113)">▄</span><span style="color:rgb(85,198,103);background-color:rgb(73,193,109)">▄</span><span style="color:rgb(95,202,97);background-color:rgb(78,195,107)">▄</span><span style="color:rgb(102,204,93);background-color:rgb(80,196,106)">▄</span><span style="color:rgb(105,205,91);background-color:rgb(80,196,106)">▄</span><span style="color:rgb(103,204,93);background-color:rgb(76,195,108)">▄</span><span style="color:rgb(95,202,97);background-color:rgb(70,192,111)">▄</span><span style="color:rgb(84,198,103);background-color:rgb(61,188,116)">▄</span><span style="color:rgb(69,191,112);background-color:rgb(51,182,122)">▄</span><span style="color:rgb(53,183,121);background-color:rgb(41,175,127)">▄</span><span style="color:rgb(39,173,129);background-color:rgb(34,167,133)">▄</span><span style="color:rgb(31,161,135);background-color:rgb(30,157,137)">▄</span><span style="color:rgb(32,148,140);background-color:rgb(32,147,140)">▄</span><span style="color:rgb(36,135,142);background-color:rgb(35,136,142)">▄</span><span style="color:rgb(42,121,142);background-color:rgb(40,125,142)">▄</span><span style="color:rgb(47,106,142);background-color:rgb(44,114,142)">▄</span><span style="color:rgb(54,92,141);background-color:rgb(49,104,142)">▄</span><span style="color:rgb(60,79,138);background-color:rgb(53,93,141)">▄</span><span style="color:rgb(66,65,134);background-color:rgb(58,84,139)">▄</span><span style="color:rgb(69,54,129);background-color:rgb(62,75,137)">▄</span><span style="color:rgb(71,44,123);background-color:rgb(65,67,135)">▄</span><span style="color:rgb(72,37,117);background-color:rgb(67,61,133)">▄</span><span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(149,216,64);background-color:rgb(184,222,41)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
      <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(37,132,142);background-color:rgb(34,140,141)">▄</span><span style="color:rgb(38,130,142);background-color:rgb(35,138,141)">▄</span><span style="color:rgb(38,131,142);background-color:rgb(35,139,141)">▄</span><span style="color:rgb(36,134,142);background-color:rgb(34,141,141)">▄</span><span style="color:rgb(34,139,141);background-color:rgb(32,146,140)">▄</span><span style="color:rgb(32,146,140);background-color:rgb(31,152,139)">▄</span><span style="color:rgb(30,155,138);background-color:rgb(31,160,136)">▄</span><span style="color:rgb(32,165,134);background-color:rgb(35,169,131)">▄</span><span style="color:rgb(41,175,128);background-color:rgb(45,178,125)">▄</span><span style="color:rgb(55,184,120);background-color:rgb(59,186,117)">▄</span><span style="color:rgb(72,193,110);background-color:rgb(75,194,109)">▄</span><span style="color:rgb(90,200,100);background-color:rgb(91,200,99)">▄</span><span style="color:rgb(106,205,91);background-color:rgb(105,205,91)">▄</span><span style="color:rgb(118,208,84);background-color:rgb(116,208,85)">▄</span><span style="color:rgb(124,210,80);background-color:rgb(121,209,82)">▄</span><span style="color:rgb(123,210,80);background-color:rgb(120,209,82)">▄</span><span style="color:rgb(116,208,85);background-color:rgb(112,207,87)">▄</span><span style="color:rgb(102,204,93);background-color:rgb(99,203,95)">▄</span><span style="color:rgb(83,197,104);background-color:rgb(81,197,105)">▄</span><span style="color:rgb(62,188,116);background-color:rgb(61,188,116)">▄</span><span style="color:rgb(42,176,127);background-color:rgb(43,176,126)">▄</span><span style="color:rgb(31,162,135);background-color:rgb(32,163,135)">▄</span><span style="color:rgb(32,146,140);background-color:rgb(32,148,140)">▄</span><span style="color:rgb(38,129,142);background-color:rgb(37,132,142)">▄</span><span style="color:rgb(45,112,142);background-color:rgb(43,116,142)">▄</span><span style="color:rgb(53,95,141);background-color:rgb(50,100,142)">▄</span><span style="color:rgb(61,76,138);background-color:rgb(58,83,139)">▄</span><span style="color:rgb(68,58,131);background-color:rgb(65,66,135)">▄</span><span style="color:rgb(72,41,121);background-color:rgb(70,51,127)">▄</span><span style="color:rgb(72,26,108);background-color:rgb(72,37,117)">▄</span><span style="color:rgb(71,14,97);background-color:rgb(72,26,108)">▄</span><span style="color:rgb(69,4,87);background-color:rgb(71,17,100)">▄</span><span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(85,198,103);background-color:rgb(115,208,85)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
      <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(36,134,142);background-color:rgb(38,130,142)">▄</span><span style="color:rgb(37,132,142);background-color:rgb(39,128,142)">▄</span><span style="color:rgb(37,132,142);background-color:rgb(38,129,142)">▄</span><span style="color:rgb(36,134,142);background-color:rgb(37,132,142)">▄</span><span style="color:rgb(35,138,141);background-color:rgb(35,137,142)">▄</span><span style="color:rgb(33,144,140);background-color:rgb(33,144,141)">▄</span><span style="color:rgb(31,151,139);background-color:rgb(31,152,139)">▄</span><span style="color:rgb(31,159,136);background-color:rgb(31,162,135)">▄</span><span style="color:rgb(34,168,132);background-color:rgb(37,171,130)">▄</span><span style="color:rgb(42,176,127);background-color:rgb(49,181,123)">▄</span><span style="color:rgb(53,183,120);background-color:rgb(64,189,114)">▄</span><span style="color:rgb(65,190,114);background-color:rgb(81,196,105)">▄</span><span style="color:rgb(76,194,108);background-color:rgb(95,202,97)">▄</span><span style="color:rgb(84,198,103);background-color:rgb(106,205,91)">▄</span><span style="color:rgb(88,199,101);background-color:rgb(112,207,87)">▄</span><span style="color:rgb(86,198,102);background-color:rgb(111,207,87)">▄</span><span style="color:rgb(80,196,106);background-color:rgb(104,204,92)">▄</span><span style="color:rgb(69,191,112);background-color:rgb(91,200,99)">▄</span><span style="color:rgb(55,185,119);background-color:rgb(74,193,109)">▄</span><span style="color:rgb(41,175,127);background-color:rgb(54,184,120)">▄</span><span style="color:rgb(32,164,134);background-color:rgb(38,172,129)">▄</span><span style="color:rgb(31,151,139);background-color:rgb(31,158,137)">▄</span><span style="color:rgb(35,137,142);background-color:rgb(33,142,141)">▄</span><span style="color:rgb(41,122,142);background-color:rgb(39,126,142)">▄</span><span style="color:rgb(48,106,142);background-color:rgb(46,109,142)">▄</span><span style="color:rgb(55,90,140);background-color:rgb(54,91,141)">▄</span><span style="color:rgb(63,73,137);background-color:rgb(63,73,137)">▄</span><span style="color:rgb(68,56,130);background-color:rgb(69,55,129)">▄</span><span style="color:rgb(72,41,121);background-color:rgb(72,38,118)">▄</span><span style="color:rgb(72,27,109);background-color:rgb(72,23,105)">▄</span><span style="color:rgb(71,16,99);background-color:rgb(70,10,93)">▄</span><span style="color:rgb(70,7,90);background-color:rgb(68,1,84)">▄</span><span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(41,175,127);background-color:rgb(60,187,117)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
      <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(30,156,137);background-color:rgb(33,143,141)">▄</span><span style="color:rgb(31,154,138);background-color:rgb(34,141,141)">▄</span><span style="color:rgb(31,152,139);background-color:rgb(34,140,141)">▄</span><span style="color:rgb(31,151,139);background-color:rgb(34,141,141)">▄</span><span style="color:rgb(31,152,139);background-color:rgb(33,144,141)">▄</span><span style="color:rgb(31,153,138);background-color:rgb(32,148,140)">▄</span><span style="color:rgb(30,155,138);background-color:rgb(31,153,138)">▄</span><span style="color:rgb(31,158,137);background-color:rgb(31,158,137)">▄</span><span style="color:rgb(31,160,136);background-color:rgb(32,164,134)">▄</span><span style="color:rgb(32,163,135);background-color:rgb(36,170,131)">▄</span><span style="color:rgb(33,165,134);background-color:rgb(41,175,127)">▄</span><span style="color:rgb(34,167,133);background-color:rgb(47,180,124)">▄</span><span style="color:rgb(34,168,132);background-color:rgb(53,183,121)">▄</span><span style="color:rgb(34,168,132);background-color:rgb(56,185,119)">▄</span><span style="color:rgb(34,167,132);background-color:rgb(57,186,118)">▄</span><span style="color:rgb(33,165,133);background-color:rgb(55,185,119)">▄</span><span style="color:rgb(31,162,135);background-color:rgb(50,182,122)">▄</span><span style="color:rgb(31,158,137);background-color:rgb(44,177,126)">▄</span><span style="color:rgb(31,152,139);background-color:rgb(36,171,130)">▄</span><span style="color:rgb(32,146,140);background-color:rgb(31,162,135)">▄</span><span style="color:rgb(35,138,141);background-color:rgb(31,152,139)">▄</span><span style="color:rgb(38,130,142);background-color:rgb(34,141,141)">▄</span><span style="color:rgb(41,121,142);background-color:rgb(38,129,142)">▄</span><span style="color:rgb(45,111,142);background-color:rgb(43,117,142)">▄</span><span style="color:rgb(50,101,142);background-color:rgb(49,104,142)">▄</span><span style="color:rgb(54,91,141);background-color:rgb(55,90,140)">▄</span><span style="color:rgb(59,81,139);background-color:rgb(61,76,138)">▄</span><span style="color:rgb(63,71,136);background-color:rgb(67,62,133)">▄</span><span style="color:rgb(67,62,133);background-color:rgb(70,49,126)">▄</span><span style="color:rgb(69,53,128);background-color:rgb(72,38,118)">▄</span><span style="color:rgb(71,46,124);background-color:rgb(72,28,110)">▄</span><span style="color:rgb(72,40,120);background-color:rgb(72,21,104)">▄</span><span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(31,150,139);background-color:rgb(32,163,135)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
      <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(62,188,115);background-color:rgb(38,172,129)">▄</span><span style="color:rgb(56,185,119);background-color:rgb(35,169,131)">▄</span><span style="color:rgb(50,181,122);background-color:rgb(33,166,133)">▄</span><span style="color:rgb(44,177,126);background-color:rgb(32,164,134)">▄</span><span style="color:rgb(38,173,129);background-color:rgb(31,162,135)">▄</span><span style="color:rgb(34,168,132);background-color:rgb(31,160,136)">▄</span><span style="color:rgb(32,163,135);background-color:rgb(31,159,136)">▄</span><span style="color:rgb(31,158,137);background-color:rgb(31,158,137)">▄</span><span style="color:rgb(31,152,139);background-color:rgb(30,156,137)">▄</span><span style="color:rgb(32,147,140);background-color:rgb(30,155,138)">▄</span><span style="color:rgb(33,142,141);background-color:rgb(31,154,138)">▄</span><span style="color:rgb(35,137,142);background-color:rgb(31,152,139)">▄</span><span style="color:rgb(37,132,142);background-color:rgb(31,150,139)">▄</span><span style="color:rgb(39,127,142);background-color:rgb(32,148,140)">▄</span><span style="color:rgb(41,123,142);background-color:rgb(32,146,140)">▄</span><span style="color:rgb(42,119,142);background-color:rgb(33,143,141)">▄</span><span style="color:rgb(44,115,142);background-color:rgb(34,139,141)">▄</span><span style="color:rgb(45,112,142);background-color:rgb(36,136,142)">▄</span><span style="color:rgb(46,109,142);background-color:rgb(37,131,142)">▄</span><span style="color:rgb(47,107,142);background-color:rgb(39,127,142)">▄</span><span style="color:rgb(48,105,142);background-color:rgb(41,122,142)">▄</span><span style="color:rgb(49,103,142);background-color:rgb(43,117,142)">▄</span><span style="color:rgb(50,101,142);background-color:rgb(45,111,142)">▄</span><span style="color:rgb(51,100,141);background-color:rgb(48,106,142)">▄</span><span style="color:rgb(51,98,141);background-color:rgb(50,100,142)">▄</span><span style="color:rgb(52,96,141);background-color:rgb(53,94,141)">▄</span><span style="color:rgb(53,95,141);background-color:rgb(56,88,140)">▄</span><span style="color:rgb(54,93,141);background-color:rgb(59,82,139)">▄</span><span style="color:rgb(55,90,140);background-color:rgb(61,76,138)">▄</span><span style="color:rgb(56,88,140);background-color:rgb(64,70,136)">▄</span><span style="color:rgb(57,85,140);background-color:rgb(66,65,134)">▄</span><span style="color:rgb(59,81,139);background-color:rgb(67,60,132)">▄</span><span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(40,125,142);background-color:rgb(35,138,141)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
      <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(130,212,76);background-color:rgb(96,202,96)">▄</span><span style="color:rgb(119,209,83);background-color:rgb(87,199,102)">▄</span><span style="color:rgb(104,204,92);background-color:rgb(76,194,108)">▄</span><span style="color:rgb(86,198,103);background-color:rgb(64,189,115)">▄</span><span style="color:rgb(66,190,113);background-color:rgb(52,182,121)">▄</span><span style="color:rgb(48,180,123);background-color:rgb(41,175,128)">▄</span><span style="color:rgb(35,169,131);background-color:rgb(33,166,133)">▄</span><span style="color:rgb(30,157,137);background-color:rgb(31,157,137)">▄</span><span style="color:rgb(33,144,140);background-color:rgb(32,148,140)">▄</span><span style="color:rgb(37,132,142);background-color:rgb(34,139,141)">▄</span><span style="color:rgb(42,120,142);background-color:rgb(38,130,142)">▄</span><span style="color:rgb(47,108,142);background-color:rgb(41,122,142)">▄</span><span style="color:rgb(52,97,141);background-color:rgb(44,114,142)">▄</span><span style="color:rgb(56,87,140);background-color:rgb(47,107,142)">▄</span><span style="color:rgb(60,79,138);background-color:rgb(50,100,142)">▄</span><span style="color:rgb(63,72,137);background-color:rgb(52,95,141)">▄</span><span style="color:rgb(65,68,135);background-color:rgb(54,91,141)">▄</span><span style="color:rgb(66,65,134);background-color:rgb(56,89,140)">▄</span><span style="color:rgb(66,65,134);background-color:rgb(56,87,140)">▄</span><span style="color:rgb(65,67,135);background-color:rgb(57,87,140)">▄</span><span style="color:rgb(64,70,136);background-color:rgb(56,87,140)">▄</span><span style="color:rgb(62,75,138);background-color:rgb(56,89,140)">▄</span><span style="color:rgb(59,81,139);background-color:rgb(55,91,141)">▄</span><span style="color:rgb(56,88,140);background-color:rgb(53,93,141)">▄</span><span style="color:rgb(53,94,141);background-color:rgb(52,96,141)">▄</span><span style="color:rgb(50,100,142);background-color:rgb(51,99,141)">▄</span><span style="color:rgb(48,105,142);background-color:rgb(50,101,142)">▄</span><span style="color:rgb(46,110,142);background-color:rgb(49,102,142)">▄</span><span style="color:rgb(45,113,142);background-color:rgb(49,103,142)">▄</span><span style="color:rgb(44,115,142);background-color:rgb(49,103,142)">▄</span><span style="color:rgb(44,115,142);background-color:rgb(50,101,142)">▄</span><span style="color:rgb(45,113,142);background-color:rgb(51,99,141)">▄</span><span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(51,99,141);background-color:rgb(45,112,142)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
      <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(167,219,52);background-color:rgb(156,217,60)">▄</span><span style="color:rgb(154,217,61);background-color:rgb(143,215,68)">▄</span><span style="color:rgb(134,213,73);background-color:rgb(125,210,79)">▄</span><span style="color:rgb(109,206,89);background-color:rgb(102,204,93)">▄</span><span style="color:rgb(81,196,105);background-color:rgb(77,195,107)">▄</span><span style="color:rgb(55,184,120);background-color:rgb(54,184,120)">▄</span><span style="color:rgb(36,170,131);background-color:rgb(36,170,131)">▄</span><span style="color:rgb(31,154,138);background-color:rgb(30,156,137)">▄</span><span style="color:rgb(35,137,142);background-color:rgb(34,141,141)">▄</span><span style="color:rgb(42,120,142);background-color:rgb(40,125,142)">▄</span><span style="color:rgb(49,104,142);background-color:rgb(46,111,142)">▄</span><span style="color:rgb(56,88,140);background-color:rgb(52,96,141)">▄</span><span style="color:rgb(63,72,137);background-color:rgb(58,83,139)">▄</span><span style="color:rgb(68,58,131);background-color:rgb(64,70,136)">▄</span><span style="color:rgb(71,46,124);background-color:rgb(67,60,132)">▄</span><span style="color:rgb(72,37,118);background-color:rgb(70,52,128)">▄</span><span style="color:rgb(72,32,113);background-color:rgb(71,47,125)">▄</span><span style="color:rgb(72,30,112);background-color:rgb(71,45,123)">▄</span><span style="color:rgb(72,32,113);background-color:rgb(71,46,124)">▄</span><span style="color:rgb(72,37,117);background-color:rgb(70,49,126)">▄</span><span style="color:rgb(71,45,123);background-color:rgb(69,56,130)">▄</span><span style="color:rgb(69,54,129);background-color:rgb(66,63,134)">▄</span><span style="color:rgb(66,65,134);background-color:rgb(63,73,137)">▄</span><span style="color:rgb(61,77,138);background-color:rgb(59,82,139)">▄</span><span style="color:rgb(56,88,140);background-color:rgb(54,91,141)">▄</span><span style="color:rgb(51,99,141);background-color:rgb(50,100,142)">▄</span><span style="color:rgb(47,108,142);background-color:rgb(47,108,142)">▄</span><span style="color:rgb(43,116,142);background-color:rgb(44,115,142)">▄</span><span style="color:rgb(41,122,142);background-color:rgb(42,120,142)">▄</span><span style="color:rgb(39,126,142);background-color:rgb(41,123,142)">▄</span><span style="color:rgb(39,128,142);background-color:rgb(40,124,142)">▄</span><span style="color:rgb(39,127,142);background-color:rgb(41,122,142)">▄</span><span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(64,71,136);background-color:rgb(57,86,140)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
      <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(141,214,69);background-color:rgb(162,218,55)">▄</span><span style="color:rgb(128,211,77);background-color:rgb(149,216,64)">▄</span><span style="color:rgb(110,206,88);background-color:rgb(129,211,77)">▄</span><span style="color:rgb(87,199,102);background-color:rgb(104,204,92)">▄</span><span style="color:rgb(64,189,115);background-color:rgb(76,195,108)">▄</span><span style="color:rgb(43,176,126);background-color:rgb(51,182,122)">▄</span><span style="color:rgb(31,162,135);background-color:rgb(34,167,133)">▄</span><span style="color:rgb(32,146,140);background-color:rgb(31,150,139)">▄</span><span style="color:rgb(38,130,142);background-color:rgb(37,133,142)">▄</span><span style="color:rgb(44,114,142);background-color:rgb(43,116,142)">▄</span><span style="color:rgb(51,98,141);background-color:rgb(51,100,141)">▄</span><span style="color:rgb(59,82,139);background-color:rgb(58,83,139)">▄</span><span style="color:rgb(65,66,135);background-color:rgb(65,67,135)">▄</span><span style="color:rgb(70,52,128);background-color:rgb(70,52,128)">▄</span><span style="color:rgb(72,41,120);background-color:rgb(72,40,120)">▄</span><span style="color:rgb(72,32,113);background-color:rgb(72,31,112)">▄</span><span style="color:rgb(72,27,109);background-color:rgb(72,25,107)">▄</span><span style="color:rgb(72,25,107);background-color:rgb(72,23,106)">▄</span><span style="color:rgb(72,26,108);background-color:rgb(72,25,107)">▄</span><span style="color:rgb(72,31,112);background-color:rgb(72,30,112)">▄</span><span style="color:rgb(72,38,118);background-color:rgb(72,39,119)">▄</span><span style="color:rgb(71,47,125);background-color:rgb(70,49,126)">▄</span><span style="color:rgb(68,58,131);background-color:rgb(67,61,132)">▄</span><span style="color:rgb(64,69,136);background-color:rgb(63,73,137)">▄</span><span style="color:rgb(59,80,139);background-color:rgb(57,85,140)">▄</span><span style="color:rgb(55,91,141);background-color:rgb(52,96,141)">▄</span><span style="color:rgb(50,100,142);background-color:rgb(48,106,142)">▄</span><span style="color:rgb(47,107,142);background-color:rgb(44,114,142)">▄</span><span style="color:rgb(45,113,142);background-color:rgb(42,120,142)">▄</span><span style="color:rgb(43,117,142);background-color:rgb(40,124,142)">▄</span><span style="color:rgb(43,118,142);background-color:rgb(40,126,142)">▄</span><span style="color:rgb(43,117,142);background-color:rgb(40,125,142)">▄</span><span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(72,38,119);background-color:rgb(69,55,129)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
      <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(65,190,114);background-color:rgb(106,205,91)">▄</span><span style="color:rgb(58,186,118);background-color:rgb(95,201,97)">▄</span><span style="color:rgb(49,181,123);background-color:rgb(80,196,106)">▄</span><span style="color:rgb(40,174,128);background-color:rgb(63,189,115)">▄</span><span style="color:rgb(33,166,133);background-color:rgb(46,179,124)">▄</span><span style="color:rgb(30,156,137);background-color:rgb(34,168,132)">▄</span><span style="color:rgb(32,146,140);background-color:rgb(30,155,138)">▄</span><span style="color:rgb(36,135,142);background-color:rgb(34,141,141)">▄</span><span style="color:rgb(40,124,142);background-color:rgb(39,127,142)">▄</span><span style="color:rgb(45,113,142);background-color:rgb(45,113,142)">▄</span><span style="color:rgb(50,102,142);background-color:rgb(51,99,141)">▄</span><span style="color:rgb(55,91,141);background-color:rgb(57,85,140)">▄</span><span style="color:rgb(59,81,139);background-color:rgb(63,71,136)">▄</span><span style="color:rgb(63,71,136);background-color:rgb(68,59,132)">▄</span><span style="color:rgb(67,63,133);background-color:rgb(70,49,126)">▄</span><span style="color:rgb(69,56,130);background-color:rgb(72,41,121)">▄</span><span style="color:rgb(70,51,127);background-color:rgb(72,36,117)">▄</span><span style="color:rgb(70,48,126);background-color:rgb(72,33,115)">▄</span><span style="color:rgb(71,47,125);background-color:rgb(72,34,115)">▄</span><span style="color:rgb(70,48,126);background-color:rgb(72,37,117)">▄</span><span style="color:rgb(70,51,127);background-color:rgb(71,42,122)">▄</span><span style="color:rgb(69,54,129);background-color:rgb(70,49,126)">▄</span><span style="color:rgb(68,59,132);background-color:rgb(68,58,131)">▄</span><span style="color:rgb(66,64,134);background-color:rgb(65,66,135)">▄</span><span style="color:rgb(64,70,136);background-color:rgb(62,75,138)">▄</span><span style="color:rgb(62,75,137);background-color:rgb(58,84,139)">▄</span><span style="color:rgb(60,79,138);background-color:rgb(55,91,141)">▄</span><span style="color:rgb(58,82,139);background-color:rgb(52,97,141)">▄</span><span style="color:rgb(57,85,140);background-color:rgb(50,101,142)">▄</span><span style="color:rgb(57,86,140);background-color:rgb(49,104,142)">▄</span><span style="color:rgb(57,85,140);background-color:rgb(48,104,142)">▄</span><span style="color:rgb(58,83,139);background-color:rgb(49,103,142)">▄</span><span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(68,1,84);background-color:rgb(72,21,103)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
    <span style="color:rgb(128,128,128)">1</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(32,146,140);background-color:rgb(35,169,131)">▄</span><span style="color:rgb(33,142,141);background-color:rgb(33,165,133)">▄</span><span style="color:rgb(34,139,141);background-color:rgb(31,161,136)">▄</span><span style="color:rgb(36,135,142);background-color:rgb(30,156,138)">▄</span><span style="color:rgb(37,132,142);background-color:rgb(31,149,139)">▄</span><span style="color:rgb(38,129,142);background-color:rgb(33,143,141)">▄</span><span style="color:rgb(40,125,142);background-color:rgb(36,136,142)">▄</span><span style="color:rgb(41,122,142);background-color:rgb(38,129,142)">▄</span><span style="color:rgb(42,118,142);background-color:rgb(41,121,142)">▄</span><span style="color:rgb(44,115,142);background-color:rgb(44,114,142)">▄</span><span style="color:rgb(45,111,142);background-color:rgb(48,106,142)">▄</span><span style="color:rgb(47,108,142);background-color:rgb(51,99,141)">▄</span><span style="color:rgb(48,104,142);background-color:rgb(54,92,141)">▄</span><span style="color:rgb(50,101,142);background-color:rgb(57,85,140)">▄</span><span style="color:rgb(52,97,141);background-color:rgb(60,80,139)">▄</span><span style="color:rgb(53,93,141);background-color:rgb(62,74,137)">▄</span><span style="color:rgb(55,90,140);background-color:rgb(64,70,136)">▄</span><span style="color:rgb(57,86,140);background-color:rgb(65,67,135)">▄</span><span style="color:rgb(59,82,139);background-color:rgb(66,64,134)">▄</span><span style="color:rgb(61,78,138);background-color:rgb(67,63,133)">▄</span><span style="color:rgb(62,74,137);background-color:rgb(67,62,133)">▄</span><span style="color:rgb(64,70,136);background-color:rgb(67,62,133)">▄</span><span style="color:rgb(66,65,134);background-color:rgb(67,62,133)">▄</span><span style="color:rgb(67,61,133);background-color:rgb(67,63,133)">▄</span><span style="color:rgb(68,57,130);background-color:rgb(66,63,133)">▄</span><span style="color:rgb(70,52,128);background-color:rgb(66,64,134)">▄</span><span style="color:rgb(71,48,125);background-color:rgb(66,64,134)">▄</span><span style="color:rgb(71,43,122);background-color:rgb(66,64,134)">▄</span><span style="color:rgb(72,39,119);background-color:rgb(66,64,134)">▄</span><span style="color:rgb(72,34,115);background-color:rgb(67,62,133)">▄</span><span style="color:rgb(72,29,111);background-color:rgb(68,60,132)">▄</span><span style="color:rgb(72,25,107);background-color:rgb(69,56,130)">▄</span><span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">└──┘</span>
      <span style="color:rgb(128,128,128)">└────────────────────────────────┘</span> <span style="color:rgb(128,128,128)">-2</span>  
       <span style="color:rgb(128,128,128)">1</span>                             <span style="color:rgb(128,128,128)">32</span></pre>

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

<pre class="ansi-plot">      ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(255,255,255)">contourplot</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀     
      <span style="color:rgb(128,128,128)">┌────────────────────────────────────────┐</span>  <span style="color:rgb(128,128,128)">1</span>  
    <span style="color:rgb(128,128,128)">2</span> <span style="color:rgb(128,128,128)">│</span>⠀<span style="color:rgb(252,165,10)">⠉</span><span style="color:rgb(252,165,10)">⠑</span><span style="color:rgb(252,165,10)">⠒</span><span style="color:rgb(252,165,10)">⠒</span><span style="color:rgb(252,165,10)">⠒</span><span style="color:rgb(252,165,10)">⠊</span><span style="color:rgb(252,165,10)">⠉</span>⠀<span style="color:rgb(221,81,58)">⡠</span><span style="color:rgb(221,81,58)">⠞</span>⠀⠀<span style="color:rgb(147,38,103)">⠘</span><span style="color:rgb(147,38,103)">⠤</span><span style="color:rgb(147,38,103)">⣀</span><span style="color:rgb(66,10,104)">⠈</span><span style="color:rgb(66,10,104)">⠉</span><span style="color:rgb(66,10,104)">⠒</span><span style="color:rgb(66,10,104)">⠒</span><span style="color:rgb(66,10,104)">⠒</span><span style="color:rgb(66,10,104)">⠒</span><span style="color:rgb(66,10,104)">⠊</span><span style="color:rgb(66,10,104)">⠁</span><span style="color:rgb(147,38,103)">⢀</span><span style="color:rgb(147,38,103)">⡤</span><span style="color:rgb(147,38,103)">⠎</span>⠀⠀<span style="color:rgb(221,81,58)">⠳</span><span style="color:rgb(221,81,58)">⢄</span><span style="color:rgb(221,81,58)">⡀</span><span style="color:rgb(252,165,10)">⠉</span><span style="color:rgb(252,165,10)">⠉</span><span style="color:rgb(252,165,10)">⠒</span><span style="color:rgb(252,165,10)">⠒</span><span style="color:rgb(252,165,10)">⠒</span><span style="color:rgb(252,165,10)">⠒</span><span style="color:rgb(252,165,10)">⠉</span>⠀<span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">┌──┐</span>
      <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(221,81,58)">⠉</span><span style="color:rgb(221,81,58)">⠉</span><span style="color:rgb(221,81,58)">⠉</span><span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⡉</span><span style="color:rgb(221,81,58)">⠉</span><span style="color:rgb(221,81,58)">⠉</span><span style="color:rgb(221,81,58)">⠉</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(147,38,103)">⠉</span><span style="color:rgb(147,38,103)">⠉</span><span style="color:rgb(147,38,103)">⠉</span><span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⡉</span><span style="color:rgb(147,38,103)">⠉</span><span style="color:rgb(147,38,103)">⠉</span><span style="color:rgb(147,38,103)">⠁</span>⠀⠀⠀⠀⠀⠀<span style="color:rgb(221,81,58)">⠈</span><span style="color:rgb(221,81,58)">⠉</span><span style="color:rgb(221,81,58)">⠉</span><span style="color:rgb(221,81,58)">⠉</span><span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⠉</span><span style="color:rgb(221,81,58)">⠉</span><span style="color:rgb(221,81,58)">⠉</span><span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(242,242,124);background-color:rgb(252,255,164)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
      <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(147,38,103)">⠉</span><span style="color:rgb(147,38,103)">⢉</span><span style="color:rgb(147,38,103)">⣉</span><span style="color:rgb(147,38,103)">⣁</span><span style="color:rgb(66,10,104)">⣀</span><span style="color:rgb(147,38,103)">⣈</span><span style="color:rgb(147,38,103)">⣉</span><span style="color:rgb(147,38,103)">⠉</span><span style="color:rgb(147,38,103)">⠉</span><span style="color:rgb(147,38,103)">⠒</span><span style="color:rgb(147,38,103)">⢄</span>⠀⠀<span style="color:rgb(221,81,58)">⢠</span><span style="color:rgb(221,81,58)">⠔</span><span style="color:rgb(221,81,58)">⠋</span><span style="color:rgb(221,81,58)">⠉</span><span style="color:rgb(252,165,10)">⢉</span><span style="color:rgb(252,165,10)">⣉</span><span style="color:rgb(252,165,10)">⣀</span><span style="color:rgb(252,165,10)">⣀</span><span style="color:rgb(252,165,10)">⣈</span><span style="color:rgb(252,165,10)">⡉</span><span style="color:rgb(221,81,58)">⠉</span><span style="color:rgb(221,81,58)">⠉</span><span style="color:rgb(221,81,58)">⠲</span><span style="color:rgb(221,81,58)">⡄</span>⠀⠀<span style="color:rgb(147,38,103)">⡠</span><span style="color:rgb(147,38,103)">⠔</span><span style="color:rgb(147,38,103)">⠋</span><span style="color:rgb(147,38,103)">⠉</span><span style="color:rgb(147,38,103)">⣉</span><span style="color:rgb(147,38,103)">⣉</span><span style="color:rgb(66,10,104)">⣀</span><span style="color:rgb(66,10,104)">⣀</span><span style="color:rgb(147,38,103)">⣉</span><span style="color:rgb(147,38,103)">⡉</span><span style="color:rgb(147,38,103)">⠉</span><span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(248,204,54);background-color:rgb(244,224,85)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
      <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(66,10,104)">⡔</span><span style="color:rgb(66,10,104)">⠁</span>⠀⠀⠀⠀⠀<span style="color:rgb(66,10,104)">⠑</span><span style="color:rgb(66,10,104)">⢆</span>⠀<span style="color:rgb(147,38,103)">⠘</span><span style="color:rgb(147,38,103)">⡄</span>⠀<span style="color:rgb(221,81,58)">⡎</span>⠀<span style="color:rgb(252,165,10)">⢀</span><span style="color:rgb(252,165,10)">⠖</span><span style="color:rgb(252,165,10)">⠁</span>⠀⠀⠀⠀<span style="color:rgb(252,165,10)">⠈</span><span style="color:rgb(252,165,10)">⠑</span><span style="color:rgb(252,165,10)">⡄</span>⠀<span style="color:rgb(221,81,58)">⢸</span>⠀<span style="color:rgb(147,38,103)">⢀</span><span style="color:rgb(147,38,103)">⠇</span>⠀<span style="color:rgb(66,10,104)">⡠</span><span style="color:rgb(66,10,104)">⠊</span><span style="color:rgb(66,10,104)">⠁</span>⠀⠀⠀⠀<span style="color:rgb(66,10,104)">⠈</span><span style="color:rgb(66,10,104)">⢣</span><span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(252,165,10);background-color:rgb(251,184,29)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
      <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(66,10,104)">⢸</span>⠀⠀<span style="color:rgb(147,38,103)">⡇</span>⠀<span style="color:rgb(221,81,58)">⡇</span>⠀<span style="color:rgb(252,165,10)">⡏</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(252,165,10)">⢸</span>⠀<span style="color:rgb(221,81,58)">⢸</span>⠀<span style="color:rgb(147,38,103)">⢸</span>⠀⠀<span style="color:rgb(66,10,104)">⡇</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(246,127,19);background-color:rgb(250,146,7)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
      <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(66,10,104)">⢆</span><span style="color:rgb(66,10,104)">⡀</span>⠀⠀⠀⠀⠀<span style="color:rgb(66,10,104)">⣀</span><span style="color:rgb(66,10,104)">⠞</span>⠀<span style="color:rgb(147,38,103)">⢠</span><span style="color:rgb(147,38,103)">⠃</span>⠀<span style="color:rgb(221,81,58)">⢇</span>⠀<span style="color:rgb(252,165,10)">⠸</span><span style="color:rgb(252,165,10)">⢄</span><span style="color:rgb(252,165,10)">⡀</span>⠀⠀⠀⠀<span style="color:rgb(252,165,10)">⢀</span><span style="color:rgb(252,165,10)">⣠</span><span style="color:rgb(252,165,10)">⠇</span>⠀<span style="color:rgb(221,81,58)">⣸</span>⠀<span style="color:rgb(147,38,103)">⠘</span><span style="color:rgb(147,38,103)">⡆</span>⠀<span style="color:rgb(66,10,104)">⠣</span><span style="color:rgb(66,10,104)">⢄</span>⠀⠀⠀⠀⠀<span style="color:rgb(66,10,104)">⢀</span><span style="color:rgb(66,10,104)">⡰</span><span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(231,95,45);background-color:rgb(240,110,33)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
      <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(147,38,103)">⣀</span><span style="color:rgb(66,10,104)">⠈</span><span style="color:rgb(66,10,104)">⠉</span><span style="color:rgb(66,10,104)">⠑</span><span style="color:rgb(66,10,104)">⠒</span><span style="color:rgb(66,10,104)">⠊</span><span style="color:rgb(66,10,104)">⠉</span><span style="color:rgb(66,10,104)">⠁</span><span style="color:rgb(147,38,103)">⣀</span><span style="color:rgb(147,38,103)">⡤</span><span style="color:rgb(147,38,103)">⠎</span>⠀⠀<span style="color:rgb(221,81,58)">⠘</span><span style="color:rgb(221,81,58)">⠦</span><span style="color:rgb(221,81,58)">⣀</span><span style="color:rgb(221,81,58)">⣀</span><span style="color:rgb(252,165,10)">⠈</span><span style="color:rgb(252,165,10)">⠉</span><span style="color:rgb(252,165,10)">⠒</span><span style="color:rgb(252,165,10)">⠒</span><span style="color:rgb(252,165,10)">⠊</span><span style="color:rgb(252,165,10)">⠉</span><span style="color:rgb(221,81,58)">⢀</span><span style="color:rgb(221,81,58)">⣀</span><span style="color:rgb(221,81,58)">⡤</span><span style="color:rgb(221,81,58)">⠃</span>⠀⠀<span style="color:rgb(147,38,103)">⠑</span><span style="color:rgb(147,38,103)">⠤</span><span style="color:rgb(147,38,103)">⣀</span><span style="color:rgb(147,38,103)">⡀</span><span style="color:rgb(66,10,104)">⠉</span><span style="color:rgb(66,10,104)">⠉</span><span style="color:rgb(66,10,104)">⠒</span><span style="color:rgb(66,10,104)">⠒</span><span style="color:rgb(66,10,104)">⠉</span><span style="color:rgb(66,10,104)">⠉</span><span style="color:rgb(147,38,103)">⢀</span><span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(208,69,69);background-color:rgb(221,81,58)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
      <span style="color:rgb(128,128,128)">│</span>⠀<span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⣉</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⡁</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(221,81,58)">⢈</span><span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⡁</span><span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(179,51,89);background-color:rgb(194,59,80)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
      <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(221,81,58)">⠉</span><span style="color:rgb(252,165,10)">⣀</span><span style="color:rgb(252,165,10)">⣀</span><span style="color:rgb(252,165,10)">⡤</span><span style="color:rgb(252,165,10)">⠤</span><span style="color:rgb(252,165,10)">⢄</span><span style="color:rgb(252,165,10)">⣀</span><span style="color:rgb(252,165,10)">⡀</span><span style="color:rgb(221,81,58)">⠉</span><span style="color:rgb(221,81,58)">⠓</span><span style="color:rgb(221,81,58)">⢆</span>⠀⠀<span style="color:rgb(147,38,103)">⢠</span><span style="color:rgb(147,38,103)">⠖</span><span style="color:rgb(147,38,103)">⠉</span><span style="color:rgb(147,38,103)">⠉</span><span style="color:rgb(66,10,104)">⢀</span><span style="color:rgb(66,10,104)">⣀</span><span style="color:rgb(66,10,104)">⠤</span><span style="color:rgb(66,10,104)">⠤</span><span style="color:rgb(66,10,104)">⢄</span><span style="color:rgb(66,10,104)">⡀</span><span style="color:rgb(147,38,103)">⠈</span><span style="color:rgb(147,38,103)">⠉</span><span style="color:rgb(147,38,103)">⠓</span><span style="color:rgb(147,38,103)">⡄</span>⠀⠀<span style="color:rgb(221,81,58)">⢠</span><span style="color:rgb(221,81,58)">⠒</span><span style="color:rgb(221,81,58)">⠉</span><span style="color:rgb(221,81,58)">⠁</span><span style="color:rgb(252,165,10)">⣀</span><span style="color:rgb(252,165,10)">⣀</span><span style="color:rgb(252,165,10)">⠤</span><span style="color:rgb(252,165,10)">⠤</span><span style="color:rgb(252,165,10)">⣀</span><span style="color:rgb(252,165,10)">⣀</span><span style="color:rgb(221,81,58)">⠈</span><span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(147,38,103);background-color:rgb(164,44,97)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
      <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(252,165,10)">⠖</span><span style="color:rgb(252,165,10)">⠁</span>⠀⠀⠀⠀⠀<span style="color:rgb(252,165,10)">⠉</span><span style="color:rgb(252,165,10)">⢢</span>⠀<span style="color:rgb(221,81,58)">⠘</span><span style="color:rgb(221,81,58)">⡄</span>⠀<span style="color:rgb(147,38,103)">⡎</span>⠀<span style="color:rgb(66,10,104)">⢠</span><span style="color:rgb(66,10,104)">⠊</span><span style="color:rgb(66,10,104)">⠁</span>⠀⠀⠀⠀<span style="color:rgb(66,10,104)">⠈</span><span style="color:rgb(66,10,104)">⠑</span><span style="color:rgb(66,10,104)">⡆</span>⠀<span style="color:rgb(147,38,103)">⢹</span>⠀<span style="color:rgb(221,81,58)">⢠</span><span style="color:rgb(221,81,58)">⠇</span>⠀<span style="color:rgb(252,165,10)">⡔</span><span style="color:rgb(252,165,10)">⠊</span>⠀⠀⠀⠀⠀<span style="color:rgb(252,165,10)">⠈</span><span style="color:rgb(252,165,10)">⠱</span><span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(115,26,110);background-color:rgb(131,32,107)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
      <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(252,165,10)">⢸</span>⠀⠀<span style="color:rgb(221,81,58)">⡇</span>⠀<span style="color:rgb(147,38,103)">⡇</span>⠀<span style="color:rgb(66,10,104)">⡇</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(66,10,104)">⢸</span>⠀<span style="color:rgb(147,38,103)">⢸</span>⠀<span style="color:rgb(221,81,58)">⢸</span>⠀⠀<span style="color:rgb(252,165,10)">⡇</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(83,14,109);background-color:rgb(99,20,110)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
      <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(252,165,10)">⠧</span><span style="color:rgb(252,165,10)">⣀</span>⠀⠀⠀⠀⠀<span style="color:rgb(252,165,10)">⣠</span><span style="color:rgb(252,165,10)">⠞</span>⠀<span style="color:rgb(221,81,58)">⢠</span><span style="color:rgb(221,81,58)">⠃</span>⠀<span style="color:rgb(147,38,103)">⢇</span>⠀<span style="color:rgb(66,10,104)">⠘</span><span style="color:rgb(66,10,104)">⢆</span><span style="color:rgb(66,10,104)">⣀</span>⠀⠀⠀⠀<span style="color:rgb(66,10,104)">⢀</span><span style="color:rgb(66,10,104)">⡠</span><span style="color:rgb(66,10,104)">⠃</span>⠀<span style="color:rgb(147,38,103)">⢸</span>⠀<span style="color:rgb(221,81,58)">⠘</span><span style="color:rgb(221,81,58)">⡆</span>⠀<span style="color:rgb(252,165,10)">⠓</span><span style="color:rgb(252,165,10)">⢄</span><span style="color:rgb(252,165,10)">⡀</span>⠀⠀⠀⠀<span style="color:rgb(252,165,10)">⢀</span><span style="color:rgb(252,165,10)">⡼</span><span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(48,10,92);background-color:rgb(66,10,104)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
      <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(221,81,58)">⣀</span><span style="color:rgb(252,165,10)">⣈</span><span style="color:rgb(252,165,10)">⣉</span><span style="color:rgb(252,165,10)">⡉</span><span style="color:rgb(252,165,10)">⠉</span><span style="color:rgb(252,165,10)">⢉</span><span style="color:rgb(252,165,10)">⣉</span><span style="color:rgb(221,81,58)">⣀</span><span style="color:rgb(221,81,58)">⣀</span><span style="color:rgb(221,81,58)">⠤</span><span style="color:rgb(221,81,58)">⠊</span>⠀⠀<span style="color:rgb(147,38,103)">⠘</span><span style="color:rgb(147,38,103)">⠢</span><span style="color:rgb(147,38,103)">⣄</span><span style="color:rgb(147,38,103)">⣀</span><span style="color:rgb(147,38,103)">⣈</span><span style="color:rgb(147,38,103)">⣉</span><span style="color:rgb(66,10,104)">⠉</span><span style="color:rgb(66,10,104)">⠉</span><span style="color:rgb(147,38,103)">⢉</span><span style="color:rgb(147,38,103)">⣁</span><span style="color:rgb(147,38,103)">⣀</span><span style="color:rgb(147,38,103)">⣀</span><span style="color:rgb(147,38,103)">⠴</span><span style="color:rgb(147,38,103)">⠃</span>⠀⠀<span style="color:rgb(221,81,58)">⠙</span><span style="color:rgb(221,81,58)">⠢</span><span style="color:rgb(221,81,58)">⣄</span><span style="color:rgb(221,81,58)">⣀</span><span style="color:rgb(252,165,10)">⣉</span><span style="color:rgb(252,165,10)">⣉</span><span style="color:rgb(252,165,10)">⠉</span><span style="color:rgb(252,165,10)">⠉</span><span style="color:rgb(252,165,10)">⣉</span><span style="color:rgb(252,165,10)">⣁</span><span style="color:rgb(221,81,58)">⣀</span><span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(16,10,46);background-color:rgb(31,12,71)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
      <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(147,38,103)">⣀</span><span style="color:rgb(147,38,103)">⣀</span><span style="color:rgb(147,38,103)">⣀</span><span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⣁</span><span style="color:rgb(147,38,103)">⣀</span><span style="color:rgb(147,38,103)">⣀</span><span style="color:rgb(147,38,103)">⣀</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(221,81,58)">⣀</span><span style="color:rgb(221,81,58)">⣀</span><span style="color:rgb(221,81,58)">⣀</span><span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⣁</span><span style="color:rgb(221,81,58)">⣀</span><span style="color:rgb(221,81,58)">⣀</span><span style="color:rgb(221,81,58)">⡀</span>⠀⠀⠀⠀⠀⠀<span style="color:rgb(147,38,103)">⢀</span><span style="color:rgb(147,38,103)">⣀</span><span style="color:rgb(147,38,103)">⣀</span><span style="color:rgb(147,38,103)">⣀</span><span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(221,81,58)">⣉</span><span style="color:rgb(147,38,103)">⣀</span><span style="color:rgb(147,38,103)">⣀</span><span style="color:rgb(147,38,103)">⣀</span><span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(0,0,4);background-color:rgb(5,4,23)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
   <span style="color:rgb(128,128,128)">-2</span> <span style="color:rgb(128,128,128)">│</span>⠀<span style="color:rgb(66,10,104)">⣀</span><span style="color:rgb(66,10,104)">⠤</span><span style="color:rgb(66,10,104)">⠤</span><span style="color:rgb(66,10,104)">⠤</span><span style="color:rgb(66,10,104)">⠤</span><span style="color:rgb(66,10,104)">⢄</span><span style="color:rgb(66,10,104)">⣀</span>⠀<span style="color:rgb(147,38,103)">⠙</span><span style="color:rgb(147,38,103)">⢆</span>⠀⠀<span style="color:rgb(221,81,58)">⣠</span><span style="color:rgb(221,81,58)">⠒</span><span style="color:rgb(221,81,58)">⠉</span><span style="color:rgb(252,165,10)">⢀</span><span style="color:rgb(252,165,10)">⣀</span><span style="color:rgb(252,165,10)">⠤</span><span style="color:rgb(252,165,10)">⠤</span><span style="color:rgb(252,165,10)">⠤</span><span style="color:rgb(252,165,10)">⠤</span><span style="color:rgb(252,165,10)">⢄</span><span style="color:rgb(252,165,10)">⡀</span><span style="color:rgb(221,81,58)">⠈</span><span style="color:rgb(221,81,58)">⠓</span><span style="color:rgb(221,81,58)">⡆</span>⠀⠀<span style="color:rgb(147,38,103)">⡰</span><span style="color:rgb(147,38,103)">⠊</span><span style="color:rgb(147,38,103)">⠁</span><span style="color:rgb(66,10,104)">⣀</span><span style="color:rgb(66,10,104)">⣀</span><span style="color:rgb(66,10,104)">⠤</span><span style="color:rgb(66,10,104)">⠤</span><span style="color:rgb(66,10,104)">⠤</span><span style="color:rgb(66,10,104)">⠤</span><span style="color:rgb(66,10,104)">⣀</span>⠀<span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">└──┘</span>
      <span style="color:rgb(128,128,128)">└────────────────────────────────────────┘</span> <span style="color:rgb(128,128,128)">-1</span>  
      ⠀<span style="color:rgb(128,128,128)">-2</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">2</span>⠀</pre>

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

<pre class="ansi-plot">    ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(255,255,255)">surfaceplot</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀     
    <span style="color:rgb(128,128,128)">┌────────────────────────────────────────┐</span>  <span style="color:rgb(128,128,128)">20</span> 
    <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">┌──┐</span>
    <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(228,228,25);background-color:rgb(253,231,37)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
    <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(174,220,48);background-color:rgb(201,224,31)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
    <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(122,209,81);background-color:rgb(147,215,65)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
    <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(205,225,30)">⣠</span><span style="color:rgb(201,224,31)">⡾</span><span style="color:rgb(208,225,28)">⣿</span><span style="color:rgb(205,225,30)">⡿</span><span style="color:rgb(196,224,34)">⣷</span><span style="color:rgb(198,224,33)">⣄</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(77,195,108);background-color:rgb(98,202,95)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
    <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(131,212,75)">⣴</span><span style="color:rgb(155,217,60)">⣿</span><span style="color:rgb(145,215,66)">⣾</span><span style="color:rgb(153,217,62)">⣷</span><span style="color:rgb(150,216,63)">⣽</span><span style="color:rgb(138,213,71)">⣿</span><span style="color:rgb(159,218,57)">⣿</span><span style="color:rgb(131,212,75)">⣧</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(44,177,126);background-color:rgb(58,186,118)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
    <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(76,194,108)">⣸</span><span style="color:rgb(76,194,108)">⣿</span><span style="color:rgb(82,197,105)">⣿</span><span style="color:rgb(88,199,101)">⣾</span><span style="color:rgb(87,199,102)">⣿</span><span style="color:rgb(105,205,91)">⣿</span><span style="color:rgb(93,201,98)">⣿</span><span style="color:rgb(83,197,104)">⣿</span><span style="color:rgb(90,200,100)">⣿</span><span style="color:rgb(90,200,100)">⣇</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(31,158,136);background-color:rgb(34,168,132)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
    <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(31,152,139)">⢀</span><span style="color:rgb(31,159,136)">⣿</span><span style="color:rgb(38,172,130)">⡿</span><span style="color:rgb(43,176,126)">⡿</span><span style="color:rgb(49,181,123)">⡿</span><span style="color:rgb(68,191,112)">⠿</span><span style="color:rgb(49,181,123)">⣿</span><span style="color:rgb(54,184,120)">⠟</span><span style="color:rgb(42,175,127)">⡿</span><span style="color:rgb(54,184,120)">⢿</span><span style="color:rgb(38,172,129)">⣿</span><span style="color:rgb(31,149,140)">⡄</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(34,139,141);background-color:rgb(31,149,139)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
    <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(69,4,87)">⣀</span><span style="color:rgb(67,60,132)">⣼</span><span style="color:rgb(36,134,142)">⣫</span><span style="color:rgb(31,152,139)">⠳</span><span style="color:rgb(32,147,140)">⣌</span><span style="color:rgb(31,152,139)">⢌</span><span style="color:rgb(31,151,139)">⢌</span><span style="color:rgb(31,161,136)">⠔</span><span style="color:rgb(30,156,137)">⣨</span><span style="color:rgb(30,155,138)">⠔</span><span style="color:rgb(33,144,140)">⡣</span><span style="color:rgb(35,137,142)">⣻</span><span style="color:rgb(41,121,142)">⣧</span><span style="color:rgb(72,28,110)">⣀</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(42,120,142);background-color:rgb(38,130,142)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
    <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(65,66,135)">⠸</span><span style="color:rgb(64,71,136)">⣿</span><span style="color:rgb(49,103,142)">⢽</span><span style="color:rgb(46,111,142)">⡳</span><span style="color:rgb(43,116,142)">⣔</span><span style="color:rgb(41,122,142)">⢦</span><span style="color:rgb(38,130,142)">⠢</span><span style="color:rgb(39,126,142)">⢊</span><span style="color:rgb(42,121,142)">⢔</span><span style="color:rgb(39,127,142)">⢎</span><span style="color:rgb(40,124,142)">⢎</span><span style="color:rgb(44,115,142)">⢽</span><span style="color:rgb(56,88,140)">⣾</span><span style="color:rgb(65,66,135)">⠇</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(50,100,142);background-color:rgb(46,110,142)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
    <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(64,69,136)">⠹</span><span style="color:rgb(67,63,133)">⣿</span><span style="color:rgb(59,81,139)">⢏</span><span style="color:rgb(55,90,140)">⢣</span><span style="color:rgb(54,91,141)">⡡</span><span style="color:rgb(55,91,141)">⡣</span><span style="color:rgb(56,89,140)">⡗</span><span style="color:rgb(54,92,141)">⡡</span><span style="color:rgb(57,86,140)">⡗</span><span style="color:rgb(58,83,139)">⣳</span><span style="color:rgb(61,76,138)">⣽</span><span style="color:rgb(64,69,135)">⠏</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(60,79,139);background-color:rgb(55,90,140)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
    <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(68,58,131)">⠈</span><span style="color:rgb(71,47,125)">⠯</span><span style="color:rgb(70,50,127)">⣗</span><span style="color:rgb(70,52,128)">⢝</span><span style="color:rgb(67,61,133)">⢎</span><span style="color:rgb(69,56,130)">⢜</span><span style="color:rgb(70,51,127)">⢮</span><span style="color:rgb(70,51,127)">⢺</span><span style="color:rgb(71,44,122)">⡺</span><span style="color:rgb(68,57,130)">⠃</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(69,56,130);background-color:rgb(65,68,135)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
    <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⡇</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(72,40,120)">⠈</span><span style="color:rgb(72,27,109)">⠪</span><span style="color:rgb(72,21,103)">⡗</span><span style="color:rgb(72,27,109)">⡩</span><span style="color:rgb(72,25,107)">⣗</span><span style="color:rgb(72,28,110)">⠝</span><span style="color:rgb(72,24,106)">⡕</span><span style="color:rgb(72,39,119)">⠁</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(72,30,112);background-color:rgb(71,43,122)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
    <span style="color:rgb(128,128,128)">│</span>⠀⠀<span style="color:rgb(128,0,0)">⣀</span><span style="color:rgb(128,0,0)">⠤</span><span style="color:rgb(0,0,128)">⠧</span><span style="color:rgb(0,128,0)">⢄</span><span style="color:rgb(0,128,0)">⡀</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(71,14,97)">⠘</span><span style="color:rgb(69,4,87)">⡮</span><span style="color:rgb(69,6,89)">⢊</span><span style="color:rgb(70,10,93)">⠎</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(68,1,84);background-color:rgb(71,16,99)">▄▄</span><span style="color:rgb(128,128,128)">│</span>
    <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(128,0,0)">⠐</span><span style="color:rgb(128,0,0)">⠉</span>⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⠈</span><span style="color:rgb(0,128,0)">⠑</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(68,1,84)">⠃</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,128,128)">└──┘</span>
    <span style="color:rgb(128,128,128)">└────────────────────────────────────────┘</span> <span style="color:rgb(128,128,128)">-4</span></pre>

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
    o.color = ansi_color(std::string_view("cyan"));

    Plot p = isosurface(x, x, x, V, n, n, n, o);
    ex::show(p);
    return 0;
}
```

Output:

<pre class="ansi-plot">    ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(255,255,255)">isosurface</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀ 
    <span style="color:rgb(128,128,128)">┌────────────────────────────────────────┐</span> 
    <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> 
    <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> 
    <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> 
    <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⢀</span><span style="color:rgb(0,128,0)">⢀</span><span style="color:rgb(0,128,0)">⠤</span><span style="color:rgb(0,128,0)">⠠</span><span style="color:rgb(0,128,0)">⠔</span>⠀<span style="color:rgb(0,128,0)">⡂</span><span style="color:rgb(0,128,0)">⠢</span><span style="color:rgb(0,128,0)">⠄</span><span style="color:rgb(0,128,0)">⡤</span><span style="color:rgb(0,128,0)">⡀</span><span style="color:rgb(0,128,0)">⡀</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> 
    <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⢀</span><span style="color:rgb(0,128,0)">⡐</span><span style="color:rgb(0,128,0)">⠖</span><span style="color:rgb(0,128,0)">⠩</span>⠀<span style="color:rgb(0,128,0)">⢈</span>⠀<span style="color:rgb(0,128,0)">⠁</span>⠀<span style="color:rgb(0,128,0)">⠄</span><span style="color:rgb(0,128,0)">⠈</span>⠀<span style="color:rgb(0,128,0)">⡁</span>⠀<span style="color:rgb(0,128,0)">⠍</span><span style="color:rgb(0,128,0)">⠲</span><span style="color:rgb(0,128,0)">⢂</span><span style="color:rgb(0,128,0)">⡀</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> 
    <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⢀</span><span style="color:rgb(0,128,0)">⠐</span><span style="color:rgb(0,128,0)">⠇</span>⠀<span style="color:rgb(0,128,0)">⠓</span><span style="color:rgb(0,128,0)">⠤</span>⠀<span style="color:rgb(0,128,0)">⢀</span>⠀<span style="color:rgb(0,128,0)">⠁</span>⠀<span style="color:rgb(0,128,0)">⠄</span><span style="color:rgb(0,128,0)">⠈</span>⠀<span style="color:rgb(0,128,0)">⡀</span>⠀<span style="color:rgb(0,128,0)">⠤</span><span style="color:rgb(0,128,0)">⠚</span>⠀<span style="color:rgb(0,128,0)">⠸</span><span style="color:rgb(0,128,0)">⠂</span><span style="color:rgb(0,128,0)">⡀</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> 
    <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⣼</span>⠀<span style="color:rgb(0,128,0)">⠔</span><span style="color:rgb(0,128,0)">⢄</span><span style="color:rgb(0,128,0)">⠄</span><span style="color:rgb(0,128,0)">⢀</span>⠀<span style="color:rgb(0,128,0)">⠁</span><span style="color:rgb(0,128,0)">⠐</span><span style="color:rgb(0,128,0)">⠒</span>⠀⠀<span style="color:rgb(0,128,0)">⠒</span><span style="color:rgb(0,128,0)">⠂</span><span style="color:rgb(0,128,0)">⠈</span>⠀<span style="color:rgb(0,128,0)">⡀</span><span style="color:rgb(0,128,0)">⠠</span><span style="color:rgb(0,128,0)">⡠</span><span style="color:rgb(0,128,0)">⠢</span>⠀<span style="color:rgb(0,128,0)">⣧</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> 
    <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⠎</span><span style="color:rgb(0,128,0)">⠐</span><span style="color:rgb(0,128,0)">⠠</span>⠀⠀<span style="color:rgb(0,128,0)">⠈</span><span style="color:rgb(0,128,0)">⠐</span><span style="color:rgb(0,128,0)">⠰</span>⠀⠀<span style="color:rgb(0,128,0)">⠠</span><span style="color:rgb(0,128,0)">⠆</span>⠀⠀<span style="color:rgb(0,128,0)">⠆</span><span style="color:rgb(0,128,0)">⠂</span><span style="color:rgb(0,128,0)">⠁</span>⠀⠀<span style="color:rgb(0,128,0)">⠄</span><span style="color:rgb(0,128,0)">⠂</span><span style="color:rgb(0,128,0)">⠱</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> 
    <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⢳</span><span style="color:rgb(0,128,0)">⡁</span><span style="color:rgb(0,128,0)">⠠</span>⠀<span style="color:rgb(0,128,0)">⡈</span>⠀<span style="color:rgb(0,128,0)">⠐</span>⠀<span style="color:rgb(0,128,0)">⠠</span><span style="color:rgb(0,128,0)">⡄</span>⠀⠀<span style="color:rgb(0,128,0)">⢠</span><span style="color:rgb(0,128,0)">⠄</span>⠀<span style="color:rgb(0,128,0)">⠂</span>⠀<span style="color:rgb(0,128,0)">⢁</span>⠀<span style="color:rgb(0,128,0)">⠄</span><span style="color:rgb(0,128,0)">⢈</span><span style="color:rgb(0,128,0)">⠜</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> 
    <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⠈</span><span style="color:rgb(0,128,0)">⠠</span><span style="color:rgb(0,128,0)">⣐</span>⠀<span style="color:rgb(0,128,0)">⠄</span>⠀<span style="color:rgb(0,128,0)">⡁</span>⠀⠀<span style="color:rgb(0,128,0)">⠒</span>⠀⠀<span style="color:rgb(0,128,0)">⠒</span>⠀⠀<span style="color:rgb(0,128,0)">⢈</span>⠀<span style="color:rgb(0,128,0)">⠠</span>⠀<span style="color:rgb(0,128,0)">⣂</span><span style="color:rgb(0,128,0)">⠄</span><span style="color:rgb(0,128,0)">⠁</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> 
    <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⠡</span><span style="color:rgb(0,128,0)">⠔</span><span style="color:rgb(0,128,0)">⣀</span><span style="color:rgb(0,128,0)">⠠</span>⠀<span style="color:rgb(0,128,0)">⢀</span><span style="color:rgb(0,128,0)">⡍</span>⠀⠀<span style="color:rgb(0,128,0)">⢩</span><span style="color:rgb(0,128,0)">⡀</span>⠀<span style="color:rgb(0,128,0)">⠄</span><span style="color:rgb(0,128,0)">⣀</span><span style="color:rgb(0,128,0)">⠢</span><span style="color:rgb(0,128,0)">⠌</span><span style="color:rgb(0,128,0)">⠁</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> 
    <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀<span style="color:rgb(0,0,128)">⢀</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⠈</span><span style="color:rgb(0,128,0)">⠈</span><span style="color:rgb(0,128,0)">⠚</span><span style="color:rgb(0,128,0)">⠐</span><span style="color:rgb(0,128,0)">⠤</span><span style="color:rgb(0,128,0)">⠐</span><span style="color:rgb(0,128,0)">⠆</span><span style="color:rgb(0,128,0)">⠤</span><span style="color:rgb(0,128,0)">⠂</span><span style="color:rgb(0,128,0)">⠓</span><span style="color:rgb(0,128,0)">⠁</span><span style="color:rgb(0,128,0)">⠁</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> 
    <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀<span style="color:rgb(0,0,128)">⢸</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> 
    <span style="color:rgb(128,128,128)">│</span>⠀<span style="color:rgb(128,0,0)">⢀</span><span style="color:rgb(128,0,0)">⡠</span><span style="color:rgb(0,0,128)">⠜</span><span style="color:rgb(0,128,0)">⠤</span><span style="color:rgb(0,128,0)">⣀</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> 
    <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(128,0,0)">⠊</span><span style="color:rgb(128,0,0)">⠁</span>⠀⠀⠀⠀<span style="color:rgb(0,128,0)">⠉</span><span style="color:rgb(0,128,0)">⠂</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> 
    <span style="color:rgb(128,128,128)">└────────────────────────────────────────┘</span></pre>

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
    o.color = ansi_color(std::string_view("cyan"));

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

<pre class="ansi-plot">        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(255,255,255)">polarplot</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀   
        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">90°</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀   
        <span style="color:rgb(128,128,128)">⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀</span>   
        <span style="color:rgb(128,128,128)">⠀</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">⣀</span><span style="color:rgb(128,128,128)">⡤</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠒</span><span style="color:rgb(128,128,128)">⠒</span><span style="color:rgb(128,128,128)">⠉</span><span style="color:rgb(128,128,128)">⠉</span><span style="color:rgb(128,128,128)">⠉</span><span style="color:rgb(128,128,128)">⠉</span><span style="color:rgb(128,128,128)">⠉</span><span style="color:rgb(128,128,128)">⡏</span><span style="color:rgb(128,128,128)">⠉</span><span style="color:rgb(128,128,128)">⠉</span><span style="color:rgb(128,128,128)">⠉</span><span style="color:rgb(128,128,128)">⠉</span><span style="color:rgb(128,128,128)">⠓</span><span style="color:rgb(128,128,128)">⠒</span><span style="color:rgb(128,128,128)">⠦</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⣀</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">⠀</span>   
        <span style="color:rgb(128,128,128)">⠀</span>⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">⢀</span><span style="color:rgb(128,128,128)">⡤</span><span style="color:rgb(128,128,128)">⠒</span><span style="color:rgb(128,128,128)">⠉</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">⡇</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">⠉</span><span style="color:rgb(128,128,128)">⠒</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⡀</span>⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">⠀</span>   
        <span style="color:rgb(128,128,128)">⠀</span>⠀⠀⠀⠀<span style="color:rgb(128,128,128)">⡠</span><span style="color:rgb(128,128,128)">⠞</span><span style="color:rgb(128,128,128)">⠓</span><span style="color:rgb(128,128,128)">⢄</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,128)">⣀</span><span style="color:rgb(0,128,128)">⣀</span><span style="color:rgb(0,128,128)">⣀</span><span style="color:rgb(0,128,128)">⣀</span><span style="color:rgb(0,128,128)">⣀</span><span style="color:rgb(0,128,128)">⣇</span><span style="color:rgb(0,128,128)">⣀</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">⢀</span><span style="color:rgb(128,128,128)">⠜</span><span style="color:rgb(128,128,128)">2</span><span style="color:rgb(128,128,128)">⢄</span>⠀⠀⠀⠀<span style="color:rgb(128,128,128)">⠀</span>   
        <span style="color:rgb(128,128,128)">⠀</span>⠀⠀<span style="color:rgb(128,128,128)">⣠</span><span style="color:rgb(128,128,128)">⠊</span>⠀⠀⠀⠀<span style="color:rgb(128,128,128)">⠉</span><span style="color:rgb(128,128,128)">⠢</span><span style="color:rgb(0,128,128)">⣀</span><span style="color:rgb(0,128,128)">⠤</span><span style="color:rgb(0,128,128)">⠒</span><span style="color:rgb(0,128,128)">⠉</span><span style="color:rgb(0,128,128)">⠉</span>⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">⡇</span>⠀<span style="color:rgb(0,128,128)">⠉</span><span style="color:rgb(0,128,128)">⠑</span><span style="color:rgb(0,128,128)">⠒</span><span style="color:rgb(0,128,128)">⢄</span><span style="color:rgb(0,128,128)">⡀</span>⠀⠀<span style="color:rgb(128,128,128)">⢀</span><span style="color:rgb(128,128,128)">⡠</span><span style="color:rgb(128,128,128)">⠊</span><span style="color:rgb(128,128,128)">⠁</span>⠀⠀⠀<span style="color:rgb(128,128,128)">⠱</span><span style="color:rgb(128,128,128)">⣄</span>⠀⠀<span style="color:rgb(128,128,128)">⠀</span>   
        <span style="color:rgb(128,128,128)">⠀</span>⠀<span style="color:rgb(128,128,128)">⡴</span><span style="color:rgb(128,128,128)">⠁</span>⠀⠀⠀⠀<span style="color:rgb(0,128,128)">⢀</span><span style="color:rgb(0,128,128)">⡠</span><span style="color:rgb(0,128,128)">⠊</span>⠀<span style="color:rgb(128,128,128)">⠑</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⡀</span>⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">⡇</span>⠀⠀⠀⠀⠀<span style="color:rgb(0,128,128)">⠈</span><span style="color:rgb(128,128,128)">1</span><span style="color:rgb(0,128,128)">⡔</span><span style="color:rgb(128,128,128)">⠁</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">⠈</span><span style="color:rgb(128,128,128)">⢦</span>⠀<span style="color:rgb(128,128,128)">⠀</span>   
        <span style="color:rgb(128,128,128)">⠀</span><span style="color:rgb(128,128,128)">⡸</span><span style="color:rgb(128,128,128)">⠁</span>⠀⠀⠀⠀<span style="color:rgb(0,128,128)">⡰</span><span style="color:rgb(0,128,128)">⠁</span>⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">⠈</span><span style="color:rgb(128,128,128)">⠒</span><span style="color:rgb(128,128,128)">⢄</span>⠀⠀⠀⠀<span style="color:rgb(128,128,128)">⡇</span>⠀⠀⠀<span style="color:rgb(128,128,128)">⢀</span><span style="color:rgb(128,128,128)">⠔</span><span style="color:rgb(128,128,128)">⠊</span>⠀<span style="color:rgb(0,128,128)">⠈</span><span style="color:rgb(0,128,128)">⢢</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">⠈</span><span style="color:rgb(128,128,128)">⣇</span><span style="color:rgb(128,128,128)">⠀</span>   
        <span style="color:rgb(128,128,128)">⠀</span><span style="color:rgb(128,128,128)">⡇</span>⠀⠀⠀⠀<span style="color:rgb(0,128,128)">⡰</span><span style="color:rgb(0,128,128)">⠁</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,128)">⡩</span><span style="color:rgb(0,128,128)">⠶</span><span style="color:rgb(0,128,128)">⣒</span><span style="color:rgb(0,128,128)">⠢</span><span style="color:rgb(0,128,128)">⣇</span><span style="color:rgb(128,128,128)">⢀</span><span style="color:rgb(128,128,128)">⡠</span><span style="color:rgb(128,128,128)">⠊</span><span style="color:rgb(128,128,128)">⠁</span>⠀⠀⠀⠀<span style="color:rgb(0,128,128)">⠘</span><span style="color:rgb(0,128,128)">⡄</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">⢸</span><span style="color:rgb(128,128,128)">⠀</span>   
   <span style="color:rgb(128,128,128)">180°</span> <span style="color:rgb(128,128,128)">⠀</span><span style="color:rgb(128,128,128)">⡧</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(0,128,128)">⡧</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(0,128,128)">⢤</span><span style="color:rgb(0,128,128)">⠮</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⡵</span><span style="color:rgb(128,128,128)">0</span><span style="color:rgb(128,128,128)">⡥</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(0,128,128)">⢴</span><span style="color:rgb(0,128,128)">⠥</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(0,128,128)">⢼</span><span style="color:rgb(128,128,128)">⠀</span> <span style="color:rgb(128,128,128)">0°</span>
        <span style="color:rgb(128,128,128)">⠀</span><span style="color:rgb(128,128,128)">⡇</span>⠀⠀⠀⠀<span style="color:rgb(0,128,128)">⡇</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,128)">⠘</span><span style="color:rgb(0,128,128)">⡄</span><span style="color:rgb(128,128,128)">⢀</span><span style="color:rgb(128,128,128)">⠔</span><span style="color:rgb(128,128,128)">⠊</span>⠀<span style="color:rgb(128,128,128)">⡇</span><span style="color:rgb(128,128,128)">⠈</span><span style="color:rgb(128,128,128)">⠒</span><span style="color:rgb(128,128,128)">⢄</span>⠀⠀⠀⠀<span style="color:rgb(0,128,128)">⢠</span><span style="color:rgb(0,128,128)">⠊</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,128)">⣾</span><span style="color:rgb(128,128,128)">⠀</span>   
        <span style="color:rgb(128,128,128)">⠀</span><span style="color:rgb(128,128,128)">⢱</span><span style="color:rgb(128,128,128)">⡀</span>⠀⠀⠀<span style="color:rgb(0,128,128)">⢣</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">⢀</span><span style="color:rgb(128,128,128)">⡠</span><span style="color:rgb(0,128,128)">⠛</span><span style="color:rgb(0,128,128)">⠥</span><span style="color:rgb(0,128,128)">⣀</span>⠀⠀<span style="color:rgb(128,128,128)">⡇</span>⠀⠀⠀<span style="color:rgb(128,128,128)">⠉</span><span style="color:rgb(0,128,128)">⢢</span><span style="color:rgb(0,128,128)">⣠</span><span style="color:rgb(0,128,128)">⠔</span><span style="color:rgb(0,128,128)">⠁</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,128)">⣸</span><span style="color:rgb(128,128,128)">⡏</span><span style="color:rgb(128,128,128)">⠀</span>   
        <span style="color:rgb(128,128,128)">⠀</span>⠀<span style="color:rgb(128,128,128)">⠳</span><span style="color:rgb(128,128,128)">⡀</span>⠀⠀⠀<span style="color:rgb(0,128,128)">⠣</span><span style="color:rgb(0,128,128)">⡀</span>⠀⠀⠀<span style="color:rgb(128,128,128)">⡠</span><span style="color:rgb(128,128,128)">⠔</span><span style="color:rgb(128,128,128)">⠁</span>⠀⠀⠀⠀<span style="color:rgb(0,128,128)">⠉</span><span style="color:rgb(0,128,128)">⠉</span><span style="color:rgb(0,128,128)">⡗</span><span style="color:rgb(0,128,128)">⠒</span><span style="color:rgb(0,128,128)">⠒</span><span style="color:rgb(0,128,128)">⠒</span><span style="color:rgb(0,128,128)">⠉</span><span style="color:rgb(0,128,128)">⠁</span>⠀<span style="color:rgb(128,128,128)">⠑</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⡀</span>⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,128)">⢀</span><span style="color:rgb(0,128,128)">⢔</span><span style="color:rgb(0,128,128)">⠟</span>⠀<span style="color:rgb(128,128,128)">⠀</span>   
        <span style="color:rgb(128,128,128)">⠀</span>⠀⠀<span style="color:rgb(128,128,128)">⠙</span><span style="color:rgb(128,128,128)">⢄</span>⠀⠀⠀<span style="color:rgb(0,128,128)">⠈</span><span style="color:rgb(0,128,128)">⢆</span><span style="color:rgb(128,128,128)">⠔</span><span style="color:rgb(128,128,128)">⠊</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">⡇</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">⠈</span><span style="color:rgb(128,128,128)">⠒</span><span style="color:rgb(128,128,128)">⢄</span>⠀⠀<span style="color:rgb(0,128,128)">⣀</span><span style="color:rgb(0,128,128)">⡠</span><span style="color:rgb(0,128,128)">⡳</span><span style="color:rgb(128,128,128)">⠋</span>⠀⠀<span style="color:rgb(128,128,128)">⠀</span>   
        <span style="color:rgb(128,128,128)">⠀</span>⠀⠀⠀⠀<span style="color:rgb(128,128,128)">⠑</span><span style="color:rgb(128,128,128)">⢦</span><span style="color:rgb(128,128,128)">⡠</span><span style="color:rgb(128,128,128)">⠊</span><span style="color:rgb(128,128,128)">⠁</span><span style="color:rgb(0,128,128)">⠑</span><span style="color:rgb(0,128,128)">⠢</span><span style="color:rgb(0,128,128)">⢄</span><span style="color:rgb(0,128,128)">⡀</span>⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">⡇</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,128)">⡠</span><span style="color:rgb(0,128,128)">⠝</span><span style="color:rgb(0,128,128)">⢪</span><span style="color:rgb(128,128,128)">⡤</span><span style="color:rgb(128,128,128)">⠊</span>⠀⠀⠀⠀<span style="color:rgb(128,128,128)">⠀</span>   
        <span style="color:rgb(128,128,128)">⠀</span>⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">⠈</span><span style="color:rgb(128,128,128)">⠓</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⣀</span>⠀⠀<span style="color:rgb(0,128,128)">⠈</span><span style="color:rgb(0,128,128)">⠑</span><span style="color:rgb(0,128,128)">⠢</span><span style="color:rgb(0,128,128)">⠤</span><span style="color:rgb(0,128,128)">⢄</span><span style="color:rgb(0,128,128)">⣀</span><span style="color:rgb(0,128,128)">⣀</span>⠀<span style="color:rgb(128,128,128)">⡇</span>⠀<span style="color:rgb(0,128,128)">⣀</span><span style="color:rgb(0,128,128)">⣀</span><span style="color:rgb(0,128,128)">⣀</span><span style="color:rgb(0,128,128)">⣀</span><span style="color:rgb(0,128,128)">⡠</span><span style="color:rgb(0,128,128)">⠤</span><span style="color:rgb(0,128,128)">⠒</span><span style="color:rgb(0,128,128)">⠒</span><span style="color:rgb(0,128,128)">⣉</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠒</span><span style="color:rgb(128,128,128)">⠁</span>⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">⠀</span>   
        <span style="color:rgb(128,128,128)">⠀</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">⠉</span><span style="color:rgb(128,128,128)">⠓</span><span style="color:rgb(128,128,128)">⠒</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⣀</span><span style="color:rgb(128,128,128)">⣀</span><span style="color:rgb(128,128,128)">⣀</span><span style="color:rgb(128,128,128)">⣀</span><span style="color:rgb(0,128,128)">⣉</span><span style="color:rgb(0,128,128)">⣏</span><span style="color:rgb(0,128,128)">⣉</span><span style="color:rgb(128,128,128)">⣀</span><span style="color:rgb(128,128,128)">⣀</span><span style="color:rgb(128,128,128)">⣀</span><span style="color:rgb(128,128,128)">⡤</span><span style="color:rgb(128,128,128)">⠤</span><span style="color:rgb(128,128,128)">⠖</span><span style="color:rgb(128,128,128)">⠒</span><span style="color:rgb(128,128,128)">⠉</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">⠀</span>   
        <span style="color:rgb(128,128,128)">⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀</span>   
        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">270°</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀</pre>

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

<pre class="ansi-plot">      ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(255,255,255)">spy</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀    
      <span style="color:rgb(128,128,128)">┌─────────────────────────┐</span>    
   <span style="color:rgb(128,128,128)">20</span> <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⠠</span><span style="color:rgb(128,0,0)">⢀</span><span style="color:rgb(128,0,0)">⠠</span><span style="color:rgb(128,0,0)">⠐</span>⠀⠀<span style="color:rgb(0,0,128)">⡀</span>⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(128,0,0)">&gt; 0</span>
      <span style="color:rgb(128,128,128)">│</span>⠀<span style="color:rgb(0,0,128)">⠈</span>⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⠂</span>⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⢠</span><span style="color:rgb(128,0,0)">⠠</span><span style="color:rgb(128,0,0)">⠐</span><span style="color:rgb(128,0,0)">⠈</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span> <span style="color:rgb(0,0,128)">&lt; 0</span>
      <span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,0,0)">⢀</span><span style="color:rgb(0,0,128)">⠢</span><span style="color:rgb(128,0,0)">⠐</span><span style="color:rgb(128,0,0)">⠈</span>⠀⠀<span style="color:rgb(0,0,128)">⠠</span>⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⡀</span>⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>    
      <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(0,0,128)">⠈</span>⠀⠀⠀<span style="color:rgb(128,0,0)">⢀</span><span style="color:rgb(128,0,0)">⠠</span><span style="color:rgb(0,0,128)">⠒</span><span style="color:rgb(128,0,0)">⠈</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>    
    <span style="color:rgb(128,128,128)">1</span> <span style="color:rgb(128,128,128)">│</span><span style="color:rgb(0,0,128)">⣀</span><span style="color:rgb(128,0,0)">⠠</span><span style="color:rgb(0,0,128)">⠘</span><span style="color:rgb(128,0,0)">⠈</span>⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⠂</span>⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⠠</span>⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⡀</span>⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>    
      <span style="color:rgb(128,128,128)">└─────────────────────────┘</span>    
      ⠀<span style="color:rgb(128,128,128)">1</span>⠀⠀⠀⠀⠀⠀⠀⠀35 ≠ 0⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">50</span>⠀</pre>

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

<pre class="ansi-plot">             <span style="color:rgb(255,255,255)">imageplot</span>         
    <span style="color:rgb(128,128,128)">┌                        ┐</span> 
    <span style="color:rgb(128,128,128)"> </span><span style="color:rgb(3,4,252);background-color:rgb(3,20,252)">▀</span><span style="color:rgb(13,4,241);background-color:rgb(13,20,241)">▀</span><span style="color:rgb(24,4,230);background-color:rgb(24,20,230)">▀</span><span style="color:rgb(35,4,220);background-color:rgb(35,20,220)">▀</span><span style="color:rgb(46,4,209);background-color:rgb(46,20,209)">▀</span><span style="color:rgb(57,4,198);background-color:rgb(57,20,198)">▀</span><span style="color:rgb(68,4,187);background-color:rgb(68,20,187)">▀</span><span style="color:rgb(78,4,176);background-color:rgb(78,20,176)">▀</span><span style="color:rgb(89,4,165);background-color:rgb(89,20,165)">▀</span><span style="color:rgb(100,4,154);background-color:rgb(100,20,154)">▀</span><span style="color:rgb(111,4,144);background-color:rgb(111,20,144)">▀</span><span style="color:rgb(122,4,133);background-color:rgb(122,20,133)">▀</span><span style="color:rgb(133,4,122);background-color:rgb(133,20,122)">▀</span><span style="color:rgb(144,4,111);background-color:rgb(144,20,111)">▀</span><span style="color:rgb(154,4,100);background-color:rgb(154,20,100)">▀</span><span style="color:rgb(165,4,89);background-color:rgb(165,20,89)">▀</span><span style="color:rgb(176,4,78);background-color:rgb(176,20,78)">▀</span><span style="color:rgb(187,4,68);background-color:rgb(187,20,68)">▀</span><span style="color:rgb(198,4,57);background-color:rgb(198,20,57)">▀</span><span style="color:rgb(209,4,46);background-color:rgb(209,20,46)">▀</span><span style="color:rgb(220,4,35);background-color:rgb(220,20,35)">▀</span><span style="color:rgb(230,4,24);background-color:rgb(230,20,24)">▀</span><span style="color:rgb(241,4,13);background-color:rgb(241,20,13)">▀</span><span style="color:rgb(252,4,3);background-color:rgb(252,20,3)">▀</span><span style="color:rgb(128,128,128)"> </span> 
    <span style="color:rgb(128,128,128)"> </span><span style="color:rgb(3,37,252);background-color:rgb(3,53,252)">▀</span><span style="color:rgb(13,37,241);background-color:rgb(13,53,241)">▀</span><span style="color:rgb(24,37,230);background-color:rgb(24,53,230)">▀</span><span style="color:rgb(35,37,220);background-color:rgb(35,53,220)">▀</span><span style="color:rgb(46,37,209);background-color:rgb(46,53,209)">▀</span><span style="color:rgb(57,37,198);background-color:rgb(57,53,198)">▀</span><span style="color:rgb(68,37,187);background-color:rgb(68,53,187)">▀</span><span style="color:rgb(78,37,176);background-color:rgb(78,53,176)">▀</span><span style="color:rgb(89,37,165);background-color:rgb(89,53,165)">▀</span><span style="color:rgb(100,37,154);background-color:rgb(100,53,154)">▀</span><span style="color:rgb(111,37,144);background-color:rgb(111,53,144)">▀</span><span style="color:rgb(122,37,133);background-color:rgb(122,53,133)">▀</span><span style="color:rgb(133,37,122);background-color:rgb(133,53,122)">▀</span><span style="color:rgb(144,37,111);background-color:rgb(144,53,111)">▀</span><span style="color:rgb(154,37,100);background-color:rgb(154,53,100)">▀</span><span style="color:rgb(165,37,89);background-color:rgb(165,53,89)">▀</span><span style="color:rgb(176,37,78);background-color:rgb(176,53,78)">▀</span><span style="color:rgb(187,37,68);background-color:rgb(187,53,68)">▀</span><span style="color:rgb(198,37,57);background-color:rgb(198,53,57)">▀</span><span style="color:rgb(209,37,46);background-color:rgb(209,53,46)">▀</span><span style="color:rgb(220,37,35);background-color:rgb(220,53,35)">▀</span><span style="color:rgb(230,37,24);background-color:rgb(230,53,24)">▀</span><span style="color:rgb(241,37,13);background-color:rgb(241,53,13)">▀</span><span style="color:rgb(252,37,3);background-color:rgb(252,53,3)">▀</span><span style="color:rgb(128,128,128)"> </span> 
    <span style="color:rgb(128,128,128)"> </span><span style="color:rgb(3,70,252);background-color:rgb(3,86,252)">▀</span><span style="color:rgb(13,70,241);background-color:rgb(13,86,241)">▀</span><span style="color:rgb(24,70,230);background-color:rgb(24,86,230)">▀</span><span style="color:rgb(35,70,220);background-color:rgb(35,86,220)">▀</span><span style="color:rgb(46,70,209);background-color:rgb(46,86,209)">▀</span><span style="color:rgb(57,70,198);background-color:rgb(57,86,198)">▀</span><span style="color:rgb(68,70,187);background-color:rgb(68,86,187)">▀</span><span style="color:rgb(78,70,176);background-color:rgb(78,86,176)">▀</span><span style="color:rgb(89,70,165);background-color:rgb(89,86,165)">▀</span><span style="color:rgb(100,70,154);background-color:rgb(100,86,154)">▀</span><span style="color:rgb(111,70,144);background-color:rgb(111,86,144)">▀</span><span style="color:rgb(122,70,133);background-color:rgb(122,86,133)">▀</span><span style="color:rgb(133,70,122);background-color:rgb(133,86,122)">▀</span><span style="color:rgb(144,70,111);background-color:rgb(144,86,111)">▀</span><span style="color:rgb(154,70,100);background-color:rgb(154,86,100)">▀</span><span style="color:rgb(165,70,89);background-color:rgb(165,86,89)">▀</span><span style="color:rgb(176,70,78);background-color:rgb(176,86,78)">▀</span><span style="color:rgb(187,70,68);background-color:rgb(187,86,68)">▀</span><span style="color:rgb(198,70,57);background-color:rgb(198,86,57)">▀</span><span style="color:rgb(209,70,46);background-color:rgb(209,86,46)">▀</span><span style="color:rgb(220,70,35);background-color:rgb(220,86,35)">▀</span><span style="color:rgb(230,70,24);background-color:rgb(230,86,24)">▀</span><span style="color:rgb(241,70,13);background-color:rgb(241,86,13)">▀</span><span style="color:rgb(252,70,3);background-color:rgb(252,86,3)">▀</span><span style="color:rgb(128,128,128)"> </span> 
    <span style="color:rgb(128,128,128)"> </span><span style="color:rgb(3,102,252);background-color:rgb(3,119,252)">▀</span><span style="color:rgb(13,102,241);background-color:rgb(13,119,241)">▀</span><span style="color:rgb(24,102,230);background-color:rgb(24,119,230)">▀</span><span style="color:rgb(35,102,220);background-color:rgb(35,119,220)">▀</span><span style="color:rgb(46,102,209);background-color:rgb(46,119,209)">▀</span><span style="color:rgb(57,102,198);background-color:rgb(57,119,198)">▀</span><span style="color:rgb(68,102,187);background-color:rgb(68,119,187)">▀</span><span style="color:rgb(78,102,176);background-color:rgb(78,119,176)">▀</span><span style="color:rgb(89,102,165);background-color:rgb(89,119,165)">▀</span><span style="color:rgb(100,102,154);background-color:rgb(100,119,154)">▀</span><span style="color:rgb(111,102,144);background-color:rgb(111,119,144)">▀</span><span style="color:rgb(122,102,133);background-color:rgb(122,119,133)">▀</span><span style="color:rgb(133,102,122);background-color:rgb(133,119,122)">▀</span><span style="color:rgb(144,102,111);background-color:rgb(144,119,111)">▀</span><span style="color:rgb(154,102,100);background-color:rgb(154,119,100)">▀</span><span style="color:rgb(165,102,89);background-color:rgb(165,119,89)">▀</span><span style="color:rgb(176,102,78);background-color:rgb(176,119,78)">▀</span><span style="color:rgb(187,102,68);background-color:rgb(187,119,68)">▀</span><span style="color:rgb(198,102,57);background-color:rgb(198,119,57)">▀</span><span style="color:rgb(209,102,46);background-color:rgb(209,119,46)">▀</span><span style="color:rgb(220,102,35);background-color:rgb(220,119,35)">▀</span><span style="color:rgb(230,102,24);background-color:rgb(230,119,24)">▀</span><span style="color:rgb(241,102,13);background-color:rgb(241,119,13)">▀</span><span style="color:rgb(252,102,3);background-color:rgb(252,119,3)">▀</span><span style="color:rgb(128,128,128)"> </span> 
    <span style="color:rgb(128,128,128)"> </span><span style="color:rgb(3,135,252);background-color:rgb(3,152,252)">▀</span><span style="color:rgb(13,135,241);background-color:rgb(13,152,241)">▀</span><span style="color:rgb(24,135,230);background-color:rgb(24,152,230)">▀</span><span style="color:rgb(35,135,220);background-color:rgb(35,152,220)">▀</span><span style="color:rgb(46,135,209);background-color:rgb(46,152,209)">▀</span><span style="color:rgb(57,135,198);background-color:rgb(57,152,198)">▀</span><span style="color:rgb(68,135,187);background-color:rgb(68,152,187)">▀</span><span style="color:rgb(78,135,176);background-color:rgb(78,152,176)">▀</span><span style="color:rgb(89,135,165);background-color:rgb(89,152,165)">▀</span><span style="color:rgb(100,135,154);background-color:rgb(100,152,154)">▀</span><span style="color:rgb(111,135,144);background-color:rgb(111,152,144)">▀</span><span style="color:rgb(122,135,133);background-color:rgb(122,152,133)">▀</span><span style="color:rgb(133,135,122);background-color:rgb(133,152,122)">▀</span><span style="color:rgb(144,135,111);background-color:rgb(144,152,111)">▀</span><span style="color:rgb(154,135,100);background-color:rgb(154,152,100)">▀</span><span style="color:rgb(165,135,89);background-color:rgb(165,152,89)">▀</span><span style="color:rgb(176,135,78);background-color:rgb(176,152,78)">▀</span><span style="color:rgb(187,135,68);background-color:rgb(187,152,68)">▀</span><span style="color:rgb(198,135,57);background-color:rgb(198,152,57)">▀</span><span style="color:rgb(209,135,46);background-color:rgb(209,152,46)">▀</span><span style="color:rgb(220,135,35);background-color:rgb(220,152,35)">▀</span><span style="color:rgb(230,135,24);background-color:rgb(230,152,24)">▀</span><span style="color:rgb(241,135,13);background-color:rgb(241,152,13)">▀</span><span style="color:rgb(252,135,3);background-color:rgb(252,152,3)">▀</span><span style="color:rgb(128,128,128)"> </span> 
    <span style="color:rgb(128,128,128)"> </span><span style="color:rgb(3,168,252);background-color:rgb(3,185,252)">▀</span><span style="color:rgb(13,168,241);background-color:rgb(13,185,241)">▀</span><span style="color:rgb(24,168,230);background-color:rgb(24,185,230)">▀</span><span style="color:rgb(35,168,220);background-color:rgb(35,185,220)">▀</span><span style="color:rgb(46,168,209);background-color:rgb(46,185,209)">▀</span><span style="color:rgb(57,168,198);background-color:rgb(57,185,198)">▀</span><span style="color:rgb(68,168,187);background-color:rgb(68,185,187)">▀</span><span style="color:rgb(78,168,176);background-color:rgb(78,185,176)">▀</span><span style="color:rgb(89,168,165);background-color:rgb(89,185,165)">▀</span><span style="color:rgb(100,168,154);background-color:rgb(100,185,154)">▀</span><span style="color:rgb(111,168,144);background-color:rgb(111,185,144)">▀</span><span style="color:rgb(122,168,133);background-color:rgb(122,185,133)">▀</span><span style="color:rgb(133,168,122);background-color:rgb(133,185,122)">▀</span><span style="color:rgb(144,168,111);background-color:rgb(144,185,111)">▀</span><span style="color:rgb(154,168,100);background-color:rgb(154,185,100)">▀</span><span style="color:rgb(165,168,89);background-color:rgb(165,185,89)">▀</span><span style="color:rgb(176,168,78);background-color:rgb(176,185,78)">▀</span><span style="color:rgb(187,168,68);background-color:rgb(187,185,68)">▀</span><span style="color:rgb(198,168,57);background-color:rgb(198,185,57)">▀</span><span style="color:rgb(209,168,46);background-color:rgb(209,185,46)">▀</span><span style="color:rgb(220,168,35);background-color:rgb(220,185,35)">▀</span><span style="color:rgb(230,168,24);background-color:rgb(230,185,24)">▀</span><span style="color:rgb(241,168,13);background-color:rgb(241,185,13)">▀</span><span style="color:rgb(252,168,3);background-color:rgb(252,185,3)">▀</span><span style="color:rgb(128,128,128)"> </span> 
    <span style="color:rgb(128,128,128)"> </span><span style="color:rgb(3,201,252);background-color:rgb(3,218,252)">▀</span><span style="color:rgb(13,201,241);background-color:rgb(13,218,241)">▀</span><span style="color:rgb(24,201,230);background-color:rgb(24,218,230)">▀</span><span style="color:rgb(35,201,220);background-color:rgb(35,218,220)">▀</span><span style="color:rgb(46,201,209);background-color:rgb(46,218,209)">▀</span><span style="color:rgb(57,201,198);background-color:rgb(57,218,198)">▀</span><span style="color:rgb(68,201,187);background-color:rgb(68,218,187)">▀</span><span style="color:rgb(78,201,176);background-color:rgb(78,218,176)">▀</span><span style="color:rgb(89,201,165);background-color:rgb(89,218,165)">▀</span><span style="color:rgb(100,201,154);background-color:rgb(100,218,154)">▀</span><span style="color:rgb(111,201,144);background-color:rgb(111,218,144)">▀</span><span style="color:rgb(122,201,133);background-color:rgb(122,218,133)">▀</span><span style="color:rgb(133,201,122);background-color:rgb(133,218,122)">▀</span><span style="color:rgb(144,201,111);background-color:rgb(144,218,111)">▀</span><span style="color:rgb(154,201,100);background-color:rgb(154,218,100)">▀</span><span style="color:rgb(165,201,89);background-color:rgb(165,218,89)">▀</span><span style="color:rgb(176,201,78);background-color:rgb(176,218,78)">▀</span><span style="color:rgb(187,201,68);background-color:rgb(187,218,68)">▀</span><span style="color:rgb(198,201,57);background-color:rgb(198,218,57)">▀</span><span style="color:rgb(209,201,46);background-color:rgb(209,218,46)">▀</span><span style="color:rgb(220,201,35);background-color:rgb(220,218,35)">▀</span><span style="color:rgb(230,201,24);background-color:rgb(230,218,24)">▀</span><span style="color:rgb(241,201,13);background-color:rgb(241,218,13)">▀</span><span style="color:rgb(252,201,3);background-color:rgb(252,218,3)">▀</span><span style="color:rgb(128,128,128)"> </span> 
    <span style="color:rgb(128,128,128)"> </span><span style="color:rgb(3,234,252);background-color:rgb(3,251,252)">▀</span><span style="color:rgb(13,234,241);background-color:rgb(13,251,241)">▀</span><span style="color:rgb(24,234,230);background-color:rgb(24,251,230)">▀</span><span style="color:rgb(35,234,220);background-color:rgb(35,251,220)">▀</span><span style="color:rgb(46,234,209);background-color:rgb(46,251,209)">▀</span><span style="color:rgb(57,234,198);background-color:rgb(57,251,198)">▀</span><span style="color:rgb(68,234,187);background-color:rgb(68,251,187)">▀</span><span style="color:rgb(78,234,176);background-color:rgb(78,251,176)">▀</span><span style="color:rgb(89,234,165);background-color:rgb(89,251,165)">▀</span><span style="color:rgb(100,234,154);background-color:rgb(100,251,154)">▀</span><span style="color:rgb(111,234,144);background-color:rgb(111,251,144)">▀</span><span style="color:rgb(122,234,133);background-color:rgb(122,251,133)">▀</span><span style="color:rgb(133,234,122);background-color:rgb(133,251,122)">▀</span><span style="color:rgb(144,234,111);background-color:rgb(144,251,111)">▀</span><span style="color:rgb(154,234,100);background-color:rgb(154,251,100)">▀</span><span style="color:rgb(165,234,89);background-color:rgb(165,251,89)">▀</span><span style="color:rgb(176,234,78);background-color:rgb(176,251,78)">▀</span><span style="color:rgb(187,234,68);background-color:rgb(187,251,68)">▀</span><span style="color:rgb(198,234,57);background-color:rgb(198,251,57)">▀</span><span style="color:rgb(209,234,46);background-color:rgb(209,251,46)">▀</span><span style="color:rgb(220,234,35);background-color:rgb(220,251,35)">▀</span><span style="color:rgb(230,234,24);background-color:rgb(230,251,24)">▀</span><span style="color:rgb(241,234,13);background-color:rgb(241,251,13)">▀</span><span style="color:rgb(252,234,3);background-color:rgb(252,251,3)">▀</span><span style="color:rgb(128,128,128)"> </span> 
    <span style="color:rgb(128,128,128)">└                        ┘</span></pre>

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

<pre class="ansi-plot"><span style="color:rgb(128,128,128)">┌────────────────────────────────────────┐</span>
<span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,128,0)">c</span><span style="color:rgb(0,128,0)">a</span><span style="color:rgb(0,128,0)">n</span><span style="color:rgb(0,128,0)">v</span><span style="color:rgb(0,128,0)">a</span><span style="color:rgb(0,128,0)">s</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>
<span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⣀</span><span style="color:rgb(0,0,128)">⣀</span><span style="color:rgb(0,0,128)">⣀</span><span style="color:rgb(0,0,128)">⣀</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>
<span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⣠</span><span style="color:rgb(0,0,128)">⠖</span><span style="color:rgb(0,0,128)">⠋</span><span style="color:rgb(0,0,128)">⠁</span>⠀⠀⠀<span style="color:rgb(0,0,128)">⠉</span><span style="color:rgb(0,0,128)">⠲</span><span style="color:rgb(0,0,128)">⣄</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>
<span style="color:rgb(128,128,128)">│</span>⠀⠀⠀<span style="color:rgb(0,0,128)">⡠</span><span style="color:rgb(0,0,128)">⠎</span><span style="color:rgb(0,0,128)">⠁</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⠑</span><span style="color:rgb(0,0,128)">⢄</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>
<span style="color:rgb(128,128,128)">│</span>⠀<span style="color:rgb(0,0,128)">⢀</span><span style="color:rgb(0,0,128)">⠞</span><span style="color:rgb(0,0,128)">⠁</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⠳</span><span style="color:rgb(0,0,128)">⡄</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>
<span style="color:rgb(128,128,128)">│</span><span style="color:rgb(0,0,128)">⡴</span><span style="color:rgb(0,0,128)">⠃</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⠈</span><span style="color:rgb(0,0,128)">⢦</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>
<span style="color:rgb(128,128,128)">│</span><span style="color:rgb(128,0,128)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,128)">⠻</span><span style="color:rgb(128,0,128)">⡍</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,0)">⠉</span><span style="color:rgb(128,0,128)">⢉</span><span style="color:rgb(128,0,128)">⠟</span><span style="color:rgb(128,128,128)">│</span>
<span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⠈</span><span style="color:rgb(0,0,128)">⢦</span><span style="color:rgb(0,0,128)">⡀</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⡴</span><span style="color:rgb(0,0,128)">⠃</span>⠀<span style="color:rgb(128,128,128)">│</span>
<span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⠑</span><span style="color:rgb(0,0,128)">⢆</span><span style="color:rgb(0,0,128)">⡀</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⡠</span><span style="color:rgb(0,0,128)">⠊</span>⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>
<span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⠙</span><span style="color:rgb(0,0,128)">⠦</span><span style="color:rgb(0,0,128)">⣄</span><span style="color:rgb(0,0,128)">⡀</span>⠀⠀⠀<span style="color:rgb(0,0,128)">⣀</span><span style="color:rgb(0,0,128)">⠴</span><span style="color:rgb(0,0,128)">⠋</span>⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>
<span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(0,0,128)">⠉</span><span style="color:rgb(0,0,128)">⠉</span><span style="color:rgb(0,0,128)">⠉</span><span style="color:rgb(0,0,128)">⠉</span>⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>
<span style="color:rgb(128,128,128)">│</span>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀<span style="color:rgb(128,128,128)">│</span>
<span style="color:rgb(128,128,128)">└────────────────────────────────────────┘</span></pre>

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

*See [Tutorial: rendering and saving](tutorial.md#rendering-and-saving) for details.*

## Notes

* Programs write ANSI colour to `std::cout`; redirect to a file to keep the
  escapes, or pass `false` to `show_plot` for plain text.
* `example_savefig` writes `lineplot.txt`, `lineplot.svg` and `lineplot.pdf` in
  the working directory.
* `surfaceplot`, `isosurface` and `contourplot` are the slowest; they are pure
  CPU rasterisation with no allocation in the inner loops.
