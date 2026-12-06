AN1-32 – Le foot aux capsules
Présentation du projet

Le foot aux capsules est un jeu de football inspiré du jeu traditionnel des capsules de bouteilles. Il oppose deux joueurs sur le même ordinateur.

Chaque joueur contrôle une équipe de capsules et doit pousser un petit ballon dans le but adverse en utilisant des pichenettes.

Objectif du jeu

Le premier joueur qui marque cinq buts remporte la partie.

Fonctionnalités prévues
Deux équipes de capsules.
Un ballon et un terrain vu de dessus.
Déplacement des capsules par pichenette à la souris.
Gestion des collisions et des frottements.
Gestion des tours et des fautes.
Système de score.
Un seul bouton de souris pour jouer.
Possibilité d'ajouter un adversaire contrôlé par ordinateur.
Technologies utilisées
Langage : C++
Construction : Jenga
Tests : programme console C++
Organisation du projet
docs/ : documentation du projet.
journal/ : journaux de bord des membres.
regles/ : logique et classes du jeu.
tests/ : programme de test console.
ecran/ : interface graphique (semaine 2).
Construction du projet

À la racine du dépôt, exécuter :

bash
jenga build
Lancement des tests

Pour lancer le programme de test console :

bash
jenga run --target tests
Membres de l'équipe
Waren
Tol I Chimi Glenn
Contrainte de conception

Un seul bouton : toutes les actions du joueur sont réalisées avec le bouton gauche de la souris. Le joueur sélectionne une capsule, prépare sa pichenette en déplaçant la souris et relâche le même bouton pour tirer.
