#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "unicodeplots/common.hpp"

namespace unicodeplots {

// ---------------------------------------------------------------- GraphicsArea

struct GraphicsArea {
    virtual ~GraphicsArea() = default;

    virtual std::pair<int, int> nrows_ncols() const = 0;
    virtual void preprocess() {}
    virtual void postprocess() {}
    virtual int print_height() const { return int(nrows_ncols().first); }

    virtual std::string print_row(int row, bool io_color, bool nocol) const = 0;

    virtual std::string print_border(bool io_color, bool nocol) const { return {}; }

    // `g.visible` in Julia's show_plot (GraphicsArea subtypes all carry it).
    virtual bool shown() const { return true; }
};

int nrows(const GraphicsArea& c);
int ncols(const GraphicsArea& c);

// `show(io, g)` for a bare GraphicsArea (graphics.jl `_show`)
std::string show_graphics(GraphicsArea& c, bool io_color);
std::string print_graphics(GraphicsArea& c, bool io_color);

// ---------------------------------------------------------------- BarplotGraphics

struct BarplotGraphics : GraphicsArea {
    BarplotGraphics() = default;
    BarplotGraphics(std::vector<double> bars_, int char_width_, ColorType color, Scale xscale_,
                    const std::vector<char32_t>& symbols_, bool unicode_exponent_,
                    char thousands_separator_);
    void addrow(double bar, ColorType color);
    void addrow(const std::vector<double>& bars_, const std::vector<ColorType>& colors_);

    std::vector<double> bars;
    std::vector<ColorType> colors;
    int char_width = 10;
    bool visible = true;
    bool shown() const override { return visible; }
    double maximum = -Inf;
    double max_val = -Inf;
    std::size_t max_len = 0;
    std::vector<char32_t> symbols{char32_t(0x25A0)};  // '■'
    bool unicode_exponent = true;
    char thousands_separator = ' ';
    Scale xscale = Scale::Identity;

    std::string formatter(double x) const {
        return nice_repr(x, unicode_exponent, thousands_separator);
    }
    ColorType suitable_color(const std::vector<ColorType>& cs, ColorType fallback) const {
        return fallback;
    }

    std::pair<int, int> nrows_ncols() const override {
        return {int(bars.size()), char_width};
    }
    void preprocess() override;
    void postprocess() override { max_val = -Inf; max_len = 0; }
    std::string print_row(int row, bool io_color, bool nocol) const override;
};

// ---------------------------------------------------------------- BoxplotGraphics
struct FiveNumberSummary {
    double minimum = 0, lower_quartile = 0, median = 0, upper_quartile = 0, maximum = 0;
};

struct BoxplotGraphics : GraphicsArea {
    BoxplotGraphics() = default;
    BoxplotGraphics(const std::vector<double>& data_, int char_width_, ColorType color,
                    double min_x_, double max_x_);
    void addseries(const std::vector<double>& d);

    std::vector<FiveNumberSummary> data;
    std::vector<ColorType> colors;
    int char_width = 10;
    bool visible = true;
    bool shown() const override { return visible; }
    double min_x = 0, max_x = 0;

    std::pair<int, int> nrows_ncols() const override {
        return {3 * int(data.size()), char_width};
    }
    std::string print_row(int row, bool io_color, bool nocol) const override;
};

// ---------------------------------------------------------------- ImageGraphics
// Row-major 8-bit RGB image (3 bytes per pixel), the input of `imageplot`.
struct ImageData {
    int h = 0, w = 0;
    std::vector<std::uint8_t> rgb;
};


struct ImageGraphics : GraphicsArea {
    int encoded_h = 0, encoded_w = 0;
    // chars[row][col], fgcols[row][col], bgcols[row][col]
    std::vector<std::vector<char32_t>> chars;
    std::vector<std::vector<ColorType>> fgcols;
    std::vector<std::vector<ColorType>> bgcols;

    std::pair<int, int> nrows_ncols() const override { return {encoded_h, encoded_w}; }
    std::string print_row(int row, bool io_color, bool nocol) const override;
};

// percentile (StatsBase: linear interpolation, R type 7)
double percentile(std::vector<double> v, double p);

}  // namespace unicodeplots