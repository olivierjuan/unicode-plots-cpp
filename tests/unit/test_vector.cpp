// Unit tests for the vector backends: grid extraction, op building, SVG and PDF.
#include <catch2/catch_test_macros.hpp>

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>

#include "unicodeplots/interface.hpp"
#include "unicodeplots/vector.hpp"

namespace up = unicodeplots;
namespace fs = std::filesystem;

namespace {

fs::path temp_path(const std::string& name) {
    static int counter = 0;
    return fs::temp_directory_path() /
           ("unicodeplots_vec_" + std::to_string(counter++) + "_" + name);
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
    o.title = "vector";
    const std::vector<double> x{0, 1, 2, 3};
    const std::vector<double> y{0, 1, 0, 1};
    up::Plot p = up::lineplot(x, y, nullptr, o);
    up::lineplot_add(p, x, y, nullptr, p.next_color(), o.name, 0, 0.05);
    return p;
}

up::VectorGrid synthetic_grid() {
    up::VectorGrid g(2, std::vector<up::VectorCell>(3));
    g[0][0].glyph = U'\u2801';  // braille dot 1 -> one rect
    g[0][1].glyph = U'A';
    g[0][1].fg = 0x112233;
    g[0][2].glyph = U'\u2500';  // ─ -> one line
    g[1][0].glyph = U' ';
    g[1][1].glyph = U'\u2588';  // █ -> one rect
    g[1][2].glyph = U'B';
    return g;
}

}  // namespace

TEST_CASE("vector_rgb resolves 24-bit and 8-bit colours", "[vector]") {
    int r = 0, g = 0, b = 0;
    REQUIRE(up::vector_rgb(0x112233, r, g, b));
    REQUIRE(r == 0x11);
    REQUIRE(g == 0x22);
    REQUIRE(b == 0x33);

    REQUIRE(up::vector_rgb(up::ColorType(up::THRESHOLD + 1), r, g, b));
    REQUIRE(r == 0x80);  // ANSI 1 is red: LUT_8BIT[1] == 0x00800000
    REQUIRE(g == 0x00);
    REQUIRE(b == 0x00);

    REQUIRE_FALSE(up::vector_rgb(up::INVALID_COLOR, r, g, b));
}

TEST_CASE("vector_cells renders a grid without escape sequences", "[vector]") {
    up::Plot p = sample_plot();
    const up::VectorGrid g = up::vector_cells(p);
    REQUIRE_FALSE(g.empty());
    for (const auto& row : g) {
        REQUIRE_FALSE(row.empty());
        for (const up::VectorCell& c : row) REQUIRE(c.glyph != 0x1b);
    }
}

TEST_CASE("vector_ops turns braille, blocks and rules into geometry", "[vector]") {
    up::VectorOptions o;
    o.cell_width = 10;
    o.cell_height = 20;
    const std::vector<up::VectorOp> ops = up::vector_ops(synthetic_grid(), o);

    int rects = 0, lines = 0, texts = 0;
    for (const up::VectorOp& op : ops) {
        if (op.kind == up::VectorOpKind::Rect) ++rects;
        if (op.kind == up::VectorOpKind::Line) ++lines;
        if (op.kind == up::VectorOpKind::Text) ++texts;
    }
    REQUIRE(rects == 2);  // one braille dot + one full block
    REQUIRE(lines == 1);  // ─
    REQUIRE(texts == 3);  // the blank cell, "A" and "B"
}

TEST_CASE("vector_ops honours monochrome", "[vector]") {
    up::VectorOptions o;
    o.color = false;
    for (const up::VectorOp& op : up::vector_ops(synthetic_grid(), o))
        REQUIRE(op.color == up::INVALID_COLOR);
}

TEST_CASE("to_svg emits a standalone document", "[vector]") {
    up::Plot p = sample_plot();
    const std::string svg = up::to_svg(p);
    REQUIRE(svg.rfind("<?xml", 0) == 0);
    REQUIRE(svg.find("<svg") != std::string::npos);
    REQUIRE(svg.find("</svg>") != std::string::npos);
    REQUIRE(svg.find("<text") != std::string::npos);
    REQUIRE(svg.find("<rect") != std::string::npos);
    REQUIRE(svg.find("fill=\"#") != std::string::npos);
    REQUIRE(svg.find('\x1b') == std::string::npos);
}

TEST_CASE("to_pdf emits a well-formed single page document", "[vector]") {
    up::Plot p = sample_plot();
    const std::string pdf = up::to_pdf(p);
    REQUIRE(pdf.rfind("%PDF-1.4", 0) == 0);
    REQUIRE(pdf.find("xref") != std::string::npos);
    REQUIRE(pdf.find("startxref") != std::string::npos);
    REQUIRE(pdf.find("%%EOF") != std::string::npos);
    REQUIRE(pdf.find("/Type /Page") != std::string::npos);
    REQUIRE(pdf.find("re f") != std::string::npos);
    REQUIRE(pdf.find('\x1b') == std::string::npos);

    // `startxref` must point at the xref table, not at the "xref" inside "startxref".
    const std::size_t xref = pdf.find("\nxref\n");
    const std::size_t startxref = pdf.find("startxref");
    REQUIRE(xref != std::string::npos);
    REQUIRE(startxref != std::string::npos);
    REQUIRE(std::stoi(pdf.substr(startxref + 9)) == std::ptrdiff_t(xref + 1));
}

TEST_CASE("savefig writes svg and pdf files", "[vector][savefig]") {
    up::Plot p = sample_plot();

    const fs::path svg_path = temp_path("out.svg");
    up::savefig(p, svg_path.string(), true);
    REQUIRE(fs::exists(svg_path));
    REQUIRE(read_all(svg_path).find("<svg") != std::string::npos);
    fs::remove(svg_path);

    const fs::path pdf_path = temp_path("out.pdf");
    up::savefig(p, pdf_path.string(), false);
    REQUIRE(fs::exists(pdf_path));
    REQUIRE(read_all(pdf_path).rfind("%PDF-1.4", 0) == 0);
    fs::remove(pdf_path);
}
