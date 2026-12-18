#include <iostream>
#include "NKRenderer/Mesh/NkDAELoader.h"

using namespace nkentseu;
using namespace nkentseu::renderer;

void tester(const char* fichier)
{
    NkGLTFMeshData mesh;
    NkString chemin(fichier);

    if (!LoadDAE(chemin, mesh))
    {
        std::cout << fichier << " : REFUSE\n";
        return;
    }

    std::cout << fichier << " : "
              << mesh.vertices.Size() << " sommets\n";

    for (uint32 i = 0; i < mesh.vertices.Size(); ++i)
    {
        const auto& p = mesh.vertices[i].pos;
        std::cout << "(" << p.x << ", "
                  << p.y << ", " << p.z << ")\n";
    }
}

int main()
{
    tester("zup.dae");
    tester("yup.dae");
    return 0;
}
