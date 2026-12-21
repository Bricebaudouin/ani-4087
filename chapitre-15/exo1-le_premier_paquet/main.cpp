#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::uint64_t moi = 0;
    int n = 0;
    std::cin >> moi >> n;
    int recus = 0, soi = 0, invalides = 0;
    for (int i = 1; i <= n; ++i) {
        std::size_t taille = 0;
        std::cin >> taille;
        std::vector<std::uint32_t> octets(taille);
        for (auto& o : octets) {
            std::string hex;
            std::cin >> hex;
            o = static_cast<std::uint32_t>(std::stoul(hex, nullptr, 16));
        }
        if (taille != 8) {
            std::cout << i << " INVALIDE\n";
            ++invalides;
            continue;
        }
        std::uint32_t id = 0, compteur = 0;
        for (std::size_t j = 0; j < 4; ++j) {
            id = (id << 8) | octets[j];
            compteur = (compteur << 8) | octets[j + 4];
        }
        if (id == moi) {
            std::cout << i << " SOI\n";
            ++soi;
        } else {
            std::cout << i << ' ' << id << ' ' << compteur << '\n';
            ++recus;
        }
    }
    std::cout << "RECUS " << recus << " SOI " << soi << " INVALIDES " << invalides << '\n';
}
