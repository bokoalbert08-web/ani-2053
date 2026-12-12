#include <iostream>
#include <string>
#include <unordered_set>

using namespace std;

int main() {
    int n;
    cin >> n;

    int fichiers = 0;
    long long regles = 0;
    long long glue = 0;

    unordered_set<string> dossiers;

    for (int i = 0; i < n; i++) {
        string chemin, genre;
        long long nb_lignes;

        cin >> chemin >> nb_lignes >> genre;

        if (genre == "PROJET") {
            continue;
        }

        fichiers++;

        if (genre == "REGLES") {
            regles += nb_lignes;
        } else if (genre == "GLUE") {
            glue += nb_lignes;
        }

        size_t position = chemin.find_last_of('/');
        string dossier;

        if (position == string::npos) {
            dossier = ".";
        } else {
            dossier = chemin.substr(0, position);
        }

        dossiers.insert(dossier);
    }

    long long lignes = regles + glue;
    string rapport;

    if (regles == 0 && glue == 0) {
        rapport = "AUCUN";
    } else if (regles == 0) {
        rapport = "SANS_REGLES";
    } else if (glue == 0) {
        rapport = "SANS_GLUE";
    } else if (glue >= regles) {
        long long k = glue / regles;
        long long reste = glue % regles;

        if (reste >= (regles + 1) / 2) {
            k++;
        }

        rapport = "1:" + to_string(k);
    } else {
        long long k = regles / glue;
        long long reste = regles % glue;

        if (reste >= (glue + 1) / 2) {
            k++;
        }

        rapport = to_string(k) + ":1";
    }

    string lecture;

    if (fichiers == 0) {
        lecture = "AUCUNE";
    } else if (dossiers.size() >= 2) {
        lecture = "PAR_DOSSIERS";
    } else {
        lecture = "BOUT_EN_BOUT";
    }

    cout << "FICHIERS " << fichiers << '\n';
    cout << "LIGNES " << lignes << '\n';
    cout << "REGLES " << regles << '\n';
    cout << "GLUE " << glue << '\n';
    cout << "RAPPORT " << rapport << '\n';
    cout << "DOSSIERS " << dossiers.size() << '\n';
    cout << "LECTURE " << lecture << '\n';

    return 0;
}
