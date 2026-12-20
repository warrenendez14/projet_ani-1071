#include <iostream>
#include <cstdlib>
#include "Jeu.hpp"

int main() {
    int total = 0;
    int echecs = 0;

    auto verifier = [&](const char* nom, bool condition) {
        ++total;
        if (condition) {
            std::cout << nom << " -> OK\n";
        } else {
            std::cout << nom << " -> ECHEC\n";
            ++echecs;
        }
    };

    Capsule rouge(10, 10, "Rouge");
    Capsule bleue(80, 10, "Bleue");
    Ballon ballon(45, 20);
    But but(90, 10, 10, 20);
Jeu jeu; 

    std::cout << "DEBUT DES TESTS DU FOOT AUX CAPSULES\n\n";

    verifier("Etape 1 : creation capsule rouge", rouge.getX() == 10);
    verifier("Etape 2 : creation capsule bleue", bleue.getX() == 80);
    verifier("Etape 3 : creation ballon", ballon.getX() == 45);
    verifier("Etape 4 : creation but", but.getX() == 90);

    // Etape 5
    rouge.pichenette(5, 2);
    verifier("Etape 5 : pichenette rouge", rouge.getVx() == 5);

    // Etape 6
    rouge.deplacer(1);
    verifier("Etape 6 : deplacement rouge", rouge.getX() == 15);

    // Etape 7
    bleue.deplacer(2);
    verifier("Etape 7 : deplacement bleue", bleue.getX() == 80);

    // Etape 8
    ballon.frapper(3, 0);
    ballon.deplacer(1);
    verifier("Etape 8 : deplacement ballon", ballon.getX() == 48);

    // Etape 9
    verifier("Etape 9 : identification capsule", rouge.type() == "Capsule");

    // Etape 10
    verifier("Etape 10 : detection dans le but", but.contient(95, 15));
    
verifier("Etape 11 : score rouge commence a zero",
         jeu.getScoreRouge() == 0);

verifier("Etape 12 : score bleu commence a zero",
         jeu.getScoreBleue() == 0);

jeu.marquerBut("Rouge");
verifier("Etape 13 : but rouge ajoute un point",
         jeu.getScoreRouge() == 1);

jeu.marquerBut("Bleue");
verifier("Etape 14 : but bleu ajoute un point",
         jeu.getScoreBleue() == 1);
        verifier("Etape 15 : but gauche pour l'equipe bleue",
                  jeu.equipeQuiMarque(35, 360) == "Bleue");

         verifier("Etape 16 : but droit pour l'equipe rouge",
                  jeu.equipeQuiMarque(1245, 360) == "Rouge");

         verifier("Etape 17 : aucun but au centre",
                  jeu.equipeQuiMarque(640, 360) == ""); 
                  
                  verifier("Etape 18 : le premier but est compte",
                           jeu.enregistrerBut(35, 360));

                  verifier("Etape 19 : le score bleu augmente",
                           jeu.getScoreBleue() == 2);

                  verifier("Etape 20 : le meme but n'est pas recompte",
                           !jeu.enregistrerBut(35, 360));

                  verifier("Etape 21 : le score bleu ne double pas",
                           jeu.getScoreBleue() == 2);

                  jeu.enregistrerBut(640, 360); // Le ballon est sorti du but : le verrou se réarme.

                  verifier("Etape 22 : un nouveau but peut etre compte",
                           jeu.enregistrerBut(35, 360));

                  verifier("Etape 23 : le nouveau but ajoute un point",
                           jeu.getScoreBleue() == 3);
    std::cout << "\n" << total << " etapes executees, " << echecs << " echec(s).\n";
    return echecs == 0 ? 0 : 1;
}
