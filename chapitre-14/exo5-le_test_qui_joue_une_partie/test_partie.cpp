#include <iostream>
#include <string>
#include "Dames/NkDamesRegles.h"
using namespace nkentseu;
using namespace nkentseu::jeux;
struct Resultat {
    int coups = 0, blancs = 0, noirs = 0;
    NkDamesCamp gagnant = NkDamesCamp::NK_BLANC;
    bool ok = true;
    std::string trace;
};
Resultat jouerPartie() {
    NkDamesPartie p; Resultat r;
    while (!p.EstTerminee(r.gagnant) && r.coups < 1000) {
        NkVector<NkDamesCoup> coups; p.CoupsLegaux(coups);
        if (coups.Size() == 0) break;
        const auto &c = coups[0];
        r.trace += std::to_string(c.depR) + "," + std::to_string(c.depC) + "," + std::to_string(c.arrR) + "," + std::to_string(c.arrC) + ";";
        if (!p.Jouer(c)) { r.ok = false; break; }
        ++r.coups;
    }
    bool finie = p.EstTerminee(r.gagnant);
    NkVector<NkDamesCoup> restants; p.CoupsLegaux(restants);
    r.blancs = p.CompterPieces(NkDamesCamp::NK_BLANC);
    r.noirs = p.CompterPieces(NkDamesCamp::NK_NOIR);
    r.ok = r.ok && finie && r.coups < 1000 && restants.Size() == 0 && r.gagnant != p.Trait();
    return r;
}
int main() {
    Resultat a = jouerPartie(), b = jouerPartie();
    const char *g = a.gagnant == NkDamesCamp::NK_BLANC ? "BLANC" : "NOIR";
    std::cout << "partie : " << a.coups << " coups, blancs " << a.blancs << " pieces, noirs " << a.noirs << " pieces, gagnant " << g << (a.ok ? " OK" : " ECHEC") << '\n';
    bool identique = a.ok && b.ok && a.trace == b.trace;
    std::cout << "rejouee : " << (identique ? "identique OK" : "differente ECHEC") << '\n';
    std::cout << (a.ok && identique ? "TOUS LES TESTS PASSENT" : "ECHEC") << '\n';
    return a.ok && identique ? 0 : 1;
}
