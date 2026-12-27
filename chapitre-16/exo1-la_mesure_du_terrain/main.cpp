#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

struct Fichier {
    string nom;
    string lieu;
    long long lignes;
};

int main() {
    int n;
    cin >> n;

    vector<Fichier> fichiers(n);
    unordered_map<string, int> positions;
    unordered_map<string, int> positions_lieux;
    vector<string> lieux;
    vector<long long> totaux_lieux;

    long long total = 0;

    for (int i = 0; i < n; i++) {
        cin >> fichiers[i].nom
            >> fichiers[i].lieu
            >> fichiers[i].lignes;

        positions[fichiers[i].nom] = i;
        total += fichiers[i].lignes;

        if (positions_lieux.find(fichiers[i].lieu) ==
            positions_lieux.end()) {
            positions_lieux[fichiers[i].lieu] = lieux.size();
            lieux.push_back(fichiers[i].lieu);
            totaux_lieux.push_back(0);
        }

        int indice_lieu = positions_lieux[fichiers[i].lieu];
        totaux_lieux[indice_lieu] += fichiers[i].lignes;
    }

    int m;
    cin >> m;

    vector<vector<int>> inclusions(n);
    vector<bool> inclus(n, false);

    for (int i = 0; i < m; i++) {
        string a, b;
        cin >> a >> b;

        int source = positions[a];
        int destination = positions[b];

        inclusions[source].push_back(destination);
        inclus[destination] = true;
    }

    vector<int> entrees;

    for (int i = 0; i < n; i++) {
        if (!inclus[i]) {
            entrees.push_back(i);
        }
    }

    long long entrees_total = 0;
    long long maximum = -1;
    string commencer_par = "AUCUN";

    for (int entree : entrees) {
        entrees_total += fichiers[entree].lignes;

        vector<bool> visite(n, false);
        vector<int> pile;
        pile.push_back(entree);

        long long avec = 0;

        while (!pile.empty()) {
            int courant = pile.back();
            pile.pop_back();

            if (visite[courant]) {
                continue;
            }

            visite[courant] = true;
            avec += fichiers[courant].lignes;

            for (int suivant : inclusions[courant]) {
                if (!visite[suivant]) {
                    pile.push_back(suivant);
                }
            }
        }

        cout << fichiers[entree].nom
             << " SEUL " << fichiers[entree].lignes
             << " AVEC " << avec << '\n';

        if (avec > maximum) {
            maximum = avec;
            commencer_par = fichiers[entree].nom;
        }
    }

    for (size_t i = 0; i < lieux.size(); i++) {
        cout << "LIEU " << lieux[i]
             << " " << totaux_lieux[i] << '\n';
    }

    long long cachees = total - entrees_total;

    cout << "TOTAL " << total << '\n';
    cout << "ENTREES " << entrees_total << '\n';
    cout << "CACHEES " << cachees << '\n';
    cout << "COMMENCER_PAR " << commencer_par << '\n';

    long long part = 0;

    if (maximum >= 0 && total > 0) {
        part = (100 * maximum) / total;
    }

    cout << "PART " << part << '\n';

    return 0;
}
