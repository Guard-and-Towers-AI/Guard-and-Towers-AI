#pragma once

#include <SFML/Graphics.hpp>
#include "../ui/Button.hpp"

namespace pages {

class StartPage {
public:
    enum class Action { None, PvP, PvE, AIvAI, Exit };

  StartPage(sf::RenderWindow& win, sf::Font& font, int topMargin);

    Action action() const;
  Action handleEvent(const sf::Event& ev);
  void   update();
  void   draw();

private:
  sf::RenderWindow& _win;
  sf::Font&         _font;
  int               _top;

  ui::Button _btnPvP, _btnPvE, _btnAIvAI, _btnExit;  
  sf::Text   _lblPvP, _lblPvE, _lblAIvAI, _lblExit;

  Action _action = Action::PvP;
};

} // namespace pages
