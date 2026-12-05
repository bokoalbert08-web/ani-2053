#include <algorithm>
#include <cmath>
#include <cstdio>

#include "NKCanvas/Renderer/Core/NkRenderer2DTypes.h"

using nkentseu::renderer::NkView2D;

float mesurer_ecart(
    const NkView2D& vue,
    int largeur,
    int hauteur,
    int viewport_largeur,
    int viewport_hauteur,
    long long& exacts
) {
    float matrice[16];
    vue.ToProjectionMatrix(matrice);

    float ecart_max = 0.0f;
    exacts = 0;

    for (int y = 0; y <= hauteur; ++y) {
        for (int x = 0; x <= largeur; ++x) {

            float nx = matrice[0] * static_cast<float>(x)
                     + matrice[4] * static_cast<float>(y)
                     + matrice[12];

            float ny = matrice[1] * static_cast<float>(x)
                     + matrice[5] * static_cast<float>(y)
                     + matrice[13];

            float px = (nx + 1.0f) * 0.5f
                     * static_cast<float>(viewport_largeur);

            float py = (1.0f - ny) * 0.5f
                     * static_cast<float>(viewport_hauteur);

            float erreur_x = std::fabs(px - static_cast<float>(x));
            float erreur_y = std::fabs(py - static_cast<float>(y));

            float erreur = std::max(erreur_x, erreur_y);

            if (erreur == 0.0f) {
                ++exacts;
            }

            if (erreur > ecart_max) {
                ecart_max = erreur;
            }
        }
    }

    return ecart_max;
}

int main() {
    const int dimensions[][2] = {
        {800, 600},
        {1280, 720},
        {1920, 1080},
        {333, 217}
    };

    bool tous_passent = true;

    for (const auto& dimension : dimensions) {
        int largeur = dimension[0];
        int hauteur = dimension[1];

        NkView2D vue;
        vue.center = {
            static_cast<float>(largeur) / 2.0f,
            static_cast<float>(hauteur) / 2.0f
        };
        vue.size = {
            static_cast<float>(largeur),
            static_cast<float>(hauteur)
        };

        long long exacts = 0;

        float ecart = mesurer_ecart(
            vue,
            largeur,
            hauteur,
            largeur,
            hauteur,
            exacts
        );

        long long total =
            static_cast<long long>(largeur + 1) * (hauteur + 1);

        bool ok = ecart < 0.001f;
        tous_passent = tous_passent && ok;

        std::printf(
            "identite %dx%d : ecart max %.9g pixel, %lld exacts sur %lld %s\n",
            largeur,
            hauteur,
            static_cast<double>(ecart),
            exacts,
            total,
            ok ? "OK" : "ECHEC"
        );
    }

    NkView2D vue_zoomee;
    vue_zoomee.center = {400.0f, 300.0f};
    vue_zoomee.size = {400.0f, 300.0f};

    long long exacts_zoom = 0;

    float ecart_zoom = mesurer_ecart(
        vue_zoomee,
        800,
        600,
        800,
        600,
        exacts_zoom
    );

    bool zoom_ok = ecart_zoom > 1.0f;
    tous_passent = tous_passent && zoom_ok;

    std::printf(
        "temoin : une vue zoomee x2 s'ecarte de %.9g pixel %s\n",
        static_cast<double>(ecart_zoom),
        zoom_ok ? "OK" : "ECHEC"
    );

    std::printf(
        "%s\n",
        tous_passent ? "TOUS LES TESTS PASSENT" : "DES TESTS ECHOUENT"
    );

    return tous_passent ? 0 : 1;
}
