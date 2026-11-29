#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Modification {
    string nom;
    int lignes = 0;
    int contacts = 0;
    int touchees = 0;
};

int main() {
    vector<Modification> modifications;

    string ligne;
    int modificationCourante = -1;

    bool fichierExistant = false;
    bool blocActif = false;

    while (getline(cin, ligne)) {
        if (ligne.find_first_not_of(" \t\r") == string::npos) {
            continue;
        }

        istringstream lecture(ligne);
        string commande;
        lecture >> commande;

        if (commande == "PATCH") {
            string nom;
            lecture >> nom;

            Modification nouvelle;
            nouvelle.nom = nom;

            modifications.push_back(nouvelle);
            modificationCourante =
                static_cast<int>(modifications.size()) - 1;

            fichierExistant = false;
            blocActif = false;
        }
        else if (commande == "FICHIER") {
            string nomFichier;
            string type;

            lecture >> nomFichier >> type;

            fichierExistant = (type == "EXISTANT");
            blocActif = false;
        }
        else {
            if (modificationCourante == -1) {
                continue;
            }

            size_t position = ligne.find_first_not_of(" \t\r");

            if (position == string::npos) {
                continue;
            }

            char signe = ligne[position];

            if (signe == '+' || signe == '-') {
                Modification &modification =
                    modifications[modificationCourante];

                modification.lignes++;

                if (fichierExistant) {
                    if (!blocActif) {
                        modification.contacts++;
                        blocActif = true;
                    }

                    if (signe == '-') {
                        modification.touchees++;
                    }
                }
            }
            else if (signe == '=') {
                blocActif = false;
            }
        }
    }

    if (modifications.empty()) {
        cout << "AUCUN\n";
        return 0;
    }

    int meilleurRisque = 0;
    int plusCourt = 0;

    for (size_t i = 0; i < modifications.size(); i++) {
        const Modification &m = modifications[i];

        int risque = m.contacts + m.touchees;

        cout << m.nom
             << " LIGNES " << m.lignes
             << " CONTACTS " << m.contacts
             << " TOUCHEES " << m.touchees
             << " RISQUE " << risque
             << " VERDICT "
             << (m.touchees == 0 ? "AJOUT" : "MODIFICATION")
             << '\n';

        if (i == 0 ||
            risque < modifications[meilleurRisque].contacts
                         + modifications[meilleurRisque].touchees) {
            meilleurRisque = static_cast<int>(i);
        }

        if (i == 0 ||
            m.lignes < modifications[plusCourt].lignes) {
            plusCourt = static_cast<int>(i);
        }
    }

    cout << "LE_PLUS_SUR "
         << modifications[meilleurRisque].nom << '\n';

    cout << "LE_PLUS_COURT "
         << modifications[plusCourt].nom << '\n';

    return 0;
}
