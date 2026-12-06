// Le premier essai : relire le journal d'un essai de confort, trouver le
// moment ou l'observateur aurait du arreter, et mesurer le conflit cumule.
//
// Entree : "T N" puis N lignes "t TYPE genre" (MOUVEMENT ou SIGNE), triees.
// Sortie : SEGMENT par segment, PREMIER_SIGNE, ARRET, CONFLIT, DE_TROP.

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Mouvement {
    long long debut;
    std::string genre;
};

const char* Risque(const std::string& genre) {
    if (genre == "ACCELERE" || genre == "VERTICAL") {
        return "FORT";
    }
    if (genre == "ROTATION" || genre == "SUBI") {
        return "TRES_FORT";
    }
    if (genre == "CONSTANTE") {
        return "FAIBLE";
    }
    return "NUL";  // TETE et MARCHE : tourner la tete soi-meme, marcher
}

}  // namespace

int main() {
    long long duree = 0;
    long long n = 0;
    std::cin >> duree >> n;

    std::vector<Mouvement> mouvements;
    bool a_un_signe = false;
    long long premier_signe = 0;
    std::string genre_du_signe;

    for (long long i = 0; i < n; ++i) {
        long long t = 0;
        std::string type;
        std::string genre;
        if (!(std::cin >> t >> type >> genre)) {
            break;
        }
        if (type == "MOUVEMENT") {
            mouvements.push_back({t, genre});
        } else if (type == "SIGNE" && !a_un_signe) {
            a_un_signe = true;  // le premier signe de l'observateur
            premier_signe = t;
            genre_du_signe = genre;
        }
    }

    // Un segment dure jusqu'au mouvement suivant, ou jusqu'a T.
    const long long arret = a_un_signe ? premier_signe : duree;
    long long conflit = 0;
    if (mouvements.empty()) {
        std::cout << "SEGMENT AUCUN" << '\n';
    }
    for (std::size_t i = 0; i < mouvements.size(); ++i) {
        const long long debut = mouvements[i].debut;
        const long long fin = (i + 1 < mouvements.size()) ? mouvements[i + 1].debut : duree;
        const std::string risque = Risque(mouvements[i].genre);
        std::cout << "SEGMENT " << debut << ' ' << fin << ' ' << mouvements[i].genre << ' '
                  << risque << '\n';

        // Les secondes en segment FORT ou TRES_FORT, avant l'arret.
        if (risque == "FORT" || risque == "TRES_FORT") {
            const long long jusqu_a = std::min(fin, arret);
            if (jusqu_a > debut) {
                conflit += jusqu_a - debut;
            }
        }
    }

    if (a_un_signe) {
        std::cout << "PREMIER_SIGNE " << premier_signe << ' ' << genre_du_signe << '\n';
    } else {
        std::cout << "PREMIER_SIGNE AUCUN" << '\n';
    }
    std::cout << "ARRET " << arret << '\n';
    std::cout << "CONFLIT " << conflit << '\n';
    std::cout << "DE_TROP " << (duree - arret) << '\n';
    return 0;
}
