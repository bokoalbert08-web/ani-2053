#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <unordered_set>

using namespace std;

struct Ligne {
    string type;
    string a;
    string b;
};

int main() {
    unordered_map<string, int> couches;
    vector<Ligne> lignes;
    vector<string> a_revoir;
    unordered_set<string> deja_signales;

    int couche1 = 0;
    int couche2 = 0;
    int couche3 = 0;

    string texte;

    while (getline(cin, texte)) {
        istringstream entree(texte);

        string type;
        entree >> type;

        if (type == "COMPOSANT") {
            string nom;
            int couche;

            entree >> nom >> couche;

            couches[nom] = couche;

            if (couche == 1) {
                couche1++;
            } else if (couche == 2) {
                couche2++;
            } else if (couche == 3) {
                couche3++;
            }
        } else if (type == "UTILISE" || type == "TESTE") {
            Ligne ligne;
            ligne.type = type;

            entree >> ligne.a >> ligne.b;

            lignes.push_back(ligne);
        }
    }

    int montees = 0;
    int garde_fou = 0;
    int inconnus = 0;

    for (const Ligne& ligne : lignes) {
        auto a = couches.find(ligne.a);

        if (ligne.type == "UTILISE") {
            auto b = couches.find(ligne.b);

            if (a == couches.end() || b == couches.end()) {
                cout << "UTILISE " << ligne.a << " "
                     << ligne.b << " INCONNU\n";
                inconnus++;
            } else if (a->second < b->second) {
                cout << "UTILISE " << ligne.a << " "
                     << ligne.b << " MONTEE\n";
                montees++;

                if (deja_signales.insert(ligne.a).second) {
                    a_revoir.push_back(ligne.a);
                }
            } else {
                cout << "UTILISE " << ligne.a << " "
                     << ligne.b << " OK\n";
            }
        } else if (ligne.type == "TESTE") {
            if (a == couches.end()) {
                cout << "TESTE " << ligne.a << " "
                     << ligne.b << " INCONNU\n";
                inconnus++;
            } else if (a->second < 3) {
                cout << "TESTE " << ligne.a << " "
                     << ligne.b << " GARDE_FOU\n";
                garde_fou++;

                if (deja_signales.insert(ligne.a).second) {
                    a_revoir.push_back(ligne.a);
                }
            } else {
                cout << "TESTE " << ligne.a << " "
                     << ligne.b << " OK\n";
            }
        }
    }

    cout << "COUCHE1 " << couche1 << '\n';
    cout << "COUCHE2 " << couche2 << '\n';
    cout << "COUCHE3 " << couche3 << '\n';
    cout << "MONTEES " << montees << '\n';
    cout << "GARDE_FOU " << garde_fou << '\n';
    cout << "INCONNUS " << inconnus << '\n';

    cout << "A_REVOIR";

    if (a_revoir.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& nom : a_revoir) {
            cout << " " << nom;
        }
    }

    cout << '\n';

    return 0;
}
