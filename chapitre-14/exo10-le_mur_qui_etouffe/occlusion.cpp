// Le mur qui etouffe : occlusion d'une source derriere un mur perce d'une
// porte, avec un rayon puis avec trois.
//
// Entree : "e sx sz", W murs "x1 z1 x2 z2", N positions "lx lz" (cm).
// Sortie : "i UN b1 v1 c1 TROIS b3 v3 c3" par position, puis SAUT_MAX.

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>

namespace {

struct Point {
    long long x;
    long long z;
};

struct Segment {
    Point a;
    Point b;
};

long long Croix(const Point& a, const Point& b, const Point& c) {
    return (b.x - a.x) * (c.z - a.z) - (b.z - a.z) * (c.x - a.x);
}

int Signe(long long v) {
    return (v > 0) - (v < 0);
}

// c est aligne avec le segment [a, b] : est-il entre ses bouts ?
bool DansLaBoite(const Point& a, const Point& b, const Point& c) {
    return std::min(a.x, b.x) <= c.x && c.x <= std::max(a.x, b.x) && std::min(a.z, b.z) <= c.z &&
           c.z <= std::max(a.z, b.z);
}

// Les segments se coupent ou se touchent, meme par un bout ou en etant alignes.
bool SeTouchent(const Segment& s, const Segment& t) {
    const int d1 = Signe(Croix(t.a, t.b, s.a));
    const int d2 = Signe(Croix(t.a, t.b, s.b));
    const int d3 = Signe(Croix(s.a, s.b, t.a));
    const int d4 = Signe(Croix(s.a, s.b, t.b));
    if (d1 * d2 < 0 && d3 * d4 < 0) {
        return true;
    }
    if (d1 == 0 && DansLaBoite(t.a, t.b, s.a)) {
        return true;
    }
    if (d2 == 0 && DansLaBoite(t.a, t.b, s.b)) {
        return true;
    }
    if (d3 == 0 && DansLaBoite(s.a, s.b, t.a)) {
        return true;
    }
    if (d4 == 0 && DansLaBoite(s.a, s.b, t.b)) {
        return true;
    }
    return false;
}

}  // namespace

int main() {
    long long ecart = 0;
    Point source = {0, 0};
    std::cin >> ecart >> source.x >> source.z;

    long long nombre_de_murs = 0;
    std::cin >> nombre_de_murs;
    std::vector<Segment> murs;
    for (long long i = 0; i < nombre_de_murs; ++i) {
        Segment mur = {{0, 0}, {0, 0}};
        if (!(std::cin >> mur.a.x >> mur.a.z >> mur.b.x >> mur.b.z)) {
            break;
        }
        murs.push_back(mur);
    }

    // Trois cibles : la source, puis la source decalee de e en x, puis en z.
    const Point cibles[3] = {source, {source.x + ecart, source.z}, {source.x, source.z + ecart}};

    long long n = 0;
    std::cin >> n;
    long long precedent_v1 = 0;
    long long precedent_v3 = 0;
    long long saut_un = 0;
    long long saut_trois = 0;

    for (long long i = 1; i <= n; ++i) {
        Point auditeur = {0, 0};
        if (!(std::cin >> auditeur.x >> auditeur.z)) {
            break;
        }

        long long bloques = 0;
        long long b1 = 0;
        for (int r = 0; r < 3; ++r) {
            const Segment rayon = {auditeur, cibles[r]};
            bool bloque = false;
            for (const Segment& mur : murs) {
                if (SeTouchent(rayon, mur)) {
                    bloque = true;
                    break;
                }
            }
            if (bloque) {
                ++bloques;
                if (r == 0) {
                    b1 = 1;
                }
            }
        }

        // En milliemes : le volume baisse de 70 %, la coupure de 90 % a un rayon.
        const long long v1 = 1000 - 700 * b1;
        const long long c1 = 1000 - 900 * b1;
        // A trois rayons : occlusion b3 / 3 pour le volume (arrondi au plus proche),
        // et 300 par rayon bloque pour la coupure.
        const long long v3 = (2 * (3000 - 700 * bloques) + 3) / 6;
        const long long c3 = 1000 - 300 * bloques;

        std::cout << i << " UN " << b1 << ' ' << v1 << ' ' << c1 << " TROIS " << bloques << ' '
                  << v3 << ' ' << c3 << '\n';

        if (i > 1) {
            saut_un = std::max(saut_un, std::llabs(v1 - precedent_v1));
            saut_trois = std::max(saut_trois, std::llabs(v3 - precedent_v3));
        }
        precedent_v1 = v1;
        precedent_v3 = v3;
    }

    std::cout << "SAUT_MAX UN " << saut_un << " TROIS " << saut_trois << '\n';
    return 0;
}
