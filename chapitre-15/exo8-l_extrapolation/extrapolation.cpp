#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>

int main() {
    long long borne = 0, delai = 0, demi = 0, t1 = 0, t2 = 0;
    double x1 = 0, x2 = 0;
    int m = 0, dehorsSans = 0, dehorsAvec = 0;
    std::cin >> borne >> delai >> demi >> t1 >> x1 >> t2 >> x2 >> m;
    const double v = (x2 - x1) / static_cast<double>(t2 - t1);
    for (int i = 0; i < m; ++i) {
        long long u = 0;
        std::cin >> u;
        const long long e = u - t2;
        const long long sans = std::llround(x2 + v * static_cast<double>(e));
        const bool sortiSans = std::llabs(sans) > demi;
        if (sortiSans) ++dehorsSans;
        std::cout << u << " SANS " << sans << (sortiSans ? " DEHORS" : " DEDANS") << " AVEC ";
        if (e > delai) {
            std::cout << "ABSENT\n";
            continue;
        }
        const long long avec = std::llround(x2 + v * static_cast<double>(std::min(e, borne)));
        const bool sortiAvec = std::llabs(avec) > demi;
        if (sortiAvec) ++dehorsAvec;
        std::cout << avec << (sortiAvec ? " DEHORS" : " DEDANS") << '\n';
    }
    std::cout << "DEHORS SANS " << dehorsSans << " AVEC " << dehorsAvec << '\n';
}
