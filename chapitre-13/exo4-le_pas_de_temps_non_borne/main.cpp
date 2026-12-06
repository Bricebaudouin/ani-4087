// Le pas de temps non borne : la distance parcourue au manche, avec et sans
// borne sur le pas de temps.
//
// Entree : "v B D", "t0 N", puis N lignes "t p".
// Sortie : SANS_BORNE, AVEC_BORNE et REMPLACES (en micrometres).

#include <cstdlib>
#include <iostream>

namespace {

struct Bilan {
    long long distance = 0;
    long long saut = 0;
    long long image = 0;  // 0 : aucune
};

void Ajouter(Bilan& bilan, long long deplacement, long long numero) {
    bilan.distance += deplacement;
    const long long absolu = std::llabs(deplacement);
    if (absolu > bilan.saut) {  // la premiere image qui atteint le maximum est gardee
        bilan.saut = absolu;
        bilan.image = numero;
    }
}

void Afficher(const char* nom, const Bilan& bilan) {
    std::cout << nom << " DISTANCE " << bilan.distance << " SAUT " << bilan.saut << " IMAGE ";
    if (bilan.saut == 0) {
        std::cout << "AUCUNE";
    } else {
        std::cout << bilan.image;
    }
    std::cout << '\n';
}

}  // namespace

int main() {
    long long v = 0;
    long long borne = 0;
    long long remplacement = 0;
    long long t0 = 0;
    long long n = 0;
    std::cin >> v >> borne >> remplacement >> t0 >> n;
    if (n <= 0) {
        std::cout << "AUCUNE IMAGE" << '\n';
        return 0;
    }

    Bilan sans;
    Bilan avec;
    long long remplaces = 0;
    long long precedent = t0;  // le premier pas se calcule depuis t0

    for (long long i = 1; i <= n; ++i) {
        long long t = 0;
        long long p = 0;
        if (!(std::cin >> t >> p)) {
            break;
        }
        const long long pas = t - precedent;
        precedent = t;

        // Avec borne : un pas negatif ou plus grand que B est remplace par D.
        // Un pas egal a B, ou nul, est garde.
        long long pas_borne = pas;
        if (pas < 0 || pas > borne) {
            pas_borne = remplacement;
            ++remplaces;  // compte meme si le manche est lache
        }

        // mm/s x ms = micrometres.
        Ajouter(sans, v * pas * p, i);
        Ajouter(avec, v * pas_borne * p, i);
    }

    Afficher("SANS_BORNE", sans);
    Afficher("AVEC_BORNE", avec);
    std::cout << "REMPLACES " << remplaces << '\n';
    return 0;
}
