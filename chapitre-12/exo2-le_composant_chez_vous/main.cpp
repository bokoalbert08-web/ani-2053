#include <iostream>
#include <string>
using namespace std;

int main() {
    string commande;
    int intervalle;
    string document;
    string chemin;

    cin >> commande >> intervalle >> document >> chemin;

    int temps_ecoule = 0;
    int instant = 0;
    bool change = false;
    bool disque_ok = true;
    int sauvegardes = 0;
    int echecs = 0;

    while (cin >> commande) {
        if (commande == "TOUCH") {
            change = true;
        }
        else if (commande == "TICK") {
            int d;
            cin >> d;

            if (d > 0) {
                temps_ecoule += d;
                instant += d;
            }

            if (change && temps_ecoule >= intervalle) {
                if (disque_ok) {
                    cout << instant << " SECOURS\n";
                    sauvegardes++;
                    change = false;
                    temps_ecoule = 0;
                }
                else {
                    cout << instant << " ECHEC\n";
                    echecs++;
                }
            }
        }
        else if (commande == "CTRL_S") {
            if (disque_ok) {
                cout << instant << " MANUELLE\n";
                change = false;
                temps_ecoule = 0;
            }
            else {
                cout << instant << " MANUELLE_ECHEC\n";
                echecs++;
            }
        }
        else if (commande == "DISQUE") {
            string etat;
            cin >> etat;

            if (etat == "PLEIN") {
                disque_ok = false;
            }
            else if (etat == "OK") {
                disque_ok = true;
            }
        }
    }

    cout << "SAUVEGARDES " << sauvegardes << "\n";
    cout << "ECHECS " << echecs << "\n";
    cout << "EN_ATTENTE " << (change ? "OUI" : "NON") << "\n";

    if (chemin == "-") {
        chemin = "planche-sans-nom.nkref";
    }

    cout << "SECOURS_NOM " << chemin << ".auto\n";

    return 0;
}
