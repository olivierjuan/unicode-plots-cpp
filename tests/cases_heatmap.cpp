// Reference cases for `heatmap` (UnicodePlots.jl/test/tst_heatmap.jl).
#include "cases.hpp"

#include <array>
#include <cmath>
#include <cstddef>
#include <functional>
#include <limits>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "rng.hpp"

#include "unicodeplots/common.hpp"
#include "unicodeplots/interface.hpp"
#include "unicodeplots/options.hpp"
#include "unicodeplots/plot.hpp"

namespace refcases {
namespace {

using unicodeplots::BorderStyle;
using unicodeplots::CanvasKind;
using unicodeplots::ColorType;
using unicodeplots::HeatmapArgs;
using unicodeplots::Lim;
using unicodeplots::Options;
using unicodeplots::Plot;

// `const T_SZ = (24, 80)` (test/runtests.jl) is the terminal size the references
// were rendered with; `out_stream_size(nullptr)` already reports {24, 80}.

// Row-major `nrow x ncol` matrix from a generator indexed by (row, col).
std::vector<double> matrix(int nrow, int ncol, const std::function<double(int, int)>& f) {
    std::vector<double> A(std::size_t(nrow) * std::size_t(ncol));
    for (int i = 0; i < nrow; ++i)
        for (int j = 0; j < ncol; ++j)
            A[std::size_t(i) * std::size_t(ncol) + std::size_t(j)] = f(i, j);
    return A;
}

// `seed!(RNG, 1_337); randn(RNG, nrow, ncol)` (column-major fill order).
std::vector<double> randn_matrix(int nrow, int ncol) {
    StableRNG rng(1337);
    std::vector<double> A(std::size_t(nrow) * std::size_t(ncol));
    for (int j = 0; j < ncol; ++j)
        for (int i = 0; i < nrow; ++i)
            A[std::size_t(i) * std::size_t(ncol) + std::size_t(j)] = rng.randn();
    return A;
}

HeatmapArgs args_of(std::vector<double> A, int nrow, int ncol) {
    HeatmapArgs a;
    a.A = std::move(A);
    a.nrow = nrow;
    a.ncol = ncol;
    return a;
}

std::string render(HeatmapArgs a, const Options& o, bool io_color) {
    Plot p = unicodeplots::heatmap(a, o);
    return show_plot_str(p, io_color);
}

}  // namespace

void cases_heatmap(std::vector<Case>& out) {
    // ---- aspect ratio ------------------------------------------------------
    reg(out, "heatmap", "fix_aspect_ratio_30x30", [](bool io_color) {
        Options o;
        o.fix_ar = true;
        HeatmapArgs a = args_of(matrix(30, 30, [](int i, int j) {
            return double((i + 1) * (j + 1));  // collect(1:30) * collect(1:30)'
        }), 30, 30);
        return render(std::move(a), o, io_color);
    });

    // ---- integer values ----------------------------------------------------
    reg(out, "heatmap", "integers_20x20", [](bool io_color) {
        Options o;
        // repeat(collect(1:20), outer = (1, 20))
        HeatmapArgs a = args_of(matrix(20, 20, [](int i, int) { return double(i + 1); }), 20, 20);
        return render(std::move(a), o, io_color);
    });

    // ---- all zero values ---------------------------------------------------
    reg(out, "heatmap", "zeros_20x20", [](bool io_color) {
        Options o;
        HeatmapArgs a = args_of(matrix(20, 20, [](int, int) { return 0.0; }), 20, 20);
        return render(std::move(a), o, io_color);
    });

    // ---- color maps --------------------------------------------------------
    const std::array<std::string, 7> colormaps{
        "viridis", "inferno", "plasma", "magma", "cividis", "grays", "jet1"};
    for (const std::string& cm : colormaps) {
        reg(out, "heatmap", "colormap_31x31_" + cm, [cm](bool io_color) {
            Options o;
            o.colormap = cm;
            // collect(0:30) * collect(0:30)'
            HeatmapArgs a =
                args_of(matrix(31, 31, [](int i, int j) { return double(i * j); }), 31, 31);
            return render(std::move(a), o, io_color);
        });
    }

    reg(out, "heatmap", "colormap_31x31_reverse_jet", [](bool io_color) {
        Options o;
        o.colormap = "reverse:jet1";  // reverse(UnicodePlots.ColorSchemes.jet1.colors)
        HeatmapArgs a = args_of(matrix(31, 31, [](int i, int j) { return double(i * j); }), 31, 31);
        return render(std::move(a), o, io_color);
    });

    reg(out, "heatmap", "colormap_rgb", [](bool io_color) {
        // seed!(RNG, 1_337); rgb = rand(RNG, 20, 20, 3); img = RGB.(rgb[:,:,1], ...)
        StableRNG rng(1337);
        constexpr int nrow = 20, ncol = 20;
        HeatmapArgs a;
        a.nrow = nrow;
        a.ncol = ncol;
        a.rgb.resize(3 * std::size_t(nrow) * std::size_t(ncol));
        for (int k = 0; k < 3; ++k)
            for (int j = 0; j < ncol; ++j)
                for (int i = 0; i < nrow; ++i)
                    a.rgb[k * std::size_t(nrow) * std::size_t(ncol) + std::size_t(i) * ncol +
                          std::size_t(j)] = rng.rand();
        Options o;
        return render(std::move(a), o, io_color);
    });

    // ---- array display convention -----------------------------------------
    reg(out, "heatmap", "array_convention", [](bool io_color) {
        Options o;
        o.fix_ar = true;
        HeatmapArgs a = args_of(matrix(20, 20, [](int i, int j) {
            return double((i + 1) * (j + 1));  // collect(1:20) * collect(1:20)'
        }), 20, 20);
        a.array = true;
        return render(std::move(a), o, io_color);
    });

    // ---- sizing ------------------------------------------------------------
    struct Dims {
        int nrow, ncol;
    };
    const std::array<Dims, 23> dims{{
        {0, 0},   {1, 1},   {2, 1},    {1, 2},    {2, 2},    {3, 6},    {6, 3},
        {9, 4},   {4, 9},   {5, 0},    {0, 5},    {5, 1},    {1, 5},    {10, 0},
        {0, 10},  {6, 8},   {8, 6},    {10, 10},  {10, 15},  {15, 10},  {60, 60},
        {200, 20}, {20, 200},
    }};
    for (const Dims& d : dims) {
        reg(out, "heatmap",
            "default_" + std::to_string(d.nrow) + "x" + std::to_string(d.ncol),
            [d](bool io_color) {
                Options o;
                o.labels = false;
                HeatmapArgs a = args_of(randn_matrix(d.nrow, d.ncol), d.nrow, d.ncol);
                return render(std::move(a), o, io_color);
            });
    }

    // ---- axis scaling ------------------------------------------------------
    // x = repeat(collect(0:10), outer = (1, 11))
    const auto scaling = [](int i, int) { return double(i); };
    const std::array<std::pair<const char*, std::function<void(HeatmapArgs&, Options&)>>,
                     5>
        scalings{{
            {"xfact_0.1", [](HeatmapArgs& a, Options&) { a.xfact = 0.1; }},
            {"yfact_0.1", [](HeatmapArgs& a, Options&) { a.yfact = 0.1; }},
            {"xfact_0.1_xoffset_-0.5",
             [](HeatmapArgs& a, Options&) {
                 a.xfact = 0.1;
                 a.xoffset = -0.5;
             }},
            {"yfact_0.1_yoffset_-0.5",
             [](HeatmapArgs& a, Options&) {
                 a.yfact = 0.1;
                 a.yoffset = -0.5;
             }},
            {"xfact_0.1_xoffset_-0.5_yfact_10_yoffset_-50",
             [](HeatmapArgs& a, Options&) {
                 a.xfact = 0.1;
                 a.xoffset = -0.5;
                 a.yfact = 10.0;
                 a.yoffset = -50.0;
             }},
        }};
    for (const auto& [suffix, apply] : scalings) {
        reg(out, "heatmap", std::string("scaling_11x11_") + suffix,
            [apply, scaling](bool io_color) {
                Options o;
                HeatmapArgs a = args_of(matrix(11, 11, scaling), 11, 11);
                apply(a, o);
                return render(std::move(a), o, io_color);
        });
    }

    // ---- axis limits -------------------------------------------------------
    // x = collect(0:30) * collect(0:30)'
    const auto limits = [](int i, int j) { return double(i * j); };
    const std::array<std::pair<const char*, std::function<void(HeatmapArgs&, Options&)>>,
                     12>
        lims{{
            {"ylim_10_20", [](HeatmapArgs&, Options& o) { o.ylim = Lim{10, 20}; }},
            {"ylim_50_50", [](HeatmapArgs&, Options& o) { o.ylim = Lim{50, 50}; }},
            {"ylim_1_50", [](HeatmapArgs&, Options& o) { o.ylim = Lim{1, 50}; }},
            {"xlim_10_20", [](HeatmapArgs&, Options& o) { o.xlim = Lim{10, 20}; }},
            {"xlim_50_60", [](HeatmapArgs&, Options& o) { o.xlim = Lim{50, 60}; }},
            {"xlim_1_50", [](HeatmapArgs&, Options& o) { o.xlim = Lim{1, 50}; }},
            {"xlim_10_20_ylim_10_20",
             [](HeatmapArgs&, Options& o) {
                 o.xlim = Lim{10, 20};
                 o.ylim = Lim{10, 20};
             }},
            {"xlim_1_50_ylim_1_50",
             [](HeatmapArgs&, Options& o) {
                 o.xlim = Lim{1, 50};
                 o.ylim = Lim{1, 50};
             }},
            {"xlim_0_0.1_xfact_0.01",
             [](HeatmapArgs& a, Options& o) {
                 o.xlim = Lim{0, 0.1};
                 a.xfact = 0.01;
             }},
            {"ylim_0_0.1_yfact_0.01",
             [](HeatmapArgs& a, Options& o) {
                 o.ylim = Lim{0, 0.1};
                 a.yfact = 0.01;
             }},
            {"xlim_0_0.1_xfact_0.01_ylim_0.1_0.2_yfact_0.01",
             [](HeatmapArgs& a, Options& o) {
                 o.xlim = Lim{0, 0.1};
                 a.xfact = 0.01;
                 o.ylim = Lim{0.1, 0.2};
                 a.yfact = 0.01;
             }},
            {"zlim_0_1800", [](HeatmapArgs&, Options& o) { o.zlim = Lim{0, 1800}; }},
        }};
    for (const auto& [suffix, apply] : lims) {
        reg(out, "heatmap", std::string("limits_31x31_") + suffix,
            [apply, limits](bool io_color) {
                Options o;
                HeatmapArgs a = args_of(matrix(31, 31, limits), 31, 31);
                apply(a, o);
                return render(std::move(a), o, io_color);
        });
    }

    // ---- parameters --------------------------------------------------------
    reg(out, "heatmap", "parameters_60x60_colorbar_false", [](bool io_color) {
        Options o;
        o.colorbar = false;
        o.colorbar_given = true;
        HeatmapArgs a = args_of(randn_matrix(60, 60), 60, 60);
        return render(std::move(a), o, io_color);
    });

    reg(out, "heatmap", "parameters_60x60_labels_false", [](bool io_color) {
        Options o;
        o.labels = false;
        HeatmapArgs a = args_of(randn_matrix(60, 60), 60, 60);
        return render(std::move(a), o, io_color);
    });

    reg(out, "heatmap",
        "parameters_60x60_title_hmap_zlabel_lab_colorbar_border_ascii_colormap_inferno",
        [](bool io_color) {
            Options o;
            o.title = "hmap";
            o.zlabel = "lab";
            o.colorbar_border = BorderStyle::Ascii;
            o.colormap = "inferno";
            HeatmapArgs a = args_of(randn_matrix(60, 60), 60, 60);
            return render(std::move(a), o, io_color);
        });

    const std::array<Dims, 2> psz{{{10, 10}, {10, 11}}};
    for (const Dims& d : psz) {
        const std::array<std::pair<const char*, std::function<void(HeatmapArgs&)>>,
                         2>
            pkw{{
                {"xfact_0.1", [](HeatmapArgs& a) { a.xfact = 0.1; }},
                {"yfact_1", [](HeatmapArgs& a) { a.yfact = 1.0; }},
            }};
        for (const auto& [suffix, apply] : pkw) {
            reg(out, "heatmap",
                "parameters_" + std::to_string(d.nrow) + "x" + std::to_string(d.ncol) + "_" +
                    suffix,
                [d, apply](bool io_color) {
                    Options o;
                    HeatmapArgs a = args_of(randn_matrix(d.nrow, d.ncol), d.nrow, d.ncol);
                    apply(a);
                    return render(std::move(a), o, io_color);
                });
        }
    }
}

}  // namespace refcases