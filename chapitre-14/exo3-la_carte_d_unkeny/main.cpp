#include <iostream>
#include <string>
#include <map>

using namespace std;

int main() {
    string chemin;
    int racine = 0;
    int fichiers = 0;

    map<string, int> dossiers;

    while (getline(cin, chemin)) {
        size_t position = chemin.find('/');

        fichiers++;

        if (position == string::npos) {
            racine++;
        } else {
            string dossier = chemin.substr(0, position);
            dossiers[dossier]++;
        }
    }

    for (const auto& element : dossiers) {
        cout << element.first << " " << element.second << '\n';
    }

    cout << "RACINE " << racine << '\n';
    cout << "DOSSIERS " << dossiers.size() << '\n';
    cout << "FICHIERS " << fichiers << '\n';

    string deborde = "AUCUN";

    if (dossiers.size() >= 2) {
        int maximum = 0;
        string candidat;
        int nombreAuMaximum = 0;

        for (const auto& element : dossiers) {
            if (element.second > maximum) {
                maximum = element.second;
                candidat = element.first;
                nombreAuMaximum = 1;
            } else if (element.second == maximum) {
                nombreAuMaximum++;
            }
        }

        if (nombreAuMaximum == 1 && maximum >= 6) {
            bool domine = true;

            for (const auto& element : dossiers) {
                if (element.first != candidat &&
                    maximum < 3 * element.second) {
                    domine = false;
                    break;
                }
            }

            if (domine) {
                deborde = candidat;
            }
        }
    }

    cout << "DEBORDE " << deborde << '\n';

    return 0;
}
