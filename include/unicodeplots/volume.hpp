#pragma once

#include <array>
#include <cmath>
#include <cstddef>
#include <string>

#include "unicodeplots/common.hpp"

namespace unicodeplots {

using Mat4 = std::array<double, 16>;  // row-major

inline Mat4 mat_identity() {
    Mat4 m{};
    m[0] = m[5] = m[10] = m[15] = 1.0;
    return m;
}
inline Mat4 mat_mul(const Mat4& a, const Mat4& b) {
    Mat4 r{};
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j) {
            double s = 0;
            for (int k = 0; k < 4; ++k) s += a[i * 4 + k] * b[k * 4 + j];
            r[i * 4 + j] = s;
        }
    return r;
}

Mat4 lookat(const std::array<double, 3>& eye, const std::array<double, 3>& target,
            const std::array<double, 3>& up_vector,
            std::array<double, 3>* out_dir = nullptr);
Mat4 frustum(double l, double r, double b, double t, double n, double f);
Mat4 ortho(double l, double r, double b, double t, double n, double f);

struct CenterInfo {
    std::array<double, 3> ctr, mini, maxi, len;
    double diag = 0;
};
CenterInfo ctr_len_diag(const std::vector<double>& x, const std::vector<double>& y,
                        const std::vector<double>& z);

// Model-View-Projection (volume.jl). `enabled == false` is the 2D identity.
struct MVP {
    bool enabled = false;
    bool ortho = true;
    double dist = 0;
    Mat4 mvp_mat = mat_identity();
    Mat4 mvp_ortho_mat = mat_identity();
    Mat4 mvp_persp_mat = mat_identity();
    std::array<double, 3> view_dir{0, 0, 0};

    static MVP disabled() { return MVP{}; }

    static MVP create(double xmin, double xmax, double ymin, double ymax, double zmin,
                      double zmax, const std::string& projection, double elevation,
                      double azimuth, double zoom, double near_, double far_,
                      const std::string& up);

    // Transform (x,y,z) -> screen (x,y) as in `(tr::MVP)(v)`.
    std::pair<double, double> apply(double x, double y, double z) const;
    std::pair<double, double> apply_ortho(double x, double y, double z) const;
};

}  // namespace unicodeplots