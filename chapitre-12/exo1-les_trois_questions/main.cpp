
#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    string mot;
    int k;

    cin >> mot >> k;

    vector<string> intouchables;

    for (int i = 0; i < k; i++) {
        string partie;
        cin >> partie;
        intouchables.push_back(partie);
    }

    int n;
    cin >> n;

    int purs = 0;
    int a_revoir = 0;
    int filets_a_poser = 0;

    vector<string> prets;

    for (int i = 0; i < n; i++) {
        string nom;
        int b;

        cin >> nom >> b;

        vector<string> besoins;

        for (int j = 0; j < b; j++) {
            string besoin;
            cin >> besoin;
            besoins.push_back(besoin);
        }

        int t;
        cin >> t;

        vector<string> modifications;

        for (int j = 0; j < t; j++) {
            string modification;
            cin >> modification;
            modifications.push_back(modification);
        }

        int e;
        cin >> e;

        // Première question : où le composant doit-il vivre ?
        string lieu = "FICHIER_PUR";

        for (string besoin : besoins) {
            if (besoin == "FENETRE" ||
                besoin == "SOURIS" ||
                besoin == "CLAVIER" ||
                besoin == "GPU") {
                lieu = "GLUE";
                break;
            }
        }

        if (lieu != "GLUE") {
            for (string besoin : besoins) {
                if (besoin == "DISQUE" ||
                    besoin == "HORLOGE" ||
                    besoin == "RESEAU") {
                    lieu = "DECOUPER";
                    break;
                }
            }
        }

        // Deuxième question : touche-t-il une partie intouchable ?
        string touche = "INTACT";
        string partie_touchee;

        for (string partie : intouchables) {
            for (string modification : modifications) {
                if (modification == partie) {
                    partie_touchee = partie;
                    break;
                }
            }

            if (!partie_touchee.empty()) {
                break;
            }
        }

        if (!partie_touchee.empty()) {
            touche = "REVOIR";
        }

        // Troisième question : existe-t-il déjà des tests ?
        string filet;

        if (e == 0) {
            filet = "FILET_D_ABORD";
        } else {
            filet = "FILET_EXISTANT";
        }

        // Affichage du composant
        cout << nom << " " << lieu << " ";

        if (touche == "REVOIR") {
            cout << "REVOIR " << partie_touchee << " ";
            a_revoir++;
        } else {
            cout << "INTACT ";
        }

        cout << filet << "\n";

        // Calcul des statistiques
        if (lieu == "FICHIER_PUR") {
            purs++;
        }

        if (filet == "FILET_D_ABORD") {
            filets_a_poser++;
        }

        if (touche == "INTACT" && filet == "FILET_EXISTANT") {
            prets.push_back(nom);
        }
    }

    // Résultats finaux
    cout << "PURS " << purs << "\n";
    cout << "A_REVOIR " << a_revoir << "\n";
    cout << "FILETS_A_POSER " << filets_a_poser << "\n";

    cout << "PRETS";

    if (prets.empty()) {
        cout << " AUCUN";
    } else {
        for (string nom : prets) {
            cout << " " << nom;
        }
    }

    cout << "\n";

    return 0;
}
