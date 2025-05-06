// gui/pages/StartPage.hpp
#pragma once

#include <SFML/Graphics.hpp>
#include "../ui/Button.hpp"

namespace pages {

class StartPage {
public:
    enum class Action { None, PvP, PvE, AIvAI, Exit };

    StartPage(sf::RenderWindow& win, const sf::Font& font, float top);
    Action handleEvent(const sf::Event& ev);
    void update();   // für Hover‑Effekte & Hintergrund‑Animation
    void draw();

private:
    sf::RenderWindow& _win;
    const sf::Font&   _font;
    float             _top;

    // Hintergrund
    sf::RectangleShape _bg;

    // Titel + Schatten
    sf::Text           _titleShadow;
    sf::Text           _title;

    // Buttons
    ui::Button         _btnPvP, _btnPvE, _btnAIvAI, _btnExit;

    // Hover‑Index
    int                _hover = -1;
    Action             _action = Action::None;

    // für Puls‑Animation
    float              _pulseTime = 0.f;
};

} // namespace pages
