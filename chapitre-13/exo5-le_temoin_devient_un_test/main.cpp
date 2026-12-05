#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string mot;
    int largeur, hauteur;

    cin >> mot >> largeur >> hauteur;

    vector<vector<int>> texture(hauteur, vector<int>(largeur));

    for (int y = 0; y < hauteur; y++) {
        for (int x = 0; x < largeur; x++) {
            cin >> texture[y][x];
        }
    }

    int k;
    cin >> k;

    int aveugles = 0;
    int echecs = 0;

    for (int test = 0; test < k; test++) {
        string nom, flip;
        cin >> nom >> flip;

        vector<vector<int>> obtenue(hauteur, vector<int>(largeur));
        vector<vector<int>> attendue(hauteur, vector<int>(largeur));

        for (int y = 0; y < hauteur; y++) {
            for (int x = 0; x < largeur; x++) {
                cin >> obtenue[y][x];
            }
        }

        bool retournerX = flip.find('X') != string::npos;
        bool retournerY = flip.find('Y') != string::npos;

        int pixelX = -1;
        int pixelY = -1;
        int valeurAttendue = 0;

        for (int y = 0; y < hauteur; y++) {
            for (int x = 0; x < largeur; x++) {
                int sourceX = retournerX ? largeur - 1 - x : x;
                int sourceY = retournerY ? hauteur - 1 - y : y;

                attendue[y][x] = texture[sourceY][sourceX];

                if (pixelX == -1 && attendue[y][x] != texture[y][x]) {
                    pixelX = x;
                    pixelY = y;
                    valeurAttendue = attendue[y][x];
                }
            }
        }

        if (pixelX == -1) {
            cout << nom << " AVEUGLE\n";
            aveugles++;
        } else {
            int differences = 0;

            for (int y = 0; y < hauteur; y++) {
                for (int x = 0; x < largeur; x++) {
                    if (obtenue[y][x] != attendue[y][x]) {
                        differences++;
                    }
                }
            }

            cout << nom << " PIXEL "
                 << pixelX << " "
                 << pixelY << " ATTENDU "
                 << valeurAttendue << " ";

            if (differences == 0) {
                cout << "OK\n";
            } else {
                cout << "ECHEC " << differences << "\n";
                echecs++;
            }
        }
    }

    cout << "AVEUGLES " << aveugles << "\n";
    cout << "ECHECS " << echecs << "\n";

    return 0;
}
