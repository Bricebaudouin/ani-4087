// Le decalage de monde : deplacer un utilisateur au manche, image par image,
// sans jamais ecrire dans la pose de sa tete.
//
// Entree : "v dz", N, puis N lignes "lacet tangage sx sy dt".
// Sortie : "i x z ETAT" par image, puis DISTANCE d (ou AUCUNE IMAGE).

#include <cmath>
#include <iostream>

int main() {
    long long v = 0;
    long long dz = 0;
    long long n = 0;
    std::cin >> v >> dz >> n;
    if (n <= 0) {
        std::cout << "AUCUNE IMAGE" << '\n';
        return 0;
    }

    const double pi = 3.14159265358979323846;
    double decalage_x = 0.0;  // le decalage reste en double : on n'arrondit qu'a l'affichage
    double decalage_z = 0.0;
    double distance = 0.0;

    for (long long i = 1; i <= n; ++i) {
        long long lacet = 0;
        long long tangage = 0;
        long long sx = 0;
        long long sy = 0;
        long long dt = 0;
        if (!(std::cin >> lacet >> tangage >> sx >> sy >> dt)) {
            break;
        }

        const char* etat = "MARCHE";
        const long long carre = sx * sx + sy * sy;
        if (carre < dz * dz) {
            etat = "ZONE_MORTE";  // on compare les carres, en entiers
        } else {
            const double yaw = static_cast<double>(lacet) * pi / 180.0;
            const double pitch = static_cast<double>(tangage) * pi / 180.0;

            // L'avant du regard, aplati : on laisse de cote sa composante verticale.
            double fx = -std::sin(yaw) * std::cos(pitch);
            double fz = -std::cos(yaw) * std::cos(pitch);
            const double longueur = std::sqrt(fx * fx + fz * fz);
            if (longueur <= 0.0001) {
                etat = "VERTICAL";  // garde-fou : jamais de division par presque zero
            } else {
                fx /= longueur;  // renormalisation
                fz /= longueur;
                const double rx = -fz;  // la droite, dans le plan du sol
                const double rz = fx;

                // Zone morte retiree, pas seuillee : la vitesse repart de zero.
                const double a = std::sqrt(static_cast<double>(carre)) / 1000.0;
                const double m = static_cast<double>(dz) / 1000.0;
                const double u = (a - m) / (1.0 - m);
                const double pas = static_cast<double>(v) * u * static_cast<double>(dt) / 1000.0;

                const double nx = static_cast<double>(sx) / (1000.0 * a);
                const double ny = static_cast<double>(sy) / (1000.0 * a);
                const double px = (fx * ny + rx * nx) * pas;
                const double pz = (fz * ny + rz * nx) * pas;

                decalage_x += px;
                decalage_z += pz;
                distance += std::sqrt(px * px + pz * pz);
            }
        }

        std::cout << i << ' ' << std::llround(decalage_x) << ' ' << std::llround(decalage_z)
                  << ' ' << etat << '\n';
    }

    std::cout << "DISTANCE " << std::llround(distance) << '\n';
    return 0;
}
