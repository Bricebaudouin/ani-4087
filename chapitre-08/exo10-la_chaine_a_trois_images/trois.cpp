// La chaine a trois images : quelle image chaque trame emploie, et combien de
// trames peignent une image que le compositeur lit encore.
//
// Entree : K puis K scenarios "n L T" (images, trames de lecture, trames).
// Sortie : "CIBLES n L" suivi des T images peintes, puis "CONFLITS n L k".

#include <iostream>

int main() {
    long long k = 0;
    std::cin >> k;

    for (long long s = 0; s < k; ++s) {
        long long n = 1;
        long long l = 0;
        long long t = 0;
        if (!(std::cin >> n >> l >> t)) {
            break;
        }
        if (n < 1) {
            n = 1;
        }

        // La trame u peint l'image (u - 1) % n, puis la soumet.
        std::cout << "CIBLES " << n << ' ' << l;
        for (long long u = 1; u <= t; ++u) {
            std::cout << ' ' << (u - 1) % n;
        }
        std::cout << '\n';

        // Conflit : l'image peinte a ete soumise par l'une des L trames
        // d'avant (u - 1 a u - L, numeros de 1 ou plus). Une trame ne compte
        // qu'une fois, meme avec plusieurs trames en cause.
        long long conflits = 0;
        for (long long u = 1; u <= t; ++u) {
            const long long image = (u - 1) % n;
            for (long long avant = u - 1; avant >= u - l && avant >= 1; --avant) {
                if ((avant - 1) % n == image) {
                    ++conflits;
                    break;
                }
            }
        }
        std::cout << "CONFLITS " << n << ' ' << l << ' ' << conflits << '\n';
    }
    return 0;
}
