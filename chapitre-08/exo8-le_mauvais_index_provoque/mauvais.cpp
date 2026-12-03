// Le mauvais index, provoque : une chaine de n images ou la soumission lit
// son index au mauvais moment, et ce que l'oeil voit quand la camera avance.
//
// Entree : "n T x0 v" puis un mot de T lettres (A, P ou D), une par trame.
//   A : on soumet l'index emprunte
//   P : on soumet (prochaine + n - 1) % n lu AVANT la liberation (faute)
//   D : on soumet (prochaine + n - 1) % n lu APRES la liberation (juste)
// Sortie : une ligne par trame, puis SAUT MIN, SAUT MAX et TREMBLE.

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

int main() {
    long long n = 1;
    long long trames = 0;
    long long x0 = 0;
    long long v = 0;
    std::string modes;
    std::cin >> n >> trames >> x0 >> v >> modes;
    if (n < 1) {
        n = 1;
    }

    // Chaque emplacement garde le numero de la derniere trame peinte dedans.
    std::vector<long long> emplacements(static_cast<std::size_t>(n), 0);
    long long prochaine = 0;

    bool precedente_montree = false;
    long long position_precedente = 0;
    bool a_un_saut = false;
    long long saut_min = 0;
    long long saut_max = 0;

    for (long long t = 1; t <= trames; ++t) {
        const std::size_t rang = static_cast<std::size_t>(t - 1);
        const char mode = (rang < modes.size()) ? modes[rang] : 'D';

        // On emprunte la prochaine image et on y peint la trame t.
        const long long empruntee = prochaine;
        emplacements[static_cast<std::size_t>(empruntee)] = t;

        long long soumis = empruntee;  // mode A
        if (mode == 'P') {
            soumis = (prochaine + n - 1) % n;  // lu avant la liberation
        }

        prochaine = (prochaine + 1) % n;  // ReleaseImage
        if (mode == 'D') {
            soumis = (prochaine + n - 1) % n;  // lu apres la liberation
        }

        const long long montree = emplacements[static_cast<std::size_t>(soumis)];
        if (montree == 0) {
            std::cout << t << " NOIR -" << '\n';
            precedente_montree = false;
            continue;
        }

        const long long position = x0 + v * montree;
        if (t == 1 || !precedente_montree) {
            std::cout << t << ' ' << position << " -" << '\n';
        } else {
            const long long saut = position - position_precedente;
            std::cout << t << ' ' << position << ' ' << saut << '\n';
            if (!a_un_saut) {
                a_un_saut = true;
                saut_min = saut;
                saut_max = saut;
            } else {
                if (saut < saut_min) {
                    saut_min = saut;
                }
                if (saut > saut_max) {
                    saut_max = saut;
                }
            }
        }
        precedente_montree = true;
        position_precedente = position;
    }

    if (!a_un_saut) {
        std::cout << "SAUTS AUCUN" << '\n';
    } else {
        std::cout << "SAUT MIN " << saut_min << '\n';
        std::cout << "SAUT MAX " << saut_max << '\n';
        std::cout << "TREMBLE " << (saut_min != saut_max ? "OUI" : "NON") << '\n';
    }
    return 0;
}
