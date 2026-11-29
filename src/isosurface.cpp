#include "unicodeplots/interface.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <vector>
#include <utility>

#include "mc_lut.hpp"

namespace unicodeplots {

namespace {

constexpr double MC_EPS = std::numeric_limits<double>::epsilon();

struct V3 {
    double x, y, z;
};

inline double dot3(const V3& a, const V3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline double norm3(const V3& a) { return std::sqrt(a.x * a.x + a.y * a.y + a.z * a.z); }

/* MarchingCubes.jl v0.1.11 `MC` structure (1-based indexing kept verbatim). */
struct MC {
    int nx = 0, ny = 0, nz = 0;
    std::vector<double> vol;  /* (nx, ny, nz) column-major: i fastest */
    double cb[8] = {};
    std::int32_t tv[3] = {};
    double vtx[3] = {}, nrm[3] = {};
    std::vector<std::int32_t> vi;  /* (3, nx, ny, nz) */
    std::vector<std::array<std::int32_t, 3>> triangles;
    std::vector<V3> vertices, normals;
    int normal_sign = 1;
    std::vector<double> x, y, z;

    double& V(int i, int j, int k) {
        return vol[(static_cast<std::size_t>(k) - 1) * nx * ny +
                   (static_cast<std::size_t>(j) - 1) * nx + (static_cast<std::size_t>(i) - 1)];
    }
    std::int32_t& VI(int d, int i, int j, int k) {
        return vi[((static_cast<std::size_t>(d) * nz + (static_cast<std::size_t>(k) - 1)) * ny +
                   (static_cast<std::size_t>(j) - 1)) *
                      nx +
                  (static_cast<std::size_t>(i) - 1)];
    }
};

inline double gv(const MC& m, int i, int j, int k) {
    return m.vol[(static_cast<std::size_t>(k) - 1) * m.nx * m.ny +
                 (static_cast<std::size_t>(j) - 1) * m.nx + (static_cast<std::size_t>(i) - 1)];
}

inline double grad_x(const MC& m, int i, int j, int k, int nx) {
    if (i > 1) return i < nx ? (gv(m, i + 1, j, k) - gv(m, i - 1, j, k)) / 2 : (gv(m, i, j, k) - gv(m, i - 1, j, k));
    return gv(m, i + 1, j, k) - gv(m, i, j, k);
}
inline double grad_y(const MC& m, int i, int j, int k, int ny) {
    if (j > 1) return j < ny ? (gv(m, i, j + 1, k) - gv(m, i, j - 1, k)) / 2 : (gv(m, i, j, k) - gv(m, i, j - 1, k));
    return gv(m, i, j + 1, k) - gv(m, i, j, k);
}
inline double grad_z(const MC& m, int i, int j, int k, int nz) {
    if (k > 1) return k < nz ? (gv(m, i, j, k + 1) - gv(m, i, j, k - 1)) / 2 : (gv(m, i, j, k) - gv(m, i, j, k - 1));
    return gv(m, i, j, k + 1) - gv(m, i, j, k);
}

int add_x_vertex(MC& m, int i, int j, int k) {
    const double u = m.cb[0] / (m.cb[0] - m.cb[1]);
    m.nrm[0] = (1 - u) * grad_x(m, i, j, k, m.nx) + u * grad_x(m, i + 1, j, k, m.nx);
    m.nrm[1] = (1 - u) * grad_y(m, i, j, k, m.ny) + u * grad_y(m, i + 1, j, k, m.ny);
    m.nrm[2] = (1 - u) * grad_z(m, i, j, k, m.nz) + u * grad_z(m, i + 1, j, k, m.nz);
    const double mag = norm3({m.nrm[0], m.nrm[1], m.nrm[2]});
    if (mag > MC_EPS) {
        m.nrm[0] /= mag;
        m.nrm[1] /= mag;
        m.nrm[2] /= mag;
    }
    m.vertices.push_back({i - 1 + u, static_cast<double>(j - 1), static_cast<double>(k - 1)});
    m.normals.push_back({m.normal_sign * m.nrm[0], m.normal_sign * m.nrm[1],
                         m.normal_sign * m.nrm[2]});
    return static_cast<int>(m.vertices.size());
}

int add_y_vertex(MC& m, int i, int j, int k) {
    const double u = m.cb[0] / (m.cb[0] - m.cb[3]);
    m.nrm[0] = (1 - u) * grad_x(m, i, j, k, m.nx) + u * grad_x(m, i, j + 1, k, m.nx);
    m.nrm[1] = (1 - u) * grad_y(m, i, j, k, m.ny) + u * grad_y(m, i, j + 1, k, m.ny);
    m.nrm[2] = (1 - u) * grad_z(m, i, j, k, m.nz) + u * grad_z(m, i, j + 1, k, m.nz);
    const double mag = norm3({m.nrm[0], m.nrm[1], m.nrm[2]});
    if (mag > MC_EPS) {
        m.nrm[0] /= mag;
        m.nrm[1] /= mag;
        m.nrm[2] /= mag;
    }
    m.vertices.push_back({static_cast<double>(i - 1), j - 1 + u, static_cast<double>(k - 1)});
    m.normals.push_back({m.normal_sign * m.nrm[0], m.normal_sign * m.nrm[1],
                         m.normal_sign * m.nrm[2]});
    return static_cast<int>(m.vertices.size());
}

int add_z_vertex(MC& m, int i, int j, int k) {
    const double u = m.cb[0] / (m.cb[0] - m.cb[4]);
    m.nrm[0] = (1 - u) * grad_x(m, i, j, k, m.nx) + u * grad_x(m, i, j, k + 1, m.nx);
    m.nrm[1] = (1 - u) * grad_y(m, i, j, k, m.ny) + u * grad_y(m, i, j, k + 1, m.ny);
    m.nrm[2] = (1 - u) * grad_z(m, i, j, k, m.nz) + u * grad_z(m, i, j, k + 1, m.nz);
    const double mag = norm3({m.nrm[0], m.nrm[1], m.nrm[2]});
    if (mag > MC_EPS) {
        m.nrm[0] /= mag;
        m.nrm[1] /= mag;
        m.nrm[2] /= mag;
    }
    m.vertices.push_back({static_cast<double>(i - 1), static_cast<double>(j - 1), k - 1 + u});
    m.normals.push_back({m.normal_sign * m.nrm[0], m.normal_sign * m.nrm[1],
                         m.normal_sign * m.nrm[2]});
    return static_cast<int>(m.vertices.size());
}

int add_c_vertex(MC& m, int i, int j, int k) {
    int u = 0;
    m.vtx[0] = m.vtx[1] = m.vtx[2] = 0;
    m.nrm[0] = m.nrm[1] = m.nrm[2] = 0;
    int n;
    for (int t = 0; t < 12; ++t) {
        int d, ai, aj, ak;
        switch (t) {
            case 0: d = 0; ai = i; aj = j; ak = k; break;
            case 1: d = 1; ai = i + 1; aj = j; ak = k; break;
            case 2: d = 0; ai = i; aj = j + 1; ak = k; break;
            case 3: d = 1; ai = i; aj = j; ak = k; break;
            case 4: d = 0; ai = i; aj = j; ak = k + 1; break;
            case 5: d = 1; ai = i + 1; aj = j; ak = k + 1; break;
            case 6: d = 0; ai = i; aj = j + 1; ak = k + 1; break;
            case 7: d = 1; ai = i; aj = j; ak = k + 1; break;
            case 8: d = 2; ai = i; aj = j; ak = k; break;
            case 9: d = 2; ai = i + 1; aj = j; ak = k; break;
            case 10: d = 2; ai = i + 1; aj = j + 1; ak = k; break;
            default: d = 2; ai = i; aj = j + 1; ak = k; break;
        }
        n = m.VI(d, ai, aj, ak);
        if (n > 0) {
            ++u;
            m.vtx[0] += m.vertices[static_cast<std::size_t>(n - 1)].x;
            m.vtx[1] += m.vertices[static_cast<std::size_t>(n - 1)].y;
            m.vtx[2] += m.vertices[static_cast<std::size_t>(n - 1)].z;
            m.nrm[0] += m.normals[static_cast<std::size_t>(n - 1)].x;
            m.nrm[1] += m.normals[static_cast<std::size_t>(n - 1)].y;
            m.nrm[2] += m.normals[static_cast<std::size_t>(n - 1)].z;
        }
    }
    m.vtx[0] /= u;
    m.vtx[1] /= u;
    m.vtx[2] /= u;
    const double mag = norm3({m.nrm[0], m.nrm[1], m.nrm[2]});
    if (mag > MC_EPS) {
        m.nrm[0] /= mag;
        m.nrm[1] /= mag;
        m.nrm[2] /= mag;
    }
    m.vertices.push_back({m.vtx[0], m.vtx[1], m.vtx[2]});
    m.normals.push_back({m.normal_sign * m.nrm[0], m.normal_sign * m.nrm[1],
                         m.normal_sign * m.nrm[2]});
    return static_cast<int>(m.vertices.size());
}

int lut_entry(MC& m, int i, int j, int k, double iso) {
    unsigned lut = 0;
    for (int p = 0; p < 8; ++p) {
        double c = m.V(i + ((p ^ (p >> 1)) & 1), j + ((p >> 1) & 1), k + ((p >> 2) & 1)) - iso;
        if (std::abs(c) < MC_EPS) c = MC_EPS;
        if (c > 0) lut += (1u << p);
        m.cb[p] = c;
    }
    return static_cast<int>(lut) + 1;
}

void compute_intersection_points(MC& m, double iso) {
    for (int k = 1; k <= m.nz; ++k)
        for (int j = 1; j <= m.ny; ++j)
            for (int i = 1; i <= m.nx; ++i) {
                const double c0 = m.V(i, j, k) - iso;
                const double c1 = i < m.nx ? m.V(i + 1, j, k) - iso : c0;
                const double c2 = j < m.ny ? m.V(i, j + 1, k) - iso : c0;
                const double c3 = k < m.nz ? m.V(i, j, k + 1) - iso : c0;
                m.cb[0] = std::abs(c0) < MC_EPS ? MC_EPS : c0;
                m.cb[1] = std::abs(c1) < MC_EPS ? MC_EPS : c1;
                m.cb[3] = std::abs(c2) < MC_EPS ? MC_EPS : c2;
                m.cb[4] = std::abs(c3) < MC_EPS ? MC_EPS : c3;
                if (m.cb[0] < 0) {
                    if (m.cb[1] > 0) m.VI(0, i, j, k) = add_x_vertex(m, i, j, k);
                    if (m.cb[3] > 0) m.VI(1, i, j, k) = add_y_vertex(m, i, j, k);
                    if (m.cb[4] > 0) m.VI(2, i, j, k) = add_z_vertex(m, i, j, k);
                } else {
                    if (m.cb[1] < 0) m.VI(0, i, j, k) = add_x_vertex(m, i, j, k);
                    if (m.cb[3] < 0) m.VI(1, i, j, k) = add_y_vertex(m, i, j, k);
                    if (m.cb[4] < 0) m.VI(2, i, j, k) = add_z_vertex(m, i, j, k);
                }
            }
}

bool test_face(const MC& m, int face) {
    double A, B, C, D;
    const int af = std::abs(face);
    if (af == 1) {
        A = m.cb[0]; B = m.cb[4]; C = m.cb[5]; D = m.cb[1];
    } else if (af == 2) {
        A = m.cb[1]; B = m.cb[5]; C = m.cb[6]; D = m.cb[2];
    } else if (af == 3) {
        A = m.cb[2]; B = m.cb[6]; C = m.cb[7]; D = m.cb[3];
    } else if (af == 4) {
        A = m.cb[3]; B = m.cb[7]; C = m.cb[4]; D = m.cb[0];
    } else if (af == 5) {
        A = m.cb[0]; B = m.cb[3]; C = m.cb[2]; D = m.cb[1];
    } else {
        A = m.cb[4]; B = m.cb[7]; C = m.cb[6]; D = m.cb[5];
    }
    return std::abs(A * C - B * D) < MC_EPS ? face >= 0 : face * A * (A * C - B * D) >= 0;
}

bool test_interior(int case_, const MC& m, int cfg, int subcfg, int s) {
    int test = 0;
    double At = 0, Bt = 0, Ct = 0, Dt = 0;
    if (case_ == 5 || case_ == 11) {
        const double a = (m.cb[4] - m.cb[0]) * (m.cb[6] - m.cb[2]) -
                         (m.cb[7] - m.cb[3]) * (m.cb[5] - m.cb[1]);
        const double b = m.cb[2] * (m.cb[4] - m.cb[0]) + m.cb[0] * (m.cb[6] - m.cb[2]) -
                         m.cb[1] * (m.cb[7] - m.cb[3]) - m.cb[3] * (m.cb[5] - m.cb[1]);
        const double t = -b / (2 * a);
        if (t < 0 || t > 1) return s > 0;
        At = m.cb[0] + (m.cb[4] - m.cb[0]) * t;
        Bt = m.cb[3] + (m.cb[7] - m.cb[3]) * t;
        Ct = m.cb[2] + (m.cb[6] - m.cb[2]) * t;
        Dt = m.cb[1] + (m.cb[5] - m.cb[1]) * t;
    } else if (case_ == 7 || case_ == 8 || case_ == 13 || case_ == 14) {
        int edge;
        if (case_ == 7)
            edge = mc::test6[static_cast<std::size_t>(cfg) * 3 + 2];
        else if (case_ == 8)
            edge = mc::test7[static_cast<std::size_t>(cfg) * 5 + 4];
        else if (case_ == 13)
            edge = mc::test12[static_cast<std::size_t>(cfg) * 4 + 3];
        else
            edge = mc::tiling13_5_1[(static_cast<std::size_t>(cfg) * 4 + (subcfg - 1)) * 18] - 1;
        double t;
        if (edge == 0) {
            t = m.cb[0] / (m.cb[0] - m.cb[1]);
            Bt = m.cb[3] + (m.cb[2] - m.cb[3]) * t;
            Ct = m.cb[7] + (m.cb[6] - m.cb[7]) * t;
            Dt = m.cb[4] + (m.cb[5] - m.cb[4]) * t;
        } else if (edge == 1) {
            t = m.cb[1] / (m.cb[1] - m.cb[2]);
            Bt = m.cb[0] + (m.cb[3] - m.cb[0]) * t;
            Ct = m.cb[4] + (m.cb[7] - m.cb[4]) * t;
            Dt = m.cb[5] + (m.cb[6] - m.cb[5]) * t;
        } else if (edge == 2) {
            t = m.cb[2] / (m.cb[2] - m.cb[3]);
            Bt = m.cb[1] + (m.cb[0] - m.cb[1]) * t;
            Ct = m.cb[5] + (m.cb[4] - m.cb[5]) * t;
            Dt = m.cb[6] + (m.cb[7] - m.cb[6]) * t;
        } else if (edge == 3) {
            t = m.cb[3] / (m.cb[3] - m.cb[0]);
            Bt = m.cb[2] + (m.cb[1] - m.cb[2]) * t;
            Ct = m.cb[6] + (m.cb[5] - m.cb[6]) * t;
            Dt = m.cb[7] + (m.cb[4] - m.cb[7]) * t;
        } else if (edge == 4) {
            t = m.cb[4] / (m.cb[4] - m.cb[5]);
            Bt = m.cb[7] + (m.cb[6] - m.cb[7]) * t;
            Ct = m.cb[3] + (m.cb[2] - m.cb[3]) * t;
            Dt = m.cb[0] + (m.cb[1] - m.cb[0]) * t;
        } else if (edge == 5) {
            t = m.cb[5] / (m.cb[5] - m.cb[6]);
            Bt = m.cb[4] + (m.cb[7] - m.cb[4]) * t;
            Ct = m.cb[0] + (m.cb[3] - m.cb[0]) * t;
            Dt = m.cb[1] + (m.cb[2] - m.cb[1]) * t;
        } else if (edge == 6) {
            t = m.cb[6] / (m.cb[6] - m.cb[7]);
            Bt = m.cb[5] + (m.cb[4] - m.cb[5]) * t;
            Ct = m.cb[1] + (m.cb[0] - m.cb[1]) * t;
            Dt = m.cb[2] + (m.cb[3] - m.cb[2]) * t;
        } else if (edge == 7) {
            t = m.cb[7] / (m.cb[7] - m.cb[4]);
            Bt = m.cb[6] + (m.cb[5] - m.cb[6]) * t;
            Ct = m.cb[2] + (m.cb[1] - m.cb[2]) * t;
            Dt = m.cb[3] + (m.cb[0] - m.cb[3]) * t;
        } else if (edge == 8) {
            t = m.cb[0] / (m.cb[0] - m.cb[4]);
            Bt = m.cb[3] + (m.cb[7] - m.cb[3]) * t;
            Ct = m.cb[2] + (m.cb[6] - m.cb[2]) * t;
            Dt = m.cb[1] + (m.cb[5] - m.cb[1]) * t;
        } else if (edge == 9) {
            t = m.cb[1] / (m.cb[1] - m.cb[5]);
            Bt = m.cb[0] + (m.cb[4] - m.cb[0]) * t;
            Ct = m.cb[3] + (m.cb[7] - m.cb[3]) * t;
            Dt = m.cb[2] + (m.cb[6] - m.cb[2]) * t;
        } else if (edge == 10) {
            t = m.cb[2] / (m.cb[2] - m.cb[6]);
            Bt = m.cb[1] + (m.cb[5] - m.cb[1]) * t;
            Ct = m.cb[0] + (m.cb[4] - m.cb[0]) * t;
            Dt = m.cb[3] + (m.cb[7] - m.cb[3]) * t;
        } else if (edge == 11) {
            t = m.cb[3] / (m.cb[3] - m.cb[7]);
            Bt = m.cb[2] + (m.cb[6] - m.cb[2]) * t;
            Ct = m.cb[1] + (m.cb[5] - m.cb[1]) * t;
            Dt = m.cb[0] + (m.cb[4] - m.cb[0]) * t;
        } else {
            return s > 0;
        }
    } else {
        return s > 0;
    }
    if (At >= 0) test += 1;
    if (Bt >= 0) test += 2;
    if (Ct >= 0) test += 4;
    if (Dt >= 0) test += 8;
    if (test == 6 || test == 8 || test == 9 || test == 12 || (test >= 0 && test <= 4))
        return s > 0;
    if (test == 5) return At * Ct - Bt * Dt < MC_EPS ? s > 0 : s < 0;
    if (test == 10) return At * Ct - Bt * Dt >= MC_EPS ? s > 0 : s < 0;
    return s < 0;
}

void add_triangle(MC& m, int i, int j, int k, const std::int8_t* tri, int n, int v12 = 0) {
    for (int t = 1; t <= 3 * n; ++t) {
        const int tr = tri[t - 1];
        const int id = (t - 1) % 3 + 1;
        std::int32_t tv;
        switch (tr) {
            case 1: tv = m.VI(0, i, j, k); break;
            case 2: tv = m.VI(1, i + 1, j, k); break;
            case 3: tv = m.VI(0, i, j + 1, k); break;
            case 4: tv = m.VI(1, i, j, k); break;
            case 5: tv = m.VI(0, i, j, k + 1); break;
            case 6: tv = m.VI(1, i + 1, j, k + 1); break;
            case 7: tv = m.VI(0, i, j + 1, k + 1); break;
            case 8: tv = m.VI(1, i, j, k + 1); break;
            case 9: tv = m.VI(2, i, j, k); break;
            case 10: tv = m.VI(2, i + 1, j, k); break;
            case 11: tv = m.VI(2, i + 1, j + 1, k); break;
            case 12: tv = m.VI(2, i, j + 1, k); break;
            default: tv = static_cast<std::int32_t>(v12); break;
        }
        m.tv[id - 1] = tv;
        if (id == 3) m.triangles.push_back({m.tv[0], m.tv[1], m.tv[2]});
    }
}

void denormalize(MC& m) {
    if (m.x.empty() || m.y.empty() || m.z.empty()) return;
    const auto mm = [](const std::vector<double>& v) {
        return std::pair<double, double>(*std::min_element(v.begin(), v.end()),
                                         *std::max_element(v.begin(), v.end()));
    };
    const auto [mx, Mx] = mm(m.x);
    const auto [my, My] = mm(m.y);
    const auto [mz, Mz] = mm(m.z);
    const double scl[3] = {(Mx - mx) / (m.nx - 1), (My - my) / (m.ny - 1), (Mz - mz) / (m.nz - 1)};
    for (V3& v : m.vertices) {
        v.x = mx + v.x * scl[0];
        v.y = my + v.y * scl[1];
        v.z = mz + v.z * scl[2];
    }
}

void march(MC& m, double iso) {
    m.triangles.clear();
    m.vertices.clear();
    m.normals.clear();
    compute_intersection_points(m, iso);
    for (int k = 1; k <= m.nz - 1; ++k)
        for (int j = 1; j <= m.ny - 1; ++j)
            for (int i = 1; i <= m.nx - 1; ++i) {
                /* `lut_entry` returns a 1-based index; `cases` is 0-based. */
                const int lut = lut_entry(m, i, j, k, iso) - 1;
                const int case_ = mc::cases[static_cast<std::size_t>(lut) * 2];
                const int cfg = mc::cases[static_cast<std::size_t>(lut) * 2 + 1] - 1;
                int subcfg = 1;
                if (case_ == 1) {
                } else if (case_ == 2) {
                    add_triangle(m, i, j, k, &mc::tiling1[static_cast<std::size_t>(cfg) * 3], 1);
                } else if (case_ == 3) {
                    add_triangle(m, i, j, k, &mc::tiling2[static_cast<std::size_t>(cfg) * 6], 2);
                } else if (case_ == 4) {
                    if (test_face(m, mc::test3[static_cast<std::size_t>(cfg)]))
                        add_triangle(m, i, j, k, &mc::tiling3_2[static_cast<std::size_t>(cfg) * 12], 4);
                    else
                        add_triangle(m, i, j, k, &mc::tiling3_1[static_cast<std::size_t>(cfg) * 6], 2);
                } else if (case_ == 5) {
                    if (test_interior(case_, m, cfg, subcfg, mc::test4[static_cast<std::size_t>(cfg)]))
                        add_triangle(m, i, j, k, &mc::tiling4_1[static_cast<std::size_t>(cfg) * 6], 2);
                    else
                        add_triangle(m, i, j, k, &mc::tiling4_2[static_cast<std::size_t>(cfg) * 18], 6);
                } else if (case_ == 6) {
                    add_triangle(m, i, j, k, &mc::tiling5[static_cast<std::size_t>(cfg) * 9], 3);
                } else if (case_ == 7) {
                    if (test_face(m, mc::test6[static_cast<std::size_t>(cfg) * 3])) {
                        add_triangle(m, i, j, k, &mc::tiling6_2[static_cast<std::size_t>(cfg) * 15], 5);
                    } else {
                        if (test_interior(case_, m, cfg, subcfg,
                                          mc::test6[static_cast<std::size_t>(cfg) * 3 + 1]))
                            add_triangle(m, i, j, k,
                                         &mc::tiling6_1_1[static_cast<std::size_t>(cfg) * 9], 3);
                        else
                            add_triangle(m, i, j, k,
                                         &mc::tiling6_1_2[static_cast<std::size_t>(cfg) * 27], 9,
                                         add_c_vertex(m, i, j, k));
                    }
                } else if (case_ == 8) {
                    if (test_face(m, mc::test7[static_cast<std::size_t>(cfg) * 5])) ++subcfg;
                    if (test_face(m, mc::test7[static_cast<std::size_t>(cfg) * 5 + 1])) subcfg += 2;
                    if (test_face(m, mc::test7[static_cast<std::size_t>(cfg) * 5 + 2])) subcfg += 4;
                    if (subcfg == 1)
                        add_triangle(m, i, j, k, &mc::tiling7_1[static_cast<std::size_t>(cfg) * 9], 3);
                    else if (subcfg == 2 || subcfg == 3)
                        add_triangle(m, i, j, k,
                                     &mc::tiling7_2[(static_cast<std::size_t>(cfg) * 3 + (subcfg - 1)) * 15],
                                     5);
                    else if (subcfg == 4)
                        add_triangle(m, i, j, k,
                                     &mc::tiling7_3[(static_cast<std::size_t>(cfg) * 3) * 27], 9,
                                     add_c_vertex(m, i, j, k));
                    else if (subcfg == 5)
                        add_triangle(m, i, j, k,
                                     &mc::tiling7_2[(static_cast<std::size_t>(cfg) * 3 + 2) * 15], 5);
                    else if (subcfg == 6 || subcfg == 7)
                        add_triangle(m, i, j, k,
                                     &mc::tiling7_3[(static_cast<std::size_t>(cfg) * 3 + (subcfg - 5)) * 27],
                                     9, add_c_vertex(m, i, j, k));
                    else if (subcfg == 8) {
                        if (test_interior(case_, m, cfg, subcfg,
                                          mc::test7[static_cast<std::size_t>(cfg) * 5 + 3]))
                            add_triangle(m, i, j, k,
                                         &mc::tiling7_4_2[static_cast<std::size_t>(cfg) * 27], 9);
                        else
                            add_triangle(m, i, j, k,
                                         &mc::tiling7_4_1[static_cast<std::size_t>(cfg) * 15], 5);
                    }
                } else if (case_ == 9) {
                    add_triangle(m, i, j, k, &mc::tiling8[static_cast<std::size_t>(cfg) * 6], 2);
                } else if (case_ == 10) {
                    add_triangle(m, i, j, k, &mc::tiling9[static_cast<std::size_t>(cfg) * 12], 4);
                } else if (case_ == 11) {
                    if (test_face(m, mc::test10[static_cast<std::size_t>(cfg) * 3])) {
                        if (test_face(m, mc::test10[static_cast<std::size_t>(cfg) * 3 + 1]))
                            add_triangle(m, i, j, k,
                                         &mc::tiling10_1_1[static_cast<std::size_t>(cfg) * 12], 4);
                        else
                            add_triangle(m, i, j, k,
                                         &mc::tiling10_2[static_cast<std::size_t>(cfg) * 24], 8,
                                         add_c_vertex(m, i, j, k));
                    } else {
                        if (test_face(m, mc::test10[static_cast<std::size_t>(cfg) * 3 + 1]))
                            add_triangle(m, i, j, k,
                                         &mc::tiling10_2_[static_cast<std::size_t>(cfg) * 24], 8,
                                         add_c_vertex(m, i, j, k));
                        else {
                            if (test_interior(case_, m, cfg, subcfg,
                                              mc::test10[static_cast<std::size_t>(cfg) * 3 + 2]))
                                add_triangle(m, i, j, k,
                                             &mc::tiling10_1_1[static_cast<std::size_t>(cfg) * 12], 4);
                            else
                                add_triangle(m, i, j, k,
                                             &mc::tiling10_1_2[static_cast<std::size_t>(cfg) * 24], 8);
                        }
                    }
                } else if (case_ == 12) {
                    add_triangle(m, i, j, k, &mc::tiling11[static_cast<std::size_t>(cfg) * 12], 4);
                } else if (case_ == 13) {
                    if (test_face(m, mc::test12[static_cast<std::size_t>(cfg) * 4])) {
                        if (test_face(m, mc::test12[static_cast<std::size_t>(cfg) * 4 + 1]))
                            add_triangle(m, i, j, k,
                                         &mc::tiling12_1_1[static_cast<std::size_t>(cfg) * 12], 4);
                        else
                            add_triangle(m, i, j, k,
                                         &mc::tiling12_2[static_cast<std::size_t>(cfg) * 24], 8,
                                         add_c_vertex(m, i, j, k));
                    } else {
                        if (test_face(m, mc::test12[static_cast<std::size_t>(cfg) * 4 + 1]))
                            add_triangle(m, i, j, k,
                                         &mc::tiling12_2_[static_cast<std::size_t>(cfg) * 24], 8,
                                         add_c_vertex(m, i, j, k));
                        else {
                            if (test_interior(case_, m, cfg, subcfg,
                                              mc::test12[static_cast<std::size_t>(cfg) * 4 + 2]))
                                add_triangle(m, i, j, k,
                                             &mc::tiling12_1_1[static_cast<std::size_t>(cfg) * 12], 4);
                            else
                                add_triangle(m, i, j, k,
                                             &mc::tiling12_1_2[static_cast<std::size_t>(cfg) * 24], 8);
                        }
                    }
                } else if (case_ == 14) {
                    if (test_face(m, mc::test13[static_cast<std::size_t>(cfg) * 7])) ++subcfg;
                    if (test_face(m, mc::test13[static_cast<std::size_t>(cfg) * 7 + 1])) subcfg += 2;
                    if (test_face(m, mc::test13[static_cast<std::size_t>(cfg) * 7 + 2])) subcfg += 4;
                    if (test_face(m, mc::test13[static_cast<std::size_t>(cfg) * 7 + 3])) subcfg += 8;
                    if (test_face(m, mc::test13[static_cast<std::size_t>(cfg) * 7 + 4])) subcfg += 16;
                    if (test_face(m, mc::test13[static_cast<std::size_t>(cfg) * 7 + 5])) subcfg += 32;
                    const int sc = mc::subcfg13[static_cast<std::size_t>(subcfg - 1)];
                    if (sc == 0)
                        add_triangle(m, i, j, k, &mc::tiling13_1[static_cast<std::size_t>(cfg) * 12], 4);
                    else if (sc >= 1 && sc <= 6)
                        add_triangle(m, i, j, k,
                                     &mc::tiling13_2[(static_cast<std::size_t>(cfg) * 6 + (sc - 1)) * 18],
                                     6);
                    else if (sc >= 7 && sc <= 18)
                        add_triangle(m, i, j, k,
                                     &mc::tiling13_3[((static_cast<std::size_t>(cfg) * 12 + (sc - 7)) * 30)],
                                     10, add_c_vertex(m, i, j, k));
                    else if (sc >= 19 && sc <= 22)
                        add_triangle(m, i, j, k,
                                     &mc::tiling13_4[(static_cast<std::size_t>(cfg) * 4 + (sc - 19)) * 36],
                                     12, add_c_vertex(m, i, j, k));
                    else if (sc >= 23 && sc <= 26) {
                        subcfg = sc - 22;
                        if (test_interior(case_, m, cfg, subcfg,
                                          mc::test13[static_cast<std::size_t>(cfg) * 7 + 5]))
                            add_triangle(m, i, j, k,
                                         &mc::tiling13_5_1[(static_cast<std::size_t>(cfg) * 4 + (subcfg - 1)) * 18],
                                         6);
                        else
                            add_triangle(m, i, j, k,
                                         &mc::tiling13_5_2[(static_cast<std::size_t>(cfg) * 4 + (subcfg - 1)) * 30],
                                         10);
                    } else if (sc >= 27 && sc <= 38)
                        add_triangle(m, i, j, k,
                                     &mc::tiling13_3_[(static_cast<std::size_t>(cfg) * 12 + (sc - 27)) * 30],
                                     10, add_c_vertex(m, i, j, k));
                    else if (sc >= 39 && sc <= 44)
                        add_triangle(m, i, j, k,
                                     &mc::tiling13_2_[(static_cast<std::size_t>(cfg) * 6 + (sc - 39)) * 18],
                                     6);
                    else if (sc == 45)
                        add_triangle(m, i, j, k, &mc::tiling13_1_[static_cast<std::size_t>(cfg) * 12], 4);
                } else if (case_ == 15) {
                    add_triangle(m, i, j, k, &mc::tiling14[static_cast<std::size_t>(cfg) * 12], 4);
                }
            }
    denormalize(m);
}

void march_legacy(MC& m, double iso) {
    m.triangles.clear();
    m.vertices.clear();
    m.normals.clear();
    compute_intersection_points(m, iso);
    for (int k = 1; k <= m.nz - 1; ++k)
        for (int j = 1; j <= m.ny - 1; ++j)
            for (int i = 1; i <= m.nx - 1; ++i) {
                const int lut = lut_entry(m, i, j, k, iso) - 1;
                int nt = 0;
                while (mc::casesClassic[static_cast<std::size_t>(lut) * 16 + 3 * nt] > 0) ++nt;
                add_triangle(m, i, j, k, &mc::casesClassic[static_cast<std::size_t>(lut) * 16], nt);
            }
    denormalize(m);
}

}  // namespace

Plot isosurface(const std::vector<double>& x, const std::vector<double>& y,
                const std::vector<double>& z, const std::vector<double>& V, int nx, int ny,
                int nz, const Options& o) {
    Options po = o;
    po.projection = o.projection ? *o.projection : std::string("orthographic");
    po.labels = false;
    std::vector<double> ex{*std::min_element(x.begin(), x.end()),
                           *std::max_element(x.begin(), x.end())};
    std::vector<double> ey{*std::min_element(y.begin(), y.end()),
                           *std::max_element(y.begin(), y.end())};
    std::vector<double> ez{*std::min_element(z.begin(), z.end()),
                           *std::max_element(z.begin(), z.end())};
    Plot p = make_plot(ex, ey, &ez, po);

    ColorType color = p.next_color();

    MC mc;
    mc.nx = nx;
    mc.ny = ny;
    mc.nz = nz;
    mc.vol = V;
    mc.vi.assign(static_cast<std::size_t>(3) * nx * ny * nz, 0);
    mc.x = x;
    mc.y = y;
    mc.z = z;
    if (o.legacy)
        march_legacy(mc, 0.0);
    else
        march(mc, 0.0);

    const std::array<double, 3> vd = p.projection.view_dir;
    std::vector<double> X, Y, Z;
    std::vector<ColorType> C;
    for (const auto& tri : mc.triangles) {
        const std::int32_t i1 = tri[0], i2 = tri[1], i3 = tri[2];
        if (i1 <= 0 || i2 <= 0 || i3 <= 0) continue;
        const V3& n1 = mc.normals[static_cast<std::size_t>(i1 - 1)];
        const V3& n2 = mc.normals[static_cast<std::size_t>(i2 - 1)];
        const V3& n3 = mc.normals[static_cast<std::size_t>(i3 - 1)];
        const bool back_face = dot3(n1, {vd[0], vd[1], vd[2]}) < 0 &&
                               dot3(n2, {vd[0], vd[1], vd[2]}) < 0 &&
                               dot3(n3, {vd[0], vd[1], vd[2]}) < 0;
        if (o.cull && back_face) continue;
        const V3& v1 = mc.vertices[static_cast<std::size_t>(i1 - 1)];
        const V3& v2 = mc.vertices[static_cast<std::size_t>(i2 - 1)];
        const V3& v3 = mc.vertices[static_cast<std::size_t>(i3 - 1)];
        const ColorType vc = back_face ? complement(color) : color;
        if (o.centroid) {
            X.push_back((v1.x + v2.x + v3.x) / 3);
            Y.push_back((v1.y + v2.y + v3.y) / 3);
            Z.push_back((v1.z + v2.z + v3.z) / 3);
            C.push_back(vc);
        } else {
            X.push_back(v1.x); X.push_back(v2.x); X.push_back(v3.x);
            Y.push_back(v1.y); Y.push_back(v2.y); Y.push_back(v3.y);
            Z.push_back(v1.z); Z.push_back(v2.z); Z.push_back(v3.z);
            C.push_back(vc); C.push_back(vc); C.push_back(vc);
        }
    }
    std::vector<bool> blends(X.size(), false);
    p.points3(X, Y, Z, C, blends);
    return p;
}

}  // namespace unicodeplots