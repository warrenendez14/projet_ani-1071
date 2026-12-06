#include <iostream>
#include <cstdlib>
#include "Jeu.hpp"

int main() {
    int total = 0;

    Capsule rouge(10, 10, "Rouge");
    Capsule bleue(80, 10, "Bleue");
    Ballon ballon(45, 20);
    But but(90, 10, 10, 20);

    std::cout << "DEBUT DES TESTS DU FOOT AUX CAPSULES\n\n";

    // Etape 1
    total++;
    std::cout << "Etape 1 : creation capsule rouge -> "
              << (rouge.getX() == 10 ? "OK" : "ECHEC") << "\n";

    // Etape 2
    total++;
    std::cout << "Etape 2 : creation capsule bleue -> "
              << (bleue.getX() == 80 ? "OK" : "ECHEC") << "\n";

    // Etape 3
    total++;
    std::cout << "Etape 3 : creation ballon -> "
              << (ballon.getX() == 45 ? "OK" : "ECHEC") << "\n";

    // Etape 4
    total++;
    std::cout << "Etape 4 : creation but -> "
              << (but.getX() == 90 ? "OK" : "ECHEC") << "\n";

    // Etape 5
    rouge.pichenette(5, 2);
    total++;
    std::cout << "Etape 5 : pichenette rouge -> "
              << (rouge.getVx() == 5 ? "OK" : "ECHEC") << "\n";

    // Etape 6
    rouge.deplacer(1);
    total++;
    std::cout << "Etape 6 : deplacement rouge -> "
              << (rouge.getX() == 15 ? "OK" : "ECHEC") << "\n";

    // Etape 7
    bleue.deplacer(2);
    total++;
    std::cout << "Etape 7 : deplacement bleue -> "
              << (bleue.getX() == 80 ? "OK" : "ECHEC") << "\n";

    // Etape 8
    ballon.frapper(3, 0);
    ballon.deplacer(1);
    total++;
    std::cout << "Etape 8 : deplacement ballon -> "
              << (ballon.getX() == 48 ? "OK" : "ECHEC") << "\n";

    // Etape 9
    total++;
    std::cout << "Etape 9 : identification capsule -> "
              << (rouge.type() == "Capsule" ? "OK" : "ECHEC") << "\n";

    // Etape 10
    total++;
    std::cout << "Etape 10 : detection dans le but -> "
              << (but.contient(95, 15) ? "OK" : "ECHEC") << "\n";

    std::cout << "\n10 etapes executees.\n";

    return 0;
}
