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
  std::string      selectedAIModel() const;
  int              selectedDepth()   const;    // neu
  int  selected()      const;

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
  int        _depthValue = 4;           // aktuelle Tiefe
  ui::Button _btnDepthDec, _btnDepthInc; // – / + Buttons
  sf::Text   _txtDepth;                  // Anzeige der Zahl
  sf::Text   _labelDepth;        // „Tiefe:“
  sf::Text   _lblDec;            // Text „–“
  sf::Text   _lblInc;            // Text „+“
};

} // namespace pages
