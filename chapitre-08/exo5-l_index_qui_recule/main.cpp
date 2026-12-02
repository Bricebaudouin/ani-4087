// L'index qui recule : l'index de la derniere image relachee, compare a deux
// ecritures plus courtes qui paraissent justes.
//
// Entree : N puis N lignes "n r" (nombre d'images, nombre de liberations).
// Sortie : "n r prochaine juste signe nonsigne" ou "n r REFUSEE", puis bilan.

#include <cstdint>
#include <iostream>

int main() {
    long long n_lignes = 0;
    std::cin >> n_lignes;

    long long refusees = 0;
    long long faux_signe = 0;
    long long faux_non_signe = 0;

    for (long long i = 0; i < n_lignes; ++i) {
        long long n = 0;
        long long r = 0;  // peut depasser un milliard : 64 bits
        if (!(std::cin >> n >> r)) {
            break;
        }
        if (n == 0 || n > 4) {
            std::cout << n << ' ' << r << " REFUSEE" << '\n';
            ++refusees;
            continue;
        }

        const long long prochaine = r % n;

        // L'ecriture du moteur : on ajoute n avant le modulo, jamais de negatif.
        const long long juste = (prochaine + n - 1) % n;

        // Ecriture signee : -1 % 3 vaut -1 en C++.
        const int signe = (static_cast<int>(prochaine) - 1) % static_cast<int>(n);

        // Ecriture non signee : 0 - 1 vaut 4294967295.
        const std::uint32_t non_signe =
            (static_cast<std::uint32_t>(prochaine) - 1u) % static_cast<std::uint32_t>(n);

        std::cout << n << ' ' << r << ' ' << prochaine << ' ' << juste << ' ' << signe << ' '
                  << non_signe << '\n';

        if (static_cast<long long>(signe) != juste) {
            ++faux_signe;
        }
        if (static_cast<long long>(non_signe) != juste) {
            ++faux_non_signe;
        }
    }

    std::cout << "REFUSEES " << refusees << '\n';
    std::cout << "FAUX SIGNE " << faux_signe << '\n';
    std::cout << "FAUX NON SIGNE " << faux_non_signe << '\n';
    return 0;
}
