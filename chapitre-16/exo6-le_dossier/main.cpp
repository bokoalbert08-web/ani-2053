#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <algorithm>
#include <cctype>

using namespace std;

struct Fichier {
    string chemin;
    long long lignes;
};

bool existe(const unordered_set<string>& chemins,
            const string& chemin) {
    return chemins.find(chemin) != chemins.end();
}

bool est_source(const string& chemin) {
    size_t debut = 0;
    size_t fin = chemin.find('/');

    while (fin != string::npos) {
        if (chemin.substr(debut, fin - debut) == "src") {
            return true;
        }

        debut = fin + 1;
        fin = chemin.find('/', debut);
    }

    size_t point = chemin.find_last_of('.');
    if (point == string::npos) {
        return false;
    }

    string extension = chemin.substr(point);

    return extension == ".cpp" ||
           extension == ".h" ||
           extension == ".hpp" ||
           extension == ".inl";
}

int main() {
    int n;
    cin >> n;

    vector<Fichier> fichiers;
    unordered_set<string> chemins;

    for (int i = 0; i < n; i++) {
        Fichier fichier;
        cin >> fichier.chemin >> fichier.lignes;

        fichiers.push_back(fichier);
        chemins.insert(fichier.chemin);
    }

    int m;
    cin >> m;

    vector<string> besoins;
    for (int i = 0; i < m; i++) {
        string chemin;
        cin >> chemin;
        besoins.push_back(chemin);
    }

    string programme = "";
    bool programme_ok = false;
    bool programme_present = false;

    for (const Fichier& fichier : fichiers) {
        if (fichier.chemin.find('/') == string::npos &&
            fichier.chemin.size() >= 4 &&
            fichier.chemin.substr(fichier.chemin.size() - 4) == ".exe") {
            programme = fichier.chemin;
            programme_present = true;
            break;
        }
    }

    if (!programme_present) {
        cout << "PROGRAMME MANQUE\n";
    } else {
        string nom_minuscule = programme;

        transform(nom_minuscule.begin(), nom_minuscule.end(),
                  nom_minuscule.begin(),
                  [](unsigned char c) {
                      return static_cast<char>(tolower(c));
                  });

        if (nom_minuscule == "a.exe" ||
            nom_minuscule.find("debug") != string::npos) {
            cout << "PROGRAMME DOUTEUX " << programme << '\n';
        } else {
            cout << "PROGRAMME OK " << programme << '\n';
            programme_ok = true;
        }
    }

    vector<string> besoins_absents;

    for (const string& besoin : besoins) {
        if (!existe(chemins, besoin)) {
            besoins_absents.push_back(besoin);
        }
    }

    if (besoins_absents.empty()) {
        cout << "BESOINS OK\n";
    } else {
        cout << "BESOINS MANQUE";
        for (const string& chemin : besoins_absents) {
            cout << " " << chemin;
        }
        cout << '\n';
    }

    bool besoins_ok = besoins_absents.empty();

    string exemple = "MANQUE";
    for (const Fichier& fichier : fichiers) {
        if (fichier.chemin.rfind("exemples/", 0) == 0 &&
            fichier.chemin.size() > 9) {
            exemple = "OK";
            break;
        }
    }

    cout << "EXEMPLE " << exemple << '\n';

    string mode_emploi = "MANQUE";

    for (const Fichier& fichier : fichiers) {
        if (fichier.chemin == "LISEZMOI.txt") {
            if (fichier.lignes == 0) {
                mode_emploi = "MANQUE";
            } else if (fichier.lignes > 11) {
                mode_emploi = "TROP_LONG";
            } else {
                mode_emploi = "OK";
            }
            break;
        }
    }

    cout << "MODE_D_EMPLOI " << mode_emploi << '\n';

    string manques = "MANQUE";
    string contact = "MANQUE";

    for (const Fichier& fichier : fichiers) {
        if (fichier.chemin == "MANQUES.txt" && fichier.lignes > 0) {
            manques = "OK";
        }

        if (fichier.chemin == "CONTACT.txt" && fichier.lignes > 0) {
            contact = "OK";
        }
    }

    cout << "MANQUES " << manques << '\n';
    cout << "CONTACT " << contact << '\n';

    vector<string> sources;

    for (const Fichier& fichier : fichiers) {
        if (est_source(fichier.chemin)) {
            sources.push_back(fichier.chemin);
        }
    }

    cout << "SOURCES " << sources.size() << '\n';

    cout << "A_RETIRER";
    if (sources.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& source : sources) {
            cout << " " << source;
        }
    }
    cout << '\n';

    bool elements_ok =
        exemple == "OK" &&
        mode_emploi == "OK" &&
        manques == "OK" &&
        contact == "OK";

    if (programme_ok && besoins_ok && elements_ok &&
        sources.empty()) {
        cout << "VERDICT LIVRABLE\n";
    } else {
        cout << "VERDICT A_REPRENDRE\n";
    }

    return 0;
}
