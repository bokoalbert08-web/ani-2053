#include <iostream>
#include <string>
#include <vector>
#include "NKThreading/NkThreadPool.h"
#include "NKThreading/NkSemaphore.h"

using namespace nkentseu::threading;

void essai(bool basseEnPremier) {
    NkSemaphore feu(0u), pret(0u);
    NkThreadPool pool(1u);
    std::vector<std::string> ordre;

    pool.Enqueue([&]() {
        (void)pret.Release();
        feu.Acquire();
    });
    pret.Acquire();

    auto basse = [&]() { ordre.emplace_back("basse"); };
    auto haute = [&]() { ordre.emplace_back("haute"); };

    if (basseEnPremier) {
        pool.EnqueuePriority(basse, -2);
        pool.EnqueuePriority(haute, 2);
    } else {
        pool.EnqueuePriority(haute, 2);
        pool.EnqueuePriority(basse, -2);
    }

    (void)feu.Release();
    pool.Join();

    bool correct = ordre[0] == "haute" && ordre[1] == "basse";
    std::cout << (basseEnPremier ? "basse soumise en premier" :
                  "haute soumise en premier")
              << " : obtenu " << ordre[0] << " puis " << ordre[1]
              << ", attendu haute puis basse "
              << (correct ? "OK" : "ECHEC") << '\n';
}

int main() {
    essai(true);
    essai(false);
    return 0;
}
