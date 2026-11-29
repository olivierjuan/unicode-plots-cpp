#include "cases.hpp"

#include <string>
#include <limits>
#include <vector>

#include "unicodeplots/graphics.hpp"

namespace refcases {

namespace {

using unicodeplots::BarplotGraphics;
using unicodeplots::BoxplotGraphics;
using unicodeplots::ColorType;
using unicodeplots::Scale;

ColorType col(const char* n) { return unicodeplots::ansi_color(std::string(n)); }

double qnan() { return std::numeric_limits<double>::quiet_NaN(); }

std::vector<char32_t> syms(const char* s) {
    std::vector<char32_t> r;
    for (const unsigned char* p = reinterpret_cast<const unsigned char*>(s); *p;) {
        char32_t c = 0;
        int n = 0;
        if (*p < 0x80) { c = *p; n = 1; }
        else if ((*p >> 5) == 0x6) { c = *p & 0x1f; n = 2; }
        else if ((*p >> 4) == 0xe) { c = *p & 0x0f; n = 3; }
        else { c = *p & 0x07; n = 4; }
        for (int i = 1; i < n; ++i) c = (c << 6) | (p[i] & 0x3f);
        p += n;
        r.push_back(c);
    }
    return r;
}

BarplotGraphics base_bar() {
    return BarplotGraphics({0, 2, 4, 6, 8, 10}, 30, col("green"), Scale::Identity,
                           syms("\u25a0"), true, ' ');
}

BoxplotGraphics base_box() {
    return BoxplotGraphics({1, 2, 2, 4, 5, 6}, 30, col("green"), qnan(), qnan());
}

}  // namespace

void cases_graphics(std::vector<Case>& out) {
    reg(out, "graphics", "bar_print_row", [](bool io_color) {
        BarplotGraphics g = base_bar();
        g.preprocess();
        std::string s = g.print_row(3, io_color, false);
        g.postprocess();
        return s;
    });
    reg(out, "graphics", "bar_print", [](bool io_color) {
        BarplotGraphics g = base_bar();
        return unicodeplots::print_graphics(g, io_color);
    });
    reg(out, "graphics", "bar_show", [](bool io_color) {
        BarplotGraphics g = base_bar();
        return unicodeplots::show_graphics(g, io_color);
    });
    reg(out, "graphics", "bar_print_nocolor", [](bool) {
        BarplotGraphics g = base_bar();
        return unicodeplots::print_graphics(g, false);
    });
    reg(out, "graphics", "bar_show_nocolor", [](bool) {
        BarplotGraphics g = base_bar();
        return unicodeplots::show_graphics(g, false);
    });
    reg(out, "graphics", "bar_addrow_scalar", [](bool io_color) {
        BarplotGraphics g = base_bar();
        g.addrow(3.0, col("normal"));
        return unicodeplots::show_graphics(g, io_color);
    });
    reg(out, "graphics", "bar_addrow_vector", [](bool io_color) {
        BarplotGraphics g = base_bar();
        g.addrow(3.0, col("normal"));
        g.addrow({50, 7}, {});
        return unicodeplots::show_graphics(g, io_color);
    });
    reg(out, "graphics", "bar_addrow_vector_colors", [](bool io_color) {
        BarplotGraphics g = base_bar();
        g.addrow(3.0, col("normal"));
        g.addrow({50, 7}, {});
        g.addrow({25, 12}, {col("blue"), col("red")});
        return unicodeplots::show_graphics(g, io_color);
    });
    reg(out, "graphics", "bar_empty", [](bool io_color) {
        BarplotGraphics g({0, 0}, 20, col("green"), Scale::Identity, syms("\u25a0"), true, ' ');
        return unicodeplots::show_graphics(g, io_color);
    });
    reg(out, "graphics", "bar_blue", [](bool io_color) {
        BarplotGraphics g({1, 1}, 20, col("blue"), Scale::Identity, syms("\u25a0"), true, ' ');
        return unicodeplots::show_graphics(g, io_color);
    });
    reg(out, "graphics", "bar_log10", [](bool io_color) {
        BarplotGraphics g({0, 1, 10, 100, 1000}, 20, col("green"), Scale::Log10,
                          syms("\u25a0"), true, ' ');
        return unicodeplots::show_graphics(g, io_color);
    });
    reg(out, "graphics", "bar_symb", [](bool io_color) {
        BarplotGraphics g({0, 1, 10}, 20, col("green"), Scale::Identity, syms("#"), true, ' ');
        return unicodeplots::show_graphics(g, io_color);
    });
    reg(out, "graphics", "bar_short", [](bool io_color) {
        BarplotGraphics g({0, 1, 9}, 1, col("green"), Scale::Identity, syms("\u25a0"), true, ' ');
        return unicodeplots::show_graphics(g, io_color);
    });
    reg(out, "graphics", "bar_short2", [](bool io_color) {
        BarplotGraphics g({0, 1, 100000}, 1, col("green"), Scale::Identity, syms("\u25a0"), true,
                          ' ');
        return unicodeplots::show_graphics(g, io_color);
    });

    reg(out, "graphics", "box_print_row", [](bool io_color) {
        BoxplotGraphics g = base_box();
        return g.print_row(3, io_color, false);
    });
    reg(out, "graphics", "box_print", [](bool io_color) {
        BoxplotGraphics g = base_box();
        return unicodeplots::print_graphics(g, io_color);
    });
    reg(out, "graphics", "box_show", [](bool io_color) {
        BoxplotGraphics g = base_box();
        return unicodeplots::show_graphics(g, io_color);
    });
    reg(out, "graphics", "box_print_nocolor", [](bool) {
        BoxplotGraphics g = base_box();
        return unicodeplots::print_graphics(g, false);
    });
    reg(out, "graphics", "box_show_nocolor", [](bool) {
        BoxplotGraphics g = base_box();
        return unicodeplots::show_graphics(g, false);
    });
    reg(out, "graphics", "box_addseries", [](bool io_color) {
        BoxplotGraphics g = base_box();
        g.addseries({3, 3, 2, 4, 0, 1});
        return unicodeplots::show_graphics(g, io_color);
    });
    reg(out, "graphics", "box_addseries_small", [](bool io_color) {
        BoxplotGraphics g = base_box();
        g.addseries({3, 3, 2, 4, 0, 1});
        g.addseries({2, 2, 2});
        return unicodeplots::show_graphics(g, io_color);
    });
    reg(out, "graphics", "box_empty", [](bool io_color) {
        BoxplotGraphics g({0, 0}, 20, col("green"), qnan(), qnan());
        return unicodeplots::show_graphics(g, io_color);
    });
    reg(out, "graphics", "box_blue", [](bool io_color) {
        BoxplotGraphics g({1, 2}, 20, col("blue"), qnan(), qnan());
        return unicodeplots::show_graphics(g, io_color);
    });
    reg(out, "graphics", "box_short", [](bool io_color) {
        BoxplotGraphics g({0, 1, 9}, 1, col("green"), qnan(), qnan());
        return unicodeplots::show_graphics(g, io_color);
    });
    reg(out, "graphics", "box_minmax1", [](bool io_color) {
        BoxplotGraphics g({1, 2, 2, 4, 5, 6}, 30, col("green"), 2, 8);
        return unicodeplots::show_graphics(g, io_color);
    });
    reg(out, "graphics", "box_minmax2", [](bool io_color) {
        BoxplotGraphics g({1, 2, 2, 4, 5, 6}, 30, col("green"), 0, 7);
        return unicodeplots::show_graphics(g, io_color);
    });
}

}  // namespace refcases