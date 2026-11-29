#include "cases.hpp"
#include "rng.hpp"

#include <string>
#include <vector>

#include "unicodeplots/canvas.hpp"

namespace refcases {

namespace {

using unicodeplots::Canvas;
using unicodeplots::CanvasKind;
using unicodeplots::ColorType;
using unicodeplots::INVALID_COLOR;

Canvas make(int kind, int h, int w, double oy, double ox, double ht, double wd) {
    return unicodeplots::make_canvas(static_cast<CanvasKind>(kind), h, w, true, true, oy, ox, ht,
                                     wd, false, false, unicodeplots::Scale::Identity,
                                     unicodeplots::Scale::Identity);
}

ColorType col(const char* name) { return unicodeplots::ansi_color(std::string(name)); }

void draw(Canvas& c, const std::vector<double>& x1, const std::vector<double>& y1,
          const std::vector<double>& x2, const std::vector<double>& y2) {
    using namespace unicodeplots;
    bool blend = c.blend;
    lines(c, 0.0, 0.0, 1.0, 1.0, col("blue"), blend);
    points(c, x1, y1, col("white"), blend);
    pixel(c, 2, 4, col("cyan"), blend);
    points(c, x2, y2, col("red"), blend);
    lines(c, 0.0, 1.0, 0.5, 0.0, col("green"), blend);
    points(c, std::vector<double>{0.05}, std::vector<double>{0.3}, col("cyan"), blend);
    lines(c, std::vector<double>{1.0, 2.0}, std::vector<double>{2.0, 1.0}, nullptr,
          INVALID_COLOR, blend);
    lines(c, 0.0, 0.0, 0.9, 9999.0, col("yellow"), blend);
    lines(c, 0.0, 0.0, 1.0, 1.0, col("blue"), blend);
    lines(c, 0.1, 0.7, 0.9, 0.6, col("red"), blend);
}

}  // namespace

void cases_canvas(std::vector<Case>& out) {
    StableRNG rng(1337);
    std::vector<double> x1(20), y1(20), x2(50), y2(50);
    for (auto& v : x1) v = rng.rand();
    for (auto& v : y1) v = rng.rand();
    for (auto& v : x2) v = rng.rand();
    for (auto& v : y2) v = rng.rand();

    struct Entry {
        int kind;
        const char* name;
    };
    const Entry entries[] = {{int(CanvasKind::Braille), "braille"},
                             {int(CanvasKind::Density), "density"},
                             {int(CanvasKind::Block), "block"},
                             {int(CanvasKind::Ascii), "ascii"},
                             {int(CanvasKind::Dot), "dot"},
                             {int(CanvasKind::Heatmap), "heatmap"}};

    for (const auto& e : entries) {
        std::string n = e.name;
        reg(out, "canvas", "empty_" + n + "_show",
            [e](bool io_color) {
                Canvas c = make(e.kind, 10, 40, 0.0, 0.0, 1.0, 1.0);
                return unicodeplots::show_graphics(c, io_color);
            });
    }
    // `empty_show.txt` is written by every non-braille/non-heatmap canvas; the last one wins.
    reg(out, "canvas", "empty_show", [](bool io_color) {
        Canvas c = make(int(CanvasKind::Dot), 10, 40, 0.0, 0.0, 1.0, 1.0);
        return unicodeplots::show_graphics(c, io_color);
    });

    for (const auto& e : entries) {
        std::string n = e.name;
        reg(out, "canvas", n + "_print_row", [e, x1, y1, x2, y2](bool io_color) {
            Canvas c = make(e.kind, 10, 40, 0.0, 0.0, 1.0, 1.0);
            draw(c, x1, y1, x2, y2);
            c.preprocess();
            std::string s = c.print_row(3, io_color, false);
            c.postprocess();
            return s;
        });
        reg(out, "canvas", n + "_print", [e, x1, y1, x2, y2](bool io_color) {
            Canvas c = make(e.kind, 10, 40, 0.0, 0.0, 1.0, 1.0);
            draw(c, x1, y1, x2, y2);
            return unicodeplots::print_graphics(c, io_color);
        });
        reg(out, "canvas", n + "_print_nocolor", [e, x1, y1, x2, y2](bool) {
            Canvas c = make(e.kind, 10, 40, 0.0, 0.0, 1.0, 1.0);
            draw(c, x1, y1, x2, y2);
            return unicodeplots::print_graphics(c, false);
        });
        reg(out, "canvas", n + "_show", [e, x1, y1, x2, y2](bool io_color) {
            Canvas c = make(e.kind, 10, 40, 0.0, 0.0, 1.0, 1.0);
            draw(c, x1, y1, x2, y2);
            return unicodeplots::show_graphics(c, io_color);
        });
        reg(out, "canvas", n + "_show_nocolor", [e, x1, y1, x2, y2](bool) {
            Canvas c = make(e.kind, 10, 40, 0.0, 0.0, 1.0, 1.0);
            draw(c, x1, y1, x2, y2);
            return unicodeplots::show_graphics(c, false);
        });
    }

    // color mixing
    auto mixing = [](bool io_color, int mode) {
        Canvas c = make(int(CanvasKind::Braille), 15, 40, 0.0, 0.0, 1.4, 1.4);
        static const char* names4[8] = {"dark_gray", "light_red", "light_green", "light_yellow",
                                         "light_blue", "light_magenta", "light_cyan", "white"};
        static const int rgb[8][3] = {{0, 0, 0},       {255, 0, 0},   {0, 255, 0},
                                      {255, 255, 0}, {0, 0, 255},   {255, 0, 255},
                                      {0, 255, 255}, {255, 255, 255}};
        auto color_of = [mode](int i) -> ColorType {
            if (mode == 0) return col(names4[i]);
            if (mode == 1) return unicodeplots::ansi_color(int(8 + i));
            return unicodeplots::ansi_color(
                std::array<int, 3>{rgb[i][0], rgb[i][1], rgb[i][2]});
        };
        /* `for line in (vert_line!, horz_line!)` -- all verticals, then all horizontals.
           The last position is the literal 1.4 (not 0.2 * 7, which is 1.4000000000000001
           and would fail `valid_y`). */
        static const double pos[8] = {0.0, 0.2, 0.4, 0.6, 0.8, 1.0, 1.2, 1.4};
        for (int pass = 0; pass < 2; ++pass) {
            for (int i = 0; i < 8; ++i) {
                const double v = pos[i];
                const ColorType color = color_of(i);
                if (pass == 0)
                    unicodeplots::lines(c, v, 0.0, v, 1.4, color, c.blend);
                else
                    unicodeplots::lines(c, 0.0, v, 1.4, v, color, c.blend);
            }
        }
        return unicodeplots::print_graphics(c, io_color);
    };
    reg(out, "canvas", "color_mixing_4bit", [mixing](bool c) { return mixing(c, 0); });
    reg(out, "canvas", "color_mixing_8bit", [mixing](bool c) { return mixing(c, 1); });
    reg(out, "canvas", "color_mixing_24bit", [mixing](bool c) { return mixing(c, 2); });
}

}  // namespace refcases