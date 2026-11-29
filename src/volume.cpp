#include "unicodeplots/volume.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <string>
#include <vector>

namespace unicodeplots {

static std::array<double, 3> normalize3(std::array<double, 3> v) {
    double n = std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    if (n != 0) {
        v[0] /= n;
        v[1] /= n;
        v[2] /= n;
    }
    return v;
}
static std::array<double, 3> cross3(const std::array<double, 3>& a,
                                    const std::array<double, 3>& b) {
    return {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2],
            a[0] * b[1] - a[1] * b[0]};
}
static double dot3(const std::array<double, 3>& a, const std::array<double, 3>& b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

Mat4 lookat(const std::array<double, 3>& eye, const std::array<double, 3>& target,
            const std::array<double, 3>& up_vector, std::array<double, 3>* out_dir) {
    std::array<double, 3> f = normalize3({eye[0] - target[0], eye[1] - target[1],
                                          eye[2] - target[2]});
    std::array<double, 3> l = normalize3(cross3(up_vector, f));
    std::array<double, 3> u = cross3(f, l);
    Mat4 m{};
    m[0] = l[0]; m[1] = l[1]; m[2] = l[2]; m[3] = -dot3(l, eye);
    m[4] = u[0]; m[5] = u[1]; m[6] = u[2]; m[7] = -dot3(u, eye);
    m[8] = f[0]; m[9] = f[1]; m[10] = f[2]; m[11] = -dot3(f, eye);
    m[12] = 0; m[13] = 0; m[14] = 0; m[15] = 1;
    if (out_dir) *out_dir = f;
    return m;
}

Mat4 frustum(double l, double r, double b, double t, double n, double f) {
    Mat4 s = mat_identity();
    s[0] = 2 * n / (r - l);
    s[5] = 2 * n / (t - b);
    s[10] = 1;
    Mat4 tr = mat_identity();
    tr[3] = (l + r) / 2 / n;
    tr[7] = (b + t) / 2 / n;
    Mat4 p{};
    p[0] = -1;
    p[5] = -1;
    p[10] = (f + n) / (f - n);
    p[11] = -2 * f * n / (f - n);
    p[14] = 1;
    return mat_mul(mat_mul(s, tr), p);
}

Mat4 ortho(double l, double r, double b, double t, double n, double f) {
    Mat4 s = mat_identity();
    s[0] = 2 / (r - l);
    s[5] = 2 / (t - b);
    s[10] = 2 / (f - n);
    Mat4 tr = mat_identity();
    tr[3] = -(l + r) / 2;
    tr[7] = -(b + t) / 2;
    tr[11] = -(n + f) / 2;
    return mat_mul(s, tr);
}

CenterInfo ctr_len_diag(const std::vector<double>& x, const std::vector<double>& y,
                        const std::vector<double>& z) {
    auto ext = [](const std::vector<double>& v, double& mn, double& mx) {
        bool first = true;
        mn = mx = 0;
        for (double a : v) {
            if (std::isnan(a)) continue;
            if (first) { mn = mx = a; first = false; }
            else { mn = std::min(mn, a); mx = std::max(mx, a); }
        }
    };
    CenterInfo ci;
    double mx, Mx, my, My, mz, Mz;
    ext(x, mx, Mx);
    ext(y, my, My);
    ext(z, mz, Mz);
    double lx = Mx - mx, ly = My - my, lz = Mz - mz;
    ci.ctr = {mx + 0.5 * lx, my + 0.5 * ly, mz + 0.5 * lz};
    ci.mini = {mx, my, mz};
    ci.maxi = {Mx, My, Mz};
    ci.len = {lx, ly, lz};
    ci.diag = std::sqrt(lx * lx + ly * ly + lz * lz);
    return ci;
}

MVP MVP::create(double xmin, double xmax, double ymin, double ymax, double zmin,
                double zmax, const std::string& projection, double elevation,
                double azimuth, double zoom, double near_, double far_,
                const std::string& up) {
    MVP t;
    std::vector<double> x = {xmin, xmax}, y = {ymin, ymax}, z = {zmin, zmax};
    bool is_ortho = (projection == "ortho" || projection == "orthographic");
    CenterInfo ci = ctr_len_diag(x, y, z);

    double disto = ci.diag / 2 / zoom;
    double distp = disto / 2;

    const double δ = 100 * 2.220446049250313e-16;
    double elev = std::clamp(elevation, -90 + δ, 90 - δ);
    if (!(elev >= -90 + δ)) elev = -90 + δ;
    if (!(elev <= 90 - δ)) elev = 90 - δ;

    // up axis / sign
    int shift = 2;
    double sign = 1.0;
    {
        std::string s = up;
        char last = s.empty() ? 'z' : s.back();
        if (last == 'x') shift = 0;
        else if (last == 'y') shift = 1;
        else if (last == 'z') shift = 2;
        if (s.size() > 1) sign = (s[0] == 'm') ? -1.0 : 1.0;
    }
    std::array<double, 3> upv{0, 0, 0};
    upv[shift] = sign;

    auto rot = [](std::array<double, 3> v, int sh) {
        std::array<double, 3> r{};
        for (int i = 0; i < 3; ++i) r[(i + sh) % 3] = v[i];
        return r;
    };
    double er = elev * Pi / 180.0;
    double ar = azimuth * Pi / 180.0;
    std::array<double, 3> cam{std::sin(er), std::cos(ar) * std::cos(er),
                              std::sin(ar) * std::cos(er)};
    cam = rot(cam, shift); /* Julia: `circshift(..., shift)` */
    for (double& c : cam) c *= disto;
    std::array<double, 3> eye{ci.ctr[0] + cam[0], ci.ctr[1] + cam[1],
                              ci.ctr[2] + cam[2]};

    std::array<double, 3> dir;
    Mat4 V_ortho = lookat(eye, ci.ctr, upv, &dir);
    std::array<double, 3> camp2{std::sin(er), std::cos(ar) * std::cos(er),
                                std::sin(ar) * std::cos(er)};
    camp2 = rot(camp2, shift);
    for (double& c : camp2) c *= distp;
    std::array<double, 3> eye2{ci.ctr[0] + camp2[0], ci.ctr[1] + camp2[1],
                               ci.ctr[2] + camp2[2]};
    Mat4 V_persp = lookat(eye2, ci.ctr, upv, nullptr);
    Mat4 V = is_ortho ? V_ortho : V_persp;

    Mat4 P_ortho = unicodeplots::ortho(-disto, disto, -disto, disto, -disto, disto);
    Mat4 P_persp = frustum(-distp, distp, -distp, distp, near_, far_);

    Mat4 I = mat_identity();
    t.mvp_ortho_mat = mat_mul(mat_mul(P_ortho, V_ortho), I);
    t.mvp_persp_mat = mat_mul(mat_mul(P_persp, V_persp), I);
    t.mvp_mat = is_ortho ? t.mvp_ortho_mat : t.mvp_persp_mat;
    t.view_dir = dir;
    t.ortho = is_ortho;
    t.dist = disto;
    t.enabled = true;
    return t;
}

std::pair<double, double> MVP::apply(double x, double y, double z) const {
    if (!enabled) return {x, y};
    double v[4] = {x, y, z, 1};
    double o[4] = {0, 0, 0, 0};
    for (int i = 0; i < 4; ++i) {
        double s = 0;
        for (int k = 0; k < 4; ++k) s += mvp_mat[i * 4 + k] * v[k];
        o[i] = s;
    }
    double w = o[3];
    if (std::abs(w) > 1e-15) { o[0] /= w; o[1] /= w; o[2] /= w; }
    if (!ortho) {
        double zz = o[2];
        if (std::abs(zz) > 1e-15) { o[0] /= zz; o[1] /= zz; }
    }
    return {o[0], o[1]};
}

std::pair<double, double> MVP::apply_ortho(double x, double y, double z) const {
    if (!enabled) return {x, y};
    double v[4] = {x, y, z, 1};
    double o[4] = {0, 0, 0, 0};
    for (int i = 0; i < 4; ++i) {
        double s = 0;
        for (int k = 0; k < 4; ++k) s += mvp_ortho_mat[i * 4 + k] * v[k];
        o[i] = s;
    }
    double w = o[3];
    if (std::abs(w) > 1e-15) { o[0] /= w; o[1] /= w; o[2] /= w; }
    return {o[0], o[1]};
}

}  // namespace unicodeplots