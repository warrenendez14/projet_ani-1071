#include "Jeu.hpp"
#include <cassert>
#include <iostream>
#include <cstdio>
#include <fstream>

int main()
{
    Jeu jeu;

    // Scores et état initial
    assert(jeu.getScoreRouge() == 0);
    assert(jeu.getScoreBleu() == 0);
    assert(!jeu.estTerminee());
    assert(jeu.getEquipeQuiJoue() == "Rouge");

    // Les équipes possèdent cinq capsules
    assert(jeu.getCapsulesRouges().size() == 5);
    assert(jeu.getCapsulesBleues().size() == 5);

    for (const auto& c : jeu.getCapsulesRouges())
        assert(c.getEquipe() == "Rouge");

    for (const auto& c : jeu.getCapsulesBleues())
        assert(c.getEquipe() == "Bleue");

    // Le rouge joue
    jeu.pichenetteRouge(0, 100, 0);
    assert(jeu.getCapsulesRouges()[0].getVx() == 100);

    // Le bleu ne peut pas jouer pendant le tour rouge
    jeu.pichenetteBleue(0, -100, 0);
    assert(jeu.getCapsulesBleues()[0].getVx() == 0);

    // Le tir rouge se termine sans toucher le ballon
    for (int i = 0; i < 300; ++i)
        jeu.mettreAJour(0.05);

    assert(jeu.getEquipeQuiJoue() == "Bleue");

    // Le bleu peut maintenant jouer
    jeu.pichenetteBleue(0, -100, 0);
    assert(jeu.getCapsulesBleues()[0].getVx() == -100);

    // Le rouge ne peut pas jouer pendant le tour bleu
    jeu.pichenetteRouge(1, 100, 0);
    assert(jeu.getCapsulesRouges()[1].getVx() == 0);

    // Réinitialisation
    jeu.reinitialiserPartie();

    assert(jeu.getScoreRouge() == 0);
    assert(jeu.getScoreBleu() == 0);
    assert(jeu.getEquipeQuiJoue() == "Rouge");
    assert(!jeu.estTerminee());
    assert(jeu.getCapsulesRouges()[0].getX() == 200);
    assert(jeu.getCapsulesBleues()[0].getX() == 1080);

    // Sauvegarde puis relecture d'une partie
    const char* chemin = "sauvegarde_test.txt";

    Jeu partieAvant;
    partieAvant.pichenetteRouge(0, 123, -45);

    assert(partieAvant.sauvegarder(chemin));

    Jeu partieApres;
    assert(partieApres.charger(chemin));

    assert(partieApres.getScoreRouge() == partieAvant.getScoreRouge());
    assert(partieApres.getScoreBleu() == partieAvant.getScoreBleu());
    assert(partieApres.getEquipeQuiJoue() == partieAvant.getEquipeQuiJoue());
    assert(partieApres.getCapsulesRouges()[0].getX() ==
           partieAvant.getCapsulesRouges()[0].getX());
    assert(partieApres.getCapsulesRouges()[0].getVx() ==
           partieAvant.getCapsulesRouges()[0].getVx());
    assert(partieApres.getCapsulesRouges()[0].getVy() ==
           partieAvant.getCapsulesRouges()[0].getVy());

    const char* cheminInvalide = "sauvegarde_invalide_test.txt";
    {
        std::ofstream fichierInvalide(cheminInvalide);
        fichierInvalide << "MAUVAISE_VERSION\n";
        assert(fichierInvalide);
    }

    const double xAvantChargementInvalide =
        partieApres.getCapsulesRouges()[0].getX();

    assert(!partieApres.charger(cheminInvalide));
    assert(partieApres.getCapsulesRouges()[0].getX() ==
           xAvantChargementInvalide);

    std::remove(cheminInvalide);
    std::remove(chemin);
    std::cout << "\nTOUS LES TESTS PASSENT !\n";
    return 0;
}
