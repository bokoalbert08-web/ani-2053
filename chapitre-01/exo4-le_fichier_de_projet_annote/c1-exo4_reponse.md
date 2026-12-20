# Exercice 4 — Le fichier de projet annoté

## 1. Présentation du projet

Le projet s'appelle `Crochets`. Il est configuré dans `crochets.jenga`.

C'est une application console utilisant le langage C++ avec la norme C++17.

## 2. Type de projet

`consoleapp()` : définit le type du projet comme une application console.

## 3. Sources

`files(["crochets.cpp"])` : déclare le fichier source du projet.

Le fichier `crochets.cpp` contient la classe `CrochetsApp`, qui hérite de `NkCanvasApp`.

## 4. Dépendances

`from Jenga import *` : importe les outils de configuration de Jenga.

`usecanvas()` : active l'utilisation de Canvas. Son fonctionnement interne reste à comprendre. ?

Le fichier source inclut également :

- `NKWindow/NKMain.h`
- `NKCanvas/App/NkCanvasApp.h`
- `<fstream>` : pour gérer les fichiers.
- `<iomanip>` : pour formater les données.

La classe utilise également plusieurs éléments de la bibliothèque Nkentseu, notamment `NkCanvasApp`, `NkVector`, `NkString`, `NkOptional` et `NkRenderWindow`.

## 5. Filtres

Aucun filtre n'est explicitement déclaré dans `crochets.jenga`.

## 6. Tests

Aucune déclaration de test n'est explicitement présente dans `crochets.jenga`.

## 7. Annotation ligne par ligne

```python
#!/usr/bin/env python3
# Indique que le fichier utilise Python 3.

# -*- coding: utf-8 -*-
# Définit l'encodage du fichier en UTF-8.

from Jenga import *
# Importe les outils et fonctions de Jenga.

with project("Crochets"):
# Déclare un projet nommé Crochets.

    consoleapp()
    # Définit le type du projet : application console.

    language("C++")
    # Définit le langage de programmation utilisé.

    cppdialect("C++17")
    # Définit la norme du langage C++ : C++17.

    files(["crochets.cpp"])
    # Déclare le fichier source du projet.

    usecanvas()
    # Active l'utilisation de Canvas. ?
```

## 8. Conclusion

Ce fichier de projet configure une application console C++17 appelée `Crochets`.

Il déclare un fichier source, `crochets.cpp`, et active l'utilisation de Canvas.

L'étude du fichier source permet d'identifier les en-têtes inclus, la classe principale et plusieurs éléments de la bibliothèque Nkentseu.

Les filtres et les tests ne sont pas explicitement déclarés dans le fichier de configuration étudié.
