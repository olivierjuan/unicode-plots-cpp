cmake_minimum_required(VERSION 3.20)
include(GNUInstallDirs)
project(unicodeplots_cpp VERSION 3.9.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if (MSVC)
  add_compile_options(/utf-8)
endif()

option(UNICODEPLOTS_BUILD_EXAMPLES "Build the examples in examples/" ON)
option(UNICODEPLOTS_BUILD_TESTS "Build the reference-test runner" ON)
option(UNICODEPLOTS_USE_CONAN "Resolve rich-cpp through find_package (Conan) instead of ../rich-cpp" OFF)

set(RICH_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(RICH_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(RICH_BUILD_IMGS OFF CACHE BOOL "" FORCE)
if (UNICODEPLOTS_USE_CONAN)
  find_package(rich REQUIRED)
else()
  add_subdirectory(../rich-cpp rich-cpp)
endif()
add_library(unicodeplots_core STATIC
  src/common.cpp
  src/canvas.cpp
  src/graphics.cpp
  src/plot.cpp
  src/plot_ctor.cpp
  src/show.cpp
  src/vector.cpp
  src/volume.cpp
  src/interface.cpp
  src/heatmap.cpp
  src/surface.cpp
  src/contour.cpp
  src/isosurface.cpp
)
target_include_directories(unicodeplots_core PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../rich-cpp/src/rich-cpp>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)
target_link_libraries(unicodeplots_core PUBLIC rich_core)

if (UNICODEPLOTS_BUILD_TESTS)
  enable_testing()

  # Catch2 is a test-only dependency: nothing in the library or the installed
  # package references it.
  include(FetchContent)
  FetchContent_Declare(Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.5.2)
  FetchContent_MakeAvailable(Catch2)

  # Unit tests: no reference fixtures needed, so they run anywhere.
  add_executable(unicodeplots_unit
    tests/unit/test_common.cpp
    tests/unit/test_canvas.cpp
    tests/unit/test_plot.cpp
    tests/unit/test_savefig.cpp
    tests/unit/test_vector.cpp
  )
  target_link_libraries(unicodeplots_unit PRIVATE unicodeplots_core Catch2::Catch2WithMain)
  add_test(NAME unit COMMAND unicodeplots_unit)

  # Reference suite: needs the vendored Julia checkout. The runner builds
  # without it (the assets are read at run time), but the test is only
  # registered when they are present, so a clone without UnicodePlots.jl
  # still configures, builds and tests cleanly.
  add_executable(unicodeplots_ref
    tests/ref_main.cpp
    tests/cases_plot.cpp
    tests/cases_canvas.cpp
    tests/cases_graphics.cpp
    tests/cases_lineplot.cpp
    tests/cases_scatterplot.cpp
    tests/cases_barplot.cpp
    tests/cases_histogram.cpp
    tests/cases_boxplot.cpp
    tests/cases_heatmap.cpp
    tests/cases_densityplot.cpp
    tests/cases_polarplot.cpp
    tests/cases_spy.cpp
    tests/cases_contourplot.cpp
    tests/cases_surfaceplot.cpp
    tests/cases_isosurface.cpp
    tests/cases_volume.cpp
    tests/cases_issues.cpp
    tests/cases_geoplot.cpp
    tests/cases_imageplot.cpp
  )
  target_link_libraries(unicodeplots_ref PRIVATE unicodeplots_core)

  set(UNICODEPLOTS_ASSETS ${CMAKE_CURRENT_SOURCE_DIR}/UnicodePlots.jl/assets)
  if (EXISTS ${UNICODEPLOTS_ASSETS})
    add_test(NAME references
             COMMAND unicodeplots_ref --root ${UNICODEPLOTS_ASSETS})
  endif()
endif()

if (UNICODEPLOTS_BUILD_EXAMPLES)
  set(UNICODEPLOTS_EXAMPLES
    lineplot
    scatterplot
    canvas_braille
    barplot
    histogram
    boxplot
    densityplot
    heatmap
    contourplot
    surfaceplot
    isosurface
    polarplot
    spy
    imageplot
    savefig
  )
  foreach(ex ${UNICODEPLOTS_EXAMPLES})
    add_executable(example_${ex} examples/${ex}.cpp)
    target_link_libraries(example_${ex} PRIVATE unicodeplots_core)
  endforeach()
endif()

# Asset generators (tools/gen_banner.cpp) — off by default: they are only
# needed to regenerate assets/banner.png.
option(UNICODEPLOTS_BUILD_TOOLS "Build the asset generators in tools/" OFF)
if (UNICODEPLOTS_BUILD_TOOLS)
  add_executable(gen_banner tools/gen_banner.cpp)
  target_include_directories(gen_banner PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/tests)
  target_link_libraries(gen_banner PRIVATE unicodeplots_core)
  # The generator's box-drawing literals are UTF-8; without this MSVC encodes
  # them in the local codepage.
  if (MSVC)
    target_compile_options(gen_banner PRIVATE /utf-8)
  endif()
endif()

# ── Install & export ──────────────────────────────────────────────────────────
include(GNUInstallDirs)

install(TARGETS unicodeplots_core
        EXPORT unicodeplots-targets
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# Installed layout mirrors the in-tree include root: <unicodeplots/plot.hpp>.
install(DIRECTORY include/unicodeplots/
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/unicodeplots
        FILES_MATCHING PATTERN "*.hpp")

install(EXPORT unicodeplots-targets
        FILE unicodeplots-targets.cmake
        NAMESPACE unicodeplots::
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/unicodeplots)

include(CMakePackageConfigHelpers)
write_basic_package_version_file(
    ${CMAKE_BINARY_DIR}/unicodeplots-config-version.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion)

configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/unicodeplots-config.cmake.in
    ${CMAKE_BINARY_DIR}/unicodeplots-config.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/unicodeplots)

install(FILES
    ${CMAKE_BINARY_DIR}/unicodeplots-config.cmake
    ${CMAKE_BINARY_DIR}/unicodeplots-config-version.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/unicodeplots)