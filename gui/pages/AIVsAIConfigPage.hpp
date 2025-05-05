#pragma once
#include <SFML/Graphics.hpp>
#include "../ui/Button.hpp"
#include "../ui/ComboBox.hpp"

namespace pages {

class AIVsAIConfigPage {
public:
  enum class Action { None, Start };
  AIVsAIConfigPage(sf::RenderWindow& win, sf::Font& font);
  Action handleEvent(const sf::Event&);
  void draw();
  std::string redAIModel() const;
  std::string blueAIModel() const;

private:
  sf::RenderWindow& _win;
  sf::Font&         _font;

  // Beschriftungen
  sf::Text _labelRed, _labelBlue, _vs, _lblStart;

  // UI-Elemente
  ui::ComboBox _comboRed, _comboBlue;
  ui::Button   _btnStart;
};

} // namespace pages
