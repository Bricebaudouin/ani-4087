
// L'auditeur qui suit : ce qu'entendent les deux oreilles quand la tete tourne
// devant une source immobile.
//
// Entree : tete "hx hy hz", source "sx sy sz" (cm), SUIVIE ou FIGEE, N, puis
//          N lacets en degres.
// Sortie : "lacet g d COTE" par ligne, puis DIFFERENTES k.

#include <cmath>
#include <cstdio>
#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

int main() {
    long long hx = 0, hy = 0, hz = 0;
    long long sx = 0, sy = 0, sz = 0;
    std::string mode;
    long long n = 0;
    std::cin >> hx >> hy >> hz >> sx >> sy >> sz >> mode >> n;

    std::vector<long long> lacets;
    for (long long i = 0; i < n; ++i) {
        long long lacet = 0;
        if (!(std::cin >> lacet)) {
            break;
        }
        lacets.push_back(lacet);
    }

    const double pi = 3.14159265358979323846;
    // Positions en centimetres, distance en metres.
    const double vx = static_cast<double>(sx - hx) / 100.0;
    const double vy = static_cast<double>(sy - hy) / 100.0;
    const double vz = static_cast<double>(sz - hz) / 100.0;
    const double dist = std::sqrt(vx * vx + vy * vy + vz * vz);
    const bool meme_position = (sx == hx && sy == hy && sz == hz);
    const double attenuation = (dist > 1.0) ? 1.0 / dist : 1.0;  // plancher d'un metre

    std::set<std::pair<long long, long long>> couples;
    for (std::size_t i = 0; i < lacets.size(); ++i) {
        // En mode FIGEE, l'auditeur garde le premier lacet : l'orientation est oubliee.
        const long long utilise = (mode == "FIGEE") ? lacets.front() : lacets[i];
        const double angle = static_cast<double>(utilise) * pi / 180.0;

        double gauche = 1.0;
        double droite = 1.0;
        if (!meme_position) {
            // La hauteur vy compte dans dist, pas au numerateur.
            const double c = (vx * std::cos(angle) - vz * std::sin(angle)) / dist;
            gauche = attenuation * (1.0 - c) / 2.0;
            droite = attenuation * (1.0 + c) / 2.0;
        }

        const char* cote = "INCERTAIN";
        if (droite > 1.3 * gauche) {
            cote = "DROITE";
        } else if (gauche > 1.3 * droite) {
            cote = "GAUCHE";
        }

        const long long g_milli = std::llround(gauche * 1000.0);
        const long long d_milli = std::llround(droite * 1000.0);
        couples.insert({g_milli, d_milli});
        std::printf("%lld %lld.%03lld %lld.%03lld %s\n", lacets[i], g_milli / 1000, g_milli % 1000,
                    d_milli / 1000, d_milli % 1000, cote);
    }

    std::printf("DIFFERENTES %zu\n", couples.size());
    return 0;
}
