#include "unicodeplots/interface.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <utility>
#include <vector>

namespace unicodeplots {

namespace {

struct Pt {
    double x, y;
};

inline int ctz4(unsigned char v) {
    int n = 0;
    while ((v & 1u) == 0u) {
        v = static_cast<unsigned char>(v >> 1);
        ++n;
    }
    return n;
}

/* Compass edges: N = 1, S = 2, E = 4, W = 8 (Contour.jl). */
constexpr unsigned char N = 1, S = 2, E = 4, W = 8;
constexpr unsigned char NE_ = N | E, NW_ = N | W, SE_ = S | E, SW_ = S | W;
constexpr unsigned char NS_ = N | S, EW_ = E | W;
constexpr unsigned char NWSE = NW_ | 0x10; /* ambiguous, bilinear high */
constexpr unsigned char NESW = NE_ | 0x10; /* ambiguous, bilinear low */

/* Contour.jl `edge_LUT`, indexed by the 4-bit case number. */
constexpr unsigned char kEdgeLUT[16] = {0,   SW_, SE_, EW_, NE_, 0,   NS_, NW_,
                                        NW_, NS_, 0,   NE_, EW_, SE_, SW_, 0};

/* Julia `hash(::Tuple{Int,Int})` with the default seed, bit for bit. */
constexpr std::uint64_t kHashSeed = 0xbdd89aa982704029ull;
constexpr std::uint64_t kTupleHashSeed = 0x77cfa1eef01bca90ull;

inline std::uint64_t hash_finalizer(std::uint64_t x) {
    x ^= x >> 32;
    x *= 0x63652a4cd374b267ull;
    x ^= x >> 33;
    return x;
}
inline std::uint64_t hash_pair(std::uint64_t a, std::uint64_t b) {
    std::uint64_t h = kHashSeed ^ kTupleHashSeed;
    h = hash_finalizer(3 * h - b);
    return hash_finalizer(3 * h - a);
}

/* `Dict{Tuple{Int,Int},UInt8}` with Julia's open-addressing slot layout, so
   that `first(cells)` in `Contour.trace_contour` yields the same cell. */
class CellMap {
   public:
    void put(std::size_t xi, std::size_t yi, unsigned char cell) {
        setindex(key(xi, yi), cell);
    }
    bool pop(std::size_t xi, std::size_t yi, unsigned char& out) {
        const std::ptrdiff_t at = keyindex(key(xi, yi));
        if (at < 0) return false;
        out = vals_[std::size_t(at)];
        erase(std::size_t(at));
        return true;
    }
    bool first(std::size_t& xi, std::size_t& yi, unsigned char& cell) {
        const std::size_t i = skip_deleted(idxfloor_);
        if (i == 0) return false;
        const std::uint64_t k = keys_[i - 1];
        xi = std::size_t(k >> 32);
        yi = std::size_t(k & 0xffffffffull);
        cell = vals_[i - 1];
        return true;
    }

   private:
    static std::uint64_t key(std::size_t xi, std::size_t yi) {
        return (std::uint64_t(xi) << 32) | std::uint64_t(yi);
    }
    static std::size_t tablesz(std::size_t x) {
        std::size_t p = 16;
        while (p < x) p <<= 1;
        return p;
    }
    std::size_t skip_deleted(std::size_t i) const {
        const std::size_t n = slots_.size();
        for (; i <= n; ++i)
            if ((slots_[i - 1] & 0x80u) != 0) return i;
        return 0;
    }
    void rehash(std::size_t newsz) {
        newsz = tablesz(newsz);
        idxfloor_ = 1;
        if (count_ == 0) {
            slots_.assign(newsz, 0);
            keys_.assign(newsz, 0);
            vals_.assign(newsz, 0);
            ndel_ = 0;
            maxprobe_ = 0;
            return;
        }
        std::vector<std::uint8_t> ns(newsz, 0);
        std::vector<std::uint64_t> nk(newsz, 0);
        std::vector<std::uint8_t> nv(newsz, 0);
        const std::size_t sz = slots_.size();
        std::size_t c = 0, mp = 0;
        for (std::size_t i = 0; i < sz; ++i) {
            if ((slots_[i] & 0x80u) == 0) continue;
            const std::uint64_t k = keys_[i];
            std::size_t index = std::size_t(hash_pair(k >> 32, k & 0xffffffffull) & (newsz - 1));
            const std::size_t index0 = index;
            while (ns[index] != 0) index = (index + 1) & (newsz - 1);
            const std::size_t probe = (index - index0) & (newsz - 1);
            if (probe > mp) mp = probe;
            ns[index] = slots_[i];
            nk[index] = k;
            nv[index] = vals_[i];
            ++c;
        }
        slots_.swap(ns);
        keys_.swap(nk);
        vals_.swap(nv);
        count_ = c;
        ndel_ = 0;
        maxprobe_ = mp;
    }
    std::ptrdiff_t keyindex2(std::uint64_t k, unsigned char& sh) {
        const std::uint64_t hsh = hash_pair(k >> 32, k & 0xffffffffull);
        sh = std::uint8_t((hsh >> 57) | 0x80u);
        std::size_t sz = keys_.size();
        if (sz == 0) {
            rehash(4);
            sz = keys_.size();
            return -std::ptrdiff_t(std::size_t(hsh & (sz - 1)) + 1);
        }
        std::size_t index = std::size_t(hsh & (sz - 1));
        std::ptrdiff_t iter = 0;
        const std::ptrdiff_t maxprobe = std::ptrdiff_t(maxprobe_);
        std::ptrdiff_t avail = 0;
        while (true) {
            const unsigned char s = slots_[index];
            if (s == 0) return avail < 0 ? avail : -std::ptrdiff_t(index + 1);
            if (s == 0x7f) {
                if (avail == 0) avail = -std::ptrdiff_t(index + 1);
            } else if (s == sh && keys_[index] == k) {
                return std::ptrdiff_t(index);
            }
            index = (index + 1) & (sz - 1);
            if (++iter > maxprobe) break;
        }
        if (avail < 0) return avail;
        const std::ptrdiff_t maxallowed = std::max<std::ptrdiff_t>(16, std::ptrdiff_t(sz >> 6));
        while (iter < maxallowed) {
            if ((slots_[index] & 0x80u) == 0) {
                maxprobe_ = std::size_t(iter);
                return -std::ptrdiff_t(index + 1);
            }
            index = (index + 1) & (sz - 1);
            ++iter;
        }
        rehash(count_ > 64000 ? sz * 2 : sz * 4);
        return keyindex2(k, sh);
    }
    std::ptrdiff_t keyindex(std::uint64_t k) const {
        if (count_ == 0) return -1;
        const std::size_t sz = keys_.size();
        const std::uint64_t hsh = hash_pair(k >> 32, k & 0xffffffffull);
        const unsigned char sh = std::uint8_t((hsh >> 57) | 0x80u);
        std::size_t index = std::size_t(hsh & (sz - 1));
        std::ptrdiff_t iter = 0;
        const std::ptrdiff_t maxprobe = std::ptrdiff_t(maxprobe_);
        while (true) {
            if (slots_[index] == 0) return -1;
            if (slots_[index] == sh && keys_[index] == k) return std::ptrdiff_t(index);
            index = (index + 1) & (sz - 1);
            if (++iter > maxprobe) return -1;
        }
    }
    void setindex(std::uint64_t k, unsigned char v) {
        unsigned char sh = 0;
        const std::ptrdiff_t index = keyindex2(k, sh);
        if (index > 0) {
            keys_[std::size_t(index)] = k;
            vals_[std::size_t(index)] = v;
            return;
        }
        const std::size_t at = std::size_t(-index - 1);
        if (slots_[at] == 0x7f) ndel_ -= 1;
        slots_[at] = sh;
        keys_[at] = k;
        vals_[at] = v;
        ++count_;
        if (at + 1 < idxfloor_) idxfloor_ = at + 1;
        const std::size_t sz = slots_.size();
        if ((count_ + std::size_t(ndel_)) * 3 > sz * 2)
            rehash(count_ > 64000 ? count_ * 2 : std::max<std::size_t>(count_ * 4, 4));
    }
    void erase(std::size_t index) {
        const std::size_t sz = slots_.size();
        std::ptrdiff_t ndel = 1;
        if (slots_[(index + 1) & (sz - 1)] == 0) {
            while (true) {
                ndel -= 1;
                slots_[index] = 0;
                index = (index + sz - 1) & (sz - 1);
                if (slots_[index] != 0x7f) break;
            }
        } else {
            slots_[index] = 0x7f;
        }
        ndel_ += ndel;
        --count_;
    }

    std::vector<std::uint8_t> slots_;
    std::vector<std::uint64_t> keys_;
    std::vector<std::uint8_t> vals_;
    std::size_t count_ = 0, idxfloor_ = 1, maxprobe_ = 0;
    std::ptrdiff_t ndel_ = 0;
};

/* Contour.jl `interpolate` for one compass edge of cell (xi, yi).
   `x` is the row (y data) vector, `y` the column (x data) vector. */
Pt interp_edge(const std::vector<double>& A, int nx, const std::vector<double>& x,
               const std::vector<double>& y, std::size_t xi, std::size_t yi,
               unsigned char edge, double level, double xstep, double ystep) {
    const std::size_t i = xi, j = yi;
    switch (edge) {
        case W: /* between (xi,yi) and (xi,yi+1) */
            return {x[i], y[j] + ystep * (level - A[i * nx + j]) /
                                   (A[i * nx + j + 1] - A[i * nx + j])};
        case E: /* between (xi+1,yi) and (xi+1,yi+1) */
            return {x[i + 1], y[j] + ystep * (level - A[(i + 1) * nx + j]) /
                                       (A[(i + 1) * nx + j + 1] - A[(i + 1) * nx + j])};
        case N: /* between (xi,yi+1) and (xi+1,yi+1) */
            return {x[i] + xstep * (level - A[i * nx + j + 1]) /
                                   (A[(i + 1) * nx + j + 1] - A[i * nx + j + 1]),
                    y[j + 1]};
        default: /* S: between (xi,yi) and (xi+1,yi) */
            return {x[i] + xstep * (level - A[i * nx + j]) /
                                   (A[(i + 1) * nx + j] - A[i * nx + j]),
                    y[j]};
    }
}

unsigned char next_edge_of(unsigned char edge) {
    switch (edge) {
        case N: return S;
        case S: return N;
        case W: return E;
        default: return W;
    }
}

/* Contour.jl `next_map = ((0,1),(0,-1),(1,0),(-1,0))` for N, S, E, W, applied
   to `ind = (xi, yi)`: N/S move the column, E/W the row. */
void advance_edge(std::size_t& xi, std::size_t& yi, unsigned char edge) {
    switch (edge) {
        case N: ++yi; break;
        case S: --yi; break;
        case E: ++xi; break;
        default: --xi; break;
    }
}

/* Follows the contour until it leaves the grid or closes on the start cell.
   Returns the final cell index. */
std::pair<std::size_t, std::size_t> chase(CellMap& cells, std::vector<Pt>& curve,
                                          const std::vector<double>& A, int nx, int ny,
                                          const std::vector<double>& x,
                                          const std::vector<double>& y,
                                          std::size_t start_xi, std::size_t start_yi,
                                          unsigned char loopback, double level,
                                          double xstep, double ystep) {
    std::size_t xi = start_xi, yi = start_yi;
    unsigned char entry = loopback;
    for (;;) {
        unsigned char cell = 0;
        if (!cells.pop(xi, yi, cell)) break;
        unsigned char exit;
        if (cell == NWSE) {
            if (entry == N || entry == W) {
                cells.put(xi, yi, SE_);
                exit = NW_;
            } else {
                cells.put(xi, yi, NW_);
                exit = SE_;
            }
        } else if (cell == NESW) {
            if (entry == N || entry == E) {
                cells.put(xi, yi, SW_);
                exit = NE_;
            } else {
                cells.put(xi, yi, NE_);
                exit = SW_;
            }
        } else {
            exit = cell ^ entry;
        }
        curve.push_back(interp_edge(A, nx, x, y, xi, yi, exit, level, xstep, ystep));
        advance_edge(xi, yi, exit);
        entry = next_edge_of(exit);
        const bool in_range = xi < std::size_t(ny - 1) && yi < std::size_t(nx - 1);
        if (!((xi != start_xi || yi != start_yi || entry != loopback) && in_range)) break;
    }
    return {xi, yi};
}

std::vector<std::vector<Pt>> trace_level(const std::vector<double>& A, int nx, int ny,
                                         const std::vector<double>& x,
                                         const std::vector<double>& y, double level,
                                         double xstep, double ystep) {
    CellMap cells;
    for (std::size_t i = 0; i + 1 < std::size_t(ny); ++i) {
        for (std::size_t j = 0; j + 1 < std::size_t(nx); ++j) {
            const double z[4] = {A[i * nx + j], A[(i + 1) * nx + j],
                                 A[(i + 1) * nx + j + 1], A[i * nx + j + 1]};
            int c = 0;
            for (int k = 0; k < 4; ++k)
                if (z[k] > level) c |= 1 << k;
            if (c == 0 || c == 15) continue;
            unsigned char cell;
            if (c == 5)
                cell = 0.25 * (z[0] + z[1] + z[2] + z[3]) >= level ? NWSE : NESW;
            else if (c == 10)
                cell = 0.25 * (z[0] + z[1] + z[2] + z[3]) >= level ? NESW : NWSE;
            else
                cell = kEdgeLUT[c];
            cells.put(i, j, cell);
        }
    }

    std::vector<std::vector<Pt>> out;
    std::size_t xi = 0, yi = 0;
    unsigned char cell = 0;
    while (cells.first(xi, yi, cell)) {
        std::vector<Pt> curve;
        const unsigned char crossing = cell == NWSE ? NW_ : (cell == NESW ? NE_ : cell);
        const unsigned char start_edge = static_cast<unsigned char>(1u << ctz4(crossing));
        curve.push_back(interp_edge(A, nx, x, y, xi, yi, start_edge, level, xstep, ystep));
        const std::size_t sx = xi, sy = yi;
        const auto end =
            chase(cells, curve, A, nx, ny, x, y, xi, yi, start_edge, level, xstep, ystep);
        if (end.first == sx && end.second == sy) {
            out.push_back(std::move(curve));
            continue;
        }
        std::size_t rx = sx, ry = sy;
        advance_edge(rx, ry, start_edge);
        const unsigned char rev_entry = next_edge_of(start_edge);
        if (rx < std::size_t(ny - 1) && ry < std::size_t(nx - 1)) {
            std::reverse(curve.begin(), curve.end());
            chase(cells, curve, A, nx, ny, x, y, rx, ry, rev_entry, level, xstep, ystep);
        }
        out.push_back(std::move(curve));
    }
    return out;
}

}  // namespace

Plot contourplot(const std::vector<double>& x, const std::vector<double>& y,
                 const std::vector<double>& A, int nx, int ny, const Options& o,
                 double xstep, double ystep) {
    if (!(xstep > 0.0)) xstep = x.size() > 1 ? x[1] - x[0] : 0.0;
    if (!(ystep > 0.0)) ystep = y.size() > 1 ? y[1] - y[0] : 0.0;
    Options po = o;
    po.colorbar = true;
    po.colorbar_given = true;
    po.blend = false;
    po.grid = false;
    std::vector<double> ex{*std::min_element(x.begin(), x.end()),
                           *std::max_element(x.begin(), x.end())};
    std::vector<double> ey{*std::min_element(y.begin(), y.end()),
                           *std::max_element(y.begin(), y.end())};
    Plot p = make_plot(ex, ey, nullptr, po);

    double mA = 0, MA = 0;
    bool any = false;
    for (double v : A) {
        if (!std::isfinite(v)) continue;
        if (!any) { mA = MA = v; any = true; }
        else { mA = std::min(mA, v); MA = std::max(MA, v); }
    }
    double mh = is_auto(o.zlim) ? mA : o.zlim[0];
    double Mh = is_auto(o.zlim) ? MA : o.zlim[1];
    p.cmap.lim = {mh, Mh};
    auto callback = make_colormap(o.colorbar_border, false, {mh, Mh}, o.colormap).callback;
    p.cmap.callback = callback;

    /* Julia: `contourlevels` -> `range(zmin + dz; step = dz, length = n)`, a
       `StepRangeLen` evaluated as `ref + (i-1)*step`. */
    const int levels = o.levels;
    const double dz = (MA - mA) / double(levels + 1);
    const double first = mA + dz;
    std::vector<double> lv(static_cast<std::size_t>(levels));
    for (int k = 0; k < levels; ++k)
        lv[std::size_t(k)] = first + double(k) * dz;
    std::vector<double> xs, ys;
    for (double level : lv) {
        ColorType color = callback(level, mh, Mh);
        for (auto& curve : trace_level(A, nx, ny, y, x, level, ystep, xstep)) {
            const std::size_t n = curve.size();
            xs.resize(n);
            ys.resize(n);
            for (std::size_t k = 0; k < n; ++k) {
                xs[k] = curve[k].y;
                ys[k] = curve[k].x;
            }
            p.lines(xs, ys, nullptr, color);
        }
    }
    if (!o.name.empty()) p.label(Loc::R, o.name, ansi_color(std::string("normal")));
    return p;
}

}  // namespace unicodeplots