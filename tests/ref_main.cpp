#include "cases.hpp"

#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

#include "unicodeplots/graphics.hpp"
#include "unicodeplots/plot.hpp"

namespace fs = std::filesystem;

namespace refcases {

void reg(std::vector<Case>& out, std::string dir, std::string name,
         std::function<std::string(bool)> fn) {
    out.push_back({std::move(dir), std::move(name), std::move(fn)});
}

std::string show_plot_str(unicodeplots::Plot& p, bool io_color) {
    return unicodeplots::show_plot(p, io_color);
}
std::string show_graphics_str(unicodeplots::GraphicsArea& g, bool io_color) {
    return unicodeplots::show_graphics(g, io_color);
}
std::string print_graphics_str(unicodeplots::GraphicsArea& g, bool io_color) {
    return unicodeplots::print_graphics(g, io_color);
}

}  // namespace refcases

namespace {

std::string read_file(const fs::path& p) {
    std::ifstream f(p, std::ios::binary);
    std::ostringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

// The golden files hold the `show` output with the single trailing newline
// ReferenceTests.jl strips. Their line endings follow the checkout: CRLF on
// Windows (`core.autocrlf`) but LF everywhere else, so both sides are
// normalised to LF before comparing.
std::string to_lf(std::string s) {
    for (std::size_t k = 0; k + 1 < s.size(); ++k)
        if (s[k] == '\r' && s[k + 1] == '\n') s.erase(k, 1);
    if (!s.empty() && s.back() == '\n') s.pop_back();
    return s;
}

}  // namespace

int main(int argc, char** argv) {
    std::cout << std::unitbuf;
    fs::path root = "UnicodePlots.jl/assets";
    std::string only;
    fs::path dump;
    for (int i = 1; i + 1 < argc; ++i) {
        if (std::strcmp(argv[i], "--root") == 0) root = argv[i + 1];
        if (std::strcmp(argv[i], "--only") == 0) only = argv[i + 1];
        if (std::strcmp(argv[i], "--dump") == 0) dump = argv[i + 1];
    }

    std::vector<refcases::Case> cases;
    refcases::cases_plot(cases);
    refcases::cases_canvas(cases);
    refcases::cases_graphics(cases);
    refcases::cases_lineplot(cases);
    refcases::cases_scatterplot(cases);
    refcases::cases_barplot(cases);
    refcases::cases_histogram(cases);
    refcases::cases_boxplot(cases);
    refcases::cases_heatmap(cases);
    refcases::cases_densityplot(cases);
    refcases::cases_polarplot(cases);
    refcases::cases_spy(cases);
    refcases::cases_contourplot(cases);
    refcases::cases_surfaceplot(cases);
    refcases::cases_isosurface(cases);
    refcases::cases_volume(cases);
    refcases::cases_issues(cases);
    refcases::cases_geoplot(cases);
    refcases::cases_imageplot(cases);

    int pass = 0, fail = 0;
    for (const auto& c : cases) {
        if (!only.empty() && c.dir + "/" + c.name != only) continue;
        for (int mode : {8, 24}) {
            unicodeplots::colormode(mode == 8 ? unicodeplots::ColorMode::EightBit
                                              : unicodeplots::ColorMode::TrueColor);
            fs::path ref = root / ("references_" + std::to_string(mode)) / c.dir /
                           (c.name + ".txt");
            if (!fs::exists(ref)) {
                std::cout << "SKIP " << c.dir << "/" << c.name << " (" << mode << ")\n";
                continue;
            }
            std::string want = to_lf(read_file(ref));
            std::string got;
            if (!dump.empty()) {
                std::ofstream(dump, std::ios::binary) << to_lf(c.render(true));
                std::cout << "DUMP " << c.dir << "/" << c.name << " (" << mode << ")\n";
                continue;
            }
            try {
                got = to_lf(c.render(true));
            } catch (const std::exception& e) {
                std::cout << "FAIL " << c.dir << "/" << c.name << " (" << mode
                          << "): exception: " << e.what() << "\n";
                ++fail;
                continue;
            }
            if (got == want) {
                ++pass;
            } else {
                ++fail;
                std::size_t n = std::min(got.size(), want.size());
                std::size_t i = 0;
                while (i < n && got[i] == want[i]) ++i;
                std::cout << "FAIL " << c.dir << "/" << c.name << " (" << mode << ") at byte "
                          << i << " got " << got.size() << " want " << want.size() << "\n";
                auto show = [](const std::string& s, std::size_t at) {
                    std::size_t a = at > 40 ? at - 40 : 0;
                    std::string t = s.substr(a, 80);
                    for (char& ch : t)
                        if (ch == '\n') ch = '~';
                        else if (ch == '\r') ch = '^';
                        else if (ch == '\033') ch = '@';
                    return t;
                };
                std::cout << "  got : " << show(got, i) << "\n";
                std::cout << "  want: " << show(want, i) << "\n";
            }
        }
    }
    std::cout << "pass " << pass << " fail " << fail << "\n";
    return fail == 0 ? 0 : 1;
}