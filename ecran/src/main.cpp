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
        jeu.enregistrerBut(ballon.getX(), ballon.getY());

        const But& butGauche = jeu.getButGauche();
        const But& butDroit = jeu.getButDroit();

        renderer.BeginFrame();

        // Terrain
        renderer.FillRect(
            0, 0, w, h,
            nkentseu::Renderer::PackColor(35, 125, 65)
        );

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

        // Capsule rouge
        renderer.FillCircle(
            static_cast<int>(rouge.getX()),
            static_cast<int>(rouge.getY()),
            18,
            nkentseu::Renderer::PackColor(220, 45, 45)
        );

        // Capsule bleue
        renderer.FillCircle(
            static_cast<int>(bleue.getX()),
            static_cast<int>(bleue.getY()),
            18,
            nkentseu::Renderer::PackColor(45, 90, 230)
        );

        // Ballon
        renderer.FillCircle(
            static_cast<int>(ballon.getX()),
            static_cast<int>(ballon.getY()),
            10,
            nkentseu::Renderer::PackColor(255, 255, 255)
        );

        renderer.EndFrame();
        renderer.Present();
    }

    renderer.Shutdown();
    window.Close();
    nkentseu::NkClose();

    return 0;
}
