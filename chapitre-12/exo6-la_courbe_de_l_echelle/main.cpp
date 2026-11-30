// La courbe de l'echelle : taille d'image par oeil, temps de carte predit,
// et plus grande echelle qui tient dans le budget.
//
// Entree : "CASQUE W H" ou "SIM L H", puis "a b T", puis N echelles (en %).
// Sortie : RECOMMANDE w h, une ligne par echelle, puis MEILLEURE.

#include <iostream>
#include <string>

namespace {

constexpr long long kEchelleMin = 20;
constexpr long long kEchelleMax = 200;
constexpr long long kPlancher = 64;

long long Borner(long long echelle) {
    if (echelle < kEchelleMin) {
        return kEchelleMin;
    }
    if (echelle > kEchelleMax) {
        return kEchelleMax;
    }
    return echelle;
}

long long AuMoinsPlancher(long long valeur) {
    return valeur < kPlancher ? kPlancher : valeur;
}

}  // namespace

int main() {
    std::string type;
    long long premiere = 0;
    long long hauteur = 0;
    std::cin >> type >> premiere >> hauteur;

    // Un casque recommande W x H par oeil ; le simulateur, une moitie de
    // fenetre par oeil : L / 2 (tronque) sur H.
    const long long largeur_recommandee = (type == "SIM") ? premiere / 2 : premiere;

    long long a = 0;  // cout fixe d'une image (microsecondes)
    long long b = 0;  // cout d'un million de pixels par oeil
    long long budget = 0;
    std::cin >> a >> b >> budget;

    long long n = 0;
    std::cin >> n;

    std::cout << "RECOMMANDE " << largeur_recommandee << ' ' << hauteur << '\n';

    bool trouvee = false;
    long long meilleure = 0;
    for (long long i = 0; i < n; ++i) {
        long long demandee = 0;
        if (!(std::cin >> demandee)) {
            break;
        }
        const long long echelle = Borner(demandee);
        const long long largeur = AuMoinsPlancher(largeur_recommandee * echelle / 100);
        const long long haut = AuMoinsPlancher(hauteur * echelle / 100);
        const long long pixels = largeur * haut;

        // Division tronquee faite a la fin.
        const long long gpu = a + b * pixels / 1000000;
        const bool tient = gpu <= budget;

        std::cout << echelle << ' ' << largeur << ' ' << haut << ' ' << pixels << ' ' << gpu
                  << (tient ? " OK" : " TROP") << '\n';

        // La meilleure est la plus grande echelle qui tient, pas la derniere.
        if (tient && (!trouvee || echelle > meilleure)) {
            trouvee = true;
            meilleure = echelle;
        }
    }

    if (trouvee) {
        std::cout << "MEILLEURE " << meilleure << '\n';
    } else {
        std::cout << "MEILLEURE AUCUNE" << '\n';
    }
    return 0;
}
