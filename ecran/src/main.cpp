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
  int framesAnimationVictoire = 0;

  auto dessinerChiffre = [&](int valeur, int x, int y, nkentseu::NkU32 couleur) {
      const int motifs[10] = {
          0x3F, 0x06, 0x5B, 0x4F, 0x66,
          0x6D, 0x7D, 0x07, 0x7F, 0x6F
      };

      if (valeur < 0 || valeur > 9) {
          valeur = 0;
      }

      const int motif = motifs[valeur];
      const int largeur = 22;
      const int hauteur = 38;
      const int epaisseur = 5;

      auto segment = [&](int numero, int sx, int sy, int sw, int sh) {
          if ((motif & (1 << numero)) != 0) {
              renderer.FillRect(sx, sy, sw, sh, couleur);
          }
      };

      segment(0, x + epaisseur, y, largeur - 2 * epaisseur, epaisseur);
      segment(1, x + largeur - epaisseur, y + epaisseur,
              epaisseur, hauteur / 2 - epaisseur);
      segment(2, x + largeur - epaisseur, y + hauteur / 2,
              epaisseur, hauteur / 2 - epaisseur);
      segment(3, x + epaisseur, y + hauteur - epaisseur,
              largeur - 2 * epaisseur, epaisseur);
      segment(4, x, y + hauteur / 2,
              epaisseur, hauteur / 2 - epaisseur);
      segment(5, x, y + epaisseur,
              epaisseur, hauteur / 2 - epaisseur);
      segment(6, x + epaisseur, y + hauteur / 2 - epaisseur / 2,
              largeur - 2 * epaisseur, epaisseur);
  };
auto dessinerMot = [&](const char* mot, int x, int y, int taille,
                       nkentseu::NkU32 couleur) {
    while (*mot != '\0') {
        int pixels[7] = {};

        switch (*mot) {
            case 'G':
                pixels[0] = 14; pixels[1] = 16; pixels[2] = 16;
                pixels[3] = 23; pixels[4] = 17; pixels[5] = 17;
                pixels[6] = 14;
                break;
            case 'A':
                pixels[0] = 14; pixels[1] = 17; pixels[2] = 17;
                pixels[3] = 31; pixels[4] = 17; pixels[5] = 17;
                pixels[6] = 17;
                break;
            case 'N':
                pixels[0] = 17; pixels[1] = 25; pixels[2] = 25;
                pixels[3] = 21; pixels[4] = 19; pixels[5] = 19;
                pixels[6] = 17;
                break;
            case 'E':
                pixels[0] = 31; pixels[1] = 16; pixels[2] = 16;
                pixels[3] = 30; pixels[4] = 16; pixels[5] = 16;
                pixels[6] = 31;
                break;
            case 'P':
                pixels[0] = 30; pixels[1] = 17; pixels[2] = 17;
                pixels[3] = 30; pixels[4] = 16; pixels[5] = 16;
                pixels[6] = 16;
                break;
            case 'R':
                pixels[0] = 30; pixels[1] = 17; pixels[2] = 17;
                pixels[3] = 30; pixels[4] = 20; pixels[5] = 18;
                pixels[6] = 17;
                break;
            case 'D':
                pixels[0] = 30; pixels[1] = 17; pixels[2] = 17;
                pixels[3] = 17; pixels[4] = 17; pixels[5] = 17;
                pixels[6] = 30;
                break;
            case 'U':
                pixels[0] = 17; pixels[1] = 17; pixels[2] = 17;
                pixels[3] = 17; pixels[4] = 17; pixels[5] = 17;
                pixels[6] = 14;
                break;
        }

        for (int ligne = 0; ligne < 7; ++ligne) {
            for (int colonne = 0; colonne < 5; ++colonne) {
                if ((pixels[ligne] & (1 << (4 - colonne))) != 0) {
                    renderer.FillRect(
                        x + colonne * taille,
                        y + ligne * taille,
                        taille, taille, couleur
                    );
                }
            }
        }

        x += 6 * taille;
        ++mot;
    }
};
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
// Tableau du score, actualise a chaque image
const int tableauX = w / 2 - 105;
const int tableauY = 18;

renderer.FillRect(
    tableauX, tableauY, 210, 58,
    nkentseu::Renderer::PackColor(25, 25, 30)
);

// Cote rouge et cote bleue
renderer.FillRect(
    tableauX, tableauY, 50, 58,
    nkentseu::Renderer::PackColor(120, 25, 25)
);
renderer.FillRect(
    tableauX + 160, tableauY, 50, 58,
    nkentseu::Renderer::PackColor(25, 45, 120)
);

// Contour du tableau
renderer.DrawRect(
    tableauX, tableauY, 210, 58,
    nkentseu::Renderer::PackColor(255, 255, 255)
);

// Chiffres du score
dessinerChiffre(
    jeu.getScoreRouge(), tableauX + 68, tableauY + 10,
    nkentseu::Renderer::PackColor(255, 100, 100)
);

renderer.DrawLine(
    tableauX + 103, tableauY + 29,
    tableauX + 108, tableauY + 29,
    nkentseu::Renderer::PackColor(255, 255, 255)
);

dessinerChiffre(
    jeu.getScoreBleue(), tableauX + 120, tableauY + 10,
    nkentseu::Renderer::PackColor(120, 170, 255)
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
  // Bannière animée quand une équipe atteint 5 buts
         if (jeu.getScoreRouge() >= 5 || jeu.getScoreBleue() >= 5) {
             framesAnimationVictoire =
                 (framesAnimationVictoire + 1) % 30;

             const bool rougeGagne = jeu.getScoreRouge() >= 5;

             const auto couleurCadre =
                 framesAnimationVictoire < 15
                     ? nkentseu::Renderer::PackColor(255, 215, 0)
                     : nkentseu::Renderer::PackColor(255, 255, 255);

             const auto couleurGagnant = rougeGagne
                 ? nkentseu::Renderer::PackColor(255, 100, 100)
                 : nkentseu::Renderer::PackColor(120, 170, 255);

             const auto couleurPerdant = rougeGagne
                 ? nkentseu::Renderer::PackColor(120, 170, 255)
                 : nkentseu::Renderer::PackColor(255, 100, 100);

             renderer.FillRect(
                 w / 2 - 180, h / 2 - 95, 360, 190,
                 nkentseu::Renderer::PackColor(20, 25, 30)
             );

             renderer.DrawRect(
                 w / 2 - 180, h / 2 - 95, 360, 190,
                 couleurCadre
             );

             dessinerMot(
                 "GAGNE", w / 2 - 90, h / 2 - 60, 6,
                 couleurGagnant
             );

             dessinerMot(
                 "PERDU", w / 2 - 90, h / 2 + 10, 6,
                 couleurPerdant
             );
         }       
            renderer.EndFrame();
            renderer.Present();
            }
            
            renderer.Shutdown();
            window.Close();
            nkentseu::NkClose();
            
            return 0;
}

