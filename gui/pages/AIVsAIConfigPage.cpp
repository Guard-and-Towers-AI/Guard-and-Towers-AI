#include "AIVsAIConfigPage.hpp"
#include "AIRegistry.hpp"

using namespace sf;

namespace pages {

AIVsAIConfigPage::AIVsAIConfigPage(RenderWindow& win, Font& font)
: _win(win)
, _font(font)
, _comboRed({150,30})
, _comboBlue({150,30})
, _btnDecRed({30,30})
, _btnIncRed({30,30})
, _btnDecBlue({30,30})
, _btnIncBlue({30,30})
, _btnStart({160,40})
{
    // VS-Label
    _vsLabel.setFont(font);
    _vsLabel.setCharacterSize(30);
    _vsLabel.setString("VS");
    _vsLabel.setFillColor(sf::Color::Black);

    // KI-Rot Label
    _labelRed.setFont(font);
    _labelRed.setCharacterSize(24);
    _labelRed.setString("KI Rot");
    _labelRed.setFillColor(sf::Color::Red);

    // KI-Blau Label
    _labelBlue.setFont(font);
    _labelBlue.setCharacterSize(24);
    _labelBlue.setString("KI Blau");
    _labelBlue.setFillColor(sf::Color::Blue);

    // Dropdowns füllen
    for (auto const& ai : AIRegistry()) {
        _comboRed.addItem(ai.name);
        _comboBlue.addItem(ai.name);
    }
    _comboRed.select(0);
    _comboBlue.select(0);

    // „Tiefe:“-Labels
    _labelDepthRed.setFont(font);
    _labelDepthRed.setCharacterSize(18);
    _labelDepthRed.setFillColor(sf::Color::Black);
    _labelDepthRed.setString("Tiefe:");

    _labelDepthBlue = _labelDepthRed;

    // Rot-Spin-Text und Buttons
    _txtDepthRed.setFont(font);
    _txtDepthRed.setCharacterSize(18);
    _txtDepthRed.setFillColor(sf::Color::Black);
    _txtDepthRed.setString(std::to_string(_depthValueRed));

    _lblDecRed.setFont(font);
    _lblDecRed.setCharacterSize(18);
    _lblDecRed.setFillColor(sf::Color::Black);
    _lblDecRed.setString("-");

    _lblIncRed = _lblDecRed;
    _lblIncRed.setString("+");

    // Blau-Spin-Text und Buttons
    _txtDepthBlue  = _txtDepthRed;
    _lblDecBlue    = _lblDecRed;
    _lblIncBlue    = _lblIncRed;

    // Start-Button-Label
    _lblStart.setFont(font);
    _lblStart.setCharacterSize(20);
    _lblStart.setFillColor(sf::Color::Black);
    _lblStart.setString("Los");
}

AIVsAIConfigPage::Action AIVsAIConfigPage::handleEvent(const Event& ev) {
    // 1) Dropdowns updaten
    _comboRed .handleEvent(ev, _win);
    _comboBlue.handleEvent(ev, _win);

    // 2) RandomAI → Tiefe immer 0
    bool isRandR = (AIRegistry()[_comboRed.selected()].name  == "ai::RandomAI");
    bool isRandB = (AIRegistry()[_comboBlue.selected()].name == "ai::RandomAI");
    if (isRandR) _depthValueRed  = 0;
    if (isRandB) _depthValueBlue = 0;

    // 3) Mausklicks
    if (ev.type == Event::MouseButtonReleased) {
        Vector2f p = _win.mapPixelToCoords({ev.mouseButton.x, ev.mouseButton.y});
        if (_btnStart.getGlobalBounds().contains(p))
            return Action::Start;

        if (!isRandR) {
            if (_btnDecRed .getGlobalBounds().contains(p) && _depthValueRed > 0) --_depthValueRed;
            if (_btnIncRed .getGlobalBounds().contains(p)) ++_depthValueRed;
        }
        if (!isRandB) {
            if (_btnDecBlue.getGlobalBounds().contains(p) && _depthValueBlue > 0) --_depthValueBlue;
            if (_btnIncBlue.getGlobalBounds().contains(p)) ++_depthValueBlue;
        }
    }

    // 4) Text-Updates
    _txtDepthRed .setString(std::to_string(_depthValueRed));
    _txtDepthBlue.setString(std::to_string(_depthValueBlue));
    return Action::None;
}

void AIVsAIConfigPage::draw() {
    // (Kein clear()/display() – macht main.cpp)

    // — Konstanten (PvE-Style, nur offsetX viel größer) —
    const float comboW   = 150.f;
    const float comboH   = 30.f;
    const float spinBtnW = 30.f;
    const float spinGap  = 10.f;
    const float offsetXB  = 100.f;  // Abstand vom Bildschirmzentrum
    const float offsetXR  = 250.f;  // Abstand vom Bildschirmzentrum
    const float labelY   = 100.f;
    const float comboY   = labelY + 120.f; 
    const float btnGap   = 40.f;    // Abstand Combo→Los
    float winW = float(_win.getSize().x);

    // 1) KI Rot (links außen)
    _labelRed.setPosition(50.f, labelY);
    _win.draw(_labelRed);

    // Dropdown-Box noch weiter nach links (-100px)
    float comboXR = winW/2.f - offsetXR - comboW/2.f - 100.f;
    _comboRed.setPosition({comboXR, comboY});
    _win.draw(_comboRed);

    bool isRandR = (AIRegistry()[_comboRed.selected()].name == "ai::RandomAI");
    // Spin +20px nach rechts
    float spinXR = comboXR + comboW + spinGap + 20.f;

    // „Tiefe:“ um +25px nach rechts
    _labelDepthRed.setPosition(spinXR + 30.f, comboY - 30.f);
    _win.draw(_labelDepthRed);

    // Zahl
    _txtDepthRed.setPosition(spinXR + spinBtnW + 5.f + 15.f, comboY + 2.f);
    _win.draw(_txtDepthRed);

    if (!isRandR) {
      // Minus
      _btnDecRed.setPosition({spinXR, comboY});
      _win.draw(_btnDecRed);
      {
        auto gb = _btnDecRed.getGlobalBounds();
        auto lb = _lblDecRed.getLocalBounds();
        _lblDecRed.setPosition(
          gb.left + (gb.width  - lb.width )/2.f - lb.left,
          gb.top  + (gb.height - lb.height)/2.f - lb.top
        );
        _win.draw(_lblDecRed);
      }
      // Plus
      float incXR = spinXR + 80.f;
      _btnIncRed.setPosition({incXR, comboY});
      _win.draw(_btnIncRed);
      {
        auto gb = _btnIncRed.getGlobalBounds();
        auto lb = _lblIncRed.getLocalBounds();
        _lblIncRed.setPosition(
          gb.left + (gb.width  - lb.width )/2.f - lb.left,
          gb.top  + (gb.height - lb.height)/2.f - lb.top
        );
        _win.draw(_lblIncRed);
      }
    }

    // 2) VS in der Mitte
    float vsX = winW/2.f - _vsLabel.getLocalBounds().width/2.f;
    _vsLabel.setPosition(vsX, labelY);
    _win.draw(_vsLabel);

    // 3) KI Blau (rechts außen)
    float blueLabelW = _labelBlue.getLocalBounds().width;
    _labelBlue.setPosition(winW - 50.f - blueLabelW, labelY);
    _win.draw(_labelBlue);

    float comboXB = winW/2.f + offsetXB - comboW/2.f + 100.f;
    _comboBlue.setPosition({comboXB, comboY});
    _win.draw(_comboBlue);

    bool isRandB = (AIRegistry()[_comboBlue.selected()].name == "ai::RandomAI");
    float spinXB = comboXB + comboW + spinGap + 20.f;

    _labelDepthBlue.setPosition(spinXB + 30.f, comboY - 30.f);
    _win.draw(_labelDepthBlue);

    _txtDepthBlue.setPosition(spinXB + spinBtnW + 5.f + 15.f, comboY + 2.f);
    _win.draw(_txtDepthBlue);

    if (!isRandB) {
      _btnDecBlue.setPosition({spinXB, comboY});
      _win.draw(_btnDecBlue);
      {
        auto gb = _btnDecBlue.getGlobalBounds();
        auto lb = _lblDecBlue.getLocalBounds();
        _lblDecBlue.setPosition(
          gb.left + (gb.width  - lb.width )/2.f - lb.left,
          gb.top  + (gb.height - lb.height)/2.f - lb.top
        );
        _win.draw(_lblDecBlue);
      }
      float incXB = spinXB + 80.f;
      _btnIncBlue.setPosition({incXB, comboY});
      _win.draw(_btnIncBlue);
      {
        auto gb = _btnIncBlue.getGlobalBounds();
        auto lb = _lblIncBlue.getLocalBounds();
        _lblIncBlue.setPosition(
          gb.left + (gb.width  - lb.width )/2.f - lb.left,
          gb.top  + (gb.height - lb.height)/2.f - lb.top
        );
        _win.draw(_lblIncBlue);
      }
    }

    // 4) Los-Button unten mittig
    float btnY = comboY + comboH + btnGap;
    float btnX = winW/2.f - _btnStart.getSize().x/2.f;
    _btnStart.setPosition({btnX, btnY});
    _win.draw(_btnStart);
    {
      auto gb = _btnStart.getGlobalBounds();
      auto lb = _lblStart.getLocalBounds();
      _lblStart.setPosition(
        gb.left + (gb.width  - lb.width )/2.f - lb.left,
        gb.top  + (gb.height - lb.height)/2.f - lb.top
      );
      _win.draw(_lblStart);
    }
}


std::string AIVsAIConfigPage::redAIModel()        const { return AIRegistry()[_comboRed.selected()].name; }
std::string AIVsAIConfigPage::blueAIModel()       const { return AIRegistry()[_comboBlue.selected()].name; }
int         AIVsAIConfigPage::selectedRed()       const { return _comboRed.selected(); }
int         AIVsAIConfigPage::selectedRedDepth()  const { return _depthValueRed; }
int         AIVsAIConfigPage::selectedBlue()      const { return _comboBlue.selected(); }
int         AIVsAIConfigPage::selectedBlueDepth() const { return _depthValueBlue; }

} // namespace pages
