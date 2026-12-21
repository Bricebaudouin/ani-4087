#include <cstdlib>
#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
    long long moi = 0, ex = 0, ey = 0, ez = 0;
    std::string mode;
    std::size_t c = 0;
    std::cin >> moi >> mode >> ex >> ey >> ez >> c;
    std::vector<std::string> couleurs(c);
    for (auto& s : couleurs) std::cin >> s;
    const int avant[4][2] = {{0, -1}, {-1, 0}, {0, 1}, {1, 0}};
    const int droite[4][2] = {{1, 0}, {0, -1}, {-1, 0}, {0, 1}};
    std::map<long long, std::size_t> rangs;
    int n = 0;
    long long dessines = 0;
    bool uni = false;
    std::cin >> n;
    for (int i = 0; i < n; ++i) {
        long long id = 0, x = 0, y = 0, z = 0, k = 0;
        std::cin >> id >> x >> y >> z >> k;
        if (mode == "FILTRE" && id == moi) {
            std::cout << id << " SOI IGNORE\n";
            continue;
        }
        const auto rang = rangs.emplace(id, rangs.size()).first->second;
        const auto q = static_cast<std::size_t>((k % 4 + 4) % 4);
        std::cout << id << " COULEUR " << couleurs[rang % c] << " REGARD "
                  << x + 100 * avant[q][0] << ' ' << y << ' ' << z + 100 * avant[q][1] << '\n';
        ++dessines;
        const long long vx = ex - x, vy = ey - y, vz = ez - z;
        const long long g = vx * droite[q][0] + vz * droite[q][1];
        const long long f = vx * avant[q][0] + vz * avant[q][1];
        if (std::llabs(g) < 90 && std::llabs(vy) < 110 && std::llabs(f) < 100) uni = true;
    }
    std::cout << "DESSINES " << dessines << " CUBES " << 3 * dessines
              << "\nECRAN " << (uni ? "UNI" : "NORMAL") << '\n';
}
