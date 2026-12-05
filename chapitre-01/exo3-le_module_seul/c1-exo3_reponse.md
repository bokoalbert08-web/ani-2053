# Le module seul

## 1. Commande exécutée

`jenga build --project NKMath --config Debug`

Configuration : Debug
Plateforme : Windows x86_64
Toolchain : clang-mingw

## 2. Ordre de construction observé

Jenga a affiché 5 projets, dans cet ordre :

1. NKPlatform
2. NKCore
3. NKMemory
4. NKContainers
5. NKMath

Résultat : construction réussie, 5 projets sur 5.

## 3. Arbre des dépendances

NKMath
├── NKContainers
│   ├── NKCore
│   │   └── NKPlatform
│   ├── NKMemory
│   │   ├── NKCore
│   │   │   └── NKPlatform
│   │   └── NKPlatform
│   └── NKPlatform
├── NKCore
│   └── NKPlatform
├── NKMemory
│   ├── NKCore
│   │   └── NKPlatform
│   └── NKPlatform
└── NKPlatform

Les dépendances communes sont répétées pour montrer toutes les
relations entre les projets.

## 4. Conclusion

NKMath ne se construit pas isolément. Il dépend de quatre
bibliothèques qui doivent être disponibles avant sa construction.

NKPlatform est construit en premier et NKMath en dernier.

Cette expérience m'a permis de comprendre comment Jenga respecte
l'ordre des dépendances lors de la construction d'un module.
