# Testing

Correctness is defined against the Julia package: the vendored checkout in
`UnicodePlots.jl/` (v3.9.0, commit `096a5ec`) contains the reference outputs
under `UnicodePlots.jl/assets/`.

## Two suites

| Suite | Target | Needs `UnicodePlots.jl/` | Registered as |
| --- | --- | --- | --- |
| Unit tests (Catch2) | `unicodeplots_unit` | no | `unit` |
| Reference suite | `unicodeplots_ref` | yes, at run time | `references` |

The unit tests cover the pure helpers — colours, number formatting, scales,
markers, borders, canvas geometry, plot construction and `savefig` — and run in
any checkout. The reference suite compares rendered output byte-for-byte with
the Julia 3.9.0 fixtures.

Because the assets are only read at run time, a clone **without**
`UnicodePlots.jl/` still configures, builds and passes `ctest`: the `references`
test is registered only when `UnicodePlots.jl/assets` exists.

## Unit tests

```bash
cmake -S . -B build
cmake --build build --config Release --target unicodeplots_unit
./build/Release/unicodeplots_unit
```

Catch2 is fetched at configure time (v3.5.2) and is a test-only dependency:
nothing in the library or the installed package references it.

## Reference suite

```bash
cmake -S . -B build
cmake --build build --config Release --target unicodeplots_ref
./build/Release/unicodeplots_ref --root UnicodePlots.jl/assets
```

The runner prints one line per case and a final tally:

```
pass 677 fail 0 known 31
```

`fail` counts only *unexpected* mismatches; the documented borderline cases
(sub-pixel rasterisation ties, libm 1-ulp, accepted contour padding) are
reported as `KNOWN` and counted under `known`. Which borderline cases differ
is platform-dependent (MSVC vs glibc), so `pass`/`known` vary by machine
(Windows: `677`/`31`, Linux: `671`/`37`) while `fail` must stay `0`. It exits
non-zero when any unexpected case fails, so it drops straight into CI.

Via CTest (both suites, when the assets are present):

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

The allowlisted `KNOWN` cases (Windows tally; the set is fixed in
`tests/ref_main.cpp`, the per-machine count is platform-relative):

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

## Continuous integration

`.github/workflows/ci.yml` runs four jobs:

| Job | Matrix | What it proves |
| --- | --- | --- |
| `build` | Linux, Windows, macOS | a plain checkout configures, builds, passes the unit tests, runs all 13 examples, installs and is consumable through `find_package` |
| `reference` | Linux | the Julia fidelity gate: `fail 0` (documented borderline cases are allowlisted and reported as `known`) |
| `docs` | Linux | `mkdocs build --strict` |

A second workflow (`.github/workflows/docs-deploy.yml`) runs on every push to
`main` and deploys the built site to
[GitHub Pages](https://olivierjuan.github.io/unicode-plots-cpp/) via the
Pages artifact actions (`upload-pages-artifact` / `deploy-pages`); the Pages
source for the repo is set to GitHub Actions, so no `gh-pages` branch is
involved.

The `build` job never clones `UnicodePlots.jl`; it clones `olivierjuan/rich-cpp`
beside the workspace (`actions/checkout` refuses paths outside the workspace)
so `add_subdirectory(../rich-cpp)` resolves. The `reference` job clones
`JuliaPlots/UnicodePlots.jl` at `096a5ec` and asserts `fail 0`, so an
unexpected change in rendered output fails the build instead of silently
drifting.

## Sanitizers

The suite is a plain executable, so it runs under the usual tooling:

```bash
cmake -S . -B build-asan -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -g"
cmake --build build-asan --config Release --target unicodeplots_ref
./build-asan/unicodeplots_ref --root UnicodePlots.jl/assets
```