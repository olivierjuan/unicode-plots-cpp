#include "unicodeplots/plot.hpp"
#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

#include "unicodeplots/tables.hpp"

#include "colormap_data.hpp"

namespace unicodeplots {

// ------------------------------------------------------------------ colormaps

namespace {

using cmapdata::RGB;

struct CmapTable {
    const RGB* data;
    std::size_t n;
};

const CmapTable* cmap_table(const std::string& name) {
    static const CmapTable viridis{cmapdata::kViridis, 256};
    static const CmapTable inferno{cmapdata::kInferno, 256};
    static const CmapTable plasma{cmapdata::kPlasma, 256};
    static const CmapTable magma{cmapdata::kMagma, 256};
    static const CmapTable cividis{cmapdata::kCividis, 256};
    static const CmapTable grays{cmapdata::kGrays, 256};
    static const CmapTable jet1{cmapdata::kJet1, 101};
    static const CmapTable jet{cmapdata::kJet, 9};
    if (name == "viridis") return &viridis;
    if (name == "inferno") return &inferno;
    if (name == "plasma") return &plasma;
    if (name == "magma") return &magma;
    if (name == "cividis") return &cividis;
    if (name == "grays") return &grays;
    if (name == "jet1") return &jet1;
    if (name == "jet") return &jet;
    return nullptr;
}

// `ColorSchemes.get(cscheme, x)` for `x ∈ [0, 1]`: `scaleby = (n-1)/(1-0)`,
// `before_fp = x*scaleby + 1`, `before = floor(before_fp)`,
// `after = min(before+1, n)`, `cpt = before_fp - before`, then the linear
// blend `(1-cpt)*colors[before] + cpt*colors[after]` (1-based in Julia).
ColorType cmap_sample(const CmapTable& t, double x) {
    const double before_fp = x * double(t.n - 1) + 1.0;
    const std::size_t before = std::size_t(std::floor(before_fp));
    const std::size_t after = std::min(before + 1, t.n);
    const double cpt = before_fp - double(before);
    const RGB& c1 = t.data[before - 1];
    const RGB& c2 = t.data[after - 1];
    return ansi_color(std::array<double, 3>{(1.0 - cpt) * c1.r + cpt * c2.r,
                                            (1.0 - cpt) * c1.g + cpt * c2.g,
                                            (1.0 - cpt) * c1.b + cpt * c2.b});
}

// `colormap_callback(cmap::AbstractVector)`: nearest neighbour, no blending.
ColorType cmap_sample_nearest(const CmapTable& t, double z, double minz, double maxz) {
    if (minz == maxz || z < minz) return ansi_color(std::array<double, 3>{t.data[0].r, t.data[0].g, t.data[0].b});
    if (z > maxz) {
        const RGB& c = t.data[t.n - 1];
        return ansi_color(std::array<double, 3>{c.r, c.g, c.b});
    }
    const std::size_t i = std::size_t(1 + std::nearbyint(((z - minz) / (maxz - minz)) * double(t.n - 1)));
    const RGB& c = t.data[std::min(i, t.n) - 1];
    return ansi_color(std::array<double, 3>{c.r, c.g, c.b});
}

}  // namespace

ColorMap make_colormap(BorderStyle border, bool bar, Lim lim, const std::string& colormap) {
    ColorMap cm;
    cm.border = border;
    cm.bar = bar;
    cm.lim = lim;
    if (colormap.empty()) {
        cm.callback = [](double, double, double) { return INVALID_COLOR; };
        return cm;
    }
    if (colormap.rfind("reverse:", 0) == 0) {
        // Julia: `colormap = reverse(colorschemes[:jet1].colors)` -> a plain vector.
        static const std::vector<RGB> rev_jet1 = [] {
            std::vector<RGB> v(cmapdata::kJet1, cmapdata::kJet1 + 101);
            std::reverse(v.begin(), v.end());
            return v;
        }();
        const CmapTable t{rev_jet1.data(), rev_jet1.size()};
        cm.callback = [t](double z, double minz, double maxz) -> ColorType {
            if (!std::isfinite(z)) return INVALID_COLOR;
            return cmap_sample_nearest(t, z, minz, maxz);
        };
        return cm;
    }
    const CmapTable* t = cmap_table(colormap);
    if (!t) t = cmap_table("viridis");
    cm.callback = [t](double z, double minz, double maxz) -> ColorType {
        if (!std::isfinite(z)) return INVALID_COLOR;
        const double z01 = minz == maxz
                               ? 0.0
                               : (std::max(minz, std::min(z, maxz)) - minz) / (maxz - minz);
        if (!std::isfinite(z01)) return INVALID_COLOR;
        return cmap_sample(*t, z01);
    };
    return cm;
}

// ---------------------------------------------------------------------- Plot

Plot Plot::from_graphics(std::unique_ptr<GraphicsArea> g, BorderStyle border_, bool compact_labels_,
                         bool compact_, bool labels_, const std::string& title_,
                         const std::string& xlabel_, const std::string& ylabel_,
                         const std::string& zlabel_, int margin_, int padding_,
                         bool unicode_exponent_, char thousands_separator_, bool colorbar,
                         BorderStyle colorbar_border, Lim colorbar_lim,
                         const std::string& colormap, MVP mvp) {
    Plot p;
    p.graphics = std::move(g);
    p.canvas = dynamic_cast<Canvas*>(p.graphics.get());
    p.projection = std::move(mvp);
    p.title = title_;
    p.xlabel = xlabel_;
    p.ylabel = ylabel_;
    p.zlabel = zlabel_;
    p.margin = margin_;
    p.padding = padding_;
    p.unicode_exponent = unicode_exponent_;
    p.thousands_separator = thousands_separator_;
    p.border = border_;
    p.compact_labels = compact_labels_;
    p.compact = compact_;
    p.labels = labels_;
    if (compact_) {
        p.margin = p.padding = 0;
        p.compact_labels = true;
    }
    p.cmap = make_colormap(colorbar_border, colorbar, colorbar_lim, colormap);
    return p;
}

ColorType Plot::next_color() {
    const auto& cyc = color_cycle();
    ColorType c = ansi_color(std::string(cyc[std::size_t(autocolor)]));
    autocolor = (autocolor + 1) % int(cyc.size());
    return c;
}

void Plot::label(Loc loc, const std::string& value, ColorType color) {
    if (loc == Loc::L || loc == Loc::R) {
        int nr = int(graphics->nrows_ncols().first);
        for (int row = 1; row <= nr; ++row) {
            auto& m = loc == Loc::L ? labels_left : labels_right;
            auto it = m.find(row);
            if (it == m.end() || it->second.empty()) {
                m[row] = value;
                (loc == Loc::L ? colors_left : colors_right)[row] = color;
                break;
            }
        }
    } else {
        decorations[int(loc)] = value;
        colors_deco[int(loc)] = color;
    }
}

void Plot::label(Loc loc, int row, const std::string& value, ColorType color) {
    if (loc == Loc::L) {
        labels_left[row] = value;
        colors_left[row] = color;
    } else if (loc == Loc::R) {
        labels_right[row] = value;
        colors_right[row] = color;
    } else {
        throw std::invalid_argument("unknown location, try `:l` or `:r` instead");
    }
}

// --------------------------------------------------------------- transforms

void Plot::lines(double x1, double y1, double x2, double y2, ColorType color, bool blend) {
    if (!canvas) return;
    if (projection.enabled) {
        auto a = projection.apply(x1, y1, 0.0);
        auto b = projection.apply(x2, y2, 0.0);
        ::unicodeplots::lines(*canvas, a.first, a.second, b.first, b.second, color, blend);
    } else {
        ::unicodeplots::lines(*canvas, x1, y1, x2, y2, color, blend);
    }
}

void Plot::lines(double x1, double y1, double x2, double y2, ColorType color) {
    lines(x1, y1, x2, y2, color, canvas ? canvas->blend : true);
}

void Plot::lines(const std::vector<double>& X, const std::vector<double>& Y,
                 const std::vector<double>* Z, ColorType color) {
    if (!canvas) return;
    const bool blend = canvas->blend;
    if (!projection.enabled) {
        ::unicodeplots::lines(*canvas, X, Y, Z, color, blend);
        return;
    }
    const std::size_t n = std::min(X.size(), Y.size());
    for (std::size_t i = 1; i < n; ++i) {
        auto a = projection.apply(X[i - 1], Y[i - 1], Z ? (*Z)[i - 1] : 0.0);
        auto b = projection.apply(X[i], Y[i], Z ? (*Z)[i] : 0.0);
        ::unicodeplots::lines(*canvas, a.first, a.second, b.first, b.second, color, blend);
    }
}

void Plot::lines(double x1, double y1, double x2, double y2, double v1, bool blend, double v2,
                 const std::function<ColorType(double)>& cb) {
    if (!canvas) return;
    ::unicodeplots::lines(*canvas, x1, y1, x2, y2, v1, blend, v2, cb);
}

void Plot::points(const std::vector<double>& X, const std::vector<double>& Y, ColorType color,
                  bool blend) {
    if (!canvas) return;
    ::unicodeplots::points(*canvas, X, Y, color, blend);
}

void Plot::points(const std::vector<double>& X, const std::vector<double>& Y,
                  const std::vector<ColorType>& color, const std::vector<bool>& blend) {
    if (!canvas) return;
    ::unicodeplots::points(*canvas, X, Y, color, blend);
}

void Plot::points3(const std::vector<double>& X, const std::vector<double>& Y,
                   const std::vector<double>& Z, const std::vector<ColorType>& color,
                   const std::vector<bool>& blend) {
    if (!canvas) return;
    std::vector<double> xs(X.size()), ys(Y.size());
    for (std::size_t i = 0; i < X.size(); ++i) {
        auto r = projection.apply(X[i], Y[i], Z[i]);
        xs[i] = r.first;
        ys[i] = r.second;
    }
    ::unicodeplots::points(*canvas, xs, ys, color, blend);
}

void Plot::pixel(int px, int py, ColorType color, bool blend) {
    if (canvas) ::unicodeplots::pixel(*canvas, px, py, color, blend);
}

void Plot::annotate(double x, double y, const std::string& text, ColorType color, bool blend) {
    if (canvas) ::unicodeplots::annotate(*canvas, x, y, text, color, blend);
}

void Plot::annotate(double x, double y, const std::string& text, ColorType color, bool blend,
                    HAlign halign, VAlign valign) {
    if (!canvas) return;
    auto r = projection.apply(x, y, 0.0);
    ::unicodeplots::annotate(*canvas, r.first, r.second, text, color, blend, halign, valign);
}

// --------------------------------------------------------------- axis_label

std::pair<std::string, std::string> axis_label(const MVP& mvp, const std::vector<double>& dat,
                                               Lim lim, Scale scale, bool flip,
                                               bool unicode_exponent, char thousands_separator) {
    std::optional<std::string_view> base = scale_base(scale);
    double min_val, max_val;
    if (mvp.enabled) {
        Lim a = autolims(lim);
        min_val = a[0];
        max_val = a[1];
    } else {
        Lim a = extend_limits(dat, lim, base ? scale : Scale::Identity);
        min_val = a[0];
        max_val = a[1];
    }
    std::string min_lab = nice_repr(min_val, unicode_exponent, thousands_separator);
    std::string max_lab = nice_repr(max_val, unicode_exponent, thousands_separator);
    if (base) {
        if (unicode_exponent) {
            min_lab = superscript(min_lab);
            max_lab = superscript(max_lab);
        }
        std::string base_str = std::string(*base) + (unicode_exponent ? "" : "^");
        min_lab = base_str + min_lab;
        max_lab = base_str + max_lab;
    }
    return flip ? std::make_pair(max_lab, min_lab) : std::make_pair(min_lab, max_lab);
}

// ---------------------------------------------------------------- plot_size

std::pair<int, int> plot_size(int height, bool height_auto, int width, bool width_auto,
                              const std::string& ylabel, const std::string& title, int margin,
                              int padding, bool compact_labels, int max_width_ylims_labels) {
    int len_ylab = int(utf8_len(ylabel));
    int width_labels = compact_labels
                           ? std::max(len_ylab, max_width_ylims_labels)
                           : len_ylab + (len_ylab > 0 ? 1 : 0) + max_width_ylims_labels;
    constexpr int borders = 2;
    constexpr int height_offset = 3;
    int h, w;
    if (height_auto) {
        auto ds = out_stream_size(24, 80);
        h = ds.first - height_offset - borders - (title.empty() ? 0 : 1);
    } else {
        h = height;
    }
    if (width_auto) {
        auto ds = out_stream_size(24, 80);
        w = ds.second - margin - 2 * padding - width_labels - borders;
    } else {
        w = width;
    }
    return {h, w};
}

}  // namespace unicodeplots