# Contributing

## Build and test

```bat
cmake -S . -B build -DUNICODEPLOTS_BUILD_TESTS=ON
cmake --build build --config Release
build\Release\unicodeplots_unit.exe
```

The reference tests (`unicodeplots_ref`) compare against the PNG/ANSI assets in
`UnicodePlots.jl/assets`; they are skipped when that submodule is not checked
out (`git submodule update --init --recursive`).

## Regenerating the banner

`assets/banner.png` and `docs/assets/banner.png` are produced entirely by this port — no Julia, no upstream
capture:

```bat
cmake -S . -B build -DUNICODEPLOTS_BUILD_TOOLS=ON
cmake --build build --target gen_banner --config Release

set PATH=build\rich-cpp\Release;build\Release;%PATH%
build\Release\gen_banner.exe tools\monarch_256.rgb > banner.txt

uv run --with pillow --with fonttools python tools\render_banner.py --in banner.txt --out assets\banner.png
```

- `tools/gen_banner.cpp` renders the 15 panels with this port (`StableRNG(1337)`
  for the same data as upstream) and composes the 4-row grid.
- `tools/render_banner.py` rasterizes the ANSI grid: 14x30 px cells, a 4 px
  border, 24-bit and 256-colour SGR resolved to RGB, block elements painted
  from a table instead of the font.
- `tools/monarch_256.rgb` is the 256x256 RGB `imageplot` input (raw, row-major).

The PNG is committed; CI does not regenerate or diff it.