#pragma once
#include <SFML/Graphics.hpp>
#include "../ui/Button.hpp"
#include "../ui/ComboBox.hpp"

namespace pages {

class PvEConfigPage {
public:
  enum class Action { None, Start, Back };
  PvEConfigPage(sf::RenderWindow& win, sf::Font& font);
  Action handleEvent(const sf::Event&);
  void draw();
  bool playerIsRed() const;
  std::string selectedAIModel() const;

private:
  sf::RenderWindow& _win;
  sf::Font&         _font;
  bool _playerRed = true;

  // Labels
  sf::Text _labelLeft, _labelRight, _vs;
  sf::Text _lblSwap, _lblStart;

  // UI-Elemente
  ui::ComboBox _combo;
  ui::Button   _btnSwap, _btnStart;
};

} // namespace pages
