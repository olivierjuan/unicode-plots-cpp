# Testing

Correctness is defined against the Julia package: the vendored checkout in
`UnicodePlots.jl/` (v3.9.0, commit `096a5ec`) contains the reference outputs
under `UnicodePlots.jl/assets/`.

## Running the suite

```bash
cmake -S . -B build
cmake --build build --config Release --target unicodeplots_ref
./build/Release/unicodeplots_ref --root UnicodePlots.jl/assets
```

The runner prints one line per case and a final tally:

```
pass 677 fail 31
```

It exits non-zero when any case fails, so it drops straight into CI.

Via CTest:

```bash
ctest --test-dir build -C Release --output-on-failure
```

## How a case works

Each case is a lambda that renders a plot and returns the string; the runner
compares it byte-for-byte with the stored reference, in both colour modes
(`references/` and `references_24/`).

```cpp
reg(out, "lineplot", "sincos", [](bool io_color) {
    Options o;
    o.title = "lineplot";
    Plot p = lineplot(x, y, nullptr, o);
    lineplot_add(p, x, y, nullptr, p.next_color(), "sin", 0, 0.05);
    return show_plot_str(p, io_color);
});
```

Cases live in `tests/cases_*.cpp`, one file per plot family, and are registered
by `tests/ref_main.cpp`.

## Current status

| Group | Failing | Cause |
| --- | --- | --- |
| `contourplot` | 10 | `padding` variants and `consistency`; accepted |
| `surfaceplot` | 9 | 1-pixel rasterisation ties (masked values, interpolation, zscale) |
| `isosurface` | 6 | 1–3 sub-pixel dots (`sphere`, `torus`, `hyperboloid`) |
| `volume` | 2 | 1 dot (`ellipsoid_xy`) |
| `lineplot` | 2 | 1-ulp libm difference (`sincos_parameters`) |
| `lineplot` | 2 | reference is internally inconsistent (`arrows`) |

The `arrows` case is not a bug in the port: the Julia reference prints
`38;5;255` for `complement(:red/:green/:blue)` in both colour modes, while
`common.jl:583` (`THRESHOLD + ~UInt8(color - THRESHOLD)`) yields `254/253/251`,
which is what this port emits. The stored fixture contradicts the source it was
generated from, so the case is left failing rather than "fixed" to match a
broken oracle.

## Adding a case

1. Add the Julia snippet to a stripped copy under `tools/` if it needs new
   reference data.
2. Regenerate the assets with the Julia package (not automated here).
3. Add a `reg(out, "<family>", "<name>", lambda)` call in the matching
   `tests/cases_*.cpp`.
4. Rebuild and run the runner; the new case must pass in both colour modes.

## Sanitizers

The suite is a plain executable, so it runs under the usual tooling:

```bash
cmake -S . -B build-asan -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -g"
cmake --build build-asan --config Release --target unicodeplots_ref
./build-asan/unicodeplots_ref --root UnicodePlots.jl/assets
```