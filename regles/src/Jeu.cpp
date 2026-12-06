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

std::string Capsule::getEquipe() const { return equipe; }

void Capsule::pichenette(double a, double b) {
    vx += a;
    vy += b;
}

std::string Capsule::type() const { return "Capsule"; }

// Ballon
Ballon::Ballon(double a, double b) : ElementJeu(a, b) {}

void Ballon::frapper(double a, double b) {
    vx += a;
    vy += b;
}

std::string Ballon::type() const { return "Ballon"; }

// But
But::But(double a, double b, double l, double h)
    : ElementJeu(a, b), largeur(l), hauteur(h) {}

bool But::contient(double a, double b) const {
    return a >= x && a <= x + largeur &&
           b >= y && b <= y + hauteur;
}

std::string But::type() const { return "But"; }

