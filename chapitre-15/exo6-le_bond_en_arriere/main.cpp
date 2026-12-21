#include <algorithm>
#include <iostream>

struct Recepteur {
    bool vide = true;
    long long numero = 0, position = 0, bonds = 0, recul = 0;

    void appliquer(long long n, long long x) {
        if (!vide) {
            if (n < numero) ++bonds;
            recul = std::max(recul, position - x);
        }
        vide = false;
        numero = n;
        position = x;
    }
};

int main() {
    int total = 0, desordre = 0, jetes = 0;
    std::cin >> total;
    Recepteur sans, avec;
    long long maxRecu = -1;
    for (int i = 1; i <= total; ++i) {
        long long n = 0, x = 0;
        std::cin >> n >> x;
        if (n < maxRecu) ++desordre;
        maxRecu = std::max(maxRecu, n);
        sans.appliquer(n, x);
        std::cout << i << ' ' << n << " SANS " << x << " AVEC ";
        if (!avec.vide && n < avec.numero) {
            ++jetes;
            std::cout << "JETE\n";
        } else {
            avec.appliquer(n, x);
            std::cout << x << '\n';
        }
    }
    std::cout << "BONDS SANS " << sans.bonds << " AVEC " << avec.bonds
              << "\nRECUL_MAX SANS " << sans.recul << " AVEC " << avec.recul
              << "\nDESORDRE " << desordre << " SUR " << total
              << "\nJETES " << jetes << '\n';
}
