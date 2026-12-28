#include "NKGraph/NkGraphDocument.h"

#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <cstring>

using namespace nkentseu::graph;
using namespace nkentseu;

static NkGraphValue lireEntree(
    const NkEvalStep& step,
    int32 socket,
    const std::vector<std::vector<NkGraphValue>>& valeurs,
    const NkNode* node)
{
    for (uint32 i = 0; i < (uint32)step.inputs.Size(); ++i) {
        const NkEvalInput& entree = step.inputs[i];

        if (entree.dstSocket != socket)
            continue;

        if (entree.srcStep != NK_EVAL_NO_SOURCE &&
            entree.srcStep < valeurs.size() &&
            entree.srcSocket >= 0 &&
            (uint32)entree.srcSocket < valeurs[entree.srcStep].size()) {
            return valeurs[entree.srcStep][entree.srcSocket];
        }

        break;
    }

    if (socket >= 0 && (uint32)socket < (uint32)node->sockets.Size()) {
        const NkGraphValue& defaut = node->sockets[(uint32)socket].defaultValue;
        if (defaut.IsSet())
            return defaut;
    }

    return NkGraphValue();
}

int main()
{
    NkGraphDocument document;
    const uint32 indexGraphe = document.AddGraph("principal");
    document.SetRoot(indexGraphe);

    NkNodeGraph& graphe = document.GraphAt(indexGraphe);

    const NkTypeId reel = graphe.RegisterType("reel");
    const NkTypeId texte = graphe.RegisterType("texte");

    // Le moteur autorise la liaison reel -> texte.
    // La conversion effective sera faite par notre evaluateur.
    graphe.AllowConversion(reel, texte);

    const NkNodeId evenement = graphe.AddNode("evenement", "Départ");
    const NkNodeId addition = graphe.AddNode("addition", "Addition");
    const NkNodeId afficher = graphe.AddNode("afficher", "Affichage");

    graphe.AddSocket(evenement, "apres", reel,
                     NkSocketDir::Output, NkSocketFamily::Exec);

    graphe.AddSocket(addition, "A", reel, NkSocketDir::Input);
    graphe.AddSocket(addition, "B", reel, NkSocketDir::Input);
    graphe.AddSocket(addition, "resultat", reel, NkSocketDir::Output);

    graphe.AddSocket(afficher, "avant", reel,
                     NkSocketDir::Input, NkSocketFamily::Exec);
    graphe.AddSocket(afficher, "texte", texte, NkSocketDir::Input);

    graphe.SetSocketDefault(addition, "A", NkSocketDir::Input,
                            NkValueReal(reel, 2.0f));
    graphe.SetSocketDefault(addition, "B", NkSocketDir::Input,
                            NkValueReal(reel, 3.0f));

    const NkLinkError lienExec =
        graphe.Connect(evenement, "apres", afficher, "avant");

    const NkLinkError lienDonnee =
        graphe.Connect(addition, "resultat", afficher, "texte");

    std::cout << "Connexion execution : " << NkLinkErrorName(lienExec) << '\n';
    std::cout << "Connexion donnee : " << NkLinkErrorName(lienDonnee) << '\n';

    NkEvalPlan plan;
    const NkPlanError erreurPlan = document.BuildPlan(plan);

    std::cout << "Construction du plan : "
              << NkPlanErrorName(erreurPlan) << '\n';
    std::cout << "Nombre d'etapes : " << plan.Size() << '\n';

    if (erreurPlan != NkPlanError::Ok)
        return 1;

    std::vector<std::vector<NkGraphValue>> valeurs(plan.Size());
    std::string x = "(aucune valeur affichee)";
    float y = 0.0f;

    for (uint32 i = 0; i < (uint32)plan.steps.Size(); ++i) {
        const NkEvalStep& step = plan.steps[i];
        const NkNode* node = graphe.Find(step.node);

        if (!node)
            continue;

        valeurs[i].resize(node->sockets.Size());

        if (std::strcmp(node->type.CStr(), "addition") == 0) {
            const int32 entreeA =
                node->FindSocket("A", NkSocketDir::Input);
            const int32 entreeB =
                node->FindSocket("B", NkSocketDir::Input);
            const int32 sortie =
                node->FindSocket("resultat", NkSocketDir::Output);

            const NkGraphValue a =
                lireEntree(step, entreeA, valeurs, node);
            const NkGraphValue b =
                lireEntree(step, entreeB, valeurs, node);

            const float va = a.numbers.Size() ? a.numbers[0] : 0.0f;
            const float vb = b.numbers.Size() ? b.numbers[0] : 0.0f;

            y = va + vb;

            if (sortie >= 0)
                valeurs[i][sortie] = NkValueReal(reel, y);
        }

        if (std::strcmp(node->type.CStr(), "afficher") == 0) {
            const int32 entreeTexte =
                node->FindSocket("texte", NkSocketDir::Input);

            const NkGraphValue v =
                lireEntree(step, entreeTexte, valeurs, node);

            if (v.type == texte) {
                x = v.text.CStr();
            } else if (v.numbers.Size()) {
                std::ostringstream conversion;
                conversion << v.numbers[0];
                x = conversion.str();
            }
        }
    }

    std::cout << "x = " << x << '\n';
    std::cout << "y = " << y << '\n';

    return 0;
}
