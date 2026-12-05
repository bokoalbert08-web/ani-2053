#include <iostream>
#include <string>
#include <utility>

using namespace std;

int main() {
    string mot;
    long long largeur, hauteur;

    cin >> mot >> largeur >> hauteur;

    long long cx, cy, zoom;
    cin >> mot >> cx >> cy >> mot >> zoom;

    auto projeter = [&](long long x, long long y) {
        long long px = (x - cx) * zoom + largeur / 2;
        long long py = (y - cy) * zoom + hauteur / 2;

        return make_pair(px, py);
    };

    int n;
    cin >> n;

    int repares = 0;
    int casses = 0;
    int intacts = 0;

    for (int i = 0; i < n; i++) {
        string nom, genre;
        long long x, y;

        cin >> nom >> genre >> x >> y;

        long long vouluX, vouluY;
        long long avantX, avantY;
        long long apresX, apresY;

        auto projection = projeter(x, y);

        if (genre == "MONDE") {
            vouluX = projection.first;
            vouluY = projection.second;

            avantX = x;
            avantY = y;

            apresX = projection.first;
            apresY = projection.second;

        } else if (genre == "MAIN") {
            vouluX = projection.first;
            vouluY = projection.second;

            avantX = projection.first;
            avantY = projection.second;

            auto doubleProjection = projeter(avantX, avantY);

            apresX = doubleProjection.first;
            apresY = doubleProjection.second;

        } else {
            vouluX = x;
            vouluY = y;

            avantX = x;
            avantY = y;

            apresX = projection.first;
            apresY = projection.second;
        }

        bool justeAvant =
            avantX == vouluX && avantY == vouluY;

        bool justeApres =
            apresX == vouluX && apresY == vouluY;

        string statut;

        if (justeAvant && justeApres) {
            statut = "INTACT";
            intacts++;
        } else if (!justeAvant && justeApres) {
            statut = "REPARE";
            repares++;
        } else {
            statut = "CASSE";
            casses++;
        }

        cout << nom
             << " AVANT " << avantX << " " << avantY
             << " APRES " << apresX << " " << apresY
             << " " << statut << "\n";
    }

    cout << "REPARES " << repares << "\n";
    cout << "CASSES " << casses << "\n";
    cout << "INTACTS " << intacts << "\n";

    return 0;
}
