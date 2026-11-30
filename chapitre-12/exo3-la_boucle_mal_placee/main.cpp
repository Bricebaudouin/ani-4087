// La boucle mal placee : ou arrive un objet quand la mise a jour est dans
// la boucle des yeux ?
//
// Entree : "v dt T", puis N, puis N lignes "E D K".
// Sortie : ATTENDUE q, une ligne par boucle, puis FAUSSES f.
// Toutes les positions sont en micrometres (mm/s x ms).

#include <iostream>
#include <string>

int main() {
    long long v = 0;
    long long dt = 0;
    long long images = 0;
    std::cin >> v >> dt >> images;

    long long n = 0;
    std::cin >> n;

    std::cout << "ATTENDUE " << images * v * dt << '\n';

    long long fausses = 0;
    for (long long i = 1; i <= n; ++i) {
        long long yeux = 1;
        std::string place;
        long long diviseur = 1;
        if (!(std::cin >> yeux >> place >> diviseur)) {
            break;
        }

        // Dehors : une mise a jour par image. Dedans : une par oeil.
        const long long mises_a_jour = (place == "DEHORS") ? 1 : yeux;

        // Chaque mise a jour avance de v x dt / K : on divise a la fin,
        // sur le produit entier, tronque vers zero comme en C++.
        const long long position = (images * mises_a_jour * v * dt) / diviseur;

        // Le verdict juge la boucle (u contre K), pas ce qu'on voit.
        const char* verdict = "JUSTE";
        if (mises_a_jour > diviseur) {
            verdict = "TROP_VITE";
        } else if (mises_a_jour < diviseur) {
            verdict = "TROP_LENT";
        }
        if (mises_a_jour != diviseur) {
            ++fausses;
        }

        std::cout << i << " MAJ " << mises_a_jour << " POSITION " << position << ' ' << verdict
                  << '\n';
    }

    std::cout << "FAUSSES " << fausses << '\n';
    return 0;
}
