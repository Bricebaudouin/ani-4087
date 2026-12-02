// La discipline respectee : suivre les appels faits a une chaine d'echange
// et refuser ceux qui violent la discipline emprunter, dessiner, rendre,
// soumettre.
//
// Entree : "n N" puis N ordres : acquire, draw, release, submit.
// Sortie : une ligne par ordre, puis SOUMISES, REFUS et HORS EMPRUNT.

#include <iostream>
#include <string>

int main() {
    long long n = 1;
    long long nombre_d_ordres = 0;
    std::cin >> n >> nombre_d_ordres;
    if (n < 1) {
        n = 1;
    }

    long long prochaine = 0;
    bool empruntee = false;
    long long image_empruntee = 0;
    bool dessinee = false;            // l'image empruntee a recu un draw
    bool rendue_a_soumettre = false;  // une image a ete rendue depuis la derniere soumission
    bool derniere_rendue_vide = false;

    long long soumises = 0;
    long long refus = 0;
    long long hors_emprunt = 0;

    for (long long i = 0; i < nombre_d_ordres; ++i) {
        std::string ordre;
        if (!(std::cin >> ordre)) {
            break;
        }
        if (ordre == "acquire") {
            if (empruntee) {
                std::cout << "ACQUIRE REFUSE" << '\n';
                ++refus;
            } else {
                empruntee = true;
                image_empruntee = prochaine;
                dessinee = false;
                std::cout << "ACQUIRE " << image_empruntee << '\n';
            }
        } else if (ordre == "draw") {
            if (empruntee) {
                dessinee = true;
                std::cout << "DRAW " << image_empruntee << '\n';
            } else {
                std::cout << "DRAW HORS EMPRUNT" << '\n';
                ++hors_emprunt;
            }
        } else if (ordre == "release") {
            if (!empruntee) {
                std::cout << "RELEASE REFUSE" << '\n';
                ++refus;
            } else {
                prochaine = (prochaine + 1) % n;
                empruntee = false;
                rendue_a_soumettre = true;
                derniere_rendue_vide = !dessinee;
                std::cout << "RELEASE OK" << '\n';
            }
        } else if (ordre == "submit") {
            if (empruntee) {
                std::cout << "SUBMIT REFUSE EMPRUNTEE" << '\n';
                ++refus;
            } else if (!rendue_a_soumettre) {
                std::cout << "SUBMIT REFUSE RIEN" << '\n';
                ++refus;
            } else {
                // La derniere image relachee : on recule d un cran.
                const long long j = (prochaine + n - 1) % n;
                std::cout << "SUBMIT " << j << (derniere_rendue_vide ? " VIDE" : "") << '\n';
                ++soumises;
                rendue_a_soumettre = false;
            }
        }
    }

    std::cout << "SOUMISES " << soumises << '\n';
    std::cout << "REFUS " << refus << '\n';
    std::cout << "HORS EMPRUNT " << hors_emprunt << '\n';
    return 0;
}
