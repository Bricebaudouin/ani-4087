// Les interrupteurs : classer les postes lourds par ce qu'ils coutent.
//
// Entree : "tout N", puis N lignes "nom t" (temps de la carte, en
//          microsecondes, quand on coupe ce poste seul).
// Sortie : "r nom cout" du plus cher au moins cher, puis TOTAL et RESTE.

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Poste {
    std::string nom;
    long long cout_du_poste;  // tout - t : peut etre negatif
};

}  // namespace

int main() {
    long long tout = 0;
    long long n = 0;
    std::cin >> tout >> n;

    std::vector<Poste> postes;
    for (long long i = 0; i < n; ++i) {
        Poste poste;
        long long t = 0;
        if (!(std::cin >> poste.nom >> t)) {
            break;
        }
        // Couper ce poste seul fait passer le temps de "tout" a "t".
        poste.cout_du_poste = tout - t;
        postes.push_back(poste);
    }

    // Du plus cher au moins cher ; a cout egal, l'ordre de l'entree est garde.
    std::stable_sort(postes.begin(), postes.end(), [](const Poste& a, const Poste& b) {
        return a.cout_du_poste > b.cout_du_poste;
    });

    long long total = 0;
    for (std::size_t i = 0; i < postes.size(); ++i) {
        std::cout << (i + 1) << ' ' << postes[i].nom << ' ' << postes[i].cout_du_poste << '\n';
        total += postes[i].cout_du_poste;
    }

    // Le reste : le temps qu'aucun interrupteur ne touche.
    std::cout << "TOTAL " << total << '\n';
    std::cout << "RESTE " << (tout - total) << '\n';
    return 0;
}
