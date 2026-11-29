#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>
using namespace std;

bool a_faute(const vector<string>& fautes, const string& faute) {
    return find(fautes.begin(), fautes.end(), faute) != fautes.end();
}

struct Composant {
    int temps = 0;
    bool change = false;
};

void touch(Composant& c, const vector<string>& fautes) {
    if (a_faute(fautes, "DEPUIS_MODIF")) {
        c.temps = 0;
    }

    c.change = true;
}

bool tick(Composant& c, int d, int intervalle,
          const vector<string>& fautes) {

    if (a_faute(fautes, "ZERO_IGNORE") && d <= 0) {
        return false;
    }

    if (d > 0 || (d < 0 && a_faute(fautes, "NEGATIF_COMPTE"))) {
        c.temps += d;
    }

    bool condition_temps;

    if (a_faute(fautes, "STRICT")) {
        condition_temps = c.temps > intervalle;
    }
    else {
        condition_temps = c.temps >= intervalle;
    }

    if (a_faute(fautes, "SANS_SALETE")) {
        return condition_temps;
    }

    return c.change && condition_temps;
}

void saved(Composant& c, const vector<string>& fautes) {
    if (!a_faute(fautes, "SAVED_GARDE_TEMPS")) {
        c.temps = 0;
    }

    if (!a_faute(fautes, "SAVED_GARDE_SALETE")) {
        c.change = false;
    }
}

string secours(const string& document,
               const vector<string>& fautes) {

    if (a_faute(fautes, "SECOURS_FIXE")) {
        return "secours.nkref.auto";
    }

    if (a_faute(fautes, "SECOURS_EST_DOC")) {
        return document;
    }

    if (document.empty()) {
        if (a_faute(fautes, "SANS_NOM_VIDE")) {
            return "";
        }

        return "planche-sans-nom.nkref.auto";
    }

    return document + ".auto";
}

int main() {
    string ligne;

    int detectes = 0;
    int non_detectes = 0;
    vector<string> angles_morts;

    while (getline(cin, ligne)) {
        if (ligne.empty()) {
            continue;
        }

        istringstream entree(ligne);

        string nom;
        entree >> nom;

        vector<string> fautes;
        string faute;

        while (entree >> faute) {
            if (faute != "AUCUN") {
                fautes.push_back(faute);
            }
        }

        if (fautes.empty()) {
            cout << nom << " PASSE\n";
            continue;
        }

        vector<int> echecs_tests;

        // Test 1
        {
            Composant c;
            bool reponse = false;

            for (int i = 0; i < 3600; i++) {
                if (tick(c, 1, 60, fautes)) {
                    reponse = true;
                }
            }

            if (reponse) {
                echecs_tests.push_back(1);
            }
        }

        // Tests 2 et 3 : meme composant
        {
            Composant c;
            touch(c, fautes);

            bool reponse = false;

            for (int i = 0; i < 59; i++) {
                if (tick(c, 1, 60, fautes)) {
                    reponse = true;
                }
            }

            if (reponse) {
                echecs_tests.push_back(2);
            }

            bool derniere_reponse = tick(c, 1, 60, fautes);

            if (!derniere_reponse) {
                echecs_tests.push_back(3);
            }
        }

        // Tests 4 et 5 : meme composant
        {
            Composant c;
            touch(c, fautes);

            for (int i = 0; i < 60; i++) {
                tick(c, 1, 60, fautes);
            }

            saved(c, fautes);

            bool reponse = false;

            for (int i = 0; i < 120; i++) {
                if (tick(c, 1, 60, fautes)) {
                    reponse = true;
                }
            }

            if (reponse) {
                echecs_tests.push_back(4);
            }

            touch(c, fautes);

            if (!tick(c, 0, 60, fautes)) {
                echecs_tests.push_back(5);
            }
        }

        // Test 6
        {
            Composant c;
            touch(c, fautes);
            saved(c, fautes);

            bool reponse = false;

            for (int i = 0; i < 100; i++) {
                if (tick(c, 1, 10, fautes)) {
                    reponse = true;
                }
            }

            if (reponse) {
                echecs_tests.push_back(6);
            }
        }

        // Test 7 : le secours ne doit pas etre le document
        {
            string document = "D:/planches/personnages.nkref";

            if (secours(document, fautes) == document) {
                echecs_tests.push_back(7);
            }
        }

        // Test 8 : le secours doit commencer par le document
        {
            string document = "D:/planches/personnages.nkref";
            string resultat = secours(document, fautes);

            if (resultat.compare(0, document.size(), document) != 0) {
                echecs_tests.push_back(8);
            }
        }

        // Test 9 : le secours sans document ne doit pas etre vide
        {
            if (secours("", fautes).empty()) {
                echecs_tests.push_back(9);
            }
        }

        if (echecs_tests.empty()) {
            cout << nom << " PASSE\n";
            non_detectes++;
            angles_morts.push_back(nom);
        }
        else {
            cout << nom << " ECHOUE";

            for (int numero : echecs_tests) {
                cout << " " << numero;
            }

            cout << "\n";
            detectes++;
        }
    }

    cout << "DETECTES " << detectes << "\n";
    cout << "NON_DETECTES " << non_detectes << "\n";
    cout << "ANGLE_MORT";

    if (angles_morts.empty()) {
        cout << " AUCUN";
    }
    else {
        for (const string& nom : angles_morts) {
            cout << " " << nom;
        }
    }

    cout << "\n";

    return 0;
}
