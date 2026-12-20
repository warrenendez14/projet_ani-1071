
#include "NKWindow/NkWindow.h"
#include "NKWindow/Core/NkMain.h"
#include "Jeu.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>

void dessinerChiffre(
    nkentseu::Renderer& renderer,
    int chiffre,
    int x,
    int y,
    int taille,
    nkentseu::NkU32 couleur)
{
    const bool segments[10][7] = {
        {1,1,1,1,1,1,0},
        {0,1,1,0,0,0,0},
        {1,1,0,1,1,0,1},
        {1,1,1,1,0,0,1},
        {0,1,1,0,0,1,1},
        {1,0,1,1,0,1,1},
        {1,0,1,1,1,1,1},
        {1,1,1,0,0,0,0},
        {1,1,1,1,1,1,1},
        {1,1,1,1,0,1,1}
    };

    if (chiffre < 0 || chiffre > 9) return;

    int l = taille;
    int h = taille * 2;
    int e = taille / 5;

    if (segments[chiffre][0])
        renderer.FillRect(x+e,y,l-2*e,e,couleur);

    if (segments[chiffre][1])
        renderer.FillRect(x+l-e,y+e,e,h/2-e,couleur);

    if (segments[chiffre][2])
        renderer.FillRect(x+l-e,y+h/2,e,h/2-e,couleur);

    if (segments[chiffre][3])
        renderer.FillRect(x+e,y+h-e,l-2*e,e,couleur);

    if (segments[chiffre][4])
        renderer.FillRect(x,y+h/2,e,h/2-e,couleur);

    if (segments[chiffre][5])
        renderer.FillRect(x,y+e,e,h/2-e,couleur);

    if (segments[chiffre][6])
        renderer.FillRect(x+e,y+h/2-e/2,l-2*e,e,couleur);
}

int nkmain(const nkentseu::NkEntryState&)
{
    nkentseu::NkAppData app;
    app.appName = "Foot aux capsules";
    app.preferredRenderer = nkentseu::NkRendererApi::NK_SOFTWARE;

    if (!nkentseu::NkInitialise(app)) return -1;

    nkentseu::NkWindowConfig cfg;
    cfg.title = "Foot aux capsules";
    cfg.width = 1280;
    cfg.height = 720;

    nkentseu::Window window(cfg);
    nkentseu::Renderer renderer(window, {});

    if (!window.IsOpen() || !renderer.IsValid()) {
        nkentseu::NkClose();
        return -2;
    }

    Jeu jeu;
    auto& events = nkentseu::EventSystem::Instance();

    int selection = -1;
    int sourisX = 0;
    int sourisY = 0;

    std::size_t index = 0;
    bool tirer = false;

    const int rayon = 18;
    const double puissance = 2.25;
    const double longueurMax = 150;

    auto dernierTemps = std::chrono::steady_clock::now();

    while (window.IsOpen()) {

        while (nkentseu::NkEvent* event = events.PollEvent()) {

            if (event->As<nkentseu::NkWindowCloseEvent>()) {
                window.Close();
                continue;
            }

            // Nouvelle partie : clic gauche après la fin du match
            if (jeu.estTerminee()) {
                if (auto* clic =
                    event->As<nkentseu::NkMouseButtonPressEvent>()) {

                    if (clic->IsLeft()) {
                        jeu.reinitialiserPartie();
                        selection = -1;
                        tirer = false;
                    }
                }
                continue;
            }

            int h = static_cast<int>(window.GetSize().y);

            if (auto* clic =
                event->As<nkentseu::NkMouseButtonPressEvent>()) {

                if (!clic->IsLeft() || jeu.estTerminee())
                    continue;

                sourisX = clic->GetX();
                sourisY = h - 1 - clic->GetY();

                selection = -1;
                tirer = false;

                bool rouge = jeu.getEquipeQuiJoue() == "Rouge";

                const auto& capsules = rouge
                    ? jeu.getCapsulesRouges()
                    : jeu.getCapsulesBleues();

                double meilleure = 25.0 * 25.0;

                for (std::size_t i = 0; i < capsules.size(); ++i) {

                    double dx = sourisX - capsules[i].getX();
                    double dy = sourisY - capsules[i].getY();

                    double d = dx*dx + dy*dy;

                    if (d <= meilleure) {
                        meilleure = d;
                        selection = rouge ? 1 : 2;
                        index = i;
                    }
                }

                tirer = selection != -1;
            }

            if (auto* m =
                event->As<nkentseu::NkMouseMoveEvent>()) {

                sourisX = m->GetX();
                sourisY = h - 1 - m->GetY();
            }

            if (auto* rel =
                event->As<nkentseu::NkMouseButtonReleaseEvent>()) {

                if (!rel->IsLeft() || !tirer)
                    continue;

                sourisX = rel->GetX();
                sourisY = h - 1 - rel->GetY();

                const auto& capsules = selection == 1
                    ? jeu.getCapsulesRouges()
                    : jeu.getCapsulesBleues();

                double fx = capsules[index].getX() - sourisX;
                double fy = capsules[index].getY() - sourisY;

                double longueur = std::sqrt(fx*fx + fy*fy);

                if (longueur > longueurMax) {
                    fx *= longueurMax / longueur;
                    fy *= longueurMax / longueur;
                }

                if (longueur > 5) {
                    if (selection == 1)
                        jeu.pichenetteRouge(
                            index, fx*puissance, fy*puissance);
                    else
                        jeu.pichenetteBleue(
                            index, fx*puissance, fy*puissance);
                }

                tirer = false;
                selection = -1;
            }
        }

        if (!window.IsOpen())
            break;

        auto maintenant = std::chrono::steady_clock::now();

        double temps = std::chrono::duration<double>(
            maintenant - dernierTemps).count();

        dernierTemps = maintenant;

        jeu.mettreAJour(std::min(temps, 0.05));

        auto taille = window.GetSize();

        int w = static_cast<int>(taille.x);
        int h = static_cast<int>(taille.y);

        const auto& rouges = jeu.getCapsulesRouges();
        const auto& bleues = jeu.getCapsulesBleues();

        const Ballon& ballon = jeu.getBallon();
        const But& gauche = jeu.getButGauche();
        const But& droit = jeu.getButDroit();

        renderer.BeginFrame();

        // FOND DU TERRAIN
        renderer.FillRect(
            0, 0, w, h,
            nkentseu::Renderer::PackColor(35,125,65));

        // LIGNES DU TERRAIN
        renderer.DrawRect(
            25, 25, w-50, h-50,
            nkentseu::Renderer::PackColor(255,255,255));

        renderer.DrawLine(
            w/2, 25, w/2, h-25,
            nkentseu::Renderer::PackColor(255,255,255));

        renderer.DrawCircle(
            w/2, h/2, 75,
            nkentseu::Renderer::PackColor(255,255,255));

        // TABLEAU DES SCORES
        auto rouge = nkentseu::Renderer::PackColor(255,60,60);
        auto bleu = nkentseu::Renderer::PackColor(70,130,255);
        auto blanc = nkentseu::Renderer::PackColor(255,255,255);

        renderer.FillRect(
            w/2-100, 5, 200, 65,
            nkentseu::Renderer::PackColor(20,70,35));

        dessinerChiffre(
            renderer, jeu.getScoreRouge(),
            w/2-65, 15, 20, rouge);

        // Résultat final
        if (jeu.estTerminee()) {
            auto fond = nkentseu::Renderer::PackColor(20, 30, 20);
            auto blanc = nkentseu::Renderer::PackColor(255, 255, 255);
            auto rouge = nkentseu::Renderer::PackColor(255, 60, 60);
            auto bleu = nkentseu::Renderer::PackColor(70, 130, 255);

            renderer.FillRect(w / 2 - 230, h / 2 - 75, 460, 150, fond);

            if (jeu.getGagnant() == "Rouge") {
                renderer.FillRect(w / 2 - 180, h / 2 - 35, 160, 12, rouge);
                renderer.FillRect(w / 2 + 20, h / 2 - 35, 160, 12, bleu);
            } else {
                renderer.FillRect(w / 2 - 180, h / 2 - 35, 160, 12, bleu);
                renderer.FillRect(w / 2 + 20, h / 2 - 35, 160, 12, rouge);
            }

            renderer.FillRect(w / 2 - 100, h / 2 + 25, 200, 8, blanc);
        }
        // Séparateur
        renderer.FillRect(w/2-5,35,10,10,blanc);
        renderer.FillRect(w/2+15,35,10,10,blanc);

        dessinerChiffre(
            renderer, jeu.getScoreBleu(),
            w/2+45, 15, 20, bleu);

        // BUTS
        renderer.DrawRect(
            static_cast<int>(gauche.getX()),
            static_cast<int>(gauche.getY()),
            static_cast<int>(gauche.getLargeur()),
            static_cast<int>(gauche.getHauteur()),
            blanc);

        renderer.DrawRect(
            static_cast<int>(droit.getX()),
            static_cast<int>(droit.getY()),
            static_cast<int>(droit.getLargeur()),
            static_cast<int>(droit.getHauteur()),
            blanc);

        // CAPSULES ROUGES
        for (const auto& c : rouges) {
            renderer.FillCircle(
                static_cast<int>(c.getX()),
                static_cast<int>(c.getY()),
                rayon,
                nkentseu::Renderer::PackColor(220,45,45));
        }

        // CAPSULES BLEUES
        for (const auto& c : bleues) {
            renderer.FillCircle(
                static_cast<int>(c.getX()),
                static_cast<int>(c.getY()),
                rayon,
                nkentseu::Renderer::PackColor(45,90,230));
        }

        // BALLON
        renderer.FillCircle(
            static_cast<int>(ballon.getX()),
            static_cast<int>(ballon.getY()),
            10,
            blanc);

        // FLECHE DE PICHENETTE
        if (tirer && selection != -1 &&
            jeu.getEquipeQuiJoue() ==
            (selection == 1 ? "Rouge" : "Bleue")) {

            const auto& c = selection == 1
                ? rouges[index]
                : bleues[index];

            double cx = c.getX();
            double cy = c.getY();

            double dx = cx - sourisX;
            double dy = cy - sourisY;

            double longueur = std::sqrt(dx*dx + dy*dy);

            if (longueur > longueurMax) {
                dx *= longueurMax / longueur;
                dy *= longueurMax / longueur;
                longueur = longueurMax;
            }

            int ex = static_cast<int>(cx+dx);
            int ey = static_cast<int>(cy+dy);

            auto couleur =
                nkentseu::Renderer::PackColor(255,230,50);

            renderer.DrawLine(
                static_cast<int>(cx),
                static_cast<int>(cy),
                ex, ey, couleur);

            if (longueur > 1) {
                double ux = dx/longueur;
                double uy = dy/longueur;

                renderer.DrawLine(
                    ex, ey,
                    static_cast<int>(ex-ux*15-uy*8),
                    static_cast<int>(ey-uy*15+ux*8),
                    couleur);

                renderer.DrawLine(
                    ex, ey,
                    static_cast<int>(ex-ux*15+uy*8),
                    static_cast<int>(ey-uy*15-ux*8),
                    couleur);
            }
        }

        renderer.EndFrame();
        renderer.Present();
    }

    renderer.Shutdown();
    window.Close();
    nkentseu::NkClose();

    return 0;
}
