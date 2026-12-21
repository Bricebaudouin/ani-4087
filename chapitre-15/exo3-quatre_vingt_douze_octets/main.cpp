#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <utility>

int main() {
    const std::map<std::string, std::pair<long long, long long>> types = {
        {"U8", {1, 1}},    {"BOOL", {1, 1}},  {"U16", {2, 2}},
        {"U32", {4, 4}},   {"F32", {4, 4}},   {"F64", {8, 8}},
        {"VEC3", {12, 4}}, {"QUAT", {16, 4}}, {"POSE", {28, 4}}};
    int k = 0;
    std::cin >> k;
    long long fin = 0, brut = 0, alignMax = 1;
    for (int i = 1; i <= k; ++i) {
        std::string nom;
        std::cin >> nom;
        const auto [taille, align] = types.at(nom);
        const long long debut = (fin + align - 1) / align * align;
        std::cout << i << ' ' << nom << ' ' << debut << '\n';
        fin = debut + taille;
        brut += taille;
        alignMax = std::max(alignMax, align);
    }
    const long long s = (fin + alignMax - 1) / alignMax * alignMax;
    std::cout << "BRUT " << brut << "\nSTRUCTURE " << s << "\nDATAGRAMME " << s + 28 << '\n';
    int l = 0;
    std::cin >> l;
    for (int i = 0; i < l; ++i) {
        long long p = 0, h = 0;
        std::cin >> p >> h;
        const long long o = s * p * h;
        const long long d = (o * 10 + 512) / 1024;
        std::cout << p << ' ' << h << ' ' << o << ' ' << d / 10 << '.' << d % 10 << '\n';
    }
}
