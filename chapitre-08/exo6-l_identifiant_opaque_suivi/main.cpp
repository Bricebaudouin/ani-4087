// L'identifiant opaque, suivi : des poignees de textures rangees dans une
// chaine, relues, et verifiees a la lecture.
//
// Entree : "n N" puis N ordres : cree h, detruit h, set i h, get i.
//          Poignees et index sont des entiers 64 bits non signes.
// Sortie : des lignes au fil des ordres, puis MORTES et LARGES.

#include <iostream>
#include <set>
#include <string>
#include <vector>

int main() {
    unsigned long long n = 0;
    unsigned long long nombre_d_ordres = 0;
    std::cin >> n >> nombre_d_ordres;

    std::vector<unsigned long long> emplacements(static_cast<std::size_t>(n), 0);
    std::set<unsigned long long> existantes;
    long long mortes = 0;
    long long larges = 0;
    const unsigned long long maximum_32_bits = 4294967295ULL;

    for (unsigned long long i = 0; i < nombre_d_ordres; ++i) {
        std::string ordre;
        if (!(std::cin >> ordre)) {
            break;
        }
        if (ordre == "cree") {
            unsigned long long h = 0;
            std::cin >> h;
            existantes.insert(h);
        } else if (ordre == "detruit") {
            unsigned long long h = 0;
            std::cin >> h;
            existantes.erase(h);  // l'emplacement garde le vieux nombre
        } else if (ordre == "set") {
            unsigned long long index = 0;
            unsigned long long h = 0;
            std::cin >> index >> h;
            if (index >= n) {
                std::cout << "SET IGNORE " << index << '\n';
            } else {
                emplacements[static_cast<std::size_t>(index)] = h;
                if (h > maximum_32_bits) {
                    ++larges;
                }
            }
        } else if (ordre == "get") {
            unsigned long long index = 0;
            std::cin >> index;
            const unsigned long long h =
                (index < n) ? emplacements[static_cast<std::size_t>(index)] : 0;
            if (h == 0) {
                std::cout << "GET " << index << " 0 VIDE" << '\n';
            } else if (existantes.count(h) != 0) {
                std::cout << "GET " << index << ' ' << h << " VIVANTE" << '\n';
            } else {
                std::cout << "GET " << index << ' ' << h << " MORTE" << '\n';
                ++mortes;
            }
        }
    }

    std::cout << "MORTES " << mortes << '\n';
    std::cout << "LARGES " << larges << '\n';
    return 0;
}
