// La table des tailles : combien de pixels de casque couvre une lettre, et
// peut-on la lire ?
//
// Entree : "L C" (L pixels sur C degres), N, puis N lignes "h d" (mm).
// Sortie : "h d p VERDICT m" par lettre, puis LISIBLES k SUR N.

#include <cmath>
#include <cstdio>
#include <iostream>

int main() {
    long long l = 0;
    long long c = 1;
    long long n = 0;
    std::cin >> l >> c >> n;

    const double pi = 3.14159265358979323846;
    const double densite = static_cast<double>(l) / static_cast<double>(c);  // pixels par degre

    // La hauteur minimale couvre exactement 20 pixels : A = 20 / D degres.
    const double angle_minimal = 20.0 / densite;

    long long lisibles = 0;
    for (long long i = 0; i < n; ++i) {
        long long h = 0;
        long long d = 0;
        if (!(std::cin >> h >> d)) {
            break;
        }
        const double hauteur = static_cast<double>(h);
        const double distance = static_cast<double>(d);

        // atan rend des radians : on convertit en degres avant de multiplier par D.
        const double angle = 2.0 * std::atan(hauteur / (2.0 * distance)) * 180.0 / pi;
        const double pixels = angle * densite;

        const char* verdict = "LISIBLE";  // le verdict se juge sur la valeur non arrondie
        if (pixels < 12.0) {
            verdict = "ILLISIBLE";
        } else if (pixels < 20.0) {
            verdict = "PENIBLE";
        } else {
            ++lisibles;
        }

        // tan travaille en radians.
        const double minimale = 2.0 * distance * std::tan(angle_minimal * pi / 180.0 / 2.0);
        std::printf("%lld %lld %.1f %s %lld\n", h, d, pixels, verdict,
                    static_cast<long long>(std::ceil(minimale)));
    }

    std::printf("LISIBLES %lld SUR %lld\n", lisibles, n);
    return 0;
}
