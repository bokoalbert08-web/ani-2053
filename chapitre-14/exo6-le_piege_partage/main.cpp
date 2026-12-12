#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <map>

struct Piege {
    std::string etiquette;
    std::set<std::string> applications;
    int commentaires = 0;
    bool correction = false;
    std::string endroit;
    int appelants = 0;
};

int main() {
    int n;
    std::cin >> n;

    std::vector<Piege> pieges;
    std::map<std::string, std::size_t> index;

    for (int i = 0; i < n; ++i) {
        std::string application, lieu, etiquette;
        std::cin >> application >> lieu >> etiquette;

        if (index.find(etiquette) == index.end()) {
            index[etiquette] = pieges.size();
            Piege p;
            p.etiquette = etiquette;
            pieges.push_back(p);
        }

        Piege &p = pieges[index[etiquette]];
        p.applications.insert(application);
        ++p.commentaires;
    }

    int m;
    std::cin >> m;

    for (int i = 0; i < m; ++i) {
        std::string etiquette, endroit;
        int appelants;
        std::cin >> etiquette >> endroit >> appelants;

        auto it = index.find(etiquette);
        if (it == index.end()) continue;

        Piege &p = pieges[it->second];

        if (p.applications.size() < 2) continue;

        if (!p.correction || appelants < p.appelants) {
            p.correction = true;
            p.endroit = endroit;
            p.appelants = appelants;
        }
    }

    int bibliotheque = 0;
    int locaux = 0;
    int commentairesEvites = 0;
    int casseTotal = 0;

    for (const Piege &p : pieges) {
        if (p.applications.size() >= 2) {
            ++bibliotheque;
            commentairesEvites += p.commentaires;

            std::cout << p.etiquette << " BIBLIOTHEQUE "
                      << p.applications.size() << " CORRIGER ";

            if (p.correction) {
                std::cout << p.endroit << " CASSE "
                          << p.appelants << '\n';
                casseTotal += p.appelants;
            } else {
                std::cout << "AUCUN\n";
            }
        } else {
            ++locaux;
            std::cout << p.etiquette << " LOCAL "
                      << p.applications.size() << '\n';
        }
    }

    std::cout << "BIBLIOTHEQUE " << bibliotheque << '\n';
    std::cout << "LOCAUX " << locaux << '\n';
    std::cout << "COMMENTAIRES_EVITES " << commentairesEvites << '\n';
    std::cout << "CASSE_TOTAL " << casseTotal << '\n';

    return 0;
}
