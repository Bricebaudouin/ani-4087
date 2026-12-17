// L'interface qui fuit : un visiteur essaie de regarder un compteur, ancre
// au monde puis ancre a la tete.
//
// Entree : "A T K" (ecart de depart en degres, tolerance de lecture en
//          degres, nombre d'essais).
// Sortie : "t lacetM ecartM lacetT ecartT" pour t de 0 a K, puis
//          MONDE LU t (ou JAMAIS) et TETE LU t (ou JAMAIS).

#include <cstdlib>
#include <iostream>

namespace {

// Le pas vaut l'ecart divise par 2, tronque vers zero (7 / 2 donne 3 et
// -7 / 2 donne -3). Il ne vaut jamais 0 tant que l'ecart n'est pas nul :
// sinon le visiteur resterait bloque a un degre du compteur.
long long Pas(long long ecart) {
    long long pas = ecart / 2;
    if (pas == 0 && ecart != 0) {
        pas = (ecart > 0) ? 1 : -1;
    }
    return pas;
}

}  // namespace

int main() {
    long long depart = 0;
    long long tolerance = 0;
    long long essais = 0;
    std::cin >> depart >> tolerance >> essais;

    // Le lacet de la tete vaut 0 au depart, dans les deux simulations, et on ne
    // le ramene jamais entre 0 et 360.
    long long lacet_monde = 0;
    long long lacet_tete = 0;
    // Ancre au monde : A - lacet. Ancre a la tete : toujours A.
    long long ecart_monde = depart;
    long long ecart_tete = depart;

    bool monde_lu = false;
    long long monde_essai = 0;
    bool tete_lue = false;
    long long tete_essai = 0;

    for (long long t = 0; t <= essais; ++t) {
        if (t > 0) {  // l'essai 0 ne bouge rien
            // Le visiteur tourne la tete d'un pas tire de l'ecart qu'il voit,
            // puis on recalcule l'ecart.
            lacet_monde += Pas(ecart_monde);
            ecart_monde = depart - lacet_monde;

            lacet_tete += Pas(ecart_tete);
            ecart_tete = depart;  // le compteur suit la tete : l'ecart ne depend pas du lacet
        }

        std::cout << t << ' ' << lacet_monde << ' ' << ecart_monde << ' ' << lacet_tete << ' '
                  << ecart_tete << '\n';

        // Lecture au premier essai (0 compris) ou |ecart| <= T.
        if (!monde_lu && std::llabs(ecart_monde) <= tolerance) {
            monde_lu = true;
            monde_essai = t;
        }
        if (!tete_lue && std::llabs(ecart_tete) <= tolerance) {
            tete_lue = true;
            tete_essai = t;
        }
    }

    if (monde_lu) {
        std::cout << "MONDE LU " << monde_essai << '\n';
    } else {
        std::cout << "MONDE JAMAIS" << '\n';
    }
    if (tete_lue) {
        std::cout << "TETE LU " << tete_essai << '\n';
    } else {
        std::cout << "TETE JAMAIS" << '\n';
    }
    return 0;
}
