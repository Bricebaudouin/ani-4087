#include <iostream>
#include <string>
#include <vector>

struct Hote {
    std::string ip;
    std::string code;
    long long derniere;
};

int main() {
    long long delai = 0;
    int n = 0;
    std::cin >> delai >> n;
    std::vector<Hote> hotes;
    int arrivees = 0, partis = 0;
    for (int i = 0; i < n; ++i) {
        long long t = 0;
        std::string type;
        std::cin >> t >> type;
        for (auto it = hotes.begin(); it != hotes.end();) {
            if (t - it->derniere > delai) {
                std::cout << t << " PARTI " << it->ip << ' ' << it->code << '\n';
                it = hotes.erase(it);
                ++partis;
            } else {
                ++it;
            }
        }
        if (type == "BALISE") {
            std::string ip, code;
            std::cin >> ip >> code;
            bool connu = false;
            for (auto& h : hotes) {
                if (h.ip == ip && h.code == code) {
                    h.derniere = t;
                    connu = true;
                }
            }
            if (!connu) {
                hotes.push_back({ip, code, t});
                ++arrivees;
            }
        } else if (hotes.empty()) {
            std::cout << t << " VIDE\n";
        } else {
            for (const auto& h : hotes) {
                std::cout << t << " HOTE " << h.ip << ' ' << h.code << ' ' << t - h.derniere << '\n';
            }
        }
    }
    std::cout << "ARRIVEES " << arrivees << " PARTIS " << partis << '\n';
}
