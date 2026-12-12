#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    int n;
    cin >> n;

    vector<string> maintenant;
    vector<string> decouper;
    vector<string> en_passant;
    vector<string> jamais;

    int offerts = 0;
    int manques = 0;
    int dettes = 0;
    int ecartes = 0;

    for (int i = 0; i < n; i++) {
        string type;
        string nom;
        cin >> type >> nom;

        if (type == "QUESTION") {
            string reponse;
            string valeur;
            string cout;

            cin >> reponse >> valeur >> cout;

            if (reponse == "OUI") {
                offerts++;
            } else {
                manques++;

                if (valeur == "FORTE" && cout == "FAIBLE") {
                    maintenant.push_back(nom);
                } else if (valeur == "FORTE" && cout == "ELEVE") {
                    decouper.push_back(nom);
                } else if (valeur == "FAIBLE" && cout == "FAIBLE") {
                    en_passant.push_back(nom);
                } else if (valeur == "FAIBLE" && cout == "ELEVE") {
                    jamais.push_back(nom);
                }
            }
        } else if (type == "DETTE") {
            dettes++;
        } else {
            ecartes++;
        }
    }

    for (const string& nom : maintenant) {
        cout << nom << " MAINTENANT\n";
    }

    for (const string& nom : decouper) {
        cout << nom << " DECOUPER\n";
    }

    for (const string& nom : en_passant) {
        cout << nom << " EN_PASSANT\n";
    }

    for (const string& nom : jamais) {
        cout << nom << " JAMAIS\n";
    }

    cout << "OFFERTS " << offerts << '\n';
    cout << "MANQUES " << manques << '\n';
    cout << "DETTES " << dettes << '\n';
    cout << "ECARTES " << ecartes << '\n';

    if (manques == 0) {
        cout << "LISTE VIDE\n";
    } else if (manques >= 3 && jamais.empty()) {
        cout << "LISTE SANS_REFUS\n";
    } else {
        cout << "LISTE DECIDEE\n";
    }

    return 0;
}
