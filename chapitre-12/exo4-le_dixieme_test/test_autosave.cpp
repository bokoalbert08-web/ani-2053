#include "NkRefAutosave.h"

#include <cstring>
#include <iostream>

using nkentseu::NkString;

namespace {
int testsPassed = 0;

void Check(bool condition, const char* description) {
    if (condition) {
        ++testsPassed;
        std::cout << testsPassed << " OK " << description << '\n';
    } else {
        std::cout << (testsPassed + 1) << " ECHEC " << description << '\n';
    }
}

bool Same(const NkString& a, const NkString& b) {
    return std::strcmp(a.CStr(), b.CStr()) == 0;
}
}

int main() {
    // 1. Aucun changement pendant une heure.
    {
        nkref::NkRefAutosave autosave(10.0f);
        Check(!autosave.Tick(3600.0f),
              "aucune sauvegarde sans modification");
    }

    // 2. Modification, mais intervalle non atteint.
    {
        nkref::NkRefAutosave autosave(10.0f);
        autosave.Touch();
        Check(!autosave.Tick(9.0f),
              "pas de sauvegarde avant l'intervalle");
    }

    // 3. Intervalle atteint.
    {
        nkref::NkRefAutosave autosave(10.0f);
        autosave.Touch();
        Check(autosave.Tick(10.0f),
              "sauvegarde declenchee a l'intervalle");
    }

    // 4. Pas de nouvelle sauvegarde sans changement.
    {
        nkref::NkRefAutosave autosave(10.0f);
        autosave.Touch();
        const bool due = autosave.Tick(10.0f);
        autosave.Saved();
        Check(due && !autosave.Tick(100.0f),
              "pas de repetition apres Saved sans changement");
    }

    // 5. Modification après une longue attente.
    {
        nkref::NkRefAutosave autosave(10.0f);
        autosave.Tick(15.0f);
        autosave.Touch();
        Check(autosave.Tick(0.0f),
              "modification apres longue attente sauvegardee immediatement");
    }

    // 6. Saved annule une sauvegarde en attente.
    {
        nkref::NkRefAutosave autosave(10.0f);
        autosave.Touch();
        autosave.Tick(5.0f);
        autosave.Saved();
        Check(!autosave.Tick(10.0f),
              "Saved annule la sauvegarde en attente");
    }

    // 7. Le chemin de sauvegarde est différent.
    {
        const NkString document("document.nkref");
        const NkString backup =
            nkref::NkRefAutosave::BackupPath(document);
        Check(!Same(document, backup),
              "chemin de sauvegarde different du document");
    }

    // 8. Le chemin de sauvegarde commence par celui du document.
    {
        const NkString document("projet/planche.nkref");
        const NkString backup =
            nkref::NkRefAutosave::BackupPath(document);
        Check(std::strncmp(backup.CStr(), document.CStr(),
                           document.Length()) == 0,
              "chemin de sauvegarde commencant par celui du document");
    }

    // 9. Chemin de secours si le document est sans nom.
    {
        const NkString document("");
        const NkString backup =
            nkref::NkRefAutosave::BackupPath(document);
        Check(Same(backup, NkString("planche-sans-nom.nkref.auto")),
              "chemin de secours pour document sans nom");
    }

    // 10. Un dt négatif ne fait pas avancer le chronomètre.
    {
        nkref::NkRefAutosave autosave(10.0f);
        autosave.Touch();
        const bool negative = autosave.Tick(-100.0f);
        const bool before = autosave.Tick(9.0f);
        const bool atInterval = autosave.Tick(1.0f);
        Check(!negative && !before && atInterval,
              "un dt negatif ne fait pas avancer le chronometre");
    }

    if (testsPassed == 10) {
        std::cout << "TOUS LES TESTS PASSENT\n";
        return 0;
    }

    std::cout << "ECHEC : " << testsPassed << "/10 tests reussis\n";
    return 1;
}
