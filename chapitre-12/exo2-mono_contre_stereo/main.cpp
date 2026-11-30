// Mono contre stereo : ne doubler que ce qui depend du point de vue.
//
// Entree : N, puis N lignes "nom cout P" (cout pour un oeil en microsecondes,
//          P = V si la tache depend du point de vue, U si elle est unique).
// Sortie : MONO, STEREO, RAPPORT, NAIF, ECONOMIE, DOUBLENT.

#include <iostream>
#include <string>
#include <vector>

int main() {
    long long n = 0;
    std::cin >> n;

    long long mono = 0;
    long long stereo = 0;
    std::vector<std::string> doublent;

    for (long long i = 0; i < n; ++i) {
        std::string nom;
        long long cout_un_oeil = 0;
        std::string point_de_vue;
        if (!(std::cin >> nom >> cout_un_oeil >> point_de_vue)) {
            break;
        }
        mono += cout_un_oeil;
        if (point_de_vue == "V") {
            stereo += 2 * cout_un_oeil;  // une fois par oeil
            doublent.push_back(nom);     // meme si elle ne coute rien
        } else {
            stereo += cout_un_oeil;  // une seule fois par trame
        }
    }

    const long long naif = 2 * mono;  // toute la trame dans la boucle des yeux
    const long long economie = naif - stereo;

    std::cout << "MONO " << mono << '\n';
    std::cout << "STEREO " << stereo << '\n';
    if (mono == 0) {
        std::cout << "RAPPORT AUCUN" << '\n';
    } else {
        std::cout << "RAPPORT " << (stereo * 100) / mono << '\n';  // tronque
    }
    std::cout << "NAIF " << naif << '\n';
    std::cout << "ECONOMIE " << economie << '\n';

    std::cout << "DOUBLENT";
    if (doublent.empty()) {
        std::cout << " AUCUN";
    }
    for (const std::string& nom : doublent) {
        std::cout << ' ' << nom;
    }
    std::cout << '\n';
    return 0;
}
