// Cent cubes, deux facons : un ordre par objet, ou un ordre par groupe.
//
// Entree : "E M c", N, puis N lignes "maillage materiau".
// Sortie : une ligne par groupe (ou AUCUN GROUPE), puis UN_PAR_UN,
//          INSTANCIE et GAIN.

#include <cstddef>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace {

struct Groupe {
    std::string maillage;
    std::string materiau;
    long long objets = 0;
};

}  // namespace

int main() {
    long long yeux = 1;
    long long max_instances = 1;
    long long cout_ordre = 0;
    std::cin >> yeux >> max_instances >> cout_ordre;
    if (max_instances < 1) {
        max_instances = 1;
    }

    long long n = 0;
    std::cin >> n;

    // Un groupe = meme maillage ET meme materiau, dans l'ordre d'apparition.
    std::vector<Groupe> groupes;
    std::map<std::pair<std::string, std::string>, std::size_t> index;
    long long objets = 0;
    for (long long i = 0; i < n; ++i) {
        std::string maillage;
        std::string materiau;
        if (!(std::cin >> maillage >> materiau)) {
            break;
        }
        ++objets;
        const std::pair<std::string, std::string> cle(maillage, materiau);
        const auto trouve = index.find(cle);
        if (trouve == index.end()) {
            index[cle] = groupes.size();
            Groupe nouveau;
            nouveau.maillage = maillage;
            nouveau.materiau = materiau;
            nouveau.objets = 1;
            groupes.push_back(nouveau);
        } else {
            ++groupes[trouve->second].objets;
        }
    }

    // Un groupe de n objets part en paquets d'au plus M instances :
    // k = n / M arrondi a l'entier superieur, par oeil.
    long long ordres_par_oeil = 0;
    for (const Groupe& groupe : groupes) {
        const long long k = (groupe.objets + max_instances - 1) / max_instances;
        ordres_par_oeil += k;
        std::cout << "GROUPE " << groupe.maillage << ' ' << groupe.materiau << ' '
                  << groupe.objets << " ORDRES " << k << '\n';
    }
    if (groupes.empty()) {
        std::cout << "AUCUN GROUPE" << '\n';
    }

    const long long ordres_un_par_un = yeux * objets;
    const long long ordres_instancies = yeux * ordres_par_oeil;
    const long long cpu_un_par_un = ordres_un_par_un * cout_ordre;
    const long long cpu_instancie = ordres_instancies * cout_ordre;

    std::cout << "UN_PAR_UN " << ordres_un_par_un << " CPU " << cpu_un_par_un << '\n';
    std::cout << "INSTANCIE " << ordres_instancies << " CPU " << cpu_instancie << '\n';
    std::cout << "GAIN " << (cpu_un_par_un - cpu_instancie) << '\n';
    return 0;
}
