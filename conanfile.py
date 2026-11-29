from conan import ConanFile
from conan.tools.cmake import CMake, CMakeToolchain, cmake_layout


class UnicodePlotsCppConan(ConanFile):
    """C++20 port of UnicodePlots.jl 3.9.0 — Unicode plots in the terminal.

    Zero third-party dependencies of its own; the terminal layer is rich-cpp,
    consumed here as the `rich` package. Static library `unicodeplots_core`.
    """

    name = "unicodeplots"
    version = "3.9.0"
    description = (
        "C++20 port of UnicodePlots.jl 3.9.0: braille/block/ascii/dot canvas "
        "plots (line, scatter, bar, histogram, box, density, heatmap, contour, "
        "surface, isosurface, polar, spy) rendered to the terminal."
    )
    topics = ("terminal", "cli", "plotting", "unicode", "braille", "charts")
    package_type = "static-library"
    settings = "os", "arch", "compiler", "build_type"
    # Build inputs only: tests, docs and the reference fixtures are not packaged.
    exports_sources = (
        "CMakeLists.txt",
        "cmake/*",
        "src/*",
        "include/*",
        "examples/*",
    )
    requires = "rich/0.0.1"

    def layout(self):
        cmake_layout(self)

    def generate(self):
        tc = CMakeToolchain(self)
        tc.variables["UNICODEPLOTS_USE_CONAN"] = True
        # A package build ships the library only.
        tc.variables["UNICODEPLOTS_BUILD_EXAMPLES"] = False
        tc.variables["UNICODEPLOTS_BUILD_TESTS"] = False
        tc.generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

    def package(self):
        cmake = CMake(self)
        cmake.install()

    def package_info(self):
        # Match the target exported by the CMake package
        # (unicodeplots-targets.cmake); keep the short alias too.
        self.cpp_info.set_property("cmake_target_name", "unicodeplots::unicodeplots_core")
        self.cpp_info.set_property("cmake_target_aliases", ["unicodeplots::unicodeplots"])
        self.cpp_info.libs = ["unicodeplots_core"]