#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <sstream>

using namespace std;

int main() {

    vector<string> membres;
    set<string> membresVus;

    vector<string> ordreMethodes;
    set<string> methodesVues;
    set<string> methodesPubliques;

    set<string> appelsVus;
    set<string> applications;

    bool moteur = false;
    long long corpsEvites = 0;

    string ligne;

    while (getline(cin, ligne)) {
        stringstream analyse(ligne);
        string genre;

        analyse >> genre;

        if (genre == "MEMBRE") {
            string nom;
            analyse >> nom;

            if (membresVus.insert(nom).second) {
                membres.push_back(nom);
            }
        }

        else if (genre == "METHODE") {
            string nom, acces;
            analyse >> nom >> acces;

            if (methodesVues.insert(nom).second) {
                ordreMethodes.push_back(nom);
            }

            if (acces == "PUBLIQUE") {
                methodesPubliques.insert(nom);
            }
        }

        else if (genre == "APPEL") {
            string chemin;
            analyse >> chemin;

            appelsVus.insert(chemin);

            if (chemin.rfind("Engine/", 0) == 0 ||
                chemin.rfind("Kernel/", 0) == 0) {
                moteur = true;
            }

            else if (chemin.rfind("Applications/", 0) == 0) {
                string prefixe = "Applications/";
                size_t debut = prefixe.size();
                size_t fin = chemin.find('/', debut);

                if (fin != string::npos) {
                    applications.insert(chemin.substr(debut, fin - debut));
                }
            }
        }

        else if (genre == "CORPS") {
            string nom;
            long long nombreLignes;

            analyse >> nom >> nombreLignes;
            corpsEvites += nombreLignes;
        }
    }

    cout << "POSSEDE " << membres.size();
    for (const string& nom : membres) {
        cout << " " << nom;
    }
    cout << '\n';

    cout << "APPELE_PAR ";
    if (appelsVus.empty()) {
        cout << "PERSONNE";
    }
    else if (moteur) {
        cout << "MOTEUR";
    }
    else if (applications.size() == 1) {
        cout << "UNE_APPLICATION " << *applications.begin();
    }
    else {
        cout << "APPLICATIONS " << applications.size();
    }
    cout << '\n';

    cout << "APPELANTS " << appelsVus.size() << '\n';

    cout << "PROMET " << methodesPubliques.size();
    for (const string& nom : ordreMethodes) {
        if (methodesPubliques.count(nom)) {
            cout << " " << nom;
        }
    }
    cout << '\n';

    cout << "CORPS_EVITES " << corpsEvites << '\n';

    cout << "VERDICT ";
    if (membres.size() <= 3) {
        cout << "SIMPLE";
    }
    else {
        cout << "RICHE";
    }
    cout << '\n';

    return 0;
}
