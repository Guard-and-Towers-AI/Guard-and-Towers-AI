#include <SFML/Graphics.hpp>
#include "pages/StartPage.hpp"
#include "pages/PvEConfigPage.hpp"
#include "pages/AIVsAIConfigPage.hpp"
#include "pages/GamePage.hpp"

#include "ai/RandomAI.hpp"
#include "ai/AlphaBetaAI.hpp"

#include <memory>
#include <iostream>

int main()
{
    // --- Fenster und Layout ---
    const float TILE = 80.f;
    const int   M_L  = 60, M_T = 20, M_B = 140;
    const unsigned W = M_L + int(7 * TILE) + 500;
    const unsigned H = M_T + int(7 * TILE) + M_B;

    sf::RenderWindow window(
        sf::VideoMode(W, H),
        "Guard & Towers",
        sf::Style::Titlebar | sf::Style::Close
    );
    window.setFramerateLimit(60);
    window.setView(sf::View(sf::FloatRect(0, 0, float(W), float(H))));

    // --- Font laden ---
    sf::Font font;
    if (!font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"))
        return 1;

    // --- Modus-Enum und Anfangszustand ---
    enum class Mode { Start, ConfigPvE, ConfigAIvAI, PvP, PvE, AIvAI };
    Mode mode = Mode::Start;

    // --- Seiten instanziieren ---
    pages::StartPage      startPage(window, font, M_T);
    pages::PvEConfigPage     pvEpage(window, font);
    pages::AIVsAIConfigPage  aivsaipage(window, font);
    pages::GamePage       gamePage(window, font, TILE, M_L, M_T, M_B);

    // --- Hauptschleife ---
    while (window.isOpen())
    {
        bool consumed = false;
        sf::Event ev;
        while (window.pollEvent(ev))
        {
            if (ev.type == sf::Event::Closed)
            {
                window.close();
                break;
            }

            // --- START PAGE ---
            if (mode == Mode::Start)
            {
                auto action = startPage.handleEvent(ev);

                if (action == pages::StartPage::Action::PvP)
                {
                    std::cout << "[Main] Switching to PvP mode\n";
                    gamePage.setMode(pages::GamePage::Mode::HumanVsHuman);
                    gamePage.reset();
                    mode = Mode::PvP;
                    consumed = true;
                }
                else if (action == pages::StartPage::Action::PvE)
                {
                    // Anstatt direkt PvE: gehe zur KI-Auswahl
                    std::cout << "[Main] Switching to SelectKI\n";
                    mode = Mode::ConfigPvE;
                    consumed = true;
                }
                else if (action == pages::StartPage::Action::AIvAI)
                {
                    std::cout << "[Main] Switching to AIvAI mode\n";
                    gamePage.setMode(pages::GamePage::Mode::AIVsAI);
                    // Standardmäßig RandomAI für beide Seiten
                    gamePage.setAIModel(std::make_unique<ai::RandomAI>());
                    gamePage.reset();
                    mode = Mode::ConfigAIvAI;
                    consumed = true;
                }
                else if (action == pages::StartPage::Action::Exit)
                {
                    std::cout << "[Main] Exit clicked\n";
                    window.close();
                    break;
                }
            }
            // --- MODEL SELECT PAGE ---
                        // --- PvE-Konfig ---
            else if (mode == Mode::ConfigPvE) {
                auto a = pvEpage.handleEvent(ev);
                if (a == pages::PvEConfigPage::Action::Start) {
                    bool redPlays = pvEpage.playerIsRed();
                    auto aiModel  = pvEpage.selectedAIModel();
                    gamePage.setMode(pages::GamePage::Mode::HumanVsAI);
                    gamePage.setHumanIsRed(redPlays);
                    if (aiModel == "Random")
                        gamePage.setAIModel(std::make_unique<ai::RandomAI>());
                    else
                        gamePage.setAIModel(std::make_unique<ai::AlphaBetaAI>(4));
                    // erst Reset – das respektiert jetzt _humanIsRed
                    gamePage.reset();
                    mode = Mode::PvE;
                    consumed = true;
                }
            }
            // --- AI-vs-AI-Konfig ---
            else if (mode == Mode::ConfigAIvAI) {
                auto a = aivsaipage.handleEvent(ev);
                if (a == pages::AIVsAIConfigPage::Action::Start) {
                    auto r = aivsaipage.redAIModel();
                    auto b = aivsaipage.blueAIModel();
                    gamePage.setMode(pages::GamePage::Mode::AIVsAI);
                    if (r == "Random")
                        gamePage.setRedAI(std::make_unique<ai::RandomAI>());
                    else
                        gamePage.setRedAI(std::make_unique<ai::AlphaBetaAI>(4));
                    if (b == "Random")
                        gamePage.setBlueAI(std::make_unique<ai::RandomAI>());
                    else
                        gamePage.setBlueAI(std::make_unique<ai::AlphaBetaAI>(4));
                    gamePage.reset();
                    mode = Mode::AIvAI;
                    consumed = true;
                }
            }
            // --- GAME PAGE (PvP, PvE, AIvAI) ---
            else {
                gamePage.handleEvent(ev);
                if (!gamePage.isActive()) {
                    std::cout << "[Main] Back to StartPage\n";
                    mode = Mode::Start;
                    consumed = true;
                }
            }

            if (consumed)
                break;
        }

        // --- Rendern ---
        window.clear({200,200,200});

        if (mode == Mode::Start) {
            startPage.update();
            startPage.draw();
        }
        else if (mode == Mode::ConfigPvE) {
            pvEpage.draw();
        }
        else if (mode == Mode::ConfigAIvAI) {
            aivsaipage.draw();
        }
        else {
            gamePage.update();
            gamePage.draw();
        }

        window.display();
    }

    return 0;
}
