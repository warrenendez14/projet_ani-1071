#include <iostream>
#include "Jeu.hpp"

int main()
{
    Capsule rouge(200, 300, "Rouge");
    Capsule bleue(400, 300, "Bleue");
    Ballon ballon(300, 200);

    std::cout << "LE FOOT AUX CAPSULES\n";
    std::cout << "====================\n";

    std::cout << "Capsule rouge : "
              << rouge.getX() << ", " << rouge.getY() << '\n';

    std::cout << "Capsule bleue : "
              << bleue.getX() << ", " << bleue.getY() << '\n';

    std::cout << "Ballon : "
              << ballon.getX() << ", " << ballon.getY() << '\n';

    return 0;
}
