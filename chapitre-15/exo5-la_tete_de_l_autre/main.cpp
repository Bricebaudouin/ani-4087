#include <array>
#include <cmath>
#include <iostream>
#include <string>

using V = std::array<double, 3>;
using M = std::array<long long, 6>;

static V croix(const V& p, const V& q) {
    return {p[1] * q[2] - p[2] * q[1], p[2] * q[0] - p[0] * q[2], p[0] * q[1] - p[1] * q[0]};
}

static V tourner(const V& u, double w, const V& v) {
    const V c1 = croix(u, v);
    const V c2 = croix(u, c1);
    V r{};
    for (std::size_t i = 0; i < 3; ++i) r[i] = v[i] + 2 * w * c1[i] + 2 * c2[i];
    return r;
}

static M regard(const V& u, double w) {
    const V a = tourner(u, w, {0, 0, -1});
    const V h = tourner(u, w, {0, 1, 0});
    M m{};
    for (std::size_t i = 0; i < 3; ++i) {
        m[i] = std::llround(a[i] * 1000);
        m[i + 3] = std::llround(h[i] * 1000);
    }
    return m;
}

static void afficher(const M& m) {
    for (long long x : m) std::cout << ' ' << x;
}

int main() {
    std::string mode;
    int n = 0, erreurs = 0;
    std::cin >> mode >> n;
    const double rad = std::acos(-1.0) / 180.0;
    for (int i = 1; i <= n; ++i) {
        double a = 0, b = 0;
        std::cin >> a >> b;
        const double ha = a * rad / 2, hb = b * rad / 2;
        const std::array<double, 4> q = {std::cos(ha) * std::sin(hb), std::sin(ha) * std::cos(hb),
                                         -std::sin(ha) * std::sin(hb), std::cos(ha) * std::cos(hb)};
        const M envoye = regard({q[0], q[1], q[2]}, q[3]);
        const M recu = mode == "WXYZ" ? regard({q[1], q[2], q[3]}, q[0]) : envoye;
        std::string verdict = "JUSTE";
        if (envoye[0] != recu[0] || envoye[1] != recu[1] || envoye[2] != recu[2]) {
            verdict = "FAUX";
        } else if (envoye != recu) {
            verdict = "RENVERSE";
        }
        if (verdict != "JUSTE") ++erreurs;
        std::cout << i << " ENVOYE";
        afficher(envoye);
        std::cout << '\n' << i << " RECU";
        afficher(recu);
        std::cout << ' ' << verdict << '\n';
    }
    std::cout << "ERREURS " << erreurs << " SUR " << n << '\n';
}
