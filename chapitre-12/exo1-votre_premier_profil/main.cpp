// Votre premier profil : mediane et maximum de chaque compteur, et qui limite.
//
// Entree : N, puis N lignes "g c o e l" (temps carte, temps processeur,
//          ordres, objets elimines, lots), une par image.
// Sortie : une ligne "NOM MEDIANE m MAX x" par compteur, puis LIMITE ...

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

namespace {

// Chaque colonne se trie seule. La mediane est la valeur a la place
// (N - 1) / 2, places comptees depuis 0 : avec un nombre pair de valeurs,
// c'est la plus petite des deux valeurs du milieu.
long long Mediane(std::vector<long long> colonne) {
    std::sort(colonne.begin(), colonne.end());
    return colonne[(colonne.size() - 1) / 2];
}

long long Maximum(const std::vector<long long>& colonne) {
    return *std::max_element(colonne.begin(), colonne.end());
}

void Afficher(const std::string& nom, const std::vector<long long>& colonne) {
    std::cout << nom << " MEDIANE " << Mediane(colonne) << " MAX " << Maximum(colonne) << '\n';
}

}  // namespace

int main() {
    long long n = 0;
    std::cin >> n;

    std::vector<long long> gpu;
    std::vector<long long> cpu;
    std::vector<long long> ordres;
    std::vector<long long> elimines;
    std::vector<long long> lots;
    for (long long i = 0; i < n; ++i) {
        long long g = 0;
        long long c = 0;
        long long o = 0;
        long long e = 0;
        long long l = 0;
        if (!(std::cin >> g >> c >> o >> e >> l)) {
            break;
        }
        gpu.push_back(g);
        cpu.push_back(c);
        ordres.push_back(o);
        elimines.push_back(e);
        lots.push_back(l);
    }

    if (gpu.empty()) {
        std::cout << "AUCUNE MESURE" << '\n';
        return 0;
    }

    Afficher("GPU", gpu);
    Afficher("CPU", cpu);
    Afficher("ORDRES", ordres);
    Afficher("ELIMINES", elimines);
    Afficher("LOTS", lots);

    // On compare les medianes des deux temps, pas leurs maximums.
    const long long mediane_gpu = Mediane(gpu);
    const long long mediane_cpu = Mediane(cpu);
    if (mediane_gpu > mediane_cpu) {
        std::cout << "LIMITE CARTE" << '\n';
    } else if (mediane_gpu < mediane_cpu) {
        std::cout << "LIMITE PROCESSEUR" << '\n';
    } else {
        std::cout << "LIMITE EGALITE" << '\n';
    }
    return 0;
}
