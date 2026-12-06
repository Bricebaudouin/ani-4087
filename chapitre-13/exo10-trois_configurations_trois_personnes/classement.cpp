// Trois configurations, trois personnes : classer des configurations de
// deplacement selon les notes de plusieurs personnes.
//
// Entree : "P C", les C noms de configurations, puis P lignes
//          "personne config note ..." dans l'ordre des essais.
// Sortie : un classement par personne, IDENTIQUES, MOYENNE, PASSAGE,
//          PREMIER_PARTOUT, SECOND_PARTOUT.

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <map>
#include <string>
#include <vector>

namespace {

struct Personne {
    std::string nom;
    std::vector<long long> notes;    // par configuration, dans l'ordre des noms
    std::vector<long long> passage;  // notes dans l'ordre des essais
    std::vector<std::size_t> rang;   // configurations, de la mieux a la moins bien notee
};

}  // namespace

int main() {
    long long p = 0;
    long long c = 0;
    std::cin >> p >> c;
    if (p <= 0) {
        std::cout << "AUCUNE PERSONNE" << '\n';
        return 0;
    }

    std::vector<std::string> noms(static_cast<std::size_t>(c));
    std::map<std::string, std::size_t> index;
    for (std::size_t j = 0; j < noms.size(); ++j) {
        std::cin >> noms[j];
        index[noms[j]] = j;
    }

    std::vector<Personne> personnes;
    for (long long i = 0; i < p; ++i) {
        Personne personne;
        if (!(std::cin >> personne.nom)) {
            break;
        }
        personne.notes.assign(noms.size(), 0);
        for (long long k = 0; k < c; ++k) {
            std::string configuration;
            long long note = 0;
            std::cin >> configuration >> note;
            personne.notes[index[configuration]] = note;
            personne.passage.push_back(note);
        }

        // Du mieux note au moins bien note ; a note egale, l'ordre de la ligne des noms.
        for (std::size_t j = 0; j < noms.size(); ++j) {
            personne.rang.push_back(j);
        }
        std::stable_sort(personne.rang.begin(), personne.rang.end(),
                         [&personne](std::size_t a, std::size_t b) {
                             return personne.notes[a] > personne.notes[b];
                         });
        personnes.push_back(personne);
    }

    for (const Personne& personne : personnes) {
        std::cout << personne.nom;
        for (const std::size_t j : personne.rang) {
            std::cout << ' ' << noms[j];
        }
        std::cout << '\n';
    }

    bool identiques = true;
    for (const Personne& personne : personnes) {
        if (personne.rang != personnes.front().rang) {
            identiques = false;
        }
    }
    std::cout << "IDENTIQUES " << (identiques ? "OUI" : "NON") << '\n';

    const long long nombre = static_cast<long long>(personnes.size());
    for (std::size_t j = 0; j < noms.size(); ++j) {
        long long somme = 0;
        for (const Personne& personne : personnes) {
            somme += personne.notes[j];
        }
        std::cout << "MOYENNE " << noms[j] << ' ' << somme * 10 / nombre << '\n';  // en dixiemes
    }
    for (std::size_t k = 0; k < noms.size(); ++k) {
        long long somme = 0;
        for (const Personne& personne : personnes) {
            somme += personne.passage[k];
        }
        std::cout << "PASSAGE " << (k + 1) << ' ' << somme * 10 / nombre << '\n';
    }

    // Une configuration est-elle a la meme place chez tout le monde ?
    for (std::size_t place = 0; place < 2; ++place) {
        std::cout << (place == 0 ? "PREMIER_PARTOUT" : "SECOND_PARTOUT");
        bool partout = !noms.empty() && place < noms.size();
        std::size_t commun = 0;
        if (partout) {
            commun = personnes.front().rang[place];
            for (const Personne& personne : personnes) {
                if (personne.rang[place] != commun) {
                    partout = false;
                }
            }
        }
        if (partout) {
            std::cout << ' ' << noms[commun];
        } else {
            std::cout << " AUCUNE";
        }
        std::cout << '\n';
    }
    return 0;
}
