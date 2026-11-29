// Unit tests for show.jl `savefig`: txt output, extension handling, failures.
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "unicodeplots/interface.hpp"

namespace up = unicodeplots;
namespace fs = std::filesystem;

namespace {
fs::path temp_path(const std::string& name) {
    static int counter = 0;
    return fs::temp_directory_path() / ("unicodeplots_test_" + std::to_string(counter++) + "_" + name);
}

std::string read_all(const fs::path& path) {
    std::ifstream in(path, std::ios::binary);
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

up::Plot sample_plot() {
    up::Options o;
    o.width = 30;
    o.height = 8;
    o.title = "savefig";
    return up::lineplot({0, 1, 2, 3}, {0, 1, 0, 1}, nullptr, o);
}
}  // namespace

TEST_CASE("savefig writes the same text as show_plot", "[savefig]") {
    up::Plot p = sample_plot();
    const std::string expected = up::show_plot(p, false);
    const fs::path path = temp_path("out.txt");
    up::savefig(p, path.string(), false);
    REQUIRE(fs::exists(path));
    REQUIRE(read_all(path) == expected);
    fs::remove(path);
}

TEST_CASE("savefig treats an extensionless name as txt", "[savefig]") {
    up::Plot p = sample_plot();
    const fs::path path = temp_path("out");
    up::savefig(p, path.string(), false);
    REQUIRE(fs::exists(path));
    REQUIRE_FALSE(read_all(path).empty());
    fs::remove(path);
}

TEST_CASE("savefig refuses png without a font rasterizer", "[savefig]") {
    up::Plot p = sample_plot();
    const fs::path path = temp_path("out.png");
    REQUIRE_THROWS_AS(up::savefig(p, path.string(), false), std::runtime_error);
    REQUIRE_FALSE(fs::exists(path));
}

TEST_CASE("savefig rejects unknown extensions", "[savefig]") {
    up::Plot p = sample_plot();
    const fs::path path = temp_path("out.bmp");
    REQUIRE_THROWS_WITH(up::savefig(p, path.string(), false),
                        Catch::Matchers::ContainsSubstring("only supports writing to `txt`, `svg` or `pdf`"));
    REQUIRE_FALSE(fs::exists(path));
}