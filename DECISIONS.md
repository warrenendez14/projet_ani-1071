# Décisions du projet

## S4 — Sauvegarde et relecture

Nous choisissons un fichier texte versionné, nommé `sauvegarde.txt`, pour enregistrer une partie.

La sauvegarde contient le numéro de version du format, les scores, l'équipe qui joue, l'état du tour et de la partie, ainsi que les positions et les vitesses des dix capsules et du ballon.

Le texte est plus facile à inspecter et à corriger pendant le développement qu'un format binaire. Le format est versionné pour qu'une évolution ultérieure puisse être détectée au chargement. Le programme lit et valide toutes les données avant de modifier la partie en mémoire ; un fichier absent, incomplet ou invalide est refusé sans changer la partie en cours. Ce choix privilégie la simplicité et la vérifiabilité, ce qui convient à la taille de notre jeu.
