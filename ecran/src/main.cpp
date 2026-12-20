#include "NKWindow/NkWindow.h"
#include "NKWindow/Core/NkMain.h"
#include "Jeu.hpp"

int nkmain(const nkentseu::NkEntryState&)
{
    nkentseu::NkAppData app;
    app.appName = "Foot aux capsules";
    app.preferredRenderer = nkentseu::NkRendererApi::NK_SOFTWARE;

    if (!nkentseu::NkInitialise(app))
        return -1;

    nkentseu::NkWindowConfig cfg;
    cfg.title = "Foot aux capsules";
    cfg.width = 1280;
    cfg.height = 720;

    nkentseu::Window window(cfg);
    nkentseu::Renderer renderer(window, {});

    if (!window.IsOpen() || !renderer.IsValid())
    {
        nkentseu::NkClose();
        return -2;
    }

    // Le jeu possède maintenant tous les objets
    Jeu jeu;

    auto& events = nkentseu::EventSystem::Instance();
int framesAnimationFilet = 0;
bool filetGaucheAnime = false;
    while (window.IsOpen())
    {
        while (nkentseu::NkEvent* event = events.PollEvent())
        {
            if (event->As<nkentseu::NkWindowCloseEvent>())
                window.Close();
        }

        if (!window.IsOpen())
            break;

        auto size = window.GetSize();
        int w = static_cast<int>(size.x);
        int h = static_cast<int>(size.y);

        const Capsule& rouge = jeu.getCapsuleRouge();
        const Capsule& bleue = jeu.getCapsuleBleue();
        const Ballon& ballon = jeu.getBallon();
        if (jeu.enregistrerBut(ballon.getX(), ballon.getY())) {
            filetGaucheAnime =
                jeu.equipeQuiMarque(ballon.getX(), ballon.getY()) == "Bleue";
            framesAnimationFilet = 30;
        } else if (framesAnimationFilet > 0) {
            --framesAnimationFilet;
        }

        const But& butGauche = jeu.getButGauche();
        const But& butDroit = jeu.getButDroit();

        renderer.BeginFrame();

        // Terrain
        renderer.FillRect(
            0, 0, w, h,
            nkentseu::Renderer::PackColor(35, 125, 65)
        );
// Indicateurs du score : un cercle rempli par but
for (int i = 0; i < 5; ++i) {
    const int xRougeScore = 45 + i * 22;
    const int xBleueScore = w - 45 - i * 22;
    const int yScore = 50;

    if (i < jeu.getScoreRouge()) {
        renderer.FillCircle(
            xRougeScore, yScore, 7,
            nkentseu::Renderer::PackColor(220, 45, 45)
        );
    } else {
        renderer.DrawCircle(
            xRougeScore, yScore, 7,
            nkentseu::Renderer::PackColor(220, 45, 45)
        );
    }

    if (i < jeu.getScoreBleue()) {
        renderer.FillCircle(
            xBleueScore, yScore, 7,
            nkentseu::Renderer::PackColor(45, 90, 230)
        );
    } else {
        renderer.DrawCircle(
            xBleueScore, yScore, 7,
            nkentseu::Renderer::PackColor(45, 90, 230)
        );
    }
}
        // Limites du terrain
        renderer.DrawRect(
            25, 25, w - 50, h - 50,
            nkentseu::Renderer::PackColor(255, 255, 255)
        );

        // Ligne centrale
        renderer.DrawLine(
            w / 2, 25, w / 2, h - 25,
            nkentseu::Renderer::PackColor(255, 255, 255)
        );

        // Cercle central
        renderer.DrawCircle(
            w / 2, h / 2, 80,
            nkentseu::Renderer::PackColor(255, 255, 255)
        );
        // Point central
        renderer.FillCircle(
            w / 2, h / 2, 6,
            nkentseu::Renderer::PackColor(255, 255, 255)
        );
          // Zones devant les buts
        renderer.DrawRect(
            25, (h - 240) / 2, 110, 240,
            nkentseu::Renderer::PackColor(255, 255, 255)
        );
                    
            renderer.DrawRect(
                w - 25 - 110, (h - 240) / 2, 110, 240,
                nkentseu::Renderer::PackColor(255, 255, 255)
            );
                    // Buts
        renderer.DrawRect(
            static_cast<int>(butGauche.getX()),
            static_cast<int>(butGauche.getY()),
            static_cast<int>(butGauche.getLargeur()),
            static_cast<int>(butGauche.getHauteur()),
            nkentseu::Renderer::PackColor(255, 255, 255)
                );
        renderer.DrawRect(
            static_cast<int>(butDroit.getX()),
            static_cast<int>(butDroit.getY()),
            static_cast<int>(butDroit.getLargeur()),
            static_cast<int>(butDroit.getHauteur()),
            nkentseu::Renderer::PackColor(255, 255, 255)
        );
    
            // Dessine la grille du filet dans un but
            auto dessinerFilet = [&](const But& but, bool anime) {
                const int x = static_cast<int>(but.getX());
                const int y = static_cast<int>(but.getY());
                const int largeur = static_cast<int>(but.getLargeur());
                const int hauteur = static_cast<int>(but.getHauteur());

                const int secousse =
                    (anime && framesAnimationFilet % 2 == 0) ? 4 : -4;
                const auto couleurFilet =
                    nkentseu::Renderer::PackColor(220, 220, 220);

                // Lignes horizontales du filet
                for (int ligne = 1; ligne < 6; ++ligne) {
                    const int yLigne = y + ligne * hauteur / 6;
                    renderer.DrawLine(
                        x + 2, yLigne, x + largeur - 2, yLigne,
                        couleurFilet
                    );
                }

                // Lignes verticales : elles zigzaguent pendant l’animation
                for (int colonne = 1; colonne < 4; ++colonne) {
                    const int xLigne = x + colonne * largeur / 4;

                    for (int segment = 0; segment < 6; ++segment) {
                        const int yDebut = y + segment * hauteur / 6;
                        const int yFin = y + (segment + 1) * hauteur / 6;

                        const int decalageDebut =
                            anime && segment % 2 == 0 ? secousse : 0;
                        const int decalageFin =
                            anime && segment % 2 == 1 ? secousse : 0;

                        renderer.DrawLine(
                            xLigne + decalageDebut, yDebut,
                            xLigne + decalageFin, yFin,
                            couleurFilet
                        );
                    }
                }
            };

            dessinerFilet(
                butGauche,
                framesAnimationFilet > 0 && filetGaucheAnime
            );
            dessinerFilet(
                butDroit,
                framesAnimationFilet > 0 && !filetGaucheAnime
            );
// Ombre de la capsule rouge
renderer.FillCircle(
    static_cast<int>(rouge.getX()) + 4,
    static_cast<int>(rouge.getY()) + 5,
    18,
    nkentseu::Renderer::PackColor(20, 55, 35)
);

// Capsule rouge
renderer.FillCircle(
    static_cast<int>(rouge.getX()),
    static_cast<int>(rouge.getY()),
    18,
    nkentseu::Renderer::PackColor(220, 45, 45)
);
renderer.DrawCircle(
    static_cast<int>(rouge.getX()),
    static_cast<int>(rouge.getY()),
    18,
    nkentseu::Renderer::PackColor(110, 20, 20)
);

// Ombre de la capsule bleue
renderer.FillCircle(
    static_cast<int>(bleue.getX()) + 4,
    static_cast<int>(bleue.getY()) + 5,
    18,
    nkentseu::Renderer::PackColor(20, 55, 35)
);

// Capsule bleue
renderer.FillCircle(
    static_cast<int>(bleue.getX()),
    static_cast<int>(bleue.getY()),
    18,
    nkentseu::Renderer::PackColor(45, 90, 230)
);
renderer.DrawCircle(
    static_cast<int>(bleue.getX()),
    static_cast<int>(bleue.getY()),
    18,
    nkentseu::Renderer::PackColor(20, 40, 120)
);
       
       // Ballon blanc avec des taches noires
        const int ballonX = static_cast<int>(ballon.getX());
        const int ballonY = static_cast<int>(ballon.getY());

        renderer.FillCircle(
            ballonX, ballonY, 10,
            nkentseu::Renderer::PackColor(255, 255, 255)
        );

        renderer.DrawCircle(
            ballonX, ballonY, 10,
            nkentseu::Renderer::PackColor(30, 30, 30)
        );

        renderer.FillCircle(
            ballonX, ballonY - 5, 2,
            nkentseu::Renderer::PackColor(20, 20, 20)
        );
        renderer.FillCircle(
            ballonX + 5, ballonY - 1, 2,
            nkentseu::Renderer::PackColor(20, 20, 20)
        );
        renderer.FillCircle(
            ballonX + 3, ballonY + 5, 2,
            nkentseu::Renderer::PackColor(20, 20, 20)
        );
        renderer.FillCircle(
            ballonX - 4, ballonY + 4, 2,
            nkentseu::Renderer::PackColor(20, 20, 20)
        );
        renderer.FillCircle(
            ballonX - 5, ballonY - 2, 2,
            nkentseu::Renderer::PackColor(20, 20, 20)
        ); 
            renderer.EndFrame();
            renderer.Present();
            }
            
            renderer.Shutdown();
            window.Close();
            nkentseu::NkClose();
            
            return 0;
}

