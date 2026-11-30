// Le programme qui attend : la table de decision de la performance.
//
// Entree : "B R" (budget d'une image en microsecondes, nombre de series),
//          puis pour chaque serie "nom n" suivie de n lignes "g c i"
//          (temps carte, temps processeur, intervalle entre deux images).
// Sortie : une ligne par serie :
//          "nom GPU g CPU c INTERVALLE i CADENCE f verdict".

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

namespace {

// Mediane d'une colonne triee : la valeur a la place (n - 1) / 2,
// places comptees depuis 0. Une colonne vide donne 0.
long long Mediane(std::vector<long long> colonne) {
    if (colonne.empty()) {
        return 0;
    }
    std::sort(colonne.begin(), colonne.end());
    return colonne[(colonne.size() - 1) / 2];
}

// La table de decision : qui limite, ou si personne ne travaille.
const char* Verdict(long long gpu, long long cpu, long long intervalle, long long budget) {
    // Un temps est grand quand deux fois sa mediane depasse le budget.
    const bool gpu_grand = 2 * gpu > budget;
    const bool cpu_grand = 2 * cpu > budget;

    if (gpu_grand && cpu_grand) {
        return "LES_DEUX";
    }
    if (gpu_grand) {
        return "CARTE";
    }
    if (cpu_grand) {
        return "PROCESSEUR";
    }
    // Deux temps faibles : si l'intervalle depasse quand meme le budget,
    // le programme attend (synchronisation verticale, verrou de cadence...).
    if (intervalle > budget) {
        return "ATTENTE";
    }
    return "DANS_LE_BUDGET";
}

}  // namespace

int main() {
    long long budget = 0;
    long long series = 0;
    std::cin >> budget >> series;

    if (series <= 0) {
        std::cout << "AUCUNE MESURE" << '\n';
        return 0;
    }

    for (long long s = 0; s < series; ++s) {
        std::string nom;
        long long n = 0;
        if (!(std::cin >> nom >> n)) {
            break;
        }

        std::vector<long long> gpu;
        std::vector<long long> cpu;
        std::vector<long long> intervalle;
        for (long long k = 0; k < n; ++k) {
            long long g = 0;
            long long c = 0;
            long long i = 0;
            if (!(std::cin >> g >> c >> i)) {
                break;
            }
            gpu.push_back(g);
            cpu.push_back(c);
            intervalle.push_back(i);
        }

        const long long mediane_gpu = Mediane(gpu);
        const long long mediane_cpu = Mediane(cpu);
        const long long mediane_intervalle = Mediane(intervalle);

        // La cadence vient de l'intervalle entre deux images, pas des temps
        // de travail : 1000000 / i, tronquee.
        const long long cadence = (mediane_intervalle > 0) ? 1000000 / mediane_intervalle : 0;

        std::cout << nom << " GPU " << mediane_gpu << " CPU " << mediane_cpu << " INTERVALLE "
                  << mediane_intervalle << " CADENCE " << cadence << ' '
                  << Verdict(mediane_gpu, mediane_cpu, mediane_intervalle, budget) << '\n';
    }
    return 0;
}
