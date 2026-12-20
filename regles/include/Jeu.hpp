
#ifndef JEU_HPP
#define JEU_HPP

#include <string>

// Classe mère
class ElementJeu {
protected:
    double x;
    double y;
    double vx;
    double vy;

public:
    ElementJeu(double px, double py);
    virtual ~ElementJeu() = default;

    double getX() const;
    double getY() const;
    double getVx() const;
    double getVy() const;

    void definirVitesse(double vitesseX, double vitesseY);
    void deplacer(double temps);

    virtual std::string type() const = 0;
};

// Capsule
class Capsule : public ElementJeu {
private:
    std::string equipe;

public:
    Capsule(double x, double y, const std::string& equipe);

    std::string getEquipe() const;
    void pichenette(double forceX, double forceY);

    std::string type() const override;
};

// Ballon
class Ballon : public ElementJeu {
public:
    Ballon(double x, double y);

    void frapper(double forceX, double forceY);

    std::string type() const override;
};

// But
class But : public ElementJeu {
private:
    double largeur;
    double hauteur;

public:
    But(double x, double y, double largeur, double hauteur);

    bool contient(double px, double py) const;

    double getLargeur() const;
    double getHauteur() const;

    std::string type() const override;
};

// Modèle central du jeu
class Jeu {
private:
    Capsule capsuleRouge;
    Capsule capsuleBleue;
    Ballon ballon;

    But butGauche;
    But butDroit;
    int scoreRouge;
    int scoreBleue;
    bool butDejaCompte;
public:
    Jeu();
    
    void marquerBut(const std::string& equipe);
    std::string equipeQuiMarque(double xBallon, double yBallon) const;
    bool enregistrerBut(double xBallon, double yBallon);
    int getScoreRouge() const;
    int getScoreBleue() const;

    const Capsule& getCapsuleRouge() const;
    const Capsule& getCapsuleBleue() const;
    const Ballon& getBallon() const;

    const But& getButGauche() const;
    const But& getButDroit() const; 
};

#endif
