// La teleportation : viser un point au sol avec un rayon, et y sauter au
// relachement de la gachette.
//
// Entree : L, "px pz", N, puis N lignes "g ox oy oz dx dy dz".
// Sortie : VISE / SAUT / ANNULE au fil des images, POSITION et SAUTS.

#include <iostream>

int main() {
    long long salle = 0;
    long long x = 0;
    long long z = 0;
    long long n = 0;
    std::cin >> salle >> x >> z >> n;

    bool tenue_avant = false;
    bool vise_valide = false;  // ce qu'on visait a la DERNIERE image tenue
    long long vise_x = 0;
    long long vise_z = 0;
    long long sauts = 0;

    for (long long i = 1; i <= n; ++i) {
        long long g = 0;
        long long ox = 0;
        long long oy = 0;
        long long oz = 0;
        long long dx = 0;
        long long dy = 0;
        long long dz = 0;
        if (!(std::cin >> g >> ox >> oy >> oz >> dx >> dy >> dz)) {
            break;
        }

        if (g == 1) {
            vise_valide = false;
            if (dy >= 0) {
                std::cout << i << " VISE HORS" << '\n';  // le rayon ne touche pas le sol
            } else {
                // Division a la fin, tronquee vers zero comme en C++.
                const long long px = ox + dx * oy / (-dy);
                const long long pz = oz + dz * oy / (-dy);
                if (px >= -salle && px <= salle && pz >= -salle && pz <= salle) {
                    vise_valide = true;  // un point sur le bord est valide
                    vise_x = px;
                    vise_z = pz;
                    std::cout << i << " VISE " << px << ' ' << pz << '\n';
                } else {
                    std::cout << i << " VISE HORS" << '\n';
                }
            }
        } else if (tenue_avant) {
            // Relachement : on saute seulement si le dernier point vise etait valide.
            if (vise_valide) {
                x = vise_x;
                z = vise_z;
                ++sauts;
                std::cout << i << " SAUT " << x << ' ' << z << '\n';
            } else {
                std::cout << i << " ANNULE" << '\n';
            }
        }
        tenue_avant = (g == 1);
    }

    std::cout << "POSITION " << x << ' ' << z << '\n';
    std::cout << "SAUTS " << sauts << '\n';
    return 0;
}
