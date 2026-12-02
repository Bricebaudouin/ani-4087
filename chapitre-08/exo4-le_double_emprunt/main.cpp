// Le double emprunt : ce que rendent AcquireImage et ReleaseImage appeles
// deux fois de suite, et ce que devient l'index.
//
// Entree : "n v N" puis N ordres : acquire X, release, last.
// Sortie : une ligne par ordre, puis EMPRUNTEE et PROCHAINE.

#include <iostream>
#include <string>

int main() {
    long long n = 1;
    unsigned long long depart = 0;  // tient sur 32 bits non signes : pas sur un int
    long long nombre_d_ordres = 0;
    std::cin >> n >> depart >> nombre_d_ordres;
    if (n < 1) {
        n = 1;
    }

    unsigned long long variables[26];
    for (unsigned long long& v : variables) {
        v = depart;
    }
    long long prochaine = 0;
    bool empruntee = false;

    for (long long i = 0; i < nombre_d_ordres; ++i) {
        std::string ordre;
        if (!(std::cin >> ordre)) {
            break;
        }
        if (ordre == "acquire") {
            char lettre = 'a';
            std::cin >> lettre;
            const int index = lettre - 'a';
            if (empruntee) {
                // Refus : la variable de l'appelant n'est pas touchee.
                std::cout << "ACQUIRE FAUX " << lettre << ' ' << variables[index] << '\n';
            } else {
                variables[index] = static_cast<unsigned long long>(prochaine);
                empruntee = true;
                std::cout << "ACQUIRE VRAI " << lettre << ' ' << variables[index] << '\n';
            }
        } else if (ordre == "release") {
            if (!empruntee) {
                std::cout << "RELEASE FAUX" << '\n';
            } else {
                prochaine = (prochaine + 1) % n;
                empruntee = false;
                std::cout << "RELEASE VRAI" << '\n';
            }
        } else if (ordre == "last") {
            std::cout << "LAST " << (prochaine + n - 1) % n << '\n';
        }
    }

    std::cout << "EMPRUNTEE " << (empruntee ? "OUI" : "NON") << '\n';
    std::cout << "PROCHAINE " << prochaine << '\n';
    return 0;
}
