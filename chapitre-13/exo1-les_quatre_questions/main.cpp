#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int c1, c2, c3, c4;
    int n;

    string etiquette;

    cin >> etiquette >> c1 >> c2 >> c3 >> c4;
    cin >> n;

    int chez_vous = 0;
    int en_dessous = 0;
    int minutes_total = 0;

    vector<string> plus_une_heure;

    for (int i = 0; i < n; i++) {
        string nom;
        string arrive, lu, ailleurs, temoin;

        cin >> nom;
        cin >> etiquette >> arrive;
        cin >> etiquette >> lu;
        cin >> etiquette >> ailleurs;
        cin >> etiquette >> temoin;

        int questions = 0;
        int minutes = 0;
        string etage;

        // Première question
        questions++;
        minutes += c1;

        if (arrive == "NON") {
            etage = "CHEZ_VOUS";
        } else {
            // Deuxième question
            questions++;
            minutes += c2;

            if (lu == "NON") {
                etage = "EN_DESSOUS";
            } else {
                // Troisième question
                questions++;
                minutes += c3;

                if (ailleurs == "ECHOUE") {
                    etage = "EN_DESSOUS";
                } else {
                    // Quatrième question
                    questions++;
                    minutes += c4;

                    if (temoin == "REPRODUIT") {
                        etage = "EN_DESSOUS";
                    } else {
                        etage = "CHEZ_VOUS";
                    }
                }
            }
        }

        cout << nom << " " << etage << " "
             << questions << " " << minutes << "\n";

        minutes_total += minutes;

        if (etage == "CHEZ_VOUS") {
            chez_vous++;
        } else {
            en_dessous++;
        }

        if (minutes > 60) {
            plus_une_heure.push_back(nom);
        }
    }

    cout << "CHEZ_VOUS " << chez_vous << "\n";
    cout << "EN_DESSOUS " << en_dessous << "\n";
    cout << "MINUTES " << minutes_total << "\n";

    cout << "PLUS_D_UNE_HEURE";

    if (plus_une_heure.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& nom : plus_une_heure) {
            cout << " " << nom;
        }
    }

    cout << "\n";

    return 0;
}
