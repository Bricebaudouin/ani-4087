
// Le decalage oublie : ce qu'entend un auditeur qui recoit le decalage de
// monde, compare a un auditeur qui ne le recoit pas.
//
// Entree : "sx sz" (source), N, puis N lignes "hx hz k mx mz".
// Sortie : "t AVEC dist cote SANS dist cote" par image, puis ECART_MAX.

#include <iostream>

namespace {

// Racine carree entiere, arrondie vers le bas.
long long RacineEntiere(long long n) {
    long long r = 0;
    while ((r + 1) * (r + 1) <= n) {
        // pas a pas serait trop lent pour de grandes valeurs : on avance par doublement
        long long pas = 1;
        while ((r + 2 * pas) * (r + 2 * pas) <= n) {
            pas *= 2;
        }
        r += pas;
    }
    return r;
}

struct Ecoute {
    long long distance;
    const char* cote;
};

Ecoute Ecouter(long long auditeur_x, long long auditeur_z, long long source_x, long long source_z,
               int quarts) {
    // La droite de la tete : (1, 0), (0, -1), (-1, 0) puis (0, 1).
    static const long long droite_x[4] = {1, 0, -1, 0};
    static const long long droite_z[4] = {0, -1, 0, 1};
    const long long vx = source_x - auditeur_x;
    const long long vz = source_z - auditeur_z;
    const long long r = vx * droite_x[quarts] + vz * droite_z[quarts];
    return {RacineEntiere(vx * vx + vz * vz), (r > 0) ? "DROITE" : (r < 0 ? "GAUCHE" : "AXE")};
}

}  // namespace

int main() {
    long long source_x = 0;
    long long source_z = 0;
    long long n = 0;
    std::cin >> source_x >> source_z >> n;

    long long decalage_x = 0;  // le decalage de monde, cumule
    long long decalage_z = 0;
    long long ecart_max = 0;

    for (long long t = 1; t <= n; ++t) {
        long long hx = 0;
        long long hz = 0;
        long long k = 0;
        long long mx = 0;
        long long mz = 0;
        if (!(std::cin >> hx >> hz >> k >> mx >> mz)) {
            break;
        }
        // Le deplacement s'ajoute au decalage avant tout autre calcul.
        decalage_x += mx;
        decalage_z += mz;
        const int quarts = static_cast<int>(((k % 4) + 4) % 4);

        const Ecoute avec = Ecouter(hx + decalage_x, hz + decalage_z, source_x, source_z, quarts);
        const Ecoute sans = Ecouter(hx, hz, source_x, source_z, quarts);  // l'oubli

        std::cout << t << " AVEC " << avec.distance << ' ' << avec.cote << " SANS "
                  << sans.distance << ' ' << sans.cote << '\n';

        long long ecart = avec.distance - sans.distance;
        if (ecart < 0) {
            ecart = -ecart;
        }
        if (ecart > ecart_max) {
            ecart_max = ecart;
        }
    }

    std::cout << "ECART_MAX " << ecart_max << '\n';
    return 0;
}
