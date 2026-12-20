#include "Jeu.hpp"

// ElementJeu
ElementJeu::ElementJeu(double px, double py)
    : x(px), y(py), vx(0), vy(0) {}

double ElementJeu::getX() const { return x; }
double ElementJeu::getY() const { return y; }

double ElementJeu::getVx() const { return vx; }
double ElementJeu::getVy() const { return vy; }

void ElementJeu::definirVitesse(double a, double b) {
    vx = a;
    vy = b;
}

void ElementJeu::deplacer(double t) {
    x += vx * t;
    y += vy * t;
}

// Capsule
Capsule::Capsule(double a, double b, const std::string& e)
    : ElementJeu(a, b), equipe(e) {}

std::string Capsule::getEquipe() const {
    return equipe;
}

void Capsule::pichenette(double a, double b) {
    vx += a;
    vy += b;
}

std::string Capsule::type() const {
    return "Capsule";
}

// Ballon
Ballon::Ballon(double a, double b)
    : ElementJeu(a, b) {}

void Ballon::frapper(double a, double b) {
    vx += a;
    vy += b;
}

std::string Ballon::type() const {
    return "Ballon";
}

// But
But::But(double a, double b, double l, double h)
    : ElementJeu(a, b), largeur(l), hauteur(h) {}

bool But::contient(double a, double b) const {
    return a >= x && a <= x + largeur &&
           b >= y && b <= y + hauteur;
}

double But::getLargeur() const {
    return largeur;
}

double But::getHauteur() const {
    return hauteur;
}

std::string But::type() const {
    return "But";
}

// Jeu
Jeu::Jeu()
    : capsuleRouge(200, 360, "Rouge"),
      capsuleBleue(1080, 360, "Bleue"),
      ballon(640, 360),
      butGauche(20, 270, 30, 180),
      butDroit(1230, 270, 30, 180) ,
      scoreRouge(0),
      scoreBleue(0),
      butDejaCompte(false) {}
  void Jeu::marquerBut(const std::string& equipe) {
          if (equipe == "Rouge") {
              ++scoreRouge;
          } else if (equipe == "Bleue") {
              ++scoreBleue;
          }
      }

      int Jeu::getScoreRouge() const {
          return scoreRouge;
      }

      int Jeu::getScoreBleue() const {
          return scoreBleue;
      }    
      std::string Jeu::equipeQuiMarque(double xBallon, double yBallon) const {
          if (butGauche.contient(xBallon, yBallon)) {
              return "Bleue";
          }

          if (butDroit.contient(xBallon, yBallon)) {
              return "Rouge";
          }

          return "";
      }
      bool Jeu::enregistrerBut(double xBallon, double yBallon) {
          const std::string equipe = equipeQuiMarque(xBallon, yBallon);

          if (equipe.empty()) {
              butDejaCompte = false;
              return false;
          }

          if (butDejaCompte) {
              return false;
          }

          marquerBut(equipe);
          butDejaCompte = true;
          return true;
      }
const Capsule& Jeu::getCapsuleRouge() const {
    return capsuleRouge;
}

const Capsule& Jeu::getCapsuleBleue() const {
    return capsuleBleue;
}

const Ballon& Jeu::getBallon() const {
    return ballon;
}

const But& Jeu::getButGauche() const {
    return butGauche;
}

const But& Jeu::getButDroit() const {
    return butDroit;
}
