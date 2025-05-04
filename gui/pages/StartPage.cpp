#include "StartPage.hpp"
using namespace sf;
using namespace std;

namespace pages {

StartPage::StartPage(RenderWindow& win, Font& font, int top)
: _win(win), _font(font), _top(top)
{
  _btnPvP = ui::Button({300,50});
    _btnPvP.setPosition({_win.getSize().x/2.0f - 150.f, float(_top+100)});  _lblPvP = Text("Spieler vs Spieler",_font,20);
  auto lb = _lblPvP.getLocalBounds();
  _lblPvP.setPosition(_btnPvP.getGlobalBounds().left + (_btnPvP.getSize().x - lb.width)/2 - lb.left,
                      _btnPvP.getGlobalBounds().top  + (_btnPvP.getSize().y - lb.height)/2 - lb.top);

  _btnExit = ui::Button({300,50});
  _btnExit.setPosition({_win.getSize().x/2.0f - 150.f, float(_top+180)});
  _lblExit = Text("Beenden",_font,20);
  lb = _lblExit.getLocalBounds();
  _lblExit.setPosition(_btnExit.getGlobalBounds().left + (_btnExit.getSize().x - lb.width)/2 - lb.left,
                      _btnExit.getGlobalBounds().top  + (_btnExit.getSize().y - lb.height)/2 - lb.top);
}

StartPage::Action StartPage::handleEvent(const Event& ev) {
  if(ev.type==Event::MouseButtonPressed) {
    Vector2f p = _win.mapPixelToCoords({ev.mouseButton.x, ev.mouseButton.y});
    if(_btnPvP.contains(p))  return Action::PvP;
    if(_btnExit.contains(p)) return Action::Exit;
  }
  return Action::None;
}

void StartPage::draw(){
  _win.clear({200,200,200});
  Text title("Guard & Towers",_font,40);
  auto tb = title.getLocalBounds();
  title.setPosition((_win.getSize().x - tb.width)/2 - tb.left, float(_top));
  _win.draw(title);

  _win.draw(_btnPvP);   _win.draw(_lblPvP);
  _win.draw(_btnExit);  _win.draw(_lblExit);
  _win.display();
}

void StartPage::update() {
    // e.g. animate your buttons, or process hover states…
}

StartPage::Action StartPage::action() const {
    return _action;
}
} // namespace pages
