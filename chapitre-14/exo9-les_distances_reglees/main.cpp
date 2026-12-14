
// Les distances reglees : gain d'une source selon sa distance, pour quatre
// modeles d'attenuation.
//
// Entree : K, K lignes "MODELE min max r", N, puis N distances (cm).
// Sortie : "i dist gain" par distance, puis "i ECART e" par configuration.

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

namespace {

double Gain(const std::string& modele, double minimum, double maximum, double chute,
            double distance) {
    double gain = 1.0;
    if (modele == "INVERSE") {
        if (distance < minimum) {
            gain = 1.0;
        } else if (distance > maximum) {
            gain = 0.0;  // a distance == max pile, on ne coupe pas encore
        } else {
            gain = minimum / (minimum + chute * (distance - minimum));
        }
    } else if (modele == "LINEAIRE") {
        gain = 1.0 - chute * (distance - minimum) / (maximum - minimum);
        gain = std::min(1.0, std::max(0.0, gain));  // sous min, il depasserait 1
    } else if (modele == "EXPONENTIEL") {
        if (distance < minimum) {
            gain = 1.0;
        } else {
            gain = std::pow(distance / minimum, -chute);  // pas de coupure au-dela de max
            gain = std::min(1.0, std::max(0.0, gain));
        }
    }  // AUCUN : le gain vaut toujours 1
    return gain;
}

}  // namespace

int main() {
    long long k = 0;
    std::cin >> k;

    struct Configuration {
        std::string modele;
        double minimum;
        double maximum;
        double chute;
    };
    std::vector<Configuration> configurations;
    for (long long i = 0; i < k; ++i) {
        Configuration config;
        long long minimum = 0;
        long long maximum = 0;
        long long r = 0;
        if (!(std::cin >> config.modele >> minimum >> maximum >> r)) {
            break;
        }
        config.minimum = static_cast<double>(minimum);
        config.maximum = static_cast<double>(maximum);
        config.chute = static_cast<double>(r) / 100.0;  // pas de division entiere
        configurations.push_back(config);
    }

    long long n = 0;
    std::cin >> n;
    std::vector<long long> distances;
    for (long long i = 0; i < n; ++i) {
        long long d = 0;
        if (!(std::cin >> d)) {
            break;
        }
        distances.push_back(d);
    }

    for (std::size_t i = 0; i < configurations.size(); ++i) {
        const Configuration& config = configurations[i];
        long long plus_petit = 0;
        long long plus_grand = 0;
        bool premier = true;
        for (const long long d : distances) {
            const double gain = Gain(config.modele, config.minimum, config.maximum, config.chute,
                                     static_cast<double>(d));
            const long long milli = std::llround(gain * 1000.0);  // le gain affiche
            std::printf("%zu %lld %lld.%03lld\n", i + 1, d, milli / 1000, milli % 1000);
            if (premier || milli < plus_petit) {
                plus_petit = milli;
            }
            if (premier || milli > plus_grand) {
                plus_grand = milli;
            }
            premier = false;
        }
        // L'ecart se calcule sur les gains arrondis.
        const long long ecart = distances.empty() ? 0 : plus_grand - plus_petit;
        std::printf("%zu ECART %lld.%03lld\n", i + 1, ecart / 1000, ecart % 1000);
    }
    return 0;
}
