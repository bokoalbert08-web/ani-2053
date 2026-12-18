#include <iostream>
#include <string>
#include <set>

using namespace std;

int main() {
    long long elements, taille;
    int m;

    cin >> elements >> taille;
    cin >> m;

    long long totalInverse = 0;
    long long totalInstantane = 0;
    int plusCheres = 0;

    set<string> genres;

    for (int i = 0; i < m; i++) {
        string operation;
        long long k = 0;

        cin >> operation;

        if (operation != "REORDONNER") {
            cin >> k;
        }

        genres.insert(operation);

        long long instantane = elements * taille;
        long long inverse = 0;

        if (operation == "DEPLACER") {
            inverse = 8 + 4 * k;
        }
        else if (operation == "TOURNER") {
            inverse = 4 + 4 * k;
        }
        else if (operation == "REORDONNER") {
            inverse = 8;
        }
        else if (operation == "SUPPRIMER") {
            inverse = k * (taille + 4);
        }
        else if (operation == "RANGER") {
            inverse = 12 * k;
        }
        else if (operation == "AJOUTER") {
            inverse = 4 * k;
        }

        cout << operation
             << " INVERSE " << inverse
             << " INSTANTANE " << instantane
             << " RETENU ";

        if (inverse < instantane) {
            cout << "INVERSE\n";
        }
        else {
            cout << "INSTANTANE\n";
            plusCheres++;
        }

        totalInverse += inverse;
        totalInstantane += instantane;

        if (operation == "SUPPRIMER") {
            elements -= k;
        }
        else if (operation == "AJOUTER") {
            elements += k;
        }
    }

    cout << "TOTAL_INVERSE " << totalInverse << '\n';
    cout << "TOTAL_INSTANTANE " << totalInstantane << '\n';
    cout << "INVERSES_A_ECRIRE " << genres.size() << '\n';
    cout << "PLUS_CHERES " << plusCheres << '\n';
    cout << "ELEMENTS " << elements << '\n';

    return 0;
}
