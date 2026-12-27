#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <sstream>

using namespace std;

struct Note {
    string heure;
    string genre;
    int secondes;
    int valeur;
    int cout;
    string nom;
};

struct Correction {
    string nom;
    int valeur;
    int cout;
    int position;
};

int convertir_temps(const string& heure) {
    int minutes = 0;
    int secondes = 0;
    char deux_points;
    istringstream flux(heure);
    flux >> minutes >> deux_points >> secondes;
    return minutes * 60 + secondes;
}

int main() {
    vector<Note> notes;
    string ligne;

    while (getline(cin, ligne)) {
        if (ligne.empty()) continue;

        Note n;
        istringstream flux(ligne);

        if (!(flux >> n.heure >> n.genre >> n.secondes
                    >> n.valeur >> n.cout >> n.nom)) {
            continue;
        }

        if (n.genre == "HESITATION" && n.secondes < 3) {
            continue;
        }

        notes.push_back(n);
    }

    int hesitations = 0;
    int questions = 0;
    int contournements = 0;
    int non_essayes = 0;
    int abandons = 0;
    int annulations = 0;

    string premiere_annulation = "AUCUNE";
    vector<string> plus_grave;
    vector<Correction> corrections;
    map<string, int> index_correction;

    for (const Note& n : notes) {
        if (n.genre == "HESITATION") ++hesitations;
        else if (n.genre == "QUESTION") ++questions;
        else if (n.genre == "CONTOURNEMENT") ++contournements;
        else if (n.genre == "NON_ESSAYE") ++non_essayes;
        else if (n.genre == "ABANDON") {
            ++abandons;
            plus_grave.push_back(n.nom);
        } else if (n.genre == "ANNULATION") {
            ++annulations;
            if (premiere_annulation == "AUCUNE") {
                premiere_annulation = n.heure;
            }
        }

        auto trouve = index_correction.find(n.nom);

        if (trouve == index_correction.end()) {
            int position = static_cast<int>(corrections.size());
            index_correction[n.nom] = position;
            corrections.push_back({
                n.nom, n.valeur, n.cout, position
            });
        } else {
            Correction& c = corrections[trouve->second];
            c.valeur = max(c.valeur, n.valeur);
        }
    }

    vector<Correction> jour_meme;
    vector<Correction> ensuite;

    for (const Correction& c : corrections) {
        if (c.cout <= 5) jour_meme.push_back(c);
        else ensuite.push_back(c);
    }

    sort(ensuite.begin(), ensuite.end(),
         [](const Correction& a, const Correction& b) {
             if (a.valeur != b.valeur) return a.valeur > b.valeur;
             if (a.cout != b.cout) return a.cout < b.cout;
             return a.position < b.position;
         });

    cout << "NOTES " << notes.size() << '\n';
    cout << "HESITATIONS " << hesitations << '\n';
    cout << "QUESTIONS " << questions << '\n';
    cout << "CONTOURNEMENTS " << contournements << '\n';
    cout << "NON_ESSAYES " << non_essayes << '\n';
    cout << "ABANDONS " << abandons << '\n';
    cout << "ANNULATIONS " << annulations << '\n';
    cout << "PREMIERE_ANNULATION " << premiere_annulation << '\n';

    cout << "LE_PLUS_GRAVE";
    if (plus_grave.empty()) cout << " AUCUN";
    else {
        for (const string& nom : plus_grave) cout << " " << nom;
    }
    cout << '\n';

    cout << "JOUR_MEME";
    if (jour_meme.empty()) cout << " AUCUN";
    else {
        for (const Correction& c : jour_meme) cout << " " << c.nom;
    }
    cout << '\n';

    cout << "ENSUITE";
    if (ensuite.empty()) cout << " AUCUN";
    else {
        for (const Correction& c : ensuite) cout << " " << c.nom;
    }
    cout << '\n';

    return 0;
}
