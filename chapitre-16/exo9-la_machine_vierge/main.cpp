#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <sstream>

using namespace std;

struct Besoin {
    string nom;
    string moment;
};

int main() {
    vector<Besoin> besoins;
    set<string> livres;
    vector<string> actions;
    string ligne;

    while (getline(cin, ligne)) {
        if (ligne.empty()) continue;

        istringstream flux(ligne);
        string type;
        flux >> type;

        if (type == "BESOIN") {
            Besoin b;
            flux >> b.nom >> b.moment;
            besoins.push_back(b);
        } else if (type == "LIVRE") {
            string nom;
            flux >> nom;
            livres.insert(nom);
        } else if (type == "SEANCE") {
            string action;
            while (flux >> action) actions.push_back(action);
        }
    }

set<string> livres_initialement = livres;
    int essais = 0;
    int ajoutes = 0;

    while (true) {
        ++essais;
        bool manque_trouve = false;

        vector<string> moments = {"LANCEMENT"};
        for (const string& action : actions) {
            moments.push_back(action);
        }

        for (const string& moment : moments) {
            for (const Besoin& besoin : besoins) {
                if (besoin.moment == moment &&
                    !livres.count(besoin.nom)) {
                    cout << "ESSAI " << essais << " "
                         << moment << " MANQUE "
                         << besoin.nom << '\n';

                    livres.insert(besoin.nom);
                    ++ajoutes;
                    manque_trouve = true;
                    break;
                }
            }
            if (manque_trouve) break;
        }

        if (!manque_trouve) {
            cout << "ESSAI " << essais << " OK\n";
            break;
        }
    }

    set<string> actions_testees(actions.begin(), actions.end());
    set<string> risques_vus;
    vector<string> risques;

    for (const Besoin& besoin : besoins) {
        if (besoin.moment != "LANCEMENT" &&
            !actions_testees.count(besoin.moment) &&
            !livres_initialement.count(besoin.nom) &&
            !risques_vus.count(besoin.nom)) {
            risques.push_back(besoin.nom);
            risques_vus.insert(besoin.nom);
        }
    }

    cout << "ESSAIS " << essais << '\n';
    cout << "AJOUTES " << ajoutes << '\n';
    cout << "RISQUES";

    if (risques.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& nom : risques) cout << " " << nom;
    }
    cout << '\n';

    return 0;
}
