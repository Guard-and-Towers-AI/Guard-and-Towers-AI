#include <SFML/Graphics.hpp>
#include "pages/StartPage.hpp"
#include "pages/GamePage.hpp"

int main()
{
    const float TILE = 80.f;
    const int   M_L  = 60, M_T = 20, M_B = 140;
    const unsigned W = M_L + int(7*TILE) + 500;
    const unsigned H = M_T + int(7*TILE) + M_B;

    sf::RenderWindow window({W, H}, "Guard & Towers",
                             sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);
    window.setView(sf::View({0,0,float(W),float(H)}));

    sf::Font font;
    if (!font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"))
        return 1;

    enum class Mode { Start, PvP, PvE, Exit };
    Mode mode = Mode::Start;

    pages::StartPage startPage(window, font, M_T);
    pages::GamePage  gamePage(window, font, TILE, M_L, M_T, M_B);

    while (window.isOpen()) {
        sf::Event ev;
        while (window.pollEvent(ev)) {
            if (ev.type == sf::Event::Closed)
                window.close();

            // dispatch to current page
            if (mode == Mode::Start) {
                auto action = startPage.handleEvent(ev);
                if (action == pages::StartPage::Action::PvP) {
                    gamePage.setMode(pages::GamePage::Mode::HumanVsHuman);
                    gamePage.reset();
                    mode = Mode::PvP;
                }
                else if (action == pages::StartPage::Action::PvE) {
                    gamePage.setMode(pages::GamePage::Mode::HumanVsAI);
                    gamePage.reset();
                    mode = Mode::PvE;
                }
                else if (action == pages::StartPage::Action::Exit) {
                    window.close();
                }
            }
            else {
                gamePage.handleEvent(ev);
                if (!gamePage.isActive())
                    mode = Mode::Start;
            }
        }

        window.clear({200,200,200});
        if (mode == Mode::Start) {
            startPage.update();
            startPage.draw();
        }
        else {
            gamePage.update();
            gamePage.draw();
        }
        window.display();
    }

    return 0;
}
