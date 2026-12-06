// Le menu de confort : appliquer les reglages choisis avant l'entree dans la
// salle, avec des defauts prudents. Une valeur non permise est refusee et la
// cle garde son defaut.
//
// Entree : N puis N lignes "cle valeur".
// Sortie : cinq reglages (CHOISI ou DEFAUT), deux lignes FIXE, REFUSES, INCONNUES.

#include <cstddef>
#include <iostream>
#include <map>
#include <string>
#include <vector>

namespace {

struct Reglage {
    std::string cle;
    std::string defaut;
    std::vector<std::string> permises;  // vide : un entier entre minimum et maximum
    long long minimum;
    long long maximum;
};

// Un entier ne s'ecrit qu'avec des chiffres : ni signe, ni espace, ni virgule.
bool EntierPermis(const std::string& valeur, long long minimum, long long maximum,
                  std::string& normalise) {
    if (valeur.empty() || valeur.size() > 9) {
        return false;
    }
    for (const char c : valeur) {
        if (c < '0' || c > '9') {
            return false;
        }
    }
    const long long nombre = std::stoll(valeur);
    if (nombre < minimum || nombre > maximum) {
        return false;
    }
    normalise = std::to_string(nombre);
    return true;
}

}  // namespace

int main() {
    const std::vector<Reglage> reglages = {
        {"deplacement", "teleportation", {"teleportation", "continu"}, 0, 0},
        {"rotation", "crans", {"crans", "continue"}, 0, 0},
        {"angle", "30", {}, 15, 90},
        {"vignettage", "modere", {"aucun", "leger", "modere", "fort"}, 0, 0},
        {"vitesse", "2500", {}, 1000, 3000},
    };

    long long n = 0;
    std::cin >> n;

    std::map<std::string, std::string> choisis;  // cle -> valeur acceptee
    std::vector<std::string> refuses;
    std::vector<std::string> inconnues;

    for (long long i = 0; i < n; ++i) {
        std::string cle;
        std::string valeur;
        if (!(std::cin >> cle >> valeur)) {
            break;
        }
        const Reglage* trouve = nullptr;
        for (const Reglage& r : reglages) {
            if (r.cle == cle) {
                trouve = &r;
            }
        }
        if (trouve == nullptr) {
            inconnues.push_back(cle);
            continue;
        }

        bool permise = false;
        std::string retenue = valeur;
        if (trouve->permises.empty()) {
            permise = EntierPermis(valeur, trouve->minimum, trouve->maximum, retenue);
        } else {
            for (const std::string& p : trouve->permises) {
                if (p == valeur) {
                    permise = true;
                }
            }
        }
        if (permise) {
            choisis[cle] = retenue;
        } else {
            refuses.push_back(cle);  // la cle garde son defaut
        }
    }

    for (const Reglage& r : reglages) {
        const auto choisi = choisis.find(r.cle);
        if (choisi != choisis.end()) {
            std::cout << r.cle << ' ' << choisi->second << " CHOISI" << '\n';
        } else {
            std::cout << r.cle << ' ' << r.defaut << " DEFAUT" << '\n';
        }
    }
    // Ces deux-la ne se choisissent pas.
    std::cout << "acceleration aucune FIXE" << '\n';
    std::cout << "vertical jamais FIXE" << '\n';

    std::cout << "REFUSES";
    if (refuses.empty()) {
        std::cout << " AUCUN";
    }
    for (const std::string& cle : refuses) {
        std::cout << ' ' << cle;
    }
    std::cout << '\n';

    std::cout << "INCONNUES";
    if (inconnues.empty()) {
        std::cout << " AUCUNE";
    }
    for (const std::string& cle : inconnues) {
        std::cout << ' ' << cle;
    }
    std::cout << '\n';
    return 0;
}
