// Le vecteur haut, oublie : de quel cote un auditeur entend une source, selon
// l'avant et le haut qu'on lui a donnes.
//
// Entree : N puis N lignes "fx fy fz ux uy uz sx sy sz".
// Sortie : "i COTE HAUT AVANT" par auditeur, puis INCOMPLETS k SUR N.

#include <iostream>

int main() {
    long long n = 0;
    std::cin >> n;

    long long incomplets = 0;
    for (long long i = 1; i <= n; ++i) {
        long long fx = 0, fy = 0, fz = 0;
        long long ux = 0, uy = 0, uz = 0;
        long long sx = 0, sy = 0, sz = 0;
        if (!(std::cin >> fx >> fy >> fz >> ux >> uy >> uz >> sx >> sy >> sz)) {
            break;
        }

        // La droite est le produit vectoriel avant x haut, dans cet ordre.
        const long long rx = fy * uz - fz * uy;
        const long long ry = fz * ux - fx * uz;
        const long long rz = fx * uy - fy * ux;
        const bool droite_nulle = (rx == 0 && ry == 0 && rz == 0);
        const bool haut_nul = (ux == 0 && uy == 0 && uz == 0);

        const char* cote = "SANS_DROITE";
        if (!droite_nulle) {  // la droite nulle se teste avant de chercher un cote
            const long long r = sx * rx + sy * ry + sz * rz;
            cote = (r > 0) ? "DROITE" : (r < 0 ? "GAUCHE" : "MILIEU");
        }

        const char* haut = "INCONNU";
        if (!haut_nul) {
            const long long u = sx * ux + sy * uy + sz * uz;
            haut = (u > 0) ? "DESSUS" : (u < 0 ? "DESSOUS" : "NIVEAU");
        }

        const long long f = sx * fx + sy * fy + sz * fz;
        const char* avant = (f > 0) ? "DEVANT" : (f < 0 ? "DERRIERE" : "TRAVERS");

        if (droite_nulle || haut_nul) {
            ++incomplets;  // un auditeur incomplet ne compte qu'une fois
        }
        std::cout << i << ' ' << cote << ' ' << haut << ' ' << avant << '\n';
    }

    std::cout << "INCOMPLETS " << incomplets << " SUR " << n << '\n';
    return 0;
}
