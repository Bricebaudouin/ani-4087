// La cible hors ecran : suivre la creation d'une cible, son branchement au
// rendu, et reperer la boucle qui se fige sans un message.
//
// Entree : "L H F N" puis N ordres : allume NOM, cible w h, vers k,
//          taille w h, image.
// Sortie : des lignes au fil des ordres, puis IMAGES n et ETAT e.

#include <iostream>
#include <string>
#include <vector>

namespace {

struct Taille {
    long long w;
    long long h;
};

}  // namespace

int main() {
    long long fenetre_l = 0;
    long long fenetre_h = 0;
    long long tampons = 1;
    long long n = 0;
    std::cin >> fenetre_l >> fenetre_h >> tampons >> n;
    if (tampons < 1) {
        tampons = 1;
    }

    bool offscreen = false;
    std::vector<Taille> cibles;  // la cible numero k est cibles[k - 1]
    long long courante = 0;      // 0 : la fenetre
    Taille zone = {fenetre_l, fenetre_h};
    std::vector<bool> pris(static_cast<std::size_t>(tampons), false);  // travail jamais termine
    long long numero_image = 0;
    long long images = 0;
    bool bloque = false;

    for (long long i = 0; i < n && !bloque; ++i) {
        std::string ordre;
        if (!(std::cin >> ordre)) {
            break;
        }
        if (ordre == "allume") {
            std::string nom;
            std::cin >> nom;
            if (nom == "OFFSCREEN") {
                offscreen = true;
            }
        } else if (ordre == "cible") {
            Taille t = {0, 0};
            std::cin >> t.w >> t.h;
            if (!offscreen) {
                std::cout << "CIBLE NULLE" << '\n';
            } else {
                cibles.push_back(t);
                std::cout << "CIBLE " << cibles.size() << ' ' << t.w << ' ' << t.h << '\n';
            }
        } else if (ordre == "vers") {
            long long k = 0;
            std::cin >> k;
            if (k == 0 || (k > 0 && k <= static_cast<long long>(cibles.size()))) {
                courante = k;
            } else {
                std::cout << "VERS REFUSE" << '\n';
            }
        } else if (ordre == "taille") {
            std::cin >> zone.w >> zone.h;
        } else if (ordre == "image") {
            ++numero_image;
            const std::size_t tampon = static_cast<std::size_t>((numero_image - 1) % tampons);
            if (pris[tampon]) {
                std::cout << "BLOQUE " << numero_image << '\n';
                bloque = true;
                break;
            }
            ++images;
            if (courante == 0) {
                std::cout << "IMAGE " << numero_image << " FENETRE" << '\n';
            } else {
                std::cout << "IMAGE " << numero_image << " CIBLE " << courante << '\n';
                // Une zone plus large OU plus haute que la cible : le travail
                // ne se termine jamais, le tampon reste pris pour toujours.
                const Taille cible = cibles[static_cast<std::size_t>(courante - 1)];
                if (zone.w > cible.w || zone.h > cible.h) {
                    pris[tampon] = true;
                }
            }
        }
    }

    std::cout << "IMAGES " << images << '\n';
    std::cout << "ETAT " << (bloque ? "BLOQUE" : "LIBRE") << '\n';
    return 0;
}
