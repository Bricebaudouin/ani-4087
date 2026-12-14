// Le panneau ancre au monde : d'ou se lit un panneau fixe au mur ?
//
// Entree : "L C", "px pz nx nz h", P, puis P lignes "x z" (yeux, vus de dessus).
// Sortie : une ligne par position, LISIBLE k SUR P, puis HAUTEUR_MIN.

#include <cmath>
#include <cstdio>
#include <iostream>

int main() {
    long long l = 0;
    long long c = 1;
    std::cin >> l >> c;
    long long px = 0;
    long long pz = 0;
    long long nx = 0;
    long long nz = 0;
    long long h = 0;
    std::cin >> px >> pz >> nx >> nz >> h;
    long long positions = 0;
    std::cin >> positions;

    const double pi = 3.14159265358979323846;
    const double densite = static_cast<double>(l) / static_cast<double>(c);
    const double angle_minimal = 20.0 / densite;

    long long lisibles = 0;
    bool a_une_distance = false;
    double distance_max = 0.0;  // la plus grande distance retenue, lisible ou non

    for (long long i = 1; i <= positions; ++i) {
        long long x = 0;
        long long z = 0;
        if (!(std::cin >> x >> z)) {
            break;
        }
        const long long vx = x - px;
        const long long vz = z - pz;

        // Derriere le panneau, ou dans son plan : produit scalaire negatif ou nul.
        if (vx * nx + vz * nz <= 0) {
            std::printf("%lld DOS\n", i);
            continue;
        }
        const long long carre = vx * vx + vz * vz;
        const double d = std::sqrt(static_cast<double>(carre));
        if (carre < 250000) {  // a moins de 500 mm : on compare les carres, en entiers
            std::printf("%lld %lld TROP_PRES\n", i, std::llround(d));
            continue;
        }

        const double angle = 2.0 * std::atan(static_cast<double>(h) / (2.0 * d)) * 180.0 / pi;
        const double pixels = angle * densite;
        const char* verdict = "LISIBLE";
        if (pixels < 12.0) {
            verdict = "ILLISIBLE";
        } else if (pixels < 20.0) {
            verdict = "PENIBLE";
        } else {
            ++lisibles;
        }
        std::printf("%lld %lld %.1f %s\n", i, std::llround(d), pixels, verdict);

        if (!a_une_distance || d > distance_max) {
            a_une_distance = true;
            distance_max = d;
        }
    }

    std::printf("LISIBLE %lld SUR %lld\n", lisibles, positions);
    if (!a_une_distance) {
        std::printf("HAUTEUR_MIN AUCUNE\n");
    } else {
        const double minimale = 2.0 * distance_max * std::tan(angle_minimal * pi / 180.0 / 2.0);
        std::printf("HAUTEUR_MIN %lld\n", static_cast<long long>(std::ceil(minimale)));
    }
    return 0;
}
