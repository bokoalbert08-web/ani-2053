#include "NkRefAutosave.h"
#include "NkRefAutosaveModif.h"

#include <iostream>

template <typename Autosave>
bool TestDistinction() {
    Autosave autosave(60.0f);

    for (int i = 0; i < 600; ++i) {
        autosave.Tick(1.0f);
    }

    autosave.Touch();

    return autosave.Tick(1.0f);
}

template <typename Autosave>
void Scenario(const char* nom) {
    Autosave autosave(60.0f);

    int secours = 0;

    for (int appel = 1; appel <= 3600; ++appel) {
        if (appel == 150) {
            autosave.Touch();
        }

        if (autosave.Tick(1.0f)) {
            if (secours == 0) {
                secours = appel;
            }
            autosave.Saved();
        }
    }

    const int fenetre = secours - 150;
    const bool avantDepart = secours <= 170;

    std::cout << nom
              << " : touche 150, secours " << secours
              << ", fenetre " << fenetre
              << ", avant le depart : "
              << (avantDepart ? "oui" : "non")
              << '\n';
}

int main() {
    const bool sauvegarde = TestDistinction<nkref::NkRefAutosave>();
    const bool modification =
        TestDistinction<nkref::NkRefAutosaveModif>();

    std::cout << "distingue : sauvegarde "
              << (sauvegarde ? "OK" : "ECHEC")
              << ", modification "
              << (modification ? "OK" : "ECHEC")
              << '\n';

    Scenario<nkref::NkRefAutosave>("depuis la sauvegarde");

    Scenario<nkref::NkRefAutosaveModif>("depuis la modification");

    return 0;
}
