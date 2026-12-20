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

    std::cout << "\n" << total << " etapes executees, " << echecs << " echec(s).\n";
    return echecs == 0 ? 0 : 1;
}
