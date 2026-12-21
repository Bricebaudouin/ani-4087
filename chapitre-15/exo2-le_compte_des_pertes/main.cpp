#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    long long intervalle = 0, borne = 0, n = 0;
    std::cin >> intervalle >> borne >> n;
    std::vector<long long> v(static_cast<std::size_t>(n));
    for (auto& x : v) std::cin >> x;
    std::sort(v.begin(), v.end());
    v.erase(std::unique(v.begin(), v.end()), v.end());
    long long r = static_cast<long long>(v.size());
    long long a = 0, p = 0, m = 0, s = 0, t = 0;
    if (r > 0) {
        a = v.back() - v.front() + 1;
        p = a - r;
        for (std::size_t i = 1; i < v.size(); ++i) m = std::max(m, v[i] - v[i - 1] - 1);
        s = (m + 1) * intervalle;
        t = (p * 20000 + a) / (2 * a);
    }
    std::cout << "RECUS " << r << "\nDOUBLONS " << n - r << "\nATTENDUS " << a
              << "\nPERDUS " << p << "\nTAUX " << t / 100 << '.' << (t % 100) / 10 << t % 10
              << "\nRAFALE " << m << "\nSILENCE " << s
              << "\nVERDICT " << (s > borne ? "FIGE" : "FLUIDE") << '\n';
}
