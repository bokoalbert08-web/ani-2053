#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

using namespace std;

struct Calcul {
    string nom;
    int nombre;
};

int main() {
    unordered_set<string> offres;
    unordered_map<string, size_t> positions;
    vector<Calcul> calculs;

    string ligne;
    int appels = 0;

    while (getline(cin, ligne)) {
        istringstream flux(ligne);

        string premier_mot;
        flux >> premier_mot;

        if (premier_mot == "OFFRE") {
            string nom;
            flux >> nom;
            offres.insert(nom);
        } else {
            string action;
            string nom;

            flux >> action >> nom;

            if (action == "CALCULE") {
                auto position = positions.find(nom);

                if (position == positions.end()) {
                    positions[nom] = calculs.size();
                    calculs.push_back({nom, 1});
                } else {
                    calculs[position->second].nombre++;
                }
            } else if (action == "APPELLE") {
                appels++;
            }
        }
    }

    int manques = 0;
    int doublons = 0;
    string premier_manque;
    int maximum = 0;

    for (const Calcul& calcul : calculs) {
        if (offres.find(calcul.nom) != offres.end()) {
            cout << calcul.nom << " DOUBLON "
                 << calcul.nombre << '\n';
            doublons++;
        } else {
            cout << calcul.nom << " MANQUE "
                 << calcul.nombre << '\n';
            manques++;

            if (calcul.nombre > maximum) {
                maximum = calcul.nombre;
                premier_manque = calcul.nom;
            }
        }
    }

    cout << "APPELS " << appels << '\n';
    cout << "MANQUES " << manques << '\n';
    cout << "DOUBLONS " << doublons << '\n';

    if (premier_manque.empty()) {
        cout << "PREMIER_MANQUE AUCUN\n";
    } else {
        cout << "PREMIER_MANQUE " << premier_manque << '\n';
    }

    return 0;
}
