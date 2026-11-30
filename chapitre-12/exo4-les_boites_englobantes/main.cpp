// Les boites englobantes : elimination hors champ, boites justes ou oubliees.
//
// Entree : "F V", V lignes "cx cz k" (cameras), N, N lignes "x z hx hz".
// Sortie : deux lignes par vue (JUSTE puis OUBLI), ou AUCUNE VUE.

#include <array>
#include <cstddef>
#include <iostream>
#include <vector>

namespace {

struct Point {
    long long x;
    long long z;
};

struct Vue {
    long long cx;
    long long cz;
    int quarts;  // 0 : -z, 1 : +x, 2 : +z, 3 : -x
};

struct Objet {
    long long x;
    long long z;
    long long hx;
    long long hz;
};

// Apres cette rotation, la camera regarde vers -z.
Point Tourner(const Point& p, int quarts) {
    switch (quarts) {
        case 0:
            return {p.x, p.z};
        case 1:
            return {p.z, -p.x};
        case 2:
            return {-p.x, -p.z};
        default:
            return {-p.z, p.x};
    }
}

// Bords du champ : 0 droit, 1 gauche, 2 fond. Un coin pose exactement sur un
// bord est dedans (inegalites strictes).
bool Dehors(const Point& p, int bord, long long fond) {
    if (bord == 0) {
        return p.x + p.z > 0;
    }
    if (bord == 1) {
        return p.z - p.x > 0;
    }
    return p.z < -fond;
}

// Elimine seulement si les quatre coins sont dehors d'un MEME bord.
bool EstElimine(const std::array<Point, 4>& coins, long long fond) {
    for (int bord = 0; bord < 3; ++bord) {
        bool tous_dehors = true;
        for (const Point& coin : coins) {
            if (!Dehors(coin, bord, fond)) {
                tous_dehors = false;
                break;
            }
        }
        if (tous_dehors) {
            return true;
        }
    }
    return false;
}

// Compte les objets elimines avec la boite juste (centre du monde) ou
// oubliee (centre reste a l'origine : on a oublie d'ajouter la position).
long long CompterElimines(const Vue& vue, const std::vector<Objet>& objets, bool boite_juste,
                          long long fond) {
    long long elimines = 0;
    for (const Objet& objet : objets) {
        const long long centre_x = boite_juste ? objet.x : 0;
        const long long centre_z = boite_juste ? objet.z : 0;

        std::array<Point, 4> coins{};
        std::size_t i = 0;
        for (const long long signe_x : {-1LL, 1LL}) {
            for (const long long signe_z : {-1LL, 1LL}) {
                // On retranche la camera, puis on tourne.
                const Point relatif = {centre_x + signe_x * objet.hx - vue.cx,
                                       centre_z + signe_z * objet.hz - vue.cz};
                coins[i] = Tourner(relatif, vue.quarts);
                ++i;
            }
        }
        if (EstElimine(coins, fond)) {
            ++elimines;
        }
    }
    return elimines;
}

}  // namespace

int main() {
    long long fond = 0;
    long long nombre_de_vues = 0;
    std::cin >> fond >> nombre_de_vues;

    std::vector<Vue> vues;
    for (long long j = 0; j < nombre_de_vues; ++j) {
        Vue vue{0, 0, 0};
        long long k = 0;
        if (!(std::cin >> vue.cx >> vue.cz >> k)) {
            break;
        }
        vue.quarts = static_cast<int>(((k % 4) + 4) % 4);
        vues.push_back(vue);
    }

    long long n = 0;
    std::cin >> n;
    std::vector<Objet> objets;
    for (long long i = 0; i < n; ++i) {
        Objet objet{0, 0, 0, 0};
        if (!(std::cin >> objet.x >> objet.z >> objet.hx >> objet.hz)) {
            break;
        }
        objets.push_back(objet);
    }

    if (vues.empty()) {
        std::cout << "AUCUNE VUE" << '\n';
        return 0;
    }

    const long long total = static_cast<long long>(objets.size());
    for (std::size_t j = 0; j < vues.size(); ++j) {
        const long long juste = CompterElimines(vues[j], objets, true, fond);
        const long long oubli = CompterElimines(vues[j], objets, false, fond);
        std::cout << "VUE " << (j + 1) << " JUSTE ELIMINES " << juste << " DESSINES "
                  << (total - juste) << '\n';
        std::cout << "VUE " << (j + 1) << " OUBLI ELIMINES " << oubli << " DESSINES "
                  << (total - oubli) << '\n';
    }
    return 0;
}
