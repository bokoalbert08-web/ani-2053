#include <iostream>
#include <string>

using namespace std;

int main() {
    int n;
    cin >> n;

    unsigned long long formats = 0;
    unsigned long long exportateurs = 0;
    unsigned long long chargeurs = 0;
    unsigned long long inexpliques = 0;
    unsigned long long a_verifier = 0;
    unsigned long long questions_total = 0;
    unsigned long long chargeur_hors_de_cause = 0;

    for (int i = 0; i < n; i++) {
        string propriete;
        string r1;
        string r2;
        string r3;

        cin >> propriete >> r1 >> r2 >> r3;

        int questions = 0;
        string cause;
        string action;

        questions++;
        if (r1 == "NON") {
            cause = "FORMAT";
            action = "CHANGER_DE_FORMAT";
            formats++;
            chargeur_hors_de_cause++;
        }
        else if (r1 == "?") {
            cause = "A_VERIFIER";
            action = "LIRE_LA_NORME";
            a_verifier++;
        }
        else {
            questions++;

            if (r2 == "NON") {
                cause = "EXPORTATEUR";
                action = "PARLER_A_L_ARTISTE";
                exportateurs++;
                chargeur_hors_de_cause++;
            }
            else if (r2 == "?") {
                cause = "A_VERIFIER";
                action = "OUVRIR_LES_OCTETS";
                a_verifier++;
            }
            else {
                questions++;

                if (r3 == "NON") {
                    cause = "CHARGEUR";
                    action = "CORRIGER_LE_CHARGEUR";
                    chargeurs++;
                }
                else if (r3 == "?") {
                    cause = "A_VERIFIER";
                    action = "LIRE_LE_CHARGEUR";
                    a_verifier++;
                }
                else {
                    cause = "INEXPLIQUE";
                    action = "CHERCHER_AILLEURS";
                    inexpliques++;
                }
            }
        }

        questions_total += questions;

        cout << propriete << " " << cause
             << " " << action << " " << questions << '\n';
    }

    cout << "FORMAT " << formats << '\n';
    cout << "EXPORTATEUR " << exportateurs << '\n';
    cout << "CHARGEUR " << chargeurs << '\n';
    cout << "INEXPLIQUE " << inexpliques << '\n';
    cout << "A_VERIFIER " << a_verifier << '\n';
    cout << "QUESTIONS " << questions_total << '\n';
    cout << "CHARGEUR_HORS_DE_CAUSE "
         << chargeur_hors_de_cause << '\n';

    return 0;
}
