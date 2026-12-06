// Le decalage applique a moitie : ce que voit l'utilisateur quand le decalage
// de monde est applique a tout, puis a la camera seule.
//
// Entree : N pas "dx dz", la tete "tx ty tz", M objets "nom type x y z".
// Sortie : DECALAGE, une ligne par objet, puis DECROCHES.

#include <iostream>
#include <string>
#include <vector>

int main() {
    long long n = 0;
    std::cin >> n;
    long long ox = 0;
    long long oz = 0;
    for (long long i = 0; i < n; ++i) {
        long long dx = 0;
        long long dz = 0;
        std::cin >> dx >> dz;
        ox += dx;  // le decalage ne touche jamais la hauteur
        oz += dz;
    }

    long long tx = 0;
    long long ty = 0;
    long long tz = 0;
    std::cin >> tx >> ty >> tz;
    // Dans les deux versions, la camera est decalee.
    const long long camera_x = tx + ox;
    const long long camera_y = ty;
    const long long camera_z = tz + oz;

    long long m = 0;
    std::cin >> m;

    std::cout << "DECALAGE " << ox << ' ' << oz << '\n';
    if (m <= 0) {
        std::cout << "AUCUN OBJET" << '\n';
        return 0;
    }

    std::vector<std::string> decroches;
    for (long long i = 0; i < m; ++i) {
        std::string nom;
        std::string type;
        long long x = 0;
        long long y = 0;
        long long z = 0;
        if (!(std::cin >> nom >> type >> x >> y >> z)) {
            break;
        }

        // Version JUSTE : ce qui est suivi est decale. Le decor ne l'est jamais.
        const long long juste_x = (type == "S") ? x + ox : x;
        const long long juste_z = (type == "S") ? z + oz : z;
        // Version MOITIE : l'objet reste ou il etait.
        const long long moitie_x = x;
        const long long moitie_z = z;

        // Ce que voit l'utilisateur : la position moins celle de la camera.
        const long long jx = juste_x - camera_x;
        const long long jy = y - camera_y;
        const long long jz = juste_z - camera_z;
        const long long mx = moitie_x - camera_x;
        const long long my = y - camera_y;
        const long long mz = moitie_z - camera_z;

        std::cout << nom << " JUSTE " << jx << ' ' << jy << ' ' << jz << " MOITIE " << mx << ' '
                  << my << ' ' << mz << '\n';
        if (jx != mx || jy != my || jz != mz) {
            decroches.push_back(nom);
        }
    }

    std::cout << "DECROCHES";
    if (decroches.empty()) {
        std::cout << " AUCUN";
    }
    for (const std::string& nom : decroches) {
        std::cout << ' ' << nom;
    }
    std::cout << '\n';
    return 0;
}
