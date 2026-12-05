#include <iostream>
#include <string>

using namespace std;

int main() {
    string moteur;
    cin >> moteur;

    string correction;
    cin >> correction;

    int n;
    cin >> n;

    int echecs = 0;
    int aveugles = 0;

    for (int i = 0; i < n; i++) {
        string nom;
        int x, y, w, h, fx, fy;

        cin >> nom >> x >> y >> w >> h >> fx >> fy;

        int u0_attendu = fx ? x + w : x;
        int v0_attendu = fy ? y + h : y;
        int u1_attendu = fx ? x : x + w;
        int v1_attendu = fy ? y : y + h;

        int u0_moteur = x;
        int v0_moteur = y;
        int u1_moteur = x + w;
        int v1_moteur = y + h;

        if (correction == "AVEC_CORRECTION") {
            u0_moteur = u0_attendu;
            v0_moteur = v0_attendu;
            u1_moteur = u1_attendu;
            v1_moteur = v1_attendu;
        }

        string verdict;

        if (fx == 0 && fy == 0) {
            verdict = "AVEUGLE";
            aveugles++;
        } else if (
            u0_moteur == u0_attendu &&
            v0_moteur == v0_attendu &&
            u1_moteur == u1_attendu &&
            v1_moteur == v1_attendu
        ) {
            verdict = "OK";
        } else {
            verdict = "ECHEC";
            echecs++;
        }

        cout << nom << " "
             << u0_moteur << " "
             << v0_moteur << " "
             << u1_moteur << " "
             << v1_moteur << " "
             << verdict << "\n";
    }

    cout << "ECHECS " << echecs << "\n";
    cout << "AVEUGLES " << aveugles << "\n";

    if (echecs > 0) {
        cout << "DEFAUT_PROUVE OUI\n";
    } else {
        cout << "DEFAUT_PROUVE NON\n";
    }

    return 0;
}
