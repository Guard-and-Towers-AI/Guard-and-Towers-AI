#include "PvEConfigPage.hpp"
#include "AIRegistry.hpp"
#include <string>

using sf::RenderWindow;
using sf::Font;
using sf::Text;
using sf::Vector2f;

using namespace sf;

namespace pages {

PvEConfigPage::PvEConfigPage(RenderWindow& win, Font& font)
: _win(win)
, _font(font)
, _combo({150,30})
, _btnSwap({160,40})
, _btnStart({160,40})
, _btnDepthDec({30,30})
, _btnDepthInc({30,30})
{   


    // VS-Label
    _vs.setFont(font);
    _vs.setCharacterSize(30);
    _vs.setString("VS");
    _vs.setFillColor(sf::Color::Black);

    // ComboBox
    _combo.setPosition({win.getSize().x / 2.f + 60.f, 100.f});
    for (auto const& ai : AIRegistry())
    _combo.addItem(ai.name);
    _combo.select(0);

// neu: falls RandomAI an Position 0 steht, sofort depth=0
    if (AIRegistry()[_combo.selected()].name == "ai::RandomAI")
        _depthValue = 0;

        // Spin-Control für Depth:
    const float baseX = win.getSize().x/2.f + 60.f;
    const float baseY = 140.f;

    // – Button
    _btnDepthDec.setPosition({baseX, baseY});
    // + Button
    _btnDepthInc.setPosition({baseX + 90, baseY});

    // Labels und Texte initialisieren
    _labelDepth.setFont(font);
    _labelDepth.setCharacterSize(20);
    _labelDepth.setFillColor(sf::Color::Black);
    _labelDepth.setString("Tiefe:");

    _txtDepth.setFont(font);
    _txtDepth.setCharacterSize(20);
    _txtDepth.setFillColor(sf::Color::Black);
    _txtDepth.setString(std::to_string(_depthValue));

    _lblDec.setFont(font);
    _lblDec.setCharacterSize(20);
    _lblDec.setFillColor(sf::Color::Black);
    _lblDec.setString("-");

    _lblInc.setFont(font);
    _lblInc.setCharacterSize(20);
    _lblInc.setFillColor(sf::Color::Black);
    _lblInc.setString("+");

    // Swap-Button + Text
    _btnSwap.setPosition({win.getSize().x/2.f - 80.f, 180.f});
    _lblSwap = Text("Farben tauschen", font, 16);
    _lblSwap.setFillColor(sf::Color::Black);
    auto lb = _lblSwap.getLocalBounds();
    _lblSwap.setPosition(
      _btnSwap.getGlobalBounds().left + (_btnSwap.getSize().x - lb.width)/2 - lb.left,
      _btnSwap.getGlobalBounds().top  + (_btnSwap.getSize().y - lb.height)/2 - lb.top
    );

    // Start-Button + Text
    _btnStart.setPosition({win.getSize().x/2.f - 80.f, 240.f});
    _lblStart = Text("Los", font, 20);
    _lblStart.setFillColor(sf::Color::Black);
    lb = _lblStart.getLocalBounds();
    _lblStart.setPosition(
      _btnStart.getGlobalBounds().left + (_btnStart.getSize().x - lb.width)/2 - lb.left,
      _btnStart.getGlobalBounds().top  + (_btnStart.getSize().y - lb.height)/2 - lb.top
    );

    // Labels für linke/rechte Seite
    _labelLeft.setFont(font);   _labelLeft.setCharacterSize(24);
    _labelRight.setFont(font);  _labelRight.setCharacterSize(24);
}

pages::PvEConfigPage::Action PvEConfigPage::handleEvent(const Event& ev) {
    // 1) Combo zuerst aktualisieren
    _combo.handleEvent(ev, _win);

    // wenn RandomAI gewählt ist, immer 0 und Buttons ignorieren
    bool isRandom = AIRegistry()[_combo.selected()].name == "ai::RandomAI";
    if (isRandom) {
        _depthValue = 0;
    }


    // 3) Erst jetzt Swap/Start/Spin abhandeln
    if (ev.type == Event::MouseButtonReleased) {
        Vector2f p = _win.mapPixelToCoords({ev.mouseButton.x, ev.mouseButton.y});
        if (_btnSwap.getGlobalBounds().contains(p)) {
            _playerRed = !_playerRed;
            return Action::None;
        }
        if (_btnStart.getGlobalBounds().contains(p)) {
            return Action::Start;
        }
        if (!isRandom) {
            if (_btnDepthDec.getGlobalBounds().contains(p) && _depthValue > 0)
                --_depthValue;
            if (_btnDepthInc.getGlobalBounds().contains(p))
                ++_depthValue;
        }
    }

    // 4) Immer die Anzeige updaten
    _txtDepth.setString(std::to_string(_depthValue));
    return Action::None;
}


void PvEConfigPage::draw() {
    _win.clear(sf::Color(200, 200, 200));

    // 1) Spieler/KI-Labels (oben)
    if (_playerRed) {
        _labelLeft.setString("Spieler Rot");
        _labelLeft.setFillColor(sf::Color::Red);
        _labelRight.setString("KI Blau");
        _labelRight.setFillColor(sf::Color::Blue);
    } else {
        _labelLeft.setString("KI Rot");
        _labelLeft.setFillColor(sf::Color::Red);
        _labelRight.setString("Spieler Blau");
        _labelRight.setFillColor(sf::Color::Blue);
    }
    _labelLeft.setPosition(50.f, 100.f);
    _labelRight.setPosition(_win.getSize().x - 200.f, 100.f);
    _win.draw(_labelLeft);
    _win.draw(_labelRight);

    // 2) VS zentriert
    float vsX = (_win.getSize().x - _vs.getLocalBounds().width) / 2.f;
    _vs.setPosition(vsX, 100.f);
    _win.draw(_vs);


    // 3) KI-Dropdown
    const float comboW = 150.f, comboH = 30.f;
    sf::Text& aiLabel    = _playerRed ? _labelRight : _labelLeft;
    auto     labelPos    = aiLabel.getPosition();
    auto     labelBounds = aiLabel.getLocalBounds();
    const float bigOffset = 190.f;
    const float leftShift = 120.f;
    float comboX = labelPos.x
                 + labelBounds.width/2.f
                 - comboW/2.f
                 - leftShift;
    float comboY = labelPos.y + labelBounds.height + bigOffset;


    float extraX = _playerRed ? 0.f : 150.f;
    comboX += extraX;

    _combo.setPosition({ comboX, comboY });
    _win.draw(_combo);

    bool isRandom = AIRegistry()[ _combo.selected() ].name == "ai::RandomAI";

    // 4) Tiefe-Spin rechts neben KI-Combo
    const float gap = 50.f;
    float depthX = comboX + comboW + gap;
    float depthY = comboY;

    // „Tiefe:“ Label
    _labelDepth.setPosition(depthX + 25.f, depthY - _labelDepth.getCharacterSize() - 5.f);
    _win.draw(_labelDepth);

    // Zahl
    _txtDepth.setPosition(depthX + _btnDepthDec.getSize().x + 20.f, depthY+2);
    _win.draw(_txtDepth);



    // „–/+“-Buttons nur, wenn nicht RandomAI
    if (!isRandom) {
        // – Button
        _btnDepthDec.setPosition({ depthX, depthY });
        _win.draw(_btnDepthDec);
        // „–“ Text
        auto b = _lblDec.getLocalBounds();
        _lblDec.setPosition(
            depthX + (_btnDepthDec.getSize().x - b.width)/2 - b.left,
            depthY + (_btnDepthDec.getSize().y - b.height)/2 - b.top
        );
        _win.draw(_lblDec);

        // + Button
        float incX = depthX + 80;
        _btnDepthInc.setPosition({ incX, depthY });
        _win.draw(_btnDepthInc);
        // „+“ Text
        b = _lblInc.getLocalBounds();
        _lblInc.setPosition(
            incX + (_btnDepthInc.getSize().x - b.width)/2 - b.left,
            depthY + (_btnDepthInc.getSize().y - b.height)/2 - b.top
        );
        _win.draw(_lblInc);
    }


    // 5) Buttons mittig unten
    const float btnGapY = 40.f;
    float buttonsY = comboY + comboH + btnGapY;
    float btnX     = (_win.getSize().x - _btnSwap.getSize().x) / 2.f;

    _btnSwap.setPosition({ btnX, buttonsY });
    {
      auto b = _lblSwap.getLocalBounds();
      _lblSwap.setPosition(
        btnX + (_btnSwap.getSize().x - b.width)/2 - b.left,
        buttonsY + (_btnSwap.getSize().y - b.height)/2 - b.top
      );
    }
    _win.draw(_btnSwap);
    _win.draw(_lblSwap);

    float startY = buttonsY + _btnSwap.getSize().y + btnGapY;
    _btnStart.setPosition({ btnX, startY });
    {
      auto b = _lblStart.getLocalBounds();
      _lblStart.setPosition(
        btnX + (_btnStart.getSize().x - b.width)/2 - b.left,
        startY + (_btnStart.getSize().y - b.height)/2 - b.top
      );
    }
    _win.draw(_btnStart);
    _win.draw(_lblStart);

    _win.display();
}



bool PvEConfigPage::playerIsRed() const {
    return _playerRed;
}

std::string PvEConfigPage::selectedAIModel() const {
    return AIRegistry()[ _combo.selected() ].name;
}


int PvEConfigPage::selected() const {
    return _combo.selected();
}

int PvEConfigPage::selectedDepth() const {
    // RandomAI → immer 0, sonst den internen Wert
    if (AIRegistry()[_combo.selected()].name == "RandomAI")
        return 0;
    return _depthValue;
}

} // namespace pages
