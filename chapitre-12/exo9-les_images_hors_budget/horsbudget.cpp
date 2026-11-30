// Les images hors budget : mediane, maximum, depassements, histogramme, serie.
//
// Entree : "B L N" (budget, largeur de classe, nombre d'images), puis N
//          temps par image en microsecondes, sur une ou plusieurs lignes.
// Sortie : MOYENNE, MEDIANE, MAX, HORS_BUDGET, POUR_MILLE, HISTO ..., SERIE.

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <vector>

namespace {

// Division entiere vers le bas (le multiple de L juste inferieur ou egal).
long long DivisionBasse(long long valeur, long long diviseur) {
    long long quotient = valeur / diviseur;
    if (valeur % diviseur != 0 && valeur < 0) {
        --quotient;
    }
    return quotient;
}

}  // namespace

int main() {
    long long budget = 0;
    long long largeur = 1;
    long long n = 0;
    std::cin >> budget >> largeur >> n;
    if (largeur < 1) {
        largeur = 1;
    }

    std::vector<long long> temps;
    for (long long i = 0; i < n; ++i) {
        long long t = 0;
        if (!(std::cin >> t)) {
            break;
        }
        temps.push_back(t);
    }

    if (temps.empty()) {
        std::cout << "AUCUNE IMAGE" << '\n';
        return 0;
    }

    const long long nombre = static_cast<long long>(temps.size());
    std::vector<long long> tries = temps;
    std::sort(tries.begin(), tries.end());

    long long somme = 0;
    long long hors_budget = 0;
    for (const long long t : temps) {
        somme += t;
        if (t > budget) {  // une image egale au budget n'est pas hors budget
            ++hors_budget;
        }
    }

    std::cout << "MOYENNE " << somme / nombre << '\n';
    std::cout << "MEDIANE " << tries[(tries.size() - 1) / 2] << '\n';
    std::cout << "MAX " << tries.back() << '\n';
    std::cout << "HORS_BUDGET " << hors_budget << '\n';
    std::cout << "POUR_MILLE " << hors_budget * 1000 / nombre << '\n';

    // Histogramme : la premiere classe commence au multiple de L juste
    // inferieur ou egal au plus petit temps ; les classes vides s'affichent.
    const long long debut = DivisionBasse(tries.front(), largeur) * largeur;
    const std::size_t classes = static_cast<std::size_t>((tries.back() - debut) / largeur) + 1;
    std::vector<long long> comptes(classes, 0);
    for (const long long t : temps) {
        ++comptes[static_cast<std::size_t>((t - debut) / largeur)];
    }
    for (std::size_t i = 0; i < classes; ++i) {
        std::cout << "HISTO " << debut + static_cast<long long>(i) * largeur << ' ' << comptes[i]
                  << '\n';
    }

    // Plus longue suite d'images hors budget consecutives ; a longueur
    // egale, la premiere serie est gardee.
    long long meilleure_longueur = 0;
    long long meilleur_debut = 0;
    long long courante = 0;
    for (long long i = 0; i < nombre; ++i) {
        if (temps[static_cast<std::size_t>(i)] > budget) {
            ++courante;
            if (courante > meilleure_longueur) {
                meilleure_longueur = courante;
                meilleur_debut = i - courante + 2;  // numero compte a partir de 1
            }
        } else {
            courante = 0;
        }
    }
    if (meilleure_longueur == 0) {
        std::cout << "SERIE 0" << '\n';
    } else {
        std::cout << "SERIE " << meilleure_longueur << " DEBUT " << meilleur_debut << '\n';
    }
    return 0;
}
