#include "StartPage.hpp"
#include <iostream>

using namespace sf;
using namespace std;

namespace pages {

StartPage::StartPage(RenderWindow& win, Font& font, int top)
: _win(win), _font(font), _top(top)
{
  // PvP
  _btnPvP = ui::Button({300,50});
  _btnPvP.setPosition({_win.getSize().x/2.0f - 150.f, float(_top+100)});
  _lblPvP = Text("Spieler vs Spieler",_font,20);
  auto lb = _lblPvP.getLocalBounds();
  _lblPvP.setPosition(_btnPvP.getGlobalBounds().left + (_btnPvP.getSize().x - lb.width)/2 - lb.left,
                      _btnPvP.getGlobalBounds().top  + (_btnPvP.getSize().y - lb.height)/2 - lb.top);

  // PvE
  _btnPvE = ui::Button({300,50});
  _btnPvE.setPosition({_win.getSize().x/2.0f - 150.f, float(_top+160)});
  _lblPvE = Text("Spieler vs KI",_font,20);
  lb = _lblPvE.getLocalBounds();
  _lblPvE.setPosition(_btnPvE.getGlobalBounds().left + (_btnPvE.getSize().x - lb.width)/2 - lb.left,
                      _btnPvE.getGlobalBounds().top  + (_btnPvE.getSize().y - lb.height)/2 - lb.top);

  // AI vs AI – NEU
  _btnAIvAI = ui::Button({300,50});
  _btnAIvAI.setPosition({_win.getSize().x/2.0f - 150.f, float(_top+220)});
  _lblAIvAI = Text("KI vs KI",_font,20);
  lb = _lblAIvAI.getLocalBounds();
  _lblAIvAI.setPosition(_btnAIvAI.getGlobalBounds().left + (_btnAIvAI.getSize().x - lb.width)/2 - lb.left,
                        _btnAIvAI.getGlobalBounds().top  + (_btnAIvAI.getSize().y - lb.height)/2 - lb.top);

  // Exit
  _btnExit = ui::Button({300,50});
  _btnExit.setPosition({_win.getSize().x/2.0f - 150.f, float(_top+280)});
  _lblExit = Text("Beenden",_font,20);
  lb = _lblExit.getLocalBounds();
  _lblExit.setPosition(_btnExit.getGlobalBounds().left + (_btnExit.getSize().x - lb.width)/2 - lb.left,
                       _btnExit.getGlobalBounds().top  + (_btnExit.getSize().y - lb.height)/2 - lb.top);

  _lblPvP.setFillColor(sf::Color::Black);
  _lblPvE.setFillColor(sf::Color::Black);
  _lblAIvAI.setFillColor(sf::Color::Black);
  _lblExit.setFillColor(sf::Color::Black);
}

StartPage::Action StartPage::handleEvent(const Event& ev) {
    if (ev.type != sf::Event::MouseButtonReleased)
        return Action::None;

    Vector2f p = _win.mapPixelToCoords({ev.mouseButton.x, ev.mouseButton.y});

    if (_btnPvP.contains(p)) return Action::PvP;
    if (_btnPvE.contains(p)) return Action::PvE;
    if (_btnAIvAI.contains(p)) return Action::AIvAI;  // NEU
    if (_btnExit.contains(p)) return Action::Exit;

    return Action::None;
}

void StartPage::draw() {
    Text title("Guard & Towers", _font, 40);
    auto tb = title.getLocalBounds();
    title.setPosition((_win.getSize().x - tb.width)/2 - tb.left, float(_top));

    _win.draw(title);
    _win.draw(_btnPvP);   _win.draw(_lblPvP);
    _win.draw(_btnPvE);   _win.draw(_lblPvE);
    _win.draw(_btnAIvAI); _win.draw(_lblAIvAI);  // NEU
    _win.draw(_btnExit);  _win.draw(_lblExit);
}

void StartPage::update() {}
StartPage::Action StartPage::action() const { return _action; }

} // namespace pages
