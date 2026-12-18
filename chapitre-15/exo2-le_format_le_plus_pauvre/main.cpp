#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string ligne;

    unsigned long long binaires = 0;
    unsigned long long textes = 0;
    unsigned long long sommets_total = 0;

    while (getline(cin, ligne)) {
        istringstream lecture(ligne);

        string commande;
        lecture >> commande;

        if (commande == "FICHIER") {
            string nom;
            unsigned long long taille;
            unsigned long long n;

            lecture >> nom >> taille >> n;

            unsigned long long taille_attendue = 84ULL + 50ULL * n;

            if (taille >= 84ULL && taille == taille_attendue) {
                unsigned long long sommets = 3ULL * n;

                cout << nom << " BINAIRE " << n
                     << " TRIANGLES " << sommets << " SOMMETS\n";

                binaires++;
                sommets_total += sommets;
            } else {
                cout << nom << " TEXTE\n";
                textes++;
            }
        }
        else if (commande == "EXPORT") {
            string nom;
            unsigned long long t;

            lecture >> nom >> t;

            unsigned long long taille = 84ULL + 50ULL * t;

            cout << nom << " TAILLE " << taille << '\n';
        }
        else if (commande == "SOURCE") {
            vector<string> gardes;
            vector<string> perdus;

            string propriete;

            while (lecture >> propriete) {
                if (propriete == "POSITION" || propriete == "NORMALE") {
                    gardes.push_back(propriete);
                } else {
                    perdus.push_back(propriete);
                }
            }

            cout << "GARDE";

            if (gardes.empty()) {
                cout << " AUCUNE";
            } else {
                for (const string& element : gardes) {
                    cout << " " << element;
                }
            }

            cout << '\n';

            cout << "PERDU";

            if (perdus.empty()) {
                cout << " AUCUNE";
            } else {
                for (const string& element : perdus) {
                    cout << " " << element;
                }
            }

            cout << '\n';
        }
    }

    cout << "BINAIRES " << binaires << '\n';
    cout << "TEXTES " << textes << '\n';
    cout << "SOMMETS " << sommets_total << '\n';

    return 0;
}
