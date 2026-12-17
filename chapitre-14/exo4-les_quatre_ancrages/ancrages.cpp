// Les quatre ancrages : ou se trouve un panneau ancre au monde, au corps, a la
// main ou a la tete, et est-il dans la vue ?
//
// Entree : "mx mz bx bz tx tz ax az", N, puis N lignes "hx hz hk px pz pk".
// Tout est vu de dessus, en millimetres ; les lacets sont en quarts de tour.
// Sortie : quatre lignes par image (MONDE, CORPS, MAIN, TETE), puis VU ...

#include <iostream>

namespace {

struct Point {
    long long x;
    long long z;
};

// Lacet ramene entre 0 et 3 par le reste positif de la division par 4.
int Quarts(long long k) {
    return static_cast<int>(((k % 4) + 4) % 4);
}

// Un decalage local (a, b) tourne de k quarts de tour.
Point Tourner(const Point& decalage, int k) {
    switch (k) {
        case 0:
            return {decalage.x, decalage.z};
        case 1:
            return {decalage.z, -decalage.x};
        case 2:
            return {-decalage.x, -decalage.z};
        default:
            return {-decalage.z, decalage.x};
    }
}

// Le panneau est VU si F > 0 et |G| <= F (F : avant, G : droite).
bool EstVu(const Point& tete, int lacet_tete, const Point& panneau) {
    static const Point avant[4] = {{0, -1}, {-1, 0}, {0, 1}, {1, 0}};
    static const Point droite[4] = {{1, 0}, {0, -1}, {-1, 0}, {0, 1}};
    const long long vx = panneau.x - tete.x;
    const long long vz = panneau.z - tete.z;
    const long long f = vx * avant[lacet_tete].x + vz * avant[lacet_tete].z;
    const long long g = vx * droite[lacet_tete].x + vz * droite[lacet_tete].z;
    const long long absolu = (g < 0) ? -g : g;
    return f > 0 && absolu <= f;
}

void Afficher(long long t, const char* nom, const Point& position, bool vu) {
    std::cout << t << ' ' << nom << ' ' << position.x << ' ' << position.z << ' '
              << (vu ? "VU" : "HORS") << '\n';
}

}  // namespace

int main() {
    Point monde = {0, 0};
    Point corps = {0, 0};
    Point tete_locale = {0, 0};
    Point main_locale = {0, 0};
    std::cin >> monde.x >> monde.z >> corps.x >> corps.z >> tete_locale.x >> tete_locale.z >>
        main_locale.x >> main_locale.z;

    long long n = 0;
    std::cin >> n;

    long long vus_monde = 0;
    long long vus_corps = 0;
    long long vus_main = 0;
    long long vus_tete = 0;

    for (long long t = 1; t <= n; ++t) {
        Point tete = {0, 0};
        Point main_ = {0, 0};
        long long hk = 0;
        long long pk = 0;
        if (!(std::cin >> tete.x >> tete.z >> hk >> main_.x >> main_.z >> pk)) {
            break;
        }
        const int lacet_tete = Quarts(hk);
        const int lacet_main = Quarts(pk);

        // Monde : il ne bouge pas.
        const Point p_monde = monde;
        // Corps : il suit la position de la tete, jamais son lacet.
        const Point p_corps = {tete.x + corps.x, tete.z + corps.z};
        // Main : position de la main, plus le decalage tourne du lacet de la MAIN.
        const Point decalage_main = Tourner(main_locale, lacet_main);
        const Point p_main = {main_.x + decalage_main.x, main_.z + decalage_main.z};
        // Tete : position de la tete, plus le decalage tourne du lacet de la TETE.
        const Point decalage_tete = Tourner(tete_locale, lacet_tete);
        const Point p_tete = {tete.x + decalage_tete.x, tete.z + decalage_tete.z};

        const bool vu_monde = EstVu(tete, lacet_tete, p_monde);
        const bool vu_corps = EstVu(tete, lacet_tete, p_corps);
        const bool vu_main = EstVu(tete, lacet_tete, p_main);
        const bool vu_tete = EstVu(tete, lacet_tete, p_tete);

        Afficher(t, "MONDE", p_monde, vu_monde);
        Afficher(t, "CORPS", p_corps, vu_corps);
        Afficher(t, "MAIN", p_main, vu_main);
        Afficher(t, "TETE", p_tete, vu_tete);
        vus_monde += vu_monde ? 1 : 0;
        vus_corps += vu_corps ? 1 : 0;
        vus_main += vu_main ? 1 : 0;
        vus_tete += vu_tete ? 1 : 0;
    }

    std::cout << "VU MONDE " << vus_monde << " CORPS " << vus_corps << " MAIN " << vus_main
              << " TETE " << vus_tete << '\n';
    return 0;
}
