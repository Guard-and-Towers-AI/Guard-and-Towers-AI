#include "PvEConfigPage.hpp"
using namespace sf;

namespace pages {

PvEConfigPage::PvEConfigPage(RenderWindow& win, Font& font)
: _win(win)
, _font(font)
, _combo({150,30})
, _btnSwap({160,40})
, _btnStart({160,40})
{
    // VS-Label
    _vs.setFont(font);
    _vs.setCharacterSize(30);
    _vs.setString("VS");
    _vs.setFillColor(Color::Black);

    // ComboBox
    _combo.setPosition({win.getSize().x / 2.f + 60.f, 100.f});
    _combo.addItem("Random");
    _combo.addItem("Alpha-Beta");
    _combo.select(0);

    // Swap-Button + Text
    _btnSwap.setPosition({win.getSize().x/2.f - 80.f, 180.f});
    _lblSwap = Text("Farben tauschen", font, 16);
    _lblSwap.setFillColor(Color::Black);
    auto lb = _lblSwap.getLocalBounds();
    _lblSwap.setPosition(
      _btnSwap.getGlobalBounds().left + (_btnSwap.getSize().x - lb.width)/2 - lb.left,
      _btnSwap.getGlobalBounds().top  + (_btnSwap.getSize().y - lb.height)/2 - lb.top
    );

    // Start-Button + Text
    _btnStart.setPosition({win.getSize().x/2.f - 80.f, 240.f});
    _lblStart = Text("Los", font, 20);
    _lblStart.setFillColor(Color::Black);
    lb = _lblStart.getLocalBounds();
    _lblStart.setPosition(
      _btnStart.getGlobalBounds().left + (_btnStart.getSize().x - lb.width)/2 - lb.left,
      _btnStart.getGlobalBounds().top  + (_btnStart.getSize().y - lb.height)/2 - lb.top
    );

    // Labels für linke/rechte Seite
    _labelLeft.setFont(font);   _labelLeft.setCharacterSize(24);
    _labelRight.setFont(font);  _labelRight.setCharacterSize(24);
}

PvEConfigPage::Action PvEConfigPage::handleEvent(const Event& ev) {
    if (ev.type == Event::MouseButtonReleased) {
        Vector2f p = _win.mapPixelToCoords({ev.mouseButton.x, ev.mouseButton.y});
        if (_btnSwap.getGlobalBounds().contains(p)) {
            _playerRed = !_playerRed;
            return Action::None;
        }
        if (_btnStart.getGlobalBounds().contains(p)) {
            return Action::Start;
        }
    }
    _combo.handleEvent(ev, _win);
    return Action::None;
}

void PvEConfigPage::draw() {
    _win.clear(Color(200, 200, 200));

    // 1) Beschriftungen
    if (_playerRed) {
        _labelLeft.setString("Spieler Rot");
        _labelLeft.setFillColor(Color::Red);
        _labelRight.setString("KI Blau");
        _labelRight.setFillColor(Color::Blue);
    } else {
        _labelLeft.setString("KI Rot");
        _labelLeft.setFillColor(Color::Red);
        _labelRight.setString("Spieler Blau");
        _labelRight.setFillColor(Color::Blue);
    }
    _labelLeft.setPosition(50.f, 100.f);
    _labelRight.setPosition(_win.getSize().x - 200.f, 100.f);
    _win.draw(_labelLeft);
    _win.draw(_labelRight);

    // 2) VS in die Mitte
    _vs.setPosition(_win.getSize().x / 2.f - _vs.getLocalBounds().width/2.f, 100.f);
    _win.draw(_vs);

    // 3) ComboBox links oder rechts vom VS
    // Breite des ComboBox-Feldes = 150
    float vsCenterX = _win.getSize().x / 2.f;
    if (_playerRed) {
        // KI-Auswahl rechts vom VS
        _combo.setPosition({ vsCenterX + 20.f, 140.f });
    } else {
        // KI-Auswahl links vom VS
        _combo.setPosition({ vsCenterX - 20.f - 150.f, 140.f });
    }
    _win.draw(_combo);

    // 4) Buttons
    _win.draw(_btnSwap);
    _win.draw(_lblSwap);
    _win.draw(_btnStart);
    _win.draw(_lblStart);

    _win.display();
}


bool PvEConfigPage::playerIsRed() const {
    return _playerRed;
}

std::string PvEConfigPage::selectedAIModel() const {
    return _combo.selected() == 0 ? "Random" : "Alpha-Beta";
}

} // namespace pages
