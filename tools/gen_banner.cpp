// Regenerates the ANSI grid behind assets/banner.png.
//
//   gen_banner [monarch.rgb] > banner.txt
//
// Mirrors UnicodePlots.jl's `banner()` (docs-md/gen_docs.jl): the same 15
// panels, the same data (StableRNG(1337)) and the same 4-row layout, but
// every plot is rendered by this port.
// `tools/render_banner.py` rasterizes the result to PNG.
#include <unicode/unicode.h>

#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

#include "unicodeplots/interface.hpp"

#include "rng.hpp"  // tests/rng.hpp: Julia's StableRNG bit stream

namespace up = unicodeplots;
using Lines = std::vector<std::string>;

namespace {

constexpr std::size_t kGridWidth = 200;   // terminal width of the official banner

// ---------------------------------------------------------------- text utils

std::string strip_ansi(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (std::size_t i = 0; i < s.size();) {
        if (s[i] == '\x1b' && i + 1 < s.size() && s[i + 1] == '[') {
            i += 2;
            while (i < s.size() && !(s[i] >= '@' && s[i] <= '~')) ++i;
            if (i < s.size()) ++i;
            continue;
        }
        out += s[i++];
    }
    return out;
}

std::size_t cell_width(const std::string& s) { return rich::unicode::string_cell_len(s); }

// `std::string(n, '─')` would truncate the multi-byte literal to its last
// byte, so the rule is repeated from a string.
std::string rule(std::size_t n) {
    std::string r;
    for (std::size_t i = 0; i < n; ++i) r += "\u2500";
    return r;
}

std::string rtrim(const std::string& s) {
    std::size_t e = s.size();
    while (e > 0 && (s[e - 1] == ' ' || s[e - 1] == '\t')) --e;
    return s.substr(0, e);
}

std::string pad_right(const std::string& s, std::size_t cells) {
    std::size_t w = cell_width(strip_ansi(s));
    return w < cells ? s + std::string(cells - w, ' ') : s;
}

// ------------------------------------------------------------------ layout

// One panel: a rounded box around the plot, title centred in the top border.
// Drawn here rather than with rich's Panel: Panel measures the ANSI body with
// its own width rules and then wraps or crops the braille rows.
Lines render_panel(const std::string& body, const std::string& title) {
    Lines in;
    std::size_t b = 0;
    while (b <= body.size()) {
        std::size_t e = body.find('\n', b);
        if (e == std::string::npos) e = body.size();
        in.push_back(rtrim(body.substr(b, e - b)));
        if (e == body.size()) break;
        b = e + 1;
    }
    while (!in.empty() && in.back().empty()) in.pop_back();

    std::size_t w = 0;
    for (const std::string& l : in) w = std::max(w, cell_width(strip_ansi(l)));

    const std::string chunk = " " + title + " ";
    const std::size_t cw = cell_width(chunk);
    const std::size_t left = w > cw ? (w - cw) / 2 : 0;
    Lines out;
    out.push_back("╭" + rule(left) + chunk + rule(w - left - cw) + "╮");
    for (const std::string& l : in) out.push_back("│" + pad_right(l, w) + "│");
    out.push_back("╰" + rule(w) + "╯");
    return out;
}

Lines hstack(const std::vector<Lines>& cells) {
    std::size_t height = 0;
    for (const Lines& c : cells) height = std::max(height, c.size());
    Lines out(height);
    for (std::size_t r = 0; r < height; ++r) {
        std::string line;
        for (const Lines& c : cells) {
            std::string cell = r < c.size() ? c[r] : std::string();
            std::size_t w = cell_width(strip_ansi(cell));
            line += cell;
            std::size_t widest = 0;
            for (const std::string& l : c) widest = std::max(widest, cell_width(strip_ansi(l)));
            line += std::string(widest - w, ' ');
        }
        out[r] = rtrim(line);
    }
    return out;
}

Lines vstack(const std::vector<Lines>& cells) {
    std::size_t widest = 0;
    for (const Lines& c : cells)
        for (const std::string& l : c) widest = std::max(widest, cell_width(strip_ansi(l)));
    Lines out;
    for (const Lines& c : cells)
        for (const std::string& l : c) out.push_back(pad_right(l, widest));
    return out;
}

// ------------------------------------------------------------------- panels

std::vector<double> colon(double a, double step, double b) {
    std::vector<double> v;
    for (double x = a; step > 0 ? x <= b : x >= b; x += step) v.push_back(x);
    return v;
}

std::vector<double> grid_A(const std::vector<double>& x, const std::vector<double>& y,
                           const std::function<double(double, double)>& f) {
    const int nx = int(x.size()), ny = int(y.size());
    std::vector<double> A(std::size_t(nx) * std::size_t(ny));
    for (int i = 0; i < ny; ++i)
        for (int j = 0; j < nx; ++j)
            A[std::size_t(i) * std::size_t(nx) + std::size_t(j)] = f(x[std::size_t(j)],
                                                                     y[std::size_t(i)]);
    return A;
}

up::ImageData load_rgb(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    if (!f) throw std::runtime_error("cannot open " + path);
    up::ImageData img;
    img.w = img.h = 256;
    img.rgb.assign(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
    if (img.rgb.size() != std::size_t(img.w) * img.h * 3)
        throw std::runtime_error(path + ": expected 256x256 RGB");
    return img;
}

}  // namespace

int main(int argc, char** argv) {
#ifdef _WIN32
    _setmode(_fileno(stdout), _O_BINARY);  // LF, not CRLF, in the ANSI grid
#endif
    std::string rgb_path = "tools/monarch_256.rgb";
    std::string dump_dir;  // --dump-panels=<dir>: one ANSI buffer per plot
    for (int i = 1; i < argc; ++i) {
        const std::string a = argv[i];
        if (a.rfind("--dump-panels=", 0) == 0) dump_dir = a.substr(14);
        else rgb_path = a;
    }

    // `default_size!(height=10)` of the official banner.
    up::DEFAULT_HEIGHT = 10;
    up::truecolors();

    refcases::StableRNG rng(1337);

    // line = lineplot(t -> exp(-.15t) * sinpi(.5t), name="decay")
    // Julia's `lineplot(f)` is `lineplot(-10, 10, f)` and samples
    // `startx:(|endx-startx| / 3width):endx` (width=40 here -> 121 points).
    const double step = 20.0 / (3.0 * up::DEFAULT_WIDTH);
    std::vector<double> t(121), ly(121);
    for (int i = 0; i <= 120; ++i) {
        t[std::size_t(i)] = -10.0 + i * step;
        ly[std::size_t(i)] =
            std::exp(-0.15 * t[std::size_t(i)]) *
            std::sin(std::acos(-1.0) * 0.5 * t[std::size_t(i)]);
    }
    up::Options o;
    o.xlabel = "t";
    o.ylabel = "y(t)";
    up::Plot line = up::lineplot(t, ly, nullptr, o);
    // `lineplot()` only builds the canvas/axes; the series is a separate call.
    up::lineplot_add(line, t, ly, nullptr, line.next_color(), "decay", 0, 0.05);

    // scat = scatterplot(1:6, 1:6; xscale=:log10, yscale=:ln)
    up::Options so;
    so.xscale = up::Scale::Log10;
    so.yscale = up::Scale::Ln;
    up::Plot scat = up::scatterplot({1, 2, 3, 4, 5, 6}, {1, 2, 3, 4, 5, 6}, nullptr, so);

    // polar = polarplot(range(0, 2π, length=20), range(0, 2, length=20))
    std::vector<double> th(20), pr(20);
    for (int i = 0; i < 20; ++i) {
        th[std::size_t(i)] = 2.0 * std::acos(-1.0) * i / 19.0;
        pr[std::size_t(i)] = 2.0 * i / 19.0;
    }
    up::Plot polar = up::polarplot(th, pr, up::Options{}, false, 6, 0.0, false);

    // stair = stairs([1, 2, 4, 7, 8], [1, 3, 4, 2, 2])
    auto st = up::compute_stair_lines({1, 2, 4, 7, 8}, {1, 3, 4, 2, 2}, true);
    up::Plot stair = up::lineplot(st.first, st.second, nullptr, up::Options{});
    up::lineplot_add(stair, st.first, st.second, nullptr, stair.next_color(), "", 0, 0.05);

    // dens = densityplot(randn(1000), randn(1000); compact_labels=true)
    std::vector<double> dx(1000), dy(1000);
    for (int i = 0; i < 1000; ++i) dx[std::size_t(i)] = rng.randn();
    for (int i = 0; i < 1000; ++i) dy[std::size_t(i)] = rng.randn();
    up::Options dopt;
    dopt.xlabel = "x label";
    dopt.ylabel = "y label";
    dopt.compact_labels = true;
    up::Plot dens = up::densityplot(dx, dy, dopt);

    // cont = contourplot(-3:.01:3, -7:.01:3, (x,y) -> exp(-(x/2)^2 - ((y+2)/4)^2))
    std::vector<double> cx = colon(-3.0, 0.01, 3.0), cy = colon(-7.0, 0.01, 3.0);
    std::vector<double> cA = grid_A(cx, cy, [](double X, double Y) {
        return std::exp(-(X / 2) * (X / 2) - ((Y + 2) / 4) * ((Y + 2) / 4));
    });
    up::Plot cont = up::contourplot(cx, cy, cA, int(cx.size()), int(cy.size()), up::Options{});

    // surf = surfaceplot(-8:.5:8, -8:.5:8, (x,y) -> 15sinc(√(x²+y²)/π))
    std::vector<double> sx = colon(-8.0, 0.5, 8.0), sy = colon(-8.0, 0.5, 8.0);
    up::SurfaceArgs sa;
    sa.x = sx;
    sa.y = sy;
    sa.A = grid_A(sx, sy, [](double X, double Y) {
        const double d = std::sqrt(X * X + Y * Y);
        return 15.0 * (d < 1e-12 ? 1.0 : std::sin(d) / d);
    });
    sa.colormap = "viridis";
    up::Plot surf = up::surfaceplot(sa, up::Options{});

    // iso = isosurface(-1:.1:1, ..., cull=true, zoom=2, elevation=50)
    std::vector<double> ix = colon(-1.0, 0.1, 1.0);
    const int n = int(ix.size());
    std::vector<double> iV(std::size_t(n) * n * n);
    for (int k = 0; k < n; ++k)
        for (int j = 0; j < n; ++j)
            for (int i = 0; i < n; ++i) {
                const double X = ix[std::size_t(i)], Y = ix[std::size_t(j)], Z = ix[std::size_t(k)];
                const double r = std::sqrt(X * X + Y * Y) - 0.5;
                iV[(std::size_t(k) * n + j) * n + i] = r * r + Z * Z - 0.2 * 0.2;
            }
    up::Options io;
    io.cull = true;
    io.zoom = 2.0;
    io.elevation = 50.0;
    up::Plot iso = up::isosurface(ix, ix, ix, iV, n, n, n, io);

    // vhist = histogram(randn(1_000_000), nbins=150, vertical=true)
    std::vector<double> vx(std::size_t(1'000'000));
    for (double& v : vx) v = rng.randn();
    up::Options vo;
    vo.compact_labels = true;
    up::Plot vhist = up::histogram(vx, true, true, true, 150, vo);

    // hhist = histogram(randn(1000) .* 0.1, nbins=15)
    std::vector<double> hx(1000);
    for (double& v : hx) v = rng.randn() * 0.1;
    up::Plot hhist = up::histogram(hx, true, false, true, 15, up::Options{});

    // hmap = heatmap(collect(0:20) * collect(0:20)'; xfact=.1, yfact=.1)
    up::HeatmapArgs ha;
    ha.nrow = ha.ncol = 21;
    ha.A.resize(std::size_t(21) * 21);
    for (int i = 0; i < 21; ++i)
        for (int j = 0; j < 21; ++j) ha.A[std::size_t(i) * 21 + j] = double(i * j);
    ha.xfact = 0.1;
    ha.yfact = 0.1;
    up::Options ho;
    ho.title = "a matrix";
    up::Plot hmap = up::heatmap(ha, ho);

    // bar = barplot(["Paris", ...], [2.244, 8.406, 3.165, 4.645, 0.821])
    up::Plot bar = up::barplot({"Paris", "New York", "Madrid", "Berlin", "Amsterdam"},
                               {2.244, 8.406, 3.165, 4.645, 0.821}, up::Options{});

    // box = boxplot(["one", "two"], [collect(1:5), collect(3:6)])
    up::Plot box = up::boxplot({"one", "two"}, {{1, 2, 3, 4, 5}, {3, 4, 5, 6}}, up::Options{});

    // img = imageplot(monarch)
    up::Options imgo;
    imgo.width = 46;
    imgo.height = 20;
    up::Plot img = up::imageplot(load_rgb(rgb_path), imgo);

    // spy = spy(sprandn(20, 50, .05); compact_labels=true)
    up::SpyData sd;
    sd.nrow = 20;
    sd.ncol = 50;
    for (int c = 0; c < 50; ++c)
        for (int r = 0; r < 20; ++r)
            if (rng.rand() < 0.05) {
                sd.rows.push_back(r);
                sd.cols.push_back(c);
                sd.vals.push_back(rng.randn());
            }
    up::Options spo;
    spo.compact_labels = true;
    up::Plot spy = up::spy(sd, spo, false);

    // ---------------------------------------------------------------- layout
    const std::vector<std::pair<up::Plot*, std::string>> panels = {
        {&line, "lineplot"},   {&scat, "scatterplot"}, {&polar, "polarplot"},
        {&stair, "stairs"},    {&dens, "densityplot"}, {&cont, "contourplot"},
        {&surf, "surfaceplot"}, {&iso, "isosurface"},  {&hhist, "histogram (horizontal)"},
        {&box, "boxplot"},     {&spy, "spy"},         {&hmap, "heatmap"},
        {&img, "imageplot"},   {&vhist, "histogram (vertical)"}, {&bar, "barplot"},
    };
    std::vector<Lines> cell;
    cell.reserve(panels.size());
    for (const auto& [p, title] : panels) {
        const std::string body = up::show_plot(*p, true);
        if (!dump_dir.empty()) {
            std::ofstream f(dump_dir + "/" + title + ".txt", std::ios::binary);
            f << body;
        }
        cell.push_back(render_panel(body, title));
    }

    // (line * scat * polar * stair) / (dens * cont * surf * iso) /
    // (hhist * (box / spy) * hmap * img) / (vhist * bar)
    Lines grid;
    const std::vector<Lines> row1{cell[0], cell[1], cell[2], cell[3]};
    const std::vector<Lines> row2{cell[4], cell[5], cell[6], cell[7]};
    const std::vector<Lines> row3{cell[8], vstack({cell[9], cell[10]}), cell[11], cell[12]};
    const std::vector<Lines> row4{cell[13], cell[14]};
    const std::vector<const std::vector<Lines>*> rows{&row1, &row2, &row3, &row4};
    for (const std::vector<Lines>* row : rows) {
        Lines lines = hstack(*row);
        grid.insert(grid.end(), lines.begin(), lines.end());
    }
    for (const std::string& l : grid) std::cout << l << '\n';

    return 0;
}