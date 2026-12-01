# Getting started

## Requirements

| | |
| --- | --- |
| Compiler | C++20 — MSVC 19.4x, GCC 11+, Clang 14+ |
| CMake | 3.20+ |
| rich-cpp | sibling checkout at `../rich-cpp` (or the `rich` Conan package) |
| Dependencies | none beyond rich-cpp |

UnicodePlots for C++ has **no third-party dependencies of its own**. The only
external code is rich-cpp, which provides ANSI colour emission and Unicode
cell-width measurement.

## Layout

```
unicode-plots-cpp/
├── CMakeLists.txt          library, reference runner, examples, install/export
├── conanfile.py            Conan 2 recipe
├── cmake/                  package config template
├── docs/                   this documentation
├── examples/               runnable programs (see Examples)
├── include/unicodeplots/   public headers
├── src/                    implementation
├── tests/                  reference-suite runner and cases
├── tools/                  table generator + stripped Julia sources
└── UnicodePlots.jl/        vendored Julia 3.9.0 checkout (reference fixtures)
```

## Build

```bash
cmake -S . -B build
cmake --build build --config Release
```

This produces:

| Target | Output |
| --- | --- |
| `unicodeplots_core` | static library |
| `unicodeplots_unit` | Catch2 unit tests (no fixtures needed) |
| `unicodeplots_ref` | reference-suite runner |
| `example_<name>` | one executable per file in `examples/` |

Useful switches:

| Option | Default | Effect |
| --- | --- | --- |
| `UNICODEPLOTS_BUILD_EXAMPLES` | `ON` | build `examples/*.cpp` |
| `UNICODEPLOTS_BUILD_TESTS` | `ON` | build `unicodeplots_unit` and `unicodeplots_ref` |
| `UNICODEPLOTS_USE_CONAN` | `OFF` | resolve rich-cpp with `find_package(rich)` instead of `add_subdirectory(../rich-cpp)` |

```bash
cmake -S . -B build -DUNICODEPLOTS_BUILD_EXAMPLES=OFF -DUNICODEPLOTS_BUILD_TESTS=OFF
```

`UnicodePlots.jl/` is **not** needed to build or to pass the unit tests: the
reference fixtures are read at run time, and the `references` CTest entry is only
registered when `UnicodePlots.jl/assets` exists. See [Testing](testing.md).

## Install

```bash
cmake --install build --prefix /usr/local
```

Installs:

```
include/unicodeplots/*.hpp
lib/unicodeplots_core.a
lib/cmake/unicodeplots/unicodeplots-config.cmake
lib/cmake/unicodeplots/unicodeplots-config-version.cmake
lib/cmake/unicodeplots/unicodeplots-targets.cmake
```

Consuming the installed package:

```cmake
find_package(unicodeplots REQUIRED)
target_link_libraries(myapp PRIVATE unicodeplots::unicodeplots_core)
```

`unicodeplots-config.cmake` calls `find_dependency(rich)`, because
`unicodeplots_core` links `rich_core` as a public dependency — the unicode
headers include `unicode/unicode.h` from rich-cpp. Install rich-cpp first, or
use the [Conan 2 package](conan.md).

## First plot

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
      │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⡆⠀⠀⠀⠀⠀⠀⠀⠀⡰⠁⠀⠀⠀⠀⠀⠀⠀│
      │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⢆⠀⠀⠀⠀⠀⢀⡰⠁⠀⠀⠀⠀⠀⠀⠀⠀│
   -1 │⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠱⢄⣀⣀⡤⠎⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀│
      └─────────────────────────���──────────────┘
      ⠀0⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀7⠀
```

`show_plot(p, true)` returns the plot as a `std::string` with ANSI colour
escapes; pass `false` for plain text.

!!! tip
    `lineplot` builds the canvas and the axes; the series is added with
    `lineplot_add`. This mirrors Julia's `lineplot(...)` followed by
    `lineplot!(...)`, and it is what makes multi-series plots possible.

## Next

* [Tutorial](tutorial.md) — options, series, labels, saving.
* [Plots](plots.md) — every constructor.
* [Examples](examples.md) — runnable programs.