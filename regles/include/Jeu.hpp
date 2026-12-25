#ifndef JEU_HPP
#define JEU_HPP

#include <array>
#include <cstddef>
#include <string>

class ElementJeu {
protected:
    double x, y, vx = 0, vy = 0;

public:
    ElementJeu(double a, double b);
    virtual ~ElementJeu() = default;

    double getX() const;
    double getY() const;
    double getVx() const;
    double getVy() const;

    void definirVitesse(double a, double b);
    void definirPosition(double a, double b);
    void deplacer(double t);
    virtual std::string type() const = 0;
};

class Capsule : public ElementJeu {
    std::string equipe;

public:
    Capsule(double x, double y, const std::string& equipe);
    std::string getEquipe() const;
    void pichenette(double x, double y);
    std::string type() const override;
};

class Ballon : public ElementJeu {
public:
    Ballon(double x, double y);
    void frapper(double x, double y);
    std::string type() const override;
};

class But : public ElementJeu {
    double largeur, hauteur;

public:
    But(double x, double y, double l, double h);
    bool contient(double x, double y) const;
    double getLargeur() const;
    double getHauteur() const;
    std::string type() const override;
};

class Jeu {
    std::array<Capsule, 5> capsulesRouges;
    std::array<Capsule, 5> capsulesBleues;
    Ballon ballon;
    But butGauche, butDroit;

    int scoreRouge = 0;
    int scoreBleu = 0;
    int touchesReussies = 0;
    bool toucheValidee = false;
    bool tirEnCours = false;
    bool equipeRougeJoue = true;
    bool terminee = false;
    std::size_t capsuleJouee = 0;
    std::string gagnant;

    void reinitialiserPositions();
    void enregistrerBut(const std::string& equipe);
    void terminerTour();

public:
    Jeu();

    const std::array<Capsule, 5>& getCapsulesRouges() const;
    const std::array<Capsule, 5>& getCapsulesBleues() const;
    const Ballon& getBallon() const;
    const But& getButGauche() const;
    const But& getButDroit() const;

    void pichenetteRouge(std::size_t i, double x, double y);
    void pichenetteBleue(std::size_t i, double x, double y);
    void mettreAJour(double temps);
    bool sauvegarder(const std::string& chemin) const;
    bool charger(const std::string& chemin);

    int getScoreRouge() const;
    int getScoreBleu() const;
    bool estTerminee() const;
    std::string getGagnant() const;
    std::string getPerdant() const;
    std::string getEquipeQuiJoue() const;
    int getTouchesReussies() const;
    void reinitialiserPartie();
};

#endif
