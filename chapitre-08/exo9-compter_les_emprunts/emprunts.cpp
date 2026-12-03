// Compter les emprunts : emprunts reussis, refuses et liberations d'une
// boucle de rendu, et le chemin qui oublie de rendre l'image.
//
// Entree : "n N" puis N mots, un par trame : normal, sortie ou double.
// Sortie : une ligne par trame, puis REUSSIES, REFUSEES, LIBERATIONS, ECART
//          et PREMIERE FUITE.

#include <iostream>
#include <string>

int main() {
    long long n = 1;
    long long trames = 0;
    std::cin >> n >> trames;
    if (n < 1) {
        n = 1;
    }

    long long prochaine = 0;
    bool empruntee = false;
    long long reussies = 0;
    long long refusees = 0;
    long long liberations = 0;
    long long premiere_fuite = 0;  // 0 : aucune

    for (long long t = 1; t <= trames; ++t) {
        std::string chemin;
        if (!(std::cin >> chemin)) {
            break;
        }

        // Chaque trame commence par un emprunt.
        if (empruntee) {
            ++refusees;
            std::cout << t << " BLOQUEE" << '\n';  // elle n'a rien emprunte : rien a rendre
            continue;
        }
        empruntee = true;
        ++reussies;

        if (chemin == "sortie") {
            // Sortie anticipee : l'image n'est jamais rendue.
            if (premiere_fuite == 0) {
                premiere_fuite = t;
            }
            std::cout << t << " FUITE" << '\n';
            continue;
        }

        if (chemin == "double") {
            ++refusees;  // le second emprunt est refuse, mais il se compte
            std::cout << t << " DOUBLE" << '\n';
        } else {
            std::cout << t << " OK" << '\n';
        }
        empruntee = false;  // ReleaseImage
        prochaine = (prochaine + 1) % n;
        ++liberations;
    }

    std::cout << "REUSSIES " << reussies << '\n';
    std::cout << "REFUSEES " << refusees << '\n';
    std::cout << "LIBERATIONS " << liberations << '\n';
    std::cout << "ECART " << (reussies - liberations) << '\n';
    if (premiere_fuite == 0) {
        std::cout << "PREMIERE FUITE AUCUNE" << '\n';
    } else {
        std::cout << "PREMIERE FUITE " << premiere_fuite << '\n';
    }
    return 0;
}
