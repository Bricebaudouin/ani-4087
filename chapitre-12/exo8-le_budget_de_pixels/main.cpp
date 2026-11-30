
// Le budget de pixels : debit de pixels de plusieurs affichages.
//
// Entree : N, puis N lignes "nom w h y f".
// Sortie : "nom DEBIT d", "RAPPORT nom r" puis PLUS_GOURMAND nom.

#include <iostream>
#include <string>
#include <vector>

namespace {

struct Configuration {
    std::string nom;
    long long debit;  // pixels par seconde
};

}  // namespace

int main() {
    long long n = 0;
    std::cin >> n;

    std::vector<Configuration> configurations;
    for (long long i = 0; i < n; ++i) {
        Configuration configuration;
        long long w = 0;
        long long h = 0;
        long long images = 0;
        long long frequence = 0;
        if (!(std::cin >> configuration.nom >> w >> h >> images >> frequence)) {
            break;
        }
        // Un casque rend une image par oeil a chaque rafraichissement.
        configuration.debit = w * h * images * frequence;
        configurations.push_back(configuration);
    }

    if (configurations.empty()) {
        std::cout << "AUCUNE CONFIGURATION" << '\n';
        return 0;
    }

    for (const Configuration& c : configurations) {
        std::cout << c.nom << " DEBIT " << c.debit << '\n';
    }

    // Chaque debit est compare a celui de la PREMIERE configuration.
    const long long reference = configurations.front().debit;
    for (const Configuration& c : configurations) {
        std::cout << "RAPPORT " << c.nom << ' ' << (c.debit * 100) / reference << '\n';
    }

    // En cas d'egalite, on garde la premiere rencontree.
    const Configuration* gourmande = &configurations.front();
    for (const Configuration& c : configurations) {
        if (c.debit > gourmande->debit) {
            gourmande = &c;
        }
    }
    std::cout << "PLUS_GOURMAND " << gourmande->nom << '\n';
    return 0;
}
