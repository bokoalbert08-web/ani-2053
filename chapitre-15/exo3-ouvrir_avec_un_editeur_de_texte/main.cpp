#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string ligne;

    unsigned long long sommets = 0;
    unsigned long long uv = 0;
    unsigned long long normales = 0;
    unsigned long long faces = 0;
    unsigned long long triangles = 0;

    bool uv_utilisees = false;

    vector<string> objets;

    while (getline(cin, ligne)) {
        istringstream lecture(ligne);

        string commande;
        lecture >> commande;

        if (commande == "v") {
            sommets++;
        }
        else if (commande == "vt") {
            uv++;
        }
        else if (commande == "vn") {
            normales++;
        }
        else if (commande == "f") {
            faces++;

            unsigned long long nombre_coins = 0;
            string coin;

            while (lecture >> coin) {
                nombre_coins++;

                size_t premiere_barre = coin.find('/');

                if (premiere_barre != string::npos) {
                    size_t deuxieme_barre = coin.find(
                        '/', premiere_barre + 1
                    );

                    size_t debut_uv = premiere_barre + 1;
                    size_t fin_uv;

                    if (deuxieme_barre == string::npos) {
                        fin_uv = coin.size();
                    } else {
                        fin_uv = deuxieme_barre;
                    }

                    if (fin_uv > debut_uv) {
                        uv_utilisees = true;
                    }
                }
            }

            if (nombre_coins >= 3) {
                triangles += nombre_coins - 2;
            }
        }
        else if (commande == "o") {
            string nom;
            if (lecture >> nom) {
                objets.push_back(nom);
            }
        }
    }

    cout << "SOMMETS " << sommets << '\n';
    cout << "UV " << uv << '\n';
    cout << "NORMALES " << normales << '\n';
    cout << "FACES " << faces << '\n';
    cout << "TRIANGLES " << triangles << '\n';

    cout << "UV_UTILISEES "
         << (uv_utilisees ? "OUI" : "NON") << '\n';

    cout << "OBJETS " << objets.size();

    for (const string& nom : objets) {
        cout << " " << nom;
    }

    cout << '\n';

    return 0;
}
