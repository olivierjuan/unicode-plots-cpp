#include "cases.hpp"

#include <cmath>
#include <string>
#include <vector>

#include "unicodeplots/interface.hpp"
#include "unicodeplots/options.hpp"
#include "unicodeplots/plot.hpp"
#include "unicodeplots/volume.hpp"

namespace {

constexpr double kPi = 3.141592653589793;

// `MVP([-1, 1], [-1, 1], [-1, 1]; ...)`: the reference frames the cube and the
// unit tetrahedron in the box [-1, 1]^3, while `make_plot` derives the MVP from
// the data limits (the tetrahedron only spans [0, 1]^3).
unicodeplots::MVP unit_box_mvp(const std::string& projection, double elevation,
                               double azimuth, double zoom) {
    return unicodeplots::MVP::create(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0, projection, elevation,
                                     azimuth, zoom, 1.0, 100.0, "z");
}

struct Seg {
    double x[2], y[2], z[2];
};

void add_segment(unicodeplots::Plot& p, const Seg& s) {
    std::vector<double> x(s.x, s.x + 2), y(s.y, s.y + 2), z(s.z, s.z + 2);
    unicodeplots::lineplot_add(p, x, y, &z, p.next_color(), "", 0, 0.0);
}

std::vector<Seg> cube_segments() {
    return {
        // near plane square
        {{-1, 1}, {1, 1}, {1, 1}},
        {{-1, -1}, {-1, 1}, {1, 1}},
        {{-1, 1}, {-1, -1}, {1, 1}},
        {{1, 1}, {-1, 1}, {1, 1}},
        // transversal edges
        {{1, 1}, {1, 1}, {-1, 1}},
        {{-1, -1}, {1, 1}, {-1, 1}},
        {{-1, -1}, {-1, -1}, {-1, 1}},
        {{1, 1}, {-1, -1}, {-1, 1}},
        // far plane square
        {{-1, 1}, {1, 1}, {-1, -1}},
        {{-1, -1}, {-1, 1}, {-1, -1}},
        {{-1, 1}, {-1, -1}, {-1, -1}},
        {{1, 1}, {-1, 1}, {-1, -1}},
    };
}

std::vector<Seg> tetra_segments() {
    return {
        // 1st triangle
        {{0, 1}, {0, 0}, {0, 0}},
        {{1, 0}, {0, 0}, {0, 1}},
        {{0, 0}, {0, 0}, {1, 0}},
        // 2nd triangle
        {{0, 0}, {0, 1}, {0, 0}},
        {{0, 0}, {1, 0}, {0, 1}},
        {{0, 0}, {0, 0}, {1, 0}},
        // 3rd triangle
        {{1, 0}, {0, 1}, {0, 0}},
        {{0, 0}, {1, 0}, {0, 1}},
        {{0, 1}, {0, 0}, {1, 0}},
    };
}

struct Cloud {
    std::vector<double> x, y, z;
};

// `ellipsoid()` of tst_volume.jl: `Iterators.product(ϕs, θs)` (ϕ outer, θ inner).
Cloud ellipsoid(double a, double b, double c) {
    constexpr int nth = 11;  // -π/2 : π/10 : π/2
    constexpr int nph = 21;  // -π   : π/10 : π
    Cloud e;
    e.x.reserve(std::size_t(nth) * nph);
    e.y.reserve(std::size_t(nth) * nph);
    e.z.reserve(std::size_t(nth) * nph);
    for (int j = 0; j < nph; ++j) {
        double ph = -kPi + double(j) * (kPi / 10.0);
        for (int i = 0; i < nth; ++i) {
            double th = -kPi / 2.0 + double(i) * (kPi / 10.0);
            e.x.push_back(a * std::cos(th) * std::cos(ph));
            e.y.push_back(b * std::cos(th) * std::sin(ph));
            e.z.push_back(c * std::sin(th));
        }
    }
    return e;
}

std::string render_ellipsoid(const char* plane, double elevation, double azimuth,
                             bool io_color) {
    Cloud e = ellipsoid(2.0, 0.5, 1.0);
    unicodeplots::Options o;
    o.title = std::string("plane=") + plane;
    o.projection = std::string("ortho");
    o.elevation = elevation;
    o.azimuth = azimuth;
    unicodeplots::Plot p = unicodeplots::make_plot(e.x, e.y, &e.z, o);
    unicodeplots::ColorType col = p.next_color();
    std::vector<unicodeplots::ColorType> colors(e.x.size(), col);
    std::vector<bool> blend(e.x.size(), p.can().blend);
    p.points3(e.x, e.y, e.z, colors, blend);
    return refcases::show_plot_str(p, io_color);
}

}  // namespace

namespace refcases {

void cases_volume(std::vector<Case>& out) {
    reg(out, "volume", "ellipsoid_yz",
        [](bool io_color) -> std::string { return render_ellipsoid("yz", 0.0, 0.0, io_color); });
    reg(out, "volume", "ellipsoid_xz", [](bool io_color) -> std::string {
        return render_ellipsoid("xz", 0.0, -90.0, io_color);
    });
    reg(out, "volume", "ellipsoid_xy", [](bool io_color) -> std::string {
        return render_ellipsoid("xy", 90.0, -90.0, io_color);
    });

    const std::vector<Seg> cube = cube_segments();
    for (const auto& proj : {std::pair<const char*, const char*>{"ortho", "cube_ortho"},
                             {"orthographic", "cube_orthographic"},
                             {"persp", "cube_persp"},
                             {"perspective", "cube_perspective"}}) {
        const bool ortho = std::string(proj.first) == "ortho" ||
                           std::string(proj.first) == "orthographic";
        const double elevation = ortho ? 35.264389682754654 : 0.0;
        const double azimuth = ortho ? 45.0 : 0.0;
        const std::string name = proj.second;
        const std::string projection = proj.first;
        const std::string title = "proj=" + projection;
        reg(out, "volume", name,
            [cube, projection, elevation, azimuth, title](bool io_color) -> std::string {
                unicodeplots::Options o;
                o.projection = projection;
                o.elevation = elevation;
                o.azimuth = azimuth;
                o.title = title;
                o.axes3d = false;
                const Seg& first = cube.front();
                std::vector<double> x(first.x, first.x + 2), y(first.y, first.y + 2),
                    z(first.z, first.z + 2);
                unicodeplots::Plot p = unicodeplots::make_plot(x, y, &z, o);
                p.projection = unit_box_mvp(projection, elevation, azimuth, 1.0);
                add_segment(p, first);
                for (std::size_t i = 1; i < cube.size(); ++i) add_segment(p, cube[i]);
                return show_plot_str(p, io_color);
            });
    }

    const std::vector<Seg> tetra = tetra_segments();
    std::vector<double> tx, ty, tz;  // `segments2xyz`: all endpoints, in order
    for (const Seg& s : tetra) {
        tx.push_back(s.x[0]); tx.push_back(s.x[1]);
        ty.push_back(s.y[0]); ty.push_back(s.y[1]);
        tz.push_back(s.z[0]); tz.push_back(s.z[1]);
    }
    for (const auto& z : {std::pair<double, const char*>{0.5, "zoom=0.5"},
                          {1.0, "zoom=1"},
                          {2.0, "zoom=2"}}) {
        const std::string name = z.second;
        const std::string title = z.second;
        reg(out, "volume", name,
            [tx, ty, tz, z, title](bool io_color) -> std::string {
                unicodeplots::Options o;
                o.projection = std::string("ortho");
                o.elevation = 35.264389682754654;
                o.azimuth = 45.0;
                o.zoom = z.first;
                o.title = title;
                o.axes3d = false;
                unicodeplots::Plot p = unicodeplots::make_plot(tx, ty, &tz, o);
                p.projection =
                    unit_box_mvp("ortho", 35.264389682754654, 45.0, z.first);
                unicodeplots::lineplot_add(p, tx, ty, &tz, p.next_color(), "", 0, 0.0);
                return show_plot_str(p, io_color);
            });
    }
}

}  // namespace refcases