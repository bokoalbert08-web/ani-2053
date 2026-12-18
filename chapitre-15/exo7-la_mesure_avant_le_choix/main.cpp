#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    long long taille, profondeur, budget;

    if (!(cin >> taille >> profondeur >> budget)) {
        return 0;
    }

    const long long MIO = 1048576;
    const long long par_element = taille * profondeur;

    long long n;
    long long planches = 0;

    while (cin >> n) {
        long long cout_total = par_element * n;

        // Arrondi au centième, moitié exacte vers le haut.
        long long centiemes = (cout_total * 100 + MIO / 2) / MIO;

        cout << n << " COUT " << cout_total
             << " MIO " << centiemes / 100 << "."
             << setfill('0') << setw(2) << centiemes % 100
             << setfill(' ')
             << " VERDICT "
             << (cout_total <= budget ? "INSTANTANE" : "INVERSE")
             << '\n';

        planches++;
    }

    cout << "PLANCHES " << planches << '\n';
    cout << "PAR_ELEMENT " << par_element << '\n';
    cout << "SEUIL " << budget / par_element << '\n';

    return 0;
}
