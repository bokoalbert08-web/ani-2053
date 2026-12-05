# Mesurer avant de croire

## 1. Méthode de comptage

J'ai effectué le comptage dans le dépôt Nkentseu avec les commandes
`find`, `wc` et `awk`, depuis Git Bash.

J'ai recherché les fichiers portant les extensions suivantes :
`.c`, `.cpp`, `.h`, `.hpp`, `.cc`, `.cxx`, `.hh`, `.hxx` et `.inl`.

J'ai exclu le dossier `.git` ainsi que les dossiers dont le nom
correspond à `Build`, sans tenir compte des majuscules et minuscules.

Les fichiers de test ont été inclus dans le comptage.

## 2. Résultats obtenus

Mon inventaire donne les résultats suivants :

| Mesure | Résultat |
|---|---:|
| Fichiers source et en-têtes | 5 049 |
| Nombre total de lignes | 2 968 168 |
| Fichiers de test identifiés | 255 |
| Lignes dans les fichiers de test | 50 676 |

Les fichiers de test sont compris dans les totaux précédents.
Ils ne doivent donc pas être ajoutés une deuxième fois.

## 3. Comparaison avec les chiffres du cours

Le cours annonce 2 641 fichiers et 1 193 385 lignes.

| Mesure | Cours | Mon comptage | Écart |
|---|---:|---:|---:|
| Fichiers | 2 641 | 5 049 | +2 408 |
| Lignes | 1 193 385 | 2 968 168 | +1 774 783 |

Mon comptage est donc supérieur aux chiffres annoncés dans le cours.

## 4. Explication des différences

Plusieurs éléments peuvent expliquer cet écart :

- J'ai compté les fichiers d'implémentation et les fichiers d'en-têtes.
- J'ai inclus les fichiers de test.
- J'ai utilisé plusieurs extensions C et C++.
- Le cours peut avoir utilisé un périmètre ou une méthode de comptage différent.

Je ne peux pas affirmer que l'un de ces éléments explique à lui seul
toute la différence, car la méthode exacte utilisée pour obtenir les
chiffres du cours n'est pas précisée.

## 5. Conclusion

Cette mesure m'a permis de constater que le dépôt Nkentseu contient
un grand nombre de fichiers et de lignes de code.

J'ai également compris qu'un résultat de comptage dépend des fichiers
inclus, des dossiers exclus et des extensions recherchées.

Il est donc important de préciser sa méthode avant de comparer des
statistiques provenant de deux sources différentes.
