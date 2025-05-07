#pragma once

#include <SFML/Graphics.hpp>
#include "../ui/Button.hpp"
#include <vector>

namespace pages {

class StartPage {
public:
    enum class Action { None, PvP, PvE, AIvAI, Exit };

    StartPage(sf::RenderWindow& win, const sf::Font& font, float top);
    Action handleEvent(const sf::Event& ev);
    void update();
    void draw();

private:
    sf::RenderWindow& _win;
    const sf::Font&   _font;
    float             _top;

    // Puls-Animation
    float             _pulseTime = 0.f;
    // Titel-Wellen-Animation
    float             _titleTime = 0.f;
    // aktueller Hintergrund-Farbwert
    sf::Color         _currentBg;
    // Partikel für Hintergrund
    std::vector<sf::CircleShape> _particles;

    // UI-Buttons
    ui::Button _btnPvP;
    ui::Button _btnPvE;
    ui::Button _btnAIvAI;
    ui::Button _btnExit;
    int        _hover = -1;

    // Titeltexte
    sf::Text   _title;
    sf::Text   _titleShadow;

    Action     _action = Action::None;
};

} // namespace pages
