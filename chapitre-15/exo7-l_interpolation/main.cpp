#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <vector>

struct Pose {
    long long t, x, l;
};

int main() {
    std::size_t n = 0;
    std::cin >> n;
    std::vector<Pose> p(n);
    for (auto& q : p) std::cin >> q.t >> q.x >> q.l;
    int m = 0;
    std::cin >> m;
    double sautBrut = 0, sautLisse = 0, avantBrut = 0, avantLisse = 0;
    for (int i = 0; i < m; ++i) {
        long long u = 0;
        std::cin >> u;
        std::size_t j = 0;
        while (j + 1 < n && p[j + 1].t <= u) ++j;
        const Pose& a = p[j];
        double x = static_cast<double>(a.x);
        double l = static_cast<double>(a.l);
        if (u > a.t && j + 1 < n) {
            const Pose& b = p[j + 1];
            const double f = static_cast<double>(u - a.t) / static_cast<double>(b.t - a.t);
            x += f * static_cast<double>(b.x - a.x);
            const long long e = ((b.l - a.l + 540) % 360 + 360) % 360 - 180;
            l = std::fmod(l + f * static_cast<double>(e), 360.0);
            if (l < 0) l += 360.0;
        }
        const double brut = static_cast<double>(a.x);
        if (i > 0) {
            sautBrut = std::max(sautBrut, std::fabs(brut - avantBrut));
            sautLisse = std::max(sautLisse, std::fabs(x - avantLisse));
        }
        avantBrut = brut;
        avantLisse = x;
        std::printf("%lld BRUT %lld %lld LISSE %.1f %.1f\n", u, a.x, a.l, x, l);
    }
    std::printf("SAUT_MAX BRUT %.1f LISSE %.1f\n", sautBrut, sautLisse);
}
