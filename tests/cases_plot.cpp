#include "cases.hpp"

#include <string>
#include <vector>

#include "unicodeplots/canvas.hpp"

namespace refcases {

namespace {

using namespace unicodeplots;

ColorType col(const char* n) { return ansi_color(std::string(n)); }

Canvas test_canvas(bool xflip = false, bool yflip = false) {
    Canvas c = make_canvas(CanvasKind::Braille, 10, 40, true, true, 0.0, 0.0, 1.0, 1.0, yflip,
                           xflip, Scale::Identity, Scale::Identity);
    lines(c, 0.0, 0.0, 1.0, 1.0, col("blue"), c.blend);
    lines(c, 0.2, 0.7, 1.0, 0.0, col("red"), c.blend);
    lines(c, 0.0, 2.0, 0.5, 0.0, col("green"), c.blend);
    points(c, std::vector<double>{0.5}, std::vector<double>{0.8}, INVALID_COLOR, c.blend);
    return c;
}

Options base_opts() {
    Options o;
    o.margin = 3;
    o.padding = 1;
    return o;
}

}  // namespace

void cases_plot(std::vector<Case>& out) {
    reg(out, "plot", "empty", [](bool io_color) {
        Options o = base_opts();
        Plot p = plot_from_canvas(
            make_canvas(CanvasKind::Braille, 10, 40, true, true, 0.0, 0.0, 1.0, 1.0, false,
                        false, Scale::Identity, Scale::Identity),
            o);
        return show_plot(p, io_color);
    });
    reg(out, "plot", "empty_small", [](bool io_color) {
        Options o = base_opts();
        Plot p = plot_from_canvas(
            make_canvas(CanvasKind::Braille, 5, 30, true, true, 0.0, 0.0, 1.0, 1.0, false, false,
                        Scale::Identity, Scale::Identity),
            o);
        return show_plot(p, io_color);
    });
    reg(out, "plot", "empty_xylim", [](bool io_color) {
        Options o = base_opts();
        o.xlim = {-3, 5};
        o.ylim = {-10, 2};
        Plot p = make_plot(std::vector<double>{}, std::vector<double>{}, nullptr, o);
        return show_plot(p, io_color);
    });
    reg(out, "plot", "noxticks", [](bool io_color) {
        Options o = base_opts();
        o.xticks = false;
        Plot p = make_plot(std::vector<double>{0, 1}, std::vector<double>{0, 1}, nullptr, o);
        return show_plot(p, io_color);
    });
    reg(out, "plot", "noyticks", [](bool io_color) {
        Options o = base_opts();
        o.yticks = false;
        Plot p = make_plot(std::vector<double>{0, 1}, std::vector<double>{0, 1}, nullptr, o);
        return show_plot(p, io_color);
    });

    auto with_canvas = [](bool io_color, const Options& o, bool xf, bool yf) {
        Plot p = plot_from_canvas(test_canvas(xf, yf), o);
        return show_plot(p, io_color);
    };

    reg(out, "plot", "canvas_only", [with_canvas](bool io_color) {
        return with_canvas(io_color, base_opts(), false, false);
    });
    struct BEntry { const char* name; BorderStyle st; };
    const BEntry borders[] = {{"solid", BorderStyle::Solid},
                              {"corners", BorderStyle::Corners},
                              {"barplot", BorderStyle::Barplot},
                              {"bold", BorderStyle::Bold},
                              {"ascii", BorderStyle::Ascii},
                              {"none", BorderStyle::None},
                              {"dashed", BorderStyle::Dashed},
                              {"dotted", BorderStyle::Dotted}};
    for (const auto& b : borders) {
        std::string n = b.name;
        BorderStyle st = b.st;
        reg(out, "plot", "border_" + n, [st, with_canvas](bool io_color) {
            Options o = base_opts();
            o.border = st;
            o.border_given = true;
            return with_canvas(io_color, o, false, false);
        });
    }
    reg(out, "plot", "xylabel", [with_canvas](bool io_color) {
        Options o = base_opts();
        o.xlabel = "x";
        o.ylabel = "y";
        return with_canvas(io_color, o, false, false);
    });
    reg(out, "plot", "xylabel_compact_labels", [with_canvas](bool io_color) {
        Options o = base_opts();
        o.xlabel = "x";
        o.ylabel = "y";
        o.compact_labels = true;
        return with_canvas(io_color, o, false, false);
    });
    reg(out, "plot", "xflip",
        [with_canvas](bool io_color) { return with_canvas(io_color, base_opts(), true, false); });
    reg(out, "plot", "yflip",
        [with_canvas](bool io_color) { return with_canvas(io_color, base_opts(), false, true); });
    reg(out, "plot", "xyflip",
        [with_canvas](bool io_color) { return with_canvas(io_color, base_opts(), true, true); });

    reg(out, "plot", "padding", [](bool io_color) {
        Options o = base_opts();
        o.title = "testtitle";
        o.xlabel = "x";
        o.ylabel = "y";
        o.margin = 4;
        o.padding = 5;
        Plot p = plot_from_canvas(test_canvas(), o);
        p.label(Loc::L, ":l auto 1");
        p.label(Loc::R, ":r auto 1", col("red"));
        return show_plot(p, io_color);
    });
    reg(out, "plot", "padding_nolabels", [](bool io_color) {
        Options o = base_opts();
        o.title = "testtitle";
        o.xlabel = "x";
        o.ylabel = "y";
        o.margin = 4;
        o.padding = 5;
        o.labels = false;
        Plot p = plot_from_canvas(test_canvas(), o);
        p.label(Loc::L, ":l auto 1");
        p.label(Loc::R, ":r auto 1", col("red"));
        return show_plot(p, io_color);
    });

    reg(out, "plot", "title", [with_canvas](bool io_color) {
        Options o = base_opts();
        o.title = "testtitle";
        return with_canvas(io_color, o, false, false);
    });
    reg(out, "plot", "title_auto", [](bool io_color) {
        Options o = base_opts();
        o.title = "testtitle";
        Plot p = plot_from_canvas(test_canvas(), o);
        p.label(Loc::L, ":l auto 1");
        p.label(Loc::R, ":r auto 1", col("red"));
        p.label(Loc::L, ":l auto 2", col("green"));
        p.label(Loc::R, ":r auto 2", col("blue"));
        return show_plot(p, io_color);
    });

    auto full_deco = [](bool io_color, bool labels) {
        Options o = base_opts();
        o.title = "testtitle";
        Plot p = plot_from_canvas(test_canvas(), o);
        for (int i = 1; i <= 10; ++i) {
            p.label(Loc::L, i, std::to_string(i), col("green"));
            p.label(Loc::R, i, std::to_string(i), col("yellow"));
        }
        p.label(Loc::L, 5, ":l  5", col("red"));
        p.label(Loc::R, 5, "5  :r", col("blue"));
        p.label(Loc::T, ":t", col("yellow"));
        p.label(Loc::TL, ":tl", col("cyan"));
        p.label(Loc::TR, ":tr");
        p.label(Loc::BL, ":bl", col("blue"));
        p.label(Loc::B, ":b", col("green"));
        p.label(Loc::BR, ":br", col("white"));
        p.lines(0.0, 1.0, 1.0, 0.0, ansi_color(std::array<int, 3>{0, 0, 255}), p.can().blend);
        p.pixel(10, 1, ansi_color(std::array<int, 3>{255, 255, 0}), p.can().blend);
        p.points(std::vector<double>{0.05}, std::vector<double>{0.75},
                 ansi_color(std::array<int, 3>{0, 255, 0}), p.can().blend);
        p.title = "title!(plot, text)";
        p.xlabel = "xlabel!(plot, text)";
        p.ylabel = "ylabel!(plot, text)";
        p.zlabel = "zlabel!(plot, text)";
        (void)labels;
        return show_plot(p, io_color);
    };
    reg(out, "plot", "full_deco", [full_deco](bool c) { return full_deco(c, true); });
    reg(out, "plot", "full_deco_nocolor", [full_deco](bool) { return full_deco(false, false); });

    /* Julia: `p = Plot(_test_canvas())` then `annotate!` at nine positions plus a
       `Char` annotation; the canvas is pre-populated by `_test_canvas()`. */
    auto annotations_braille = [](bool io_color) {
        Options o = base_opts();
        Plot p = plot_from_canvas(test_canvas(), o);
        p.annotate(0.5, 0.5, "Origin", INVALID_COLOR, p.can().blend, HAlign::Center,
                   VAlign::Center);
        p.annotate(0.5, 1.0, "North", INVALID_COLOR, p.can().blend, HAlign::Center,
                   VAlign::Center);
        p.annotate(1.0, 1.0, "North East", INVALID_COLOR, p.can().blend, HAlign::Right,
                   VAlign::Center);
        p.annotate(1.0, 0.5, "East", INVALID_COLOR, p.can().blend, HAlign::Right,
                   VAlign::Center);
        p.annotate(1.0, 0.0, "South East", INVALID_COLOR, p.can().blend, HAlign::Right,
                   VAlign::Center);
        p.annotate(0.5, 0.0, "South", INVALID_COLOR, p.can().blend, HAlign::Center,
                   VAlign::Center);
        p.annotate(0.0, 0.0, "South West", INVALID_COLOR, p.can().blend, HAlign::Left,
                   VAlign::Center);
        p.annotate(0.0, 0.5, "West", INVALID_COLOR, p.can().blend, HAlign::Left,
                   VAlign::Center);
        p.annotate(0.0, 1.0, "North West", INVALID_COLOR, p.can().blend, HAlign::Left,
                   VAlign::Center);
        p.annotate(0.0, 0.25, "\U0001F5F9", INVALID_COLOR, p.can().blend, HAlign::Center,
                   VAlign::Center);
        return show_plot(p, io_color);
    };
    /* Julia: `p = lineplot([-1, 1], [-1, 1]; canvas = sym)` then `annotate!`. */
    auto annotations = [](bool io_color, CanvasKind kind) {
        Options o = base_opts();
        o.canvas = kind;
        Plot p = make_plot(std::vector<double>{-1, 1}, std::vector<double>{-1, 1}, nullptr, o);
        p.lines(std::vector<double>{-1, 1}, std::vector<double>{-1, 1}, nullptr,
                p.next_color());
        p.annotate(0.0, 0.0, "Origin", INVALID_COLOR, p.can().blend, HAlign::Center,
                   VAlign::Center);
        p.annotate(0.0, 1.0, "North", INVALID_COLOR, p.can().blend, HAlign::Center,
                   VAlign::Center);
        p.annotate(1.0, 1.0, "North East", INVALID_COLOR, p.can().blend, HAlign::Right,
                   VAlign::Center);
        p.annotate(1.0, 0.0, "East", INVALID_COLOR, p.can().blend, HAlign::Right,
                   VAlign::Center);
        p.annotate(1.0, -1.0, "South East", INVALID_COLOR, p.can().blend, HAlign::Right,
                   VAlign::Center);
        p.annotate(0.0, -1.0, "South", INVALID_COLOR, p.can().blend, HAlign::Center,
                   VAlign::Center);
        p.annotate(-1.0, -1.0, "South West", INVALID_COLOR, p.can().blend, HAlign::Left,
                   VAlign::Center);
        p.annotate(-1.0, 0.0, "West", INVALID_COLOR, p.can().blend, HAlign::Left,
                   VAlign::Center);
        p.annotate(-1.0, 1.0, "North West", INVALID_COLOR, p.can().blend, HAlign::Left,
                   VAlign::Center);
        return show_plot(p, io_color);
    };
    reg(out, "plot", "annotations_BrailleCanvas",
        [annotations_braille](bool c) { return annotations_braille(c); });
    reg(out, "plot", "annotations_OctantCanvas",
        [annotations](bool c) { return annotations(c, CanvasKind::Octant); });
    reg(out, "plot", "annotations_AsciiCanvas",
        [annotations](bool c) { return annotations(c, CanvasKind::Ascii); });
    reg(out, "plot", "annotations_DotCanvas",
        [annotations](bool c) { return annotations(c, CanvasKind::Dot); });
    reg(out, "plot", "annotations_BlockCanvas",
        [annotations](bool c) { return annotations(c, CanvasKind::Block); });

    reg(out, "plot", "no_unicode_exponent", [](bool io_color) {
        Options o = base_opts();
        o.xscale = Scale::Log10;
        o.yscale = Scale::Ln;
        o.unicode_exponent = false;
        Plot p = make_plot(std::vector<double>{1, 2, 3, 4}, std::vector<double>{1, 2, 3, 4},
                           nullptr, o);
        p.lines(std::vector<double>{1, 2, 3, 4}, std::vector<double>{1, 2, 3, 4}, nullptr,
                p.next_color());
        return show_plot(p, io_color);
    });
    auto thousands = [](bool io_color, char sep) {
        Options o = base_opts();
        o.xlim = {1000, 1000000};
        o.ylim = {1000, 1000000};
        o.thousands_separator = sep;
        Plot p = make_plot(std::vector<double>{1}, std::vector<double>{1}, nullptr, o);
        return show_plot(p, io_color);
    };
    reg(out, "plot", "no_thousands_separator",
        [thousands](bool c) { return thousands(c, '\0'); });
    reg(out, "plot", "underscore_thousands_separator",
        [thousands](bool c) { return thousands(c, '_'); });
}

}  // namespace refcases