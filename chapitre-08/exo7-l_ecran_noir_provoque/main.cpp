// L'ecran noir, provoque : ce que le compositeur affiche apres un
// redimensionnement quand la chaine n'a pas ete reenregistree.
//
// Entree : N puis N ordres : cible w h, chaine, enregistre, image.
// Sortie : des lignes au fil des ordres, puis AFFICHEES, NOIRES, PERIMEES.

#include <iostream>
#include <string>

int main() {
    long long n = 0;
    std::cin >> n;

    long long poignee_courante = 0;  // avant la premiere cible
    long long derniere_attribuee = 100;
    long long index_zero = 0;  // ce que la chaine a range a l'index 0
    long long numero_image = 0;
    long long affichees = 0;
    long long noires = 0;
    long long perimees = 0;

    for (long long i = 0; i < n; ++i) {
        std::string ordre;
        if (!(std::cin >> ordre)) {
            break;
        }
        if (ordre == "cible") {
            long long w = 0;
            long long h = 0;
            std::cin >> w >> h;
            ++derniere_attribuee;
            poignee_courante = derniere_attribuee;
            std::cout << "CIBLE " << poignee_courante << ' ' << w << ' ' << h << '\n';
        } else if (ordre == "chaine") {
            index_zero = 0;  // chaine neuve : tableau plein de zeros
        } else if (ordre == "enregistre") {
            index_zero = poignee_courante;
        } else if (ordre == "image") {
            ++numero_image;
            if (index_zero == 0) {
                std::cout << "IMAGE " << numero_image << " NOIR" << '\n';
                ++noires;
            } else if (index_zero == poignee_courante) {
                std::cout << "IMAGE " << numero_image << " AFFICHE " << index_zero << '\n';
                ++affichees;
            } else {
                std::cout << "IMAGE " << numero_image << " PERIMEE " << index_zero << '\n';
                ++perimees;
            }
        }
    }

    std::cout << "AFFICHEES " << affichees << '\n';
    std::cout << "NOIRES " << noires << '\n';
    std::cout << "PERIMEES " << perimees << '\n';
    return 0;
}
