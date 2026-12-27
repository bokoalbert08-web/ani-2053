#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>

using namespace std;

struct Noeud {
    string nom;
    unordered_map<string, string> entrees;
    unordered_map<string, string> sorties;
};

struct Liaison {
    int source;
    string prise_sortie;
    int destination;
    string prise_entree;
    bool fautive;
};

int main() {
    string politique;
    if (!getline(cin, politique)) {
        return 0;
    }

    vector<Noeud> noeuds;
    unordered_map<string, int> positions;
    unordered_set<string> conversions;
    vector<Liaison> liaisons;

    vector<string> resultats;
    string ligne;

    while (getline(cin, ligne)) {
        istringstream entree(ligne);

        string commande;
        entree >> commande;

        if (commande == "NOEUD") {
            string nom;
            entree >> nom;

            int indice = static_cast<int>(noeuds.size());
            positions[nom] = indice;

            Noeud nouveau;
            nouveau.nom = nom;
            noeuds.push_back(nouveau);
        }

        else if (commande == "ENTREE") {
            string nom, prise, type;
            entree >> nom >> prise >> type;

            auto it = positions.find(nom);
            if (it != positions.end()) {
                noeuds[it->second].entrees[prise] = type;
            }
        }

        else if (commande == "SORTIE") {
            string nom, prise, type;
            entree >> nom >> prise >> type;

            auto it = positions.find(nom);
            if (it != positions.end()) {
                noeuds[it->second].sorties[prise] = type;
            }
        }

        else if (commande == "CONVERSION") {
            string de, vers;
            entree >> de >> vers;

            conversions.insert(de + "\n" + vers);
        }

        else if (commande == "LIER") {
            string nom_a, sortie, nom_b, prise;
            entree >> nom_a >> sortie >> nom_b >> prise;

            string resultat;
            bool fautive = false;

            auto a = positions.find(nom_a);
            auto b = positions.find(nom_b);

            if (a == positions.end() || b == positions.end()) {
                resultat = "REFUSE NOEUD_INCONNU";
            }

            else if (a->second == b->second) {
                resultat = "REFUSE MEME_NOEUD";
            }

            else {
                Noeud& noeud_a = noeuds[a->second];
                Noeud& noeud_b = noeuds[b->second];

                auto sortie_it = noeud_a.sorties.find(sortie);
                auto entree_it = noeud_b.entrees.find(prise);

                if (sortie_it == noeud_a.sorties.end() ||
                    entree_it == noeud_b.entrees.end()) {

                    bool mauvais_sens =
                        noeud_a.entrees.find(sortie) != noeud_a.entrees.end() ||
                        noeud_b.sorties.find(prise) != noeud_b.sorties.end();

                    if (mauvais_sens) {
                        resultat = "REFUSE SENS";
                    } else {
                        resultat = "REFUSE PRISE_INCONNUE";
                    }
                }

                else {
                    string type_sortie = sortie_it->second;
                    string type_entree = entree_it->second;

                    fautive = (type_sortie != type_entree &&
                        conversions.find(type_sortie + "\n" + type_entree)
                        == conversions.end());

                    if (fautive && politique == "EMPECHER") {
                        resultat = "REFUSE TYPE";
                    }

                    else {
                        vector<bool> visite(noeuds.size(), false);
                        vector<int> pile;
                        pile.push_back(b->second);

                        bool boucle = false;

                        while (!pile.empty()) {
                            int courant = pile.back();
                            pile.pop_back();

                            if (courant == a->second) {
                                boucle = true;
                                break;
                            }

                            if (visite[courant]) {
                                continue;
                            }

                            visite[courant] = true;

                            for (const Liaison& l : liaisons) {
                                if (l.source == courant &&
                                    !visite[l.destination]) {
                                    pile.push_back(l.destination);
                                }
                            }
                        }

                        if (boucle) {
                            resultat = "REFUSE BOUCLE";
                        }

                        else {
                            bool remplace = false;

                            auto ancienne = remove_if(
                                liaisons.begin(),
                                liaisons.end(),
                                [&](const Liaison& l) {
                                    if (l.destination == b->second &&
                                        l.prise_entree == prise) {
                                        remplace = true;
                                        return true;
                                    }
                                    return false;
                                }
                            );

                            liaisons.erase(ancienne, liaisons.end());

                            Liaison nouvelle;
                            nouvelle.source = a->second;
                            nouvelle.prise_sortie = sortie;
                            nouvelle.destination = b->second;
                            nouvelle.prise_entree = prise;
                            nouvelle.fautive = fautive;

                            liaisons.push_back(nouvelle);

                            if (fautive && politique == "SIGNALER") {
                                resultat = "ROUGE";
                            } else {
                                resultat = "ACCEPTE";
                            }

                            if (remplace) {
                                resultat += " REMPLACE";
                            }
                        }
                    }
                }
            }

            resultats.push_back(
                "LIER " + nom_a + " " + sortie + " " +
                nom_b + " " + prise + " " + resultat
            );
        }
    }

    for (const string& resultat : resultats) {
        cout << resultat << '\n';
    }

    int fautifs = 0;

    for (const Liaison& l : liaisons) {
        if (l.fautive) {
            fautifs++;
        }
    }

    int signales = (politique == "SIGNALER") ? fautifs : 0;

    cout << "LIENS " << liaisons.size() << '\n';
    cout << "FAUTIFS " << fautifs << '\n';
    cout << "SIGNALES " << signales << '\n';

    vector<bool> ecrits(noeuds.size(), false);
    vector<string> ordre;

    bool progression = true;

    while (progression) {
        progression = false;

        for (size_t i = 0; i < noeuds.size(); i++) {
            if (ecrits[i]) {
                continue;
            }

            bool sources_ecrites = true;

            for (const Liaison& l : liaisons) {
                if (l.destination == static_cast<int>(i) &&
                    !ecrits[l.source]) {
                    sources_ecrites = false;
                    break;
                }
            }

            if (sources_ecrites) {
                ecrits[i] = true;
                ordre.push_back(noeuds[i].nom);
                progression = true;
            }
        }
    }

    cout << "ORDRE";

    if (ordre.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& nom : ordre) {
            cout << " " << nom;
        }
    }

    cout << '\n';

    cout << "EXECUTION "
         << (fautifs > 0 ? "ECHEC" : "OK") << '\n';

    return 0;
}
