// L'interface en surface : transformer le rayon de la main en position de
// pointeur, en pixels, sur une interface posee dans le monde.
//
// Entree : "cx cy zp W H", "PX PY", R, puis R lignes "ox oy oz dx dy dz".
// Sortie : une ligne par rayon, puis TOUCHES k SUR R.

#include <cmath>
#include <iostream>

int main() {
    long long cx = 0;
    long long cy = 0;
    long long zp = 0;
    long long largeur = 1;
    long long hauteur = 1;
    long long px_largeur = 1;
    long long px_hauteur = 1;
    long long n = 0;
    std::cin >> cx >> cy >> zp >> largeur >> hauteur >> px_largeur >> px_hauteur >> n;

    long long touches = 0;
    for (long long i = 1; i <= n; ++i) {
        long long ox = 0;
        long long oy = 0;
        long long oz = 0;
        long long dx = 0;
        long long dy = 0;
        long long dz = 0;
        if (!(std::cin >> ox >> oy >> oz >> dx >> dy >> dz)) {
            break;
        }

        // Les trois refus, dans l'ordre, avant tout calcul.
        if (oz <= zp) {
            std::cout << i << " DOS" << '\n';
            continue;
        }
        if (dz == 0) {
            std::cout << i << " PARALLELE" << '\n';
            continue;
        }
        if (dz > 0) {
            std::cout << i << " OPPOSE" << '\n';
            continue;
        }

        // Le rayon touche le plan : t en nombre a virgule.
        const double t = static_cast<double>(zp - oz) / static_cast<double>(dz);
        const double x = static_cast<double>(ox) + t * static_cast<double>(dx);
        const double y = static_cast<double>(oy) + t * static_cast<double>(dy);

        const double gauche = static_cast<double>(cx) - static_cast<double>(largeur) / 2.0;
        const double haut = static_cast<double>(cy) + static_cast<double>(hauteur) / 2.0;
        const double u = (x - gauche) / static_cast<double>(largeur);  // 0 a gauche, 1 a droite
        const double v = (haut - y) / static_cast<double>(hauteur);    // 0 en haut, 1 en bas

        // Le bord droit et le bord bas sont exclus.
        if (u < 0.0 || u >= 1.0 || v < 0.0 || v >= 1.0) {
            std::cout << i << " HORS" << '\n';
            continue;
        }
        const long long colonne = static_cast<long long>(std::floor(u * static_cast<double>(px_largeur)));
        const long long ligne = static_cast<long long>(std::floor(v * static_cast<double>(px_hauteur)));
        std::cout << i << " PIXEL " << colonne << ' ' << ligne << '\n';
        ++touches;
    }

    std::cout << "TOUCHES " << touches << " SUR " << n << '\n';
    return 0;
}
