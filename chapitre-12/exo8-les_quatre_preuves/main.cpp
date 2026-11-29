#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    int avertissementsAvant, avertissementsApres;
    int totalTests, echecs;

    int hauteur, largeur;

    string mot;
    cin >> mot >> avertissementsAvant >> avertissementsApres;

    cin >> mot >> totalTests >> echecs;

    cin >> mot >> hauteur >> largeur;

    vector<string> captureAvant(hauteur);
    vector<string> captureApres(hauteur);

    for (int i = 0; i < hauteur; ++i) {
        cin >> captureAvant[i];
    }

    for (int i = 0; i < hauteur; ++i) {
        cin >> captureApres[i];
    }

    string usage;
    cin >> mot >> usage;

    // Comparaison des captures.
    int differences = 0;
    int premiereLigne = 0;
    int premiereColonne = 0;

    for (int i = 0; i < hauteur; ++i) {
        for (int j = 0; j < largeur; ++j) {
            if (captureAvant[i][j] != captureApres[i][j]) {
                ++differences;

                if (premiereLigne == 0) {
                    premiereLigne = i + 1;
                    premiereColonne = j + 1;
                }
            }
        }
    }

    int coutTotal = 0;
    int preuveEchouee = 0;

    vector<string> resultats(4);

    // Preuve 1 : compilation.
    coutTotal += 30;

    if (avertissementsApres > avertissementsAvant) {
        int augmentation =
            avertissementsApres - avertissementsAvant;

        resultats[0] = "ECHEC +" + to_string(augmentation);
        preuveEchouee = 1;
    } else {
        resultats[0] = "OK";
    }

    // Preuve 2 : tests.
    if (preuveEchouee == 0) {
        coutTotal += 60;

        if (totalTests == 0) {
            resultats[1] = "ECHEC AUCUN_TEST";
            preuveEchouee = 2;
        } else if (echecs > 0) {
            resultats[1] = "ECHEC " + to_string(echecs);
            preuveEchouee = 2;
        } else {
            resultats[1] = "OK " + to_string(totalTests);
        }
    } else {
        resultats[1] = "NON_JOUEE";
    }

    // Preuve 3 : captures.
    if (preuveEchouee == 0) {
        coutTotal += 180;

        if (differences > 0) {
            resultats[2] =
                "ECHEC " + to_string(differences) + " " +
                to_string(premiereLigne) + " " +
                to_string(premiereColonne);

            preuveEchouee = 3;
        } else {
            resultats[2] = "OK";
        }
    } else {
        resultats[2] = "NON_JOUEE";
    }

    // Preuve 4 : usage.
    if (preuveEchouee == 0) {
        coutTotal += 600;

        if (usage == "PLAINTE") {
            resultats[3] = "ECHEC";
            preuveEchouee = 4;
        } else {
            resultats[3] = "OK";
        }
    } else {
        resultats[3] = "NON_JOUEE";
    }

    // Affichage des quatre preuves.
    cout << "1 COMPILATION " << resultats[0] << '\n';
    cout << "2 TESTS " << resultats[1] << '\n';
    cout << "3 CAPTURES " << resultats[2] << '\n';
    cout << "4 USAGE " << resultats[3] << '\n';

    cout << "COUT " << coutTotal << '\n';

    if (preuveEchouee == 0) {
        cout << "VERDICT RIEN_CASSE\n";
    } else {
        cout << "VERDICT CASSE " << preuveEchouee << '\n';
    }

    return 0;
}
