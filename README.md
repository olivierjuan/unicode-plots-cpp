# UnicodePlots for C++

C++20 port of [UnicodePlots.jl](https://github.com/JuliaPlots/UnicodePlots.jl)
**v3.9.0** — braille, block and ASCII plots in the terminal, built on
[rich-cpp](https://github.com/olivierjuan/rich-cpp). No third-party dependencies
beyond rich-cpp.

<p align="center">
  <img src="assets/banner.png" alt="A 15-panel terminal grid (lineplot, scatterplot, polarplot, stairs, densityplot, contourplot, surfaceplot, isosurface, horizontal histogram, boxplot, spy, heatmap, imageplot, vertical histogram, barplot) rendered by this port and rasterized from its ANSI output" width="900">
</p>

> Every panel is rendered by this port; `tools/gen_banner.cpp` composes the
> grid and `tools/render_banner.py` rasterizes it. See
> [CONTRIBUTING](CONTRIBUTING.md#regenerating-the-banner).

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
    o.xlabel = "x";
    o.ylabel = "y";

    Plot p = lineplot(x, y, nullptr, o);
    lineplot_add(p, x, y, nullptr, p.next_color(), "sin", 0, 0.05);

    std::cout << show_plot(p, true) << '\n';
}
```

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
   y    │⠧⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠼⡤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⠤⢤⠤⠤⠤⠤│
        │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠱⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⠇⠀⠀⠀⠀│
        │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢣⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡎⠀⠀⠀⠀⠀│
        │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⢇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡼⠀⠀⠀⠀⠀⠀│
        │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠘⣄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡰⠁⠀⠀⠀⠀⠀⠀│
        │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⡆⠀⠀⠀⠀⠀⠀⠀⠀⡰⠁⠀⠀⠀⠀⠀⠀⠀│
        │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⢆⠀⠀⠀⠀⠀⢀⡰⠁⠀⠀⠀⠀⠀⠀⠀⠀│
     -1 │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠱⢄⣀⣀⡤⠎⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│
        └────────────────────────────────────────┘
        ⠀0⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀7⠀
        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀x⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
```

## Build

```bash
cmake -S . -B build
cmake --build build --config Release
./build/Release/example_lineplot
```

Requires a C++20 compiler, CMake 3.20+, and rich-cpp checked out at `../rich-cpp`
(or the `rich` Conan package — see `docs/conan.md`).

## Test

```bash
ctest --test-dir build -C Release --output-on-failure
```

Two suites: Catch2 unit tests (no fixtures needed) and 708 reference cases
generated from the Julia 3.9.0 outputs. The reference suite needs the vendored
checkout and reports `pass 677 fail 0 known 31` on Windows; the 31 remaining
differences (sub-pixel rasterisation ties, a 1-ulp libm difference and one
internally inconsistent Julia fixture) are allowlisted as `KNOWN` — which of
them differ is platform-dependent (Linux: `671`/`37`) — while any unexpected
mismatch fails the suite. A clone without `UnicodePlots.jl/` builds and tests
green — see [`docs/testing.md`](docs/testing.md).

## Continuous integration

[`.github/workflows/ci.yml`](.github/workflows/ci.yml) builds on Linux, Windows
and macOS from a plain checkout (no `UnicodePlots.jl`), runs the unit tests, all
13 examples and a downstream `find_package` smoke test. Separate jobs run the
Julia reference suite (gated on `fail 0`; the allowlisted borderline cases are
reported as `known`) and `mkdocs build --strict`; a second workflow deploys
the built docs to [GitHub Pages](https://olivierjuan.github.io/unicode-plots-cpp/)
on every push to `main`.

## Documentation

Full documentation lives in [`docs/`](docs/index.md) and builds with mkdocs:

```bash
pip install -r docs/requirements.txt
mkdocs serve
```

| Page | |
| --- | --- |
| [Getting started](docs/getting-started.md) | requirements, CMake, install |
| [Tutorial](docs/tutorial.md) | options, series, labels, saving |
| [Canvases](docs/canvases.md) | the seven canvas kinds |
| [Plots](docs/plots.md) | every constructor |
| [API reference](docs/api.md) | header-by-header |
| [Examples](docs/examples.md) | the programs in `examples/` |
| [Julia parity](docs/parity.md) | what is ported and what is not |

## Layout

```
CMakeLists.txt   conanfile.py   mkdocs.yml
include/         src/           tests/        examples/
docs/            cmake/         tools/        UnicodePlots.jl/
```
