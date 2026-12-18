#include <iostream>
#include <deque>
#include <string>
using namespace std;

int main() {
    int profondeur;
    int valeur;

    if (!(cin >> profondeur >> valeur)) {
        return 0;
    }

    deque<int> passe;
    deque<int> futur;

    int dernier_geste = 0;
    long long emplies = 0;
    long long fusionnes = 0;
    long long oublies = 0;

    string ordre;

    while (cin >> ordre) {
        if (ordre == "AVANT") {
            int geste;
            cin >> geste;

            if (geste != 0 &&
                geste == dernier_geste &&
                !passe.empty()) {
                fusionnes++;
            } else {
                dernier_geste = geste;
                passe.push_back(valeur);
                emplies++;

                futur.clear();

                while (static_cast<int>(passe.size()) > profondeur) {
                    passe.pop_front();
                    oublies++;
                }
            }
        } else if (ordre == "POSER") {
            cin >> valeur;
        } else if (ordre == "FIN") {
            dernier_geste = 0;
        } else if (ordre == "ANNULER") {
            dernier_geste = 0;

            if (passe.empty()) {
                cout << "ANNULER RIEN\n";
            } else {
                futur.push_back(valeur);
                valeur = passe.back();
                passe.pop_back();

                cout << "ANNULER " << valeur << '\n';
            }
        } else if (ordre == "REFAIRE") {
            dernier_geste = 0;

            if (futur.empty()) {
                cout << "REFAIRE RIEN\n";
            } else {
                passe.push_back(valeur);
                valeur = futur.back();
                futur.pop_back();

                cout << "REFAIRE " << valeur << '\n';
            }
        } else if (ordre == "VIDER") {
            passe.clear();
            futur.clear();
            dernier_geste = 0;
        }
    }

    cout << "VALEUR " << valeur << '\n';
    cout << "PASSES " << passe.size() << '\n';
    cout << "FUTURS " << futur.size() << '\n';
    cout << "EMPILES " << emplies << '\n';
    cout << "FUSIONNES " << fusionnes << '\n';
    cout << "OUBLIES " << oublies << '\n';

    return 0;
}
