#include <iostream>
#include <sstream>
#include <string>

using namespace std;

int main() {
    long long durees[5] = {0, 0, 0, 0, 0};

    bool vus[4] = {false, false, false, false};
    int ordre[4];
    int nombre_vus = 0;

    long long debut = 0;
    long long fin = 0;
    long long minute_precedente = 0;
    long long source_avant_carte = 0;

    bool premiere_ligne = true;
    bool carte_vue = false;

    string action_precedente;
    string ligne;

    while (getline(cin, ligne)) {
        istringstream flux(ligne);

        long long minute;
        string action;

        flux >> minute >> action;

        if (premiere_ligne) {
            debut = minute;
            premiere_ligne = false;
        } else {
            long long duree = minute - minute_precedente;

            if (action_precedente == "MESURE") {
                durees[0] += duree;
            } else if (action_precedente == "CARTE") {
                durees[1] += duree;
            } else if (action_precedente == "LISTE") {
                durees[2] += duree;
            } else if (action_precedente == "PROPOSITION") {
                durees[3] += duree;
            } else if (action_precedente == "SOURCE") {
                durees[4] += duree;

                if (!carte_vue) {
                    source_avant_carte += duree;
                }
            }
        }

        if (action == "FIN") {
            fin = minute;
            break;
        }

        if (action == "MESURE" && !vus[0]) {
            vus[0] = true;
            ordre[nombre_vus++] = 0;
        } else if (action == "CARTE" && !vus[1]) {
            vus[1] = true;
            ordre[nombre_vus++] = 1;
            carte_vue = true;
        } else if (action == "LISTE" && !vus[2]) {
            vus[2] = true;
            ordre[nombre_vus++] = 2;
        } else if (action == "PROPOSITION" && !vus[3]) {
            vus[3] = true;
            ordre[nombre_vus++] = 3;
        } else if (action == "CARTE") {
            carte_vue = true;
        }

        action_precedente = action;
        minute_precedente = minute;
    }

    cout << "MESURE " << durees[0] << '\n';
    cout << "CARTE " << durees[1] << '\n';
    cout << "LISTE " << durees[2] << '\n';
    cout << "PROPOSITION " << durees[3] << '\n';
    cout << "SOURCE " << durees[4] << '\n';

    cout << "SOURCE_AVANT_CARTE " << source_avant_carte << '\n';
    cout << "LIVRABLES " << nombre_vus << '\n';

    long long temps = fin - debut;
    cout << "TEMPS " << temps << '\n';

    string verdict;

    if (nombre_vus < 4) {
        verdict = "INCOMPLET";
    } else {
        bool ordre_correct = true;

        for (int i = 0; i < 4; i++) {
            if (ordre[i] != i) {
                ordre_correct = false;
                break;
            }
        }

        if (!ordre_correct) {
            verdict = "DESORDRE";
        } else if (source_avant_carte > 0) {
            verdict = "SOURCE_TROP_TOT";
        } else if (temps > 120) {
            verdict = "HORS_TEMPS";
        } else {
            verdict = "METHODE_TENUE";
        }
    }

    cout << "VERDICT " << verdict << '\n';

    return 0;
}
