#include "Jeu.hpp"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>

ElementJeu::ElementJeu(double a, double b) : x(a), y(b) {}
double ElementJeu::getX() const { return x; }
double ElementJeu::getY() const { return y; }
double ElementJeu::getVx() const { return vx; }
double ElementJeu::getVy() const { return vy; }

void ElementJeu::definirVitesse(double a, double b) { vx = a; vy = b; }
void ElementJeu::definirPosition(double a, double b) { x = a; y = b; }
void ElementJeu::deplacer(double t) { x += vx * t; y += vy * t; }

Capsule::Capsule(double a, double b, const std::string& e)
    : ElementJeu(a, b), equipe(e) {}
std::string Capsule::getEquipe() const { return equipe; }
void Capsule::pichenette(double a, double b) { vx += a; vy += b; }
std::string Capsule::type() const { return "Capsule"; }

Ballon::Ballon(double a, double b) : ElementJeu(a, b) {}
void Ballon::frapper(double a, double b) { vx += a; vy += b; }
std::string Ballon::type() const { return "Ballon"; }

But::But(double a, double b, double l, double h)
    : ElementJeu(a, b), largeur(l), hauteur(h) {}

bool But::contient(double a, double b) const {
    return a >= x && a <= x + largeur &&
           b >= y && b <= y + hauteur;
}
double But::getLargeur() const { return largeur; }
double But::getHauteur() const { return hauteur; }
std::string But::type() const { return "But"; }

Jeu::Jeu()
    : capsulesRouges{
        Capsule(200,250,"Rouge"), Capsule(200,350,"Rouge"),
        Capsule(200,450,"Rouge"), Capsule(300,300,"Rouge"),
        Capsule(300,400,"Rouge")},
      capsulesBleues{
        Capsule(1080,250,"Bleue"), Capsule(1080,350,"Bleue"),
        Capsule(1080,450,"Bleue"), Capsule(980,300,"Bleue"),
        Capsule(980,400,"Bleue")},
      ballon(640,360), butGauche(20,270,30,180),
      butDroit(1230,270,30,180) {}

const std::array<Capsule,5>& Jeu::getCapsulesRouges() const { return capsulesRouges; }
const std::array<Capsule,5>& Jeu::getCapsulesBleues() const { return capsulesBleues; }
const Ballon& Jeu::getBallon() const { return ballon; }
const But& Jeu::getButGauche() const { return butGauche; }
const But& Jeu::getButDroit() const { return butDroit; }

void Jeu::pichenetteRouge(std::size_t i, double a, double b) {
    if (terminee || !equipeRougeJoue || tirEnCours || i >= 5) return;
    capsuleJouee = i;
    toucheValidee = false;
    tirEnCours = true;
    capsulesRouges[i].pichenette(a,b);
}

void Jeu::pichenetteBleue(std::size_t i, double a, double b) {
    if (terminee || equipeRougeJoue || tirEnCours || i >= 5) return;
    capsuleJouee = i;
    toucheValidee = false;
    tirEnCours = true;
    capsulesBleues[i].pichenette(a,b);
}

static bool collision(ElementJeu& a, ElementJeu& b, double rayon) {
    double dx = b.getX()-a.getX(), dy = b.getY()-a.getY();
    double d = std::sqrt(dx*dx+dy*dy);
    if (d >= rayon || d == 0) return false;

    double nx=dx/d, ny=dy/d;
    double v=(a.getVx()-b.getVx())*nx+(a.getVy()-b.getVy())*ny;

    a.definirPosition(a.getX()-nx*(rayon-d)/2, a.getY()-ny*(rayon-d)/2);
    b.definirPosition(b.getX()+nx*(rayon-d)/2, b.getY()+ny*(rayon-d)/2);

    if (v > 0) {
        a.definirVitesse(a.getVx()-v*nx, a.getVy()-v*ny);
        b.definirVitesse(b.getVx()+v*nx, b.getVy()+v*ny);
    }
    return true;
}

void Jeu::terminerTour() {
    tirEnCours = false;

    if (toucheValidee) {
        ++touchesReussies;
        if (touchesReussies < 3) {
            toucheValidee = false;
            return;
        }
    }

    equipeRougeJoue = !equipeRougeJoue;
    touchesReussies = 0;
    toucheValidee = false;
}

void Jeu::mettreAJour(double t) {
    if (terminee || t <= 0) return;
    t = std::min(t, 0.05);

    for (auto& c : capsulesRouges) c.deplacer(t);
    for (auto& c : capsulesBleues) c.deplacer(t);
    ballon.deplacer(t);

            // Limites et rebonds du ballon
        const double rayonBallon = 16.0;

        const double limiteGauche = 25.0 + rayonBallon;
        const double limiteDroite = 1255.0 - rayonBallon;
        const double limiteHaut = 25.0 + rayonBallon;
        const double limiteBas = 695.0 - rayonBallon;

        // Rebonds sur les bordures haut et bas
        if (ballon.getY() < limiteHaut) {
            ballon.definirPosition(ballon.getX(), limiteHaut);
            ballon.definirVitesse(ballon.getVx(), std::abs(ballon.getVy()) * 0.8);
        }

        if (ballon.getY() > limiteBas) {
            ballon.definirPosition(ballon.getX(), limiteBas);
            ballon.definirVitesse(ballon.getVx(), -std::abs(ballon.getVy()) * 0.8);
        }

        // Ouverture des buts : le ballon peut passer uniquement dans cette zone
        bool dansOuvertureBut =
            ballon.getY() >= 270.0 + rayonBallon &&
            ballon.getY() <= 450.0 - rayonBallon;

        if (!dansOuvertureBut) {
            if (ballon.getX() < limiteGauche) {
                ballon.definirPosition(limiteGauche, ballon.getY());
                ballon.definirVitesse(std::abs(ballon.getVx()) * 0.8, ballon.getVy());
            }

            if (ballon.getX() > limiteDroite) {
                ballon.definirPosition(limiteDroite, ballon.getY());
                ballon.definirVitesse(-std::abs(ballon.getVx()) * 0.8, ballon.getVy());
            }
        }

    if (tirEnCours && !toucheValidee) {
        auto& equipe = equipeRougeJoue ? capsulesRouges : capsulesBleues;

        for (std::size_t i=0; i<5; ++i) {
            if (i == capsuleJouee) continue;
            double dx = equipe[i].getX()-ballon.getX();
            double dy = equipe[i].getY()-ballon.getY();

            if (dx*dx+dy*dy <= 32*32) {
                toucheValidee = true;
                break;
            }
        }
    }

    for (auto& r : capsulesRouges)
        for (auto& b : capsulesBleues) collision(r,b,36);

    for (int i=0; i<5; ++i)
        for (int j=i+1; j<5; ++j) {
            collision(capsulesRouges[i], capsulesBleues[j], 44);
            collision(capsulesRouges[i], capsulesRouges[j], 44);
            collision(capsulesBleues[i], capsulesBleues[j], 44);
        }

    for (auto& c : capsulesRouges) collision(c,ballon,32);
    for (auto& c : capsulesBleues) collision(c,ballon,32);

        // Limites du terrain : capsules
    auto limiterCapsule = [](ElementJeu& c) {
        constexpr double minX = 43;
        constexpr double maxX = 1237;
        constexpr double minY = 43;
        constexpr double maxY = 677;

        if (c.getX() < minX) {
            c.definirPosition(minX, c.getY());
            if (c.getVx() < 0)
                c.definirVitesse(-c.getVx(), c.getVy());
        }

        if (c.getX() > maxX) {
            c.definirPosition(maxX, c.getY());
            if (c.getVx() > 0)
                c.definirVitesse(-c.getVx(), c.getVy());
        }

        if (c.getY() < minY) {
            c.definirPosition(c.getX(), minY);
            if (c.getVy() < 0)
                c.definirVitesse(c.getVx(), -c.getVy());
        }

        if (c.getY() > maxY) {
            c.definirPosition(c.getX(), maxY);
            if (c.getVy() > 0)
                c.definirVitesse(c.getVx(), -c.getVy());
        }
    };

    for (auto& c : capsulesRouges)
        limiterCapsule(c);

    for (auto& c : capsulesBleues)
        limiterCapsule(c);

    // Le ballon entre dans le but gauche : point pour les Bleus
    if (butGauche.contient(ballon.getX(), ballon.getY())) {
        enregistrerBut("Bleue");
        return;
    }

    // Le ballon entre dans le but droit : point pour les Rouges
    if (butDroit.contient(ballon.getX(), ballon.getY())) {
        enregistrerBut("Rouge");
        return;
    }

    double f = std::pow(0.993, t*60);
    auto freiner = [f](ElementJeu& e) {
        double x=e.getVx()*f, y=e.getVy()*f;
        e.definirVitesse(std::abs(x)<2 ? 0 : x, std::abs(y)<2 ? 0 : y);
    };

    bool stop = true;
    for (auto& c : capsulesRouges) {
        freiner(c);
        if (c.getVx()!=0 || c.getVy()!=0) stop=false;
    }
    for (auto& c : capsulesBleues) {
        freiner(c);
        if (c.getVx()!=0 || c.getVy()!=0) stop=false;
    }

    freiner(ballon);
    if (ballon.getVx()!=0 || ballon.getVy()!=0) stop=false;

    if (stop && tirEnCours) terminerTour();
}

void Jeu::enregistrerBut(const std::string& e) {
    if (e=="Rouge") ++scoreRouge;
    else ++scoreBleu;

    if (scoreRouge>=5 || scoreBleu>=5) {
        terminee=true;
        gagnant=scoreRouge>=5 ? "Rouge" : "Bleue";
    }

    reinitialiserPositions();
    equipeRougeJoue = (e=="Bleue");
    touchesReussies=0;
    toucheValidee=false;
    tirEnCours=false;
}

void Jeu::reinitialiserPositions() {
    capsulesRouges={
        Capsule(200,250,"Rouge"), Capsule(200,350,"Rouge"),
        Capsule(200,450,"Rouge"), Capsule(300,300,"Rouge"),
        Capsule(300,400,"Rouge")};

    capsulesBleues={
        Capsule(1080,250,"Bleue"), Capsule(1080,350,"Bleue"),
        Capsule(1080,450,"Bleue"), Capsule(980,300,"Bleue"),
        Capsule(980,400,"Bleue")};

    ballon.definirPosition(640,360);
    ballon.definirVitesse(0,0);
}

int Jeu::getScoreRouge() const { return scoreRouge; }
int Jeu::getScoreBleu() const { return scoreBleu; }
bool Jeu::estTerminee() const { return terminee; }
std::string Jeu::getGagnant() const { return gagnant; }
std::string Jeu::getPerdant() const {
    return gagnant=="Rouge" ? "Bleue" : gagnant=="Bleue" ? "Rouge" : "";
}
std::string Jeu::getEquipeQuiJoue() const {
    return equipeRougeJoue ? "Rouge" : "Bleue";
}
int Jeu::getTouchesReussies() const { return touchesReussies; }

void Jeu::reinitialiserPartie() {
    scoreRouge=scoreBleu=touchesReussies=0;
    equipeRougeJoue=true;
    toucheValidee=tirEnCours=terminee=false;
    gagnant.clear();
    reinitialiserPositions();
}
bool Jeu::sauvegarder(const std::string& chemin) const {
    std::ofstream fichier(chemin);
    if (!fichier) {
        return false;
    }

    fichier << std::setprecision(17);
    fichier << "FOOTCAPSULES 1\n";
    fichier << scoreRouge << ' ' << scoreBleu << '\n';
    fichier << touchesReussies << ' '
            << toucheValidee << ' '
            << tirEnCours << ' '
            << equipeRougeJoue << ' '
            << terminee << ' '
            << capsuleJouee << '\n';
    fichier << (gagnant.empty() ? "-" : gagnant) << '\n';

    auto ecrireElement = [&fichier](const ElementJeu& element) {
        fichier << element.getX() << ' '
                << element.getY() << ' '
                << element.getVx() << ' '
                << element.getVy() << '\n';
    };

    for (const auto& capsule : capsulesRouges) {
        ecrireElement(capsule);
    }

    for (const auto& capsule : capsulesBleues) {
        ecrireElement(capsule);
    }

    ecrireElement(ballon);
    return fichier.good();
}
bool Jeu::charger(const std::string& chemin) {
    std::ifstream fichier(chemin);
    if (!fichier) {
        return false;
    }

    std::string format;
    int version = 0;
    if (!(fichier >> format >> version) ||
        format != "FOOTCAPSULES" || version != 1) {
        return false;
    }

    int nouveauScoreRouge = 0;
    int nouveauScoreBleu = 0;
    int nouvellesTouches = 0;
    int toucheValideeLue = 0;
    int tirEnCoursLu = 0;
    int equipeRougeJoueLue = 0;
    int termineeLue = 0;
    std::size_t capsuleJoueeLue = 0;
    std::string gagnantLu;

    if (!(fichier >> nouveauScoreRouge >> nouveauScoreBleu
                  >> nouvellesTouches
                  >> toucheValideeLue
                  >> tirEnCoursLu
                  >> equipeRougeJoueLue
                  >> termineeLue
                  >> capsuleJoueeLue
                  >> gagnantLu)) {
        return false;
    }

    auto booleenValide = [](int valeur) {
        return valeur == 0 || valeur == 1;
    };

    if (nouveauScoreRouge < 0 || nouveauScoreRouge > 5 ||
        nouveauScoreBleu < 0 || nouveauScoreBleu > 5 ||
        nouvellesTouches < 0 || nouvellesTouches > 2 ||
        !booleenValide(toucheValideeLue) ||
        !booleenValide(tirEnCoursLu) ||
        !booleenValide(equipeRougeJoueLue) ||
        !booleenValide(termineeLue) ||
        capsuleJoueeLue >= 5 ||
        (toucheValideeLue && !tirEnCoursLu)) {
        return false;
    }

    const bool partieTerminee =
        nouveauScoreRouge >= 5 || nouveauScoreBleu >= 5;

    if (partieTerminee != (termineeLue != 0)) {
        return false;
    }

    const std::string gagnantAttendu =
        nouveauScoreRouge >= 5 ? "Rouge" :
        nouveauScoreBleu >= 5 ? "Bleue" : "-";

    if (gagnantLu != gagnantAttendu) {
        return false;
    }

    std::array<std::array<double, 4>, 5> rouges{};
    std::array<std::array<double, 4>, 5> bleues{};
    std::array<double, 4> ballonLu{};

    auto lireElement = [&fichier](std::array<double, 4>& valeurs) {
        return static_cast<bool>(
            fichier >> valeurs[0] >> valeurs[1]
                    >> valeurs[2] >> valeurs[3]);
    };

    for (auto& capsule : rouges) {
        if (!lireElement(capsule)) return false;
    }

    for (auto& capsule : bleues) {
        if (!lireElement(capsule)) return false;
    }

    if (!lireElement(ballonLu)) {
        return false;
    }

    auto valeursFinies = [](const std::array<double, 4>& valeurs) {
        for (double valeur : valeurs) {
            if (!std::isfinite(valeur)) return false;
        }
        return true;
    };

    for (const auto& capsule : rouges) {
        if (!valeursFinies(capsule)) return false;
    }

    for (const auto& capsule : bleues) {
        if (!valeursFinies(capsule)) return false;
    }

    if (!valeursFinies(ballonLu)) {
        return false;
    }

    std::string contenuEnTrop;
    if (fichier >> contenuEnTrop) {
        return false;
    }

    auto appliquerElement = [](ElementJeu& element,
                               const std::array<double, 4>& valeurs) {
        element.definirPosition(valeurs[0], valeurs[1]);
        element.definirVitesse(valeurs[2], valeurs[3]);
    };

    for (std::size_t i = 0; i < 5; ++i) {
        appliquerElement(capsulesRouges[i], rouges[i]);
        appliquerElement(capsulesBleues[i], bleues[i]);
    }
    appliquerElement(ballon, ballonLu);

    scoreRouge = nouveauScoreRouge;
    scoreBleu = nouveauScoreBleu;
    touchesReussies = nouvellesTouches;
    toucheValidee = toucheValideeLue != 0;
    tirEnCours = tirEnCoursLu != 0;
    equipeRougeJoue = equipeRougeJoueLue != 0;
    terminee = termineeLue != 0;
    capsuleJouee = capsuleJoueeLue;
    gagnant = gagnantLu == "-" ? "" : gagnantLu;

    return true;
}
