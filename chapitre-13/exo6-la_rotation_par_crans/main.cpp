// La rotation par crans : un axe de manche devient des crans, avec un
// armement qui empeche de repeter le cran.
//
// Entree : "S C", N, puis N axes en milliemes.
// Sortie : "i pivot lacet" par image, puis CRANS et SANS_ARMEMENT.

#include <cstdlib>
#include <iostream>

int main() {
    long long seuil = 0;
    long long cran = 0;
    long long n = 0;
    std::cin >> seuil >> cran >> n;
    if (n <= 0) {
        std::cout << "AUCUNE IMAGE" << '\n';
        return 0;
    }

    bool arme = false;
    long long cumul = 0;
    long long crans = 0;
    long long sans_armement = 0;

    for (long long i = 1; i <= n; ++i) {
        long long a = 0;
        if (!(std::cin >> a)) {
            break;
        }
        const long long absolu = std::llabs(a);
        long long pivot = 0;

        if (absolu > seuil) {
            ++sans_armement;  // un programme sans armement tournerait a chaque image
        }

        if (!arme && absolu > seuil) {
            pivot = (a > 0) ? cran : -cran;
            arme = true;
        } else if (arme && 2 * absolu < seuil) {
            arme = false;  // il faut relacher sous la moitie du seuil
        }

        if (pivot != 0) {
            ++crans;
        }
        cumul += pivot;
        const long long lacet = ((cumul % 360) + 360) % 360;
        std::cout << i << ' ' << pivot << ' ' << lacet << '\n';
    }

    std::cout << "CRANS " << crans << " SANS_ARMEMENT " << sans_armement << '\n';
    return 0;
}
