# UnicodePlots for C++

C++20 port of [UnicodePlots.jl](https://github.com/JuliaPlots/UnicodePlots.jl)
**v3.9.0** — braille, block and ASCII plots in the terminal, built on
[rich-cpp](https://github.com/wsvincent/rich-cpp). No third-party dependencies
beyond rich-cpp.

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
./build/Release/unicodeplots_ref --root UnicodePlots.jl/assets
# pass 677 fail 31
```

708 reference cases generated from the Julia 3.9.0 outputs; the 31 remaining
differences are sub-pixel rasterisation ties, a 1-ulp libm difference and one
internally inconsistent Julia fixture. See `docs/testing.md`.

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