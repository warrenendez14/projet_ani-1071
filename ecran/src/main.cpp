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

    Capsule rouge(200, 300, "Rouge");
    Capsule bleue(400, 300, "Bleue");
    Ballon ballon(300, 200);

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

        renderer.BeginFrame();

        renderer.FillRect(0, 0, w, h,
            nkentseu::Renderer::PackColor(35, 125, 65));

        renderer.DrawRect(25, 25, w - 50, h - 50,
            nkentseu::Renderer::PackColor(255, 255, 255));

        renderer.DrawLine(w / 2, 25, w / 2, h - 25,
            nkentseu::Renderer::PackColor(255, 255, 255));

        renderer.FillCircle(rouge.getX(), rouge.getY(), 18,
            nkentseu::Renderer::PackColor(220, 45, 45));

        renderer.FillCircle(bleue.getX(), bleue.getY(), 18,
            nkentseu::Renderer::PackColor(45, 90, 230));

        renderer.FillCircle(ballon.getX(), ballon.getY(), 10,
            nkentseu::Renderer::PackColor(255, 255, 255));

        renderer.EndFrame();
        renderer.Present();
    }

    renderer.Shutdown();
    window.Close();
    nkentseu::NkClose();

    return 0;
}
