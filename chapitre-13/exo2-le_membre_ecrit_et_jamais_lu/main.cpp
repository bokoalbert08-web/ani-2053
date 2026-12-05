#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <sstream>

using namespace std;

int main() {
    string ligne;

    vector<string> ordre_declaration;
    set<string> membres_declares;

    map<string, string> premieres_ecritures;
    set<string> membres_lus;

    vector<pair<string, string>> getters;
    set<string> getters_appeles;

    int ignores = 0;

    while (getline(cin, ligne)) {
        if (ligne.empty()) {
            continue;
        }

        istringstream flux(ligne);

        string lieu, genre;
        flux >> lieu >> genre;

        if (genre == "COMMENTE") {
            ignores++;
            continue;
        }

        if (genre == "DECL") {
            string membre;
            flux >> membre;

            if (membres_declares.insert(membre).second) {
                ordre_declaration.push_back(membre);
            }
        }

        else if (genre == "ECRIT") {
            string membre;
            flux >> membre;

            if (premieres_ecritures.find(membre) == premieres_ecritures.end()) {
                premieres_ecritures[membre] = lieu;
            }
        }

        else if (genre == "LU") {
            string membre;
            flux >> membre;

            membres_lus.insert(membre);
        }

        else if (genre == "GETTER") {
            string fonction, membre;
            flux >> fonction >> membre;

            getters.push_back({fonction, membre});
        }

        else if (genre == "APPEL") {
            string fonction;
            flux >> fonction;

            getters_appeles.insert(fonction);
        }
    }

    int morts = 0;

    for (const string& membre : ordre_declaration) {

        if (premieres_ecritures.find(membre) == premieres_ecritures.end()) {
            cout << membre << " JAMAIS_ECRIT\n";
        }

        else {
            bool vivant = membres_lus.count(membre) > 0;

            for (const auto& getter : getters) {
                if (getter.second == membre &&
                    getters_appeles.count(getter.first) > 0) {
                    vivant = true;
                    break;
                }
            }

            if (vivant) {
                cout << membre << " VIVANT\n";
            }

            else {
                cout << membre << " MORT "
                     << premieres_ecritures[membre] << "\n";

                morts++;
            }
        }
    }

    cout << "MORTS " << morts << "\n";
    cout << "IGNORES " << ignores << "\n";

    return 0;
}
