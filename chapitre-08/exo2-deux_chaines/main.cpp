// Deux chaines : creer des chaines d'echange a partir de leur description,
// dire lesquelles sont refusees, et faire le bilan par oeil.
//
// Entree : N puis N lignes "largeur hauteur images oeil nom".
// Sortie : une ligne par chaine, puis six lignes de bilan.

#include <iostream>
#include <string>

int main() {
    long long n = 0;
    std::cin >> n;

    long long acceptees = 0;
    long long occupes = 0;
    long long gauche = 0;
    long long droit = 0;
    long long sans_nom = 0;

    for (long long i = 0; i < n; ++i) {
        long long largeur = 0;
        long long hauteur = 0;
        long long images = 0;
        long long oeil = 0;
        std::string nom;
        if (!(std::cin >> largeur >> hauteur >> images >> oeil >> nom)) {
            break;
        }
        const std::string affiche = (nom == "-") ? "SANS-NOM" : nom;

        if (largeur == 0 || hauteur == 0) {  // la taille se controle en premier
            std::cout << "REFUSEE " << affiche << " TAILLE" << '\n';
        } else if (images == 0 || images > 4) {
            std::cout << "REFUSEE " << affiche << " IMAGES" << '\n';
        } else {
            std::cout << "CHAINE " << affiche << ' ' << largeur << ' ' << hauteur << ' ' << images
                      << ' ' << (oeil == 0 ? "GAUCHE" : "DROIT") << '\n';
            ++acceptees;
            occupes += images;
            if (oeil == 0) {
                ++gauche;
            } else {
                ++droit;
            }
            if (nom == "-") {
                ++sans_nom;
            }
        }
    }

    std::cout << "ACCEPTEES " << acceptees << '\n';
    std::cout << "EMPLACEMENTS " << 4 * acceptees << '\n';  // tableau fixe de 4 par chaine
    std::cout << "OCCUPES " << occupes << '\n';
    std::cout << "GAUCHE " << gauche << '\n';
    std::cout << "DROIT " << droit << '\n';
    std::cout << "SANS NOM " << sans_nom << '\n';
    return 0;
}
