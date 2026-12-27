#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <sstream>
#include <algorithm>
#include <cctype>

using namespace std;

string encoder(unsigned int c) {
    string r;
    if (c <= 0x7F) {
        r += static_cast<char>(c);
    } else if (c <= 0x7FF) {
        r += static_cast<char>(0xC0 | (c >> 6));
        r += static_cast<char>(0x80 | (c & 0x3F));
    } else {
        r += static_cast<char>(0xE0 | (c >> 12));
        r += static_cast<char>(0x80 | ((c >> 6) & 0x3F));
        r += static_cast<char>(0x80 | (c & 0x3F));
    }
    return r;
}

vector<unsigned int> decoder(const string& s) {
    vector<unsigned int> resultat;
    for (size_t i = 0; i < s.size();) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        unsigned int code = 0;
        size_t longueur = 1;

        if (c < 0x80) {
            code = c;
        } else if ((c & 0xE0) == 0xC0 && i + 1 < s.size()) {
            code = ((c & 0x1F) << 6) |
                   (static_cast<unsigned char>(s[i + 1]) & 0x3F);
            longueur = 2;
        } else if ((c & 0xF0) == 0xE0 && i + 2 < s.size()) {
            code = ((c & 0x0F) << 12) |
                   ((static_cast<unsigned char>(s[i + 1]) & 0x3F) << 6) |
                   (static_cast<unsigned char>(s[i + 2]) & 0x3F);
            longueur = 3;
        } else {
            ++i;
            continue;
        }

        resultat.push_back(code);
        i += longueur;
    }
    return resultat;
}

bool est_lettre(unsigned int c) {
    return (c >= 'A' && c <= 'Z') ||
           (c >= 'a' && c <= 'z') ||
           (c >= 0x00C0 && c <= 0x02AF) ||
           (c >= 0x1E00 && c <= 0x1EFF);
}

bool est_chiffre(unsigned int c) {
    return c >= '0' && c <= '9';
}

unsigned int minuscule(unsigned int c) {
    if (c >= 'A' && c <= 'Z') return c + 32;
    if ((c >= 0x00C0 && c <= 0x00D6) ||
        (c >= 0x00D8 && c <= 0x00DE)) return c + 32;
    if (c == 0x0178) return 0x00FF;
    if (c == 0x1E9E) return 0x00DF;
    return c;
}

vector<string> decouper_mots(const string& ligne) {
    vector<string> mots;
    string mot;

    for (unsigned int c : decoder(ligne)) {
        if (est_lettre(c) || est_chiffre(c)) {
            mot += encoder(minuscule(c));
        } else if (!mot.empty()) {
            mots.push_back(mot);
            mot.clear();
        }
    }

    if (!mot.empty()) mots.push_back(mot);
    return mots;
}

int main() {
    const set<string> excuses = {
        "désolé", "désolée", "désolés",
        "malheureusement", "pardon", "excusez", "hélas"
    };

    const set<string> promesses = {
        "bientôt", "prochaine", "prochainement",
        "futur", "future", "ultérieurement"
    };

    const set<string> jargon = {
        "texture", "sérialiser", "sérialisation",
        "importer", "instance", "compiler", "pointeur",
        "mémoire", "bibliothèque", "shader"
    };

    string ligne;
    int lignes = 0;
    int nb_excuses = 0;
    int nb_promesses = 0;
    int nb_jargons = 0;
    bool faute = false;

    while (getline(cin, ligne)) {
        vector<string> mots = decouper_mots(ligne);
        if (ligne.find_first_not_of(" \t\r\n") == string::npos) continue;

        ++lignes;

        bool excuse = false;
        bool promesse = false;
        bool mot_jargon = false;

        for (const string& mot : mots) {
            if (excuses.count(mot)) excuse = true;
            if (promesses.count(mot)) promesse = true;
            if (jargon.count(mot)) mot_jargon = true;

            if (mot.size() == 4 &&
                mot[0] == '2' && mot[1] == '0' &&
                isdigit(static_cast<unsigned char>(mot[2])) &&
                isdigit(static_cast<unsigned char>(mot[3]))) {
                promesse = true;
            }
        }

        if (excuse || promesse || mot_jargon) {
            cout << lignes;
            if (excuse) cout << " EXCUSE";
            if (promesse) cout << " PROMESSE";
            if (mot_jargon) cout << " JARGON";
            cout << '\n';
            faute = true;
        } else {
            cout << lignes << " OK\n";
        }

        if (excuse) ++nb_excuses;
        if (promesse) ++nb_promesses;
        if (mot_jargon) ++nb_jargons;
    }

    cout << "LIGNES " << lignes << '\n';
    cout << "EXCUSES " << nb_excuses << '\n';
    cout << "PROMESSES " << nb_promesses << '\n';
    cout << "JARGONS " << nb_jargons << '\n';

    bool trop_long = lignes > 20;
    cout << "LONGUEUR " << (trop_long ? "TROP_LONG" : "OK") << '\n';

    string verdict;
    if (lignes == 0) verdict = "VIDE";
    else if (!faute && !trop_long) verdict = "HONNETE";
    else verdict = "A_RECRIRE";

    cout << "VERDICT " << verdict << '\n';
    return 0;
}
