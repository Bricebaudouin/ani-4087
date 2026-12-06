// Les quatre fautes : les symptomes d'un deplacement ecrit naivement
// (avant et droite de l'orientation) pour plusieurs poses de la tete.
//
// Entree : "v N" puis N lignes "lacet tangage roulis" (degres entiers).
// Sortie : "i vy h ly symptomes" par pose, puis le bilan.

#include <cmath>
#include <iostream>

int main() {
    long long v = 0;
    long long n = 0;
    std::cin >> v >> n;
    if (n <= 0) {
        std::cout << "AUCUNE POSE" << '\n';
        return 0;
    }

    const double pi = 3.14159265358979323846;
    long long plonge = 0;
    long long monte = 0;
    long long lent = 0;
    long long roule = 0;
    long long garde = 0;

    for (long long i = 1; i <= n; ++i) {
        long long lacet = 0;
        long long tangage = 0;
        long long roulis = 0;
        if (!(std::cin >> lacet >> tangage >> roulis)) {
            break;
        }
        const double yaw = static_cast<double>(lacet) * pi / 180.0;
        const double pitch = static_cast<double>(tangage) * pi / 180.0;
        const double roll = static_cast<double>(roulis) * pi / 180.0;

        const double fx = -std::cos(pitch) * std::sin(yaw);
        const double fy = std::sin(pitch);
        const double fz = -std::cos(pitch) * std::cos(yaw);
        const double ry = std::sin(roll) * std::cos(pitch);

        const double plat = std::sqrt(fx * fx + fz * fz);  // longueur de l'avant aplati
        const double vitesse = static_cast<double>(v);
        const long long vy = std::llround(vitesse * fy);
        const long long h = std::llround(vitesse * plat);
        const long long ly = std::llround(vitesse * ry);

        // Le garde-fou se teste avant tout arrondi.
        const bool a_garde = (plat <= 0.0001);

        std::cout << i << ' ' << vy << ' ' << h << ' ' << ly;
        bool aucun = true;
        if (vy < 0) {
            std::cout << " PLONGE";
            ++plonge;
            aucun = false;
        }
        if (vy > 0) {
            std::cout << " MONTE";
            ++monte;
            aucun = false;
        }
        if (h < v) {
            std::cout << " LENT";
            ++lent;
            aucun = false;
        }
        if (ly != 0) {
            std::cout << " ROULE";
            ++roule;
            aucun = false;
        }
        if (a_garde) {
            std::cout << " GARDE";
            ++garde;
            aucun = false;
        }
        if (aucun) {
            std::cout << " AUCUNE";
        }
        std::cout << '\n';
    }

    std::cout << "PLONGE " << plonge << " MONTE " << monte << " LENT " << lent << " ROULE "
              << roule << " GARDE " << garde << '\n';
    return 0;
}
