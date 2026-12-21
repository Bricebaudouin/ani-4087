#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Message {
    long long arrivee;
    int id;
    std::string action;
};

int main() {
    int n = 0;
    std::cin >> n;
    std::vector<Message> messages;
    for (int i = 0; i < n; ++i) {
        long long t = 0, latence = 0;
        int id = 0;
        std::string action;
        std::cin >> t >> id >> action >> latence;
        messages.push_back({t + latence, id, action});
    }
    std::stable_sort(messages.begin(), messages.end(),
                     [](const Message& a, const Message& b) { return a.arrivee < b.arrivee; });
    int proprietaire = 0, accordes = 0, refuses = 0, ignores = 0;
    for (const auto& m : messages) {
        std::string resultat;
        if (m.action == "PRENDRE") {
            if (proprietaire == 0) {
                proprietaire = m.id;
                resultat = "ACCORDE";
                ++accordes;
            } else {
                resultat = "REFUSE";
                ++refuses;
            }
        } else if (proprietaire == m.id) {
            proprietaire = 0;
            resultat = "RENDU";
        } else {
            resultat = "IGNORE";
            ++ignores;
        }
        std::cout << m.arrivee << ' ' << m.id << ' ' << m.action << ' ' << resultat << '\n';
    }
    std::cout << "ACCORDES " << accordes << " REFUSES " << refuses << " IGNORES " << ignores
              << "\nPROPRIETAIRE " << proprietaire << '\n';
}
