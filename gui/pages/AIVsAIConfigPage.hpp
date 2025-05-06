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
  std::string redAIModel()        const;
  std::string blueAIModel()       const;
  int         selectedRed()       const;
  int         selectedRedDepth()  const;
  int         selectedBlue()      const;
  int         selectedBlueDepth() const;

private:
  sf::RenderWindow& _win;
  sf::Font&         _font;

  // Obere Labels
  sf::Text _labelRed, _labelBlue, _vsLabel, _lblStart;

  // „Tiefe:“ Label für jede Seite
  sf::Text _labelDepthRed, _labelDepthBlue;

  // KI-Dropdowns
  ui::ComboBox _comboRed, _comboBlue;

  // Spin-Control Rot
  int        _depthValueRed = 4;
  ui::Button _btnDecRed, _btnIncRed;
  sf::Text   _txtDepthRed, _lblDecRed, _lblIncRed;

  // Spin-Control Blau
  int        _depthValueBlue = 4;
  ui::Button _btnDecBlue, _btnIncBlue;
  sf::Text   _txtDepthBlue, _lblDecBlue, _lblIncBlue;

  // Start-Button
  ui::Button _btnStart;
};

} // namespace pages
