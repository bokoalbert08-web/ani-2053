#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

struct Ligne {
    int numero;
    string auteur;
    vector<int> dependances;
    string texte;
    bool gardee = true;
};

int main() {
    string premiere_ligne;
    getline(cin, premiere_ligne);

    istringstream lecture_defaut(premiere_ligne);

    string mot;
    int nombre_defauts;

    lecture_defaut >> mot >> nombre_defauts;

    vector<int> defauts(nombre_defauts);

    for (int i = 0; i < nombre_defauts; ++i) {
        lecture_defaut >> defauts[i];
    }

    int n;
    cin >> n;
    cin.ignore();

    vector<Ligne> lignes(n);

    for (int i = 0; i < n; ++i) {
        string contenu;
        getline(cin, contenu);

        istringstream lecture(contenu);

        int nombre_dependances;

        lecture >> lignes[i].numero;
        lecture >> lignes[i].auteur;
        lecture >> nombre_dependances;

        for (int j = 0; j < nombre_dependances; ++j) {
            int dependance;
            lecture >> dependance;
            lignes[i].dependances.push_back(dependance);
        }

        getline(lecture, lignes[i].texte);

        if (!lignes[i].texte.empty() && lignes[i].texte[0] == ' ') {
            lignes[i].texte.erase(0, 1);
        }
    }

    int essais = 0;
    int refus = 0;

    vector<int> decisives;

    for (int i = n - 1; i >= 0; --i) {
        if (!lignes[i].gardee) {
            continue;
        }

        ++essais;

        lignes[i].gardee = false;

        bool compile = true;

        for (const Ligne& ligne : lignes) {
            if (!ligne.gardee) {
                continue;
            }

            for (int dependance : ligne.dependances) {
                if (!lignes[dependance - 1].gardee) {
                    compile = false;
                    break;
                }
            }

            if (!compile) {
                break;
            }
        }

        if (!compile) {
            lignes[i].gardee = true;
            ++refus;
            continue;
        }

        bool defaut_present = true;

        for (int numero : defauts) {
            if (!lignes[numero - 1].gardee) {
                defaut_present = false;
                break;
            }
        }

        if (!defaut_present) {
            lignes[i].gardee = true;
            decisives.push_back(lignes[i].numero);
        }
    }

    int nombre_lignes = 0;

    for (const Ligne& ligne : lignes) {
        if (ligne.gardee) {
            ++nombre_lignes;
            cout << ligne.numero << " " << ligne.texte << '\n';
        }
    }

    cout << "LIGNES " << nombre_lignes << '\n';
    cout << "ESSAIS " << essais << '\n';
    cout << "REFUS " << refus << '\n';

    sort(decisives.begin(), decisives.end());

    cout << "DECISIVES";

    for (int numero : decisives) {
        cout << " " << numero;
    }

    cout << '\n';

    int plus_petite_ligne_app = -1;

    for (int numero : decisives) {
        if (lignes[numero - 1].auteur == "APP") {
            if (plus_petite_ligne_app == -1 ||
                numero < plus_petite_ligne_app) {
                plus_petite_ligne_app = numero;
            }
        }
    }

    if (plus_petite_ligne_app != -1) {
        cout << "VERDICT REGARDEZ_LIGNE "
             << plus_petite_ligne_app << '\n';
    } else {
        cout << "VERDICT TEMOIN_A_ENVOYER\n";
    }

    return 0;
}
