#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Evenement {
    int seconde;
    string action;
};

int main() {
    string mot, mode, documentInitial;
    int intervalle;

    cin >> mot >> mode;
    cin >> mot >> intervalle;
    cin >> mot >> documentInitial;

    vector<Evenement> evenements;
    Evenement evenement;
    int fin = 0;

    while (cin >> evenement.seconde >> evenement.action) {
        evenements.push_back(evenement);

        if (evenement.action == "FIN") {
            fin = evenement.seconde;
            break;
        }
    }

    string cheminCourant = documentInitial;

    int v = 0;
    int a = 0;
    int E = 0;

    bool change = false;
    bool etoile = false;
    bool termine = false;

    size_t index = 0;

    for (int seconde = 0; seconde <= fin && !termine; ++seconde) {

        // Traiter tous les événements de cette seconde.
        while (index < evenements.size() &&
               evenements[index].seconde == seconde) {

            const string &action = evenements[index].action;

            if (action == "FIN") {
                termine = true;
                break;
            }

            if (action == "CHANGE") {
                ++v;
                change = true;
                etoile = true;
            }
            else if (action == "CTRL_S") {
                cout << seconde << " MANUEL "
                     << cheminCourant << " " << v << '\n';

                if (cheminCourant == documentInitial) {
                    a = v;
                }

                etoile = false;
                change = false;
                E = 0;
            }

            ++index;
        }

        // FIN arrête immédiatement la simulation.
        if (termine) {
            break;
        }

        // Faire avancer le temps d'une seconde.
        if (seconde >= 1) {
            ++E;

            if (change && E >= intervalle) {
                string cheminSecours = cheminCourant + ".auto";

                cout << seconde << " AUTO "
                     << cheminSecours << " " << v << '\n';

                change = false;
                E = 0;

                if (mode == "NAIF") {
                    cheminCourant = cheminSecours;
                    etoile = false;
                }
            }
        }
    }

    cout << "FIN " << fin << '\n';
    cout << "CHEMIN_COURANT " << cheminCourant << '\n';
    cout << "ETOILE " << (etoile ? "OUI" : "NON") << '\n';
    cout << "DOCUMENT " << a << " SUR " << v << '\n';
    cout << "HORS_DOCUMENT " << v - a << '\n';

    return 0;
}
