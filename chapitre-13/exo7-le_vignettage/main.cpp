// Le vignettage : fermer et rouvrir un vignettage peu a peu, image par image,
// selon la vitesse de l'utilisateur.
//
// Entree : "vmax F Pf Po hz N" puis N vitesses (mm/s).
// Sortie : "i cible c" par image, puis FERMETURE, OUVERTURE et MAX.

#include <iostream>

namespace {

// Nombre d'images pour passer de 0 a F avec un pas par image : arrondi superieur.
long long ImagesPour(long long fermeture, long long pas) {
    return (fermeture + pas - 1) / pas;
}

}  // namespace

int main() {
    long long vmax = 1;
    long long fermeture_max = 0;
    long long gain = 1;
    long long perte = 1;
    long long hz = 1;
    long long n = 0;
    std::cin >> vmax >> fermeture_max >> gain >> perte >> hz >> n;

    long long c = 0;
    long long maximum = 0;
    long long assombries = 0;

    for (long long i = 1; i <= n; ++i) {
        long long vitesse = 0;
        if (!(std::cin >> vitesse)) {
            break;
        }
        if (vitesse > vmax) {
            vitesse = vmax;  // au-dela de vmax, ca compte comme vmax
        }
        const long long cible = fermeture_max * vitesse / vmax;  // tronquee

        // Jamais d'un coup : on limite ce que la fermeture gagne ou perd par image.
        if (cible > c) {
            c += gain;
            if (c > cible) {
                c = cible;
            }
        } else if (cible < c) {
            c -= perte;
            if (c < cible) {
                c = cible;
            }
        }

        if (c > maximum) {
            maximum = c;
        }
        if (c > 0) {
            ++assombries;
        }
        std::cout << i << ' ' << cible << ' ' << c << '\n';
    }

    const long long images_fermeture = ImagesPour(fermeture_max, gain);
    const long long images_ouverture = ImagesPour(fermeture_max, perte);
    std::cout << "FERMETURE " << images_fermeture << " IMAGES " << images_fermeture * 1000 / hz
              << " MS" << '\n';
    std::cout << "OUVERTURE " << images_ouverture << " IMAGES " << images_ouverture * 1000 / hz
              << " MS" << '\n';
    std::cout << "MAX " << maximum << " IMAGES_ASSOMBRIES " << assombries << '\n';
    return 0;
}
