#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <set>

using namespace std;

int main() {
    int n;
    cin >> n;

    map<pair<string, string>, string> contrat;

    for (int i = 0; i < n; i++) {
        string format;
        string propriete;
        string etat;

        cin >> format >> propriete >> etat;

        contrat[{format, propriete}] = etat;
    }

    int m;
    cin >> m;

    int portees = 0;
    int definitives = 0;
    int revisables = 0;
    int muettes = 0;

    vector<string> formats_a_documenter;
    set<string> formats_deja_ajoutes;

    for (int i = 0; i < m; i++) {
        string format;
        string propriete;

        cin >> format >> propriete;

        auto recherche = contrat.find({format, propriete});

        if (recherche == contrat.end()) {
            cout << format << " " << propriete << " MUET\n";
            muettes++;

            if (formats_deja_ajoutes.insert(format).second) {
                formats_a_documenter.push_back(format);
            }
        } else if (recherche->second == "LU") {
            cout << format << " " << propriete << " PORTE\n";
            portees++;
        } else if (recherche->second == "FORMAT_NON") {
            cout << format << " " << propriete
                 << " PERDU_DEFINITIF\n";
            definitives++;
        } else if (recherche->second == "CHARGEUR_NON") {
            cout << format << " " << propriete
                 << " PERDU_REVISABLE\n";
            revisables++;
        }
    }

    cout << "PORTEES " << portees << '\n';
    cout << "DEFINITIVES " << definitives << '\n';
    cout << "REVISABLES " << revisables << '\n';
    cout << "MUETTES " << muettes << '\n';

    cout << "A_DOCUMENTER";

    if (formats_a_documenter.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& format : formats_a_documenter) {
            cout << " " << format;
        }
    }

    cout << '\n';

    return 0;
}
