// gui/pages/StartPage.cpp
#include "StartPage.hpp"
#include <cmath>

using namespace sf;
using namespace pages;

static constexpr float BTN_W    = 300.f;
static constexpr float BTN_H    = 50.f;
static constexpr float BTN_GAP  = 20.f;
static const Color    COL_BG1   (30, 30, 40);
static const Color    COL_BG2   (50, 50, 70);
static const Color    COL_TEXT  (240,240,240);
static const Color    COL_SHADOW(20,20,20,150);

StartPage::StartPage(RenderWindow& win, const Font& font, float top)
: _win(win), _font(font), _top(top)
{
    // Hintergrund
    _bg.setSize(Vector2f(win.getSize()));
    _bg.setFillColor(COL_BG1);

    // Titel + Schatten
    _titleShadow.setFont(_font);
    _titleShadow.setString("Guard & Towers");
    _titleShadow.setCharacterSize(48);
    _titleShadow.setFillColor(COL_SHADOW);

    _title.setFont(_font);
    _title.setString("Guard & Towers");
    _title.setCharacterSize(48);
    _title.setFillColor(COL_TEXT);

    // Position Titel
    FloatRect tb = _title.getLocalBounds();
    float tx = (win.getSize().x - tb.width)/2 - tb.left;
    _titleShadow.setPosition(tx+2, _top+10+2);
    _title.setPosition(tx,   _top+10);

    // Buttons erzeugen
    float cx = win.getSize().x/2.f - BTN_W/2.f;
    float y = _top + 120.f;
    _btnPvP   = ui::makeButton(_font, "Spieler vs Spieler", {cx, y}, {BTN_W, BTN_H});
    y += BTN_H + BTN_GAP;
    _btnPvE   = ui::makeButton(_font, "Spieler vs KI",      {cx, y}, {BTN_W, BTN_H});
    y += BTN_H + BTN_GAP;
    _btnAIvAI = ui::makeButton(_font, "KI vs KI",           {cx, y}, {BTN_W, BTN_H});
    y += BTN_H + BTN_GAP;
    _btnExit  = ui::makeButton(_font, "Beenden",            {cx, y}, {BTN_W, BTN_H});
}

StartPage::Action StartPage::handleEvent(const Event& ev) {
    if (ev.type == Event::MouseButtonReleased && ev.mouseButton.button == Mouse::Left) {
        Vector2f p = _win.mapPixelToCoords({ev.mouseButton.x, ev.mouseButton.y});
        if (_btnPvP.contains(p))   return _action = Action::PvP;
        if (_btnPvE.contains(p))   return _action = Action::PvE;
        if (_btnAIvAI.contains(p)) return _action = Action::AIvAI;
        if (_btnExit.contains(p))  return _action = Action::Exit;
    }
    return Action::None;
}

void StartPage::update() {
    // Hintergrund‑Puls
    _pulseTime += 0.02f;
    float t = (std::sin(_pulseTime) + 1.f)/2.f * 0.2f;
    Color bg(
        Uint8(COL_BG1.r + (COL_BG2.r - COL_BG1.r)*t),
        Uint8(COL_BG1.g + (COL_BG2.g - COL_BG1.g)*t),
        Uint8(COL_BG1.b + (COL_BG2.b - COL_BG1.b)*t)
    );
    _bg.setFillColor(bg);

    // Hover‑Effekt
    Vector2f m = _win.mapPixelToCoords(Mouse::getPosition(_win));
    _hover = -1;
    if (_btnPvP.contains(m))   _hover = 0;
    if (_btnPvE.contains(m))   _hover = 1;
    if (_btnAIvAI.contains(m)) _hover = 2;
    if (_btnExit.contains(m))  _hover = 3;

    // Button-Farben
    auto setCol = [&](ui::Button& b, int idx){
        b.box.setFillColor(idx==_hover
            ? Color(140,140,180)
            : Color(100,100,140));
    };
    setCol(_btnPvP,   0);
    setCol(_btnPvE,   1);
    setCol(_btnAIvAI, 2);
    setCol(_btnExit,  3);
}

void StartPage::draw() {
    _win.draw(_bg);
    _win.draw(_titleShadow);
    _win.draw(_title);
    _win.draw(_btnPvP);
    _win.draw(_btnPvE);
    _win.draw(_btnAIvAI);
    _win.draw(_btnExit);
}
