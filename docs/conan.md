# Conan 2 package

The repository ships a Conan 2 recipe (`conanfile.py`) that builds and packages
`unicodeplots_core` as a static library.

## Recipe

| Field | Value |
| --- | --- |
| `name` | `unicodeplots` |
| `version` | `3.9.0` |
| `package_type` | `static-library` |
| `requires` | `rich/0.0.1` |
| exported target | `unicodeplots::unicodeplots_core` (alias `unicodeplots::unicodeplots`) |
| `exports_sources` | `CMakeLists.txt`, `cmake/*`, `src/*`, `include/*`, `examples/*` |

The recipe sets `UNICODEPLOTS_USE_CONAN=ON`, so the build resolves rich-cpp with
`find_package(rich)` instead of `add_subdirectory(../rich-cpp)`, and turns off
the examples and the reference runner.

## Export and build

```bash
conan profile detect            # once
conan create . --build=missing
```

## Consuming

`conanfile.txt`:

```ini
[requires]
unicodeplots/3.9.0

[generators]
CMakeDeps
CMakeToolchain
```

`CMakeLists.txt`:

```cmake
find_package(unicodeplots REQUIRED)
target_link_libraries(myapp PRIVATE unicodeplots::unicodeplots_core)
```

```bash
conan install . --build=missing
cmake --preset conan-release
cmake --build --preset conan-release
```

## Local development without Conan

The default build uses the sibling checkout:

```bash
cmake -S . -B build            # add_subdirectory(../rich-cpp)
```

`UNICODEPLOTS_USE_CONAN=OFF` is the default; set it to `ON` only inside a Conan
build, where `rich` is provided by `CMakeDeps`.

## Installing by hand

`cmake --install` emits a CMake package:

```
lib/cmake/unicodeplots/unicodeplots-config.cmake
lib/cmake/unicodeplots/unicodeplots-config-version.cmake
lib/cmake/unicodeplots/unicodeplots-targets.cmake
```

`unicodeplots-config.cmake` calls `find_dependency(rich)`, because
`unicodeplots_core` links `rich_core` publicly — the public headers include
`unicode/unicode.h` from rich-cpp. Install rich-cpp first:

```bash
cmake -S ../rich-cpp -B ../rich-cpp/build
cmake --build ../rich-cpp/build --config Release
cmake --install ../rich-cpp/build --prefix /usr/local
```