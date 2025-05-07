// gui/pages/StartPage.cpp
#include "StartPage.hpp"
#include <cmath>
#include <cstdlib>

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
: _win(win)
, _font(font)
, _top(top)
, _pulseTime(0.f)
, _titleTime(0.f)
{
    // Partikel initialisieren
    for(int i=0; i<100; ++i){
        CircleShape p(1.5f);
        p.setPosition(std::rand() % _win.getSize().x, std::rand() % _win.getSize().y);
        p.setFillColor(Color(200,200,255,100));
        _particles.push_back(p);
    }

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

    // Titel + Schatten
    _title.setFont(_font);
    _title.setString("Guard & Towers");
    _title.setCharacterSize(48);
    _title.setFillColor(COL_TEXT);

    _titleShadow = _title;
    _titleShadow.setFillColor(COL_SHADOW);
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
    float t = (std::sin(_pulseTime) + 1.f)/2.f;
    Color bg1(
        Uint8(COL_BG1.r + (COL_BG2.r - COL_BG1.r)*t),
        Uint8(COL_BG1.g + (COL_BG2.g - COL_BG1.g)*t),
        Uint8(COL_BG1.b + (COL_BG2.b - COL_BG1.b)*t)
    );

    // Partikel bewegen
    for(auto& p: _particles){
        p.move(0, 0.3f + 0.2f * t);
        if(p.getPosition().y > _win.getSize().y)
            p.setPosition(p.getPosition().x, 0);
    }

    // Hover‑Index ermitteln
    Vector2f m = _win.mapPixelToCoords(Mouse::getPosition(_win));
    _hover = -1;
    if (_btnPvP.contains(m))   _hover = 0;
    if (_btnPvE.contains(m))   _hover = 1;
    if (_btnAIvAI.contains(m)) _hover = 2;
    if (_btnExit.contains(m))  _hover = 3;

    // Button-Farben & Skalierung
    auto styleBtn = [&](ui::Button& b, int idx){
        bool hov = (idx == _hover);
        b.box.setFillColor(hov ? Color(140,140,180) : Color(100,100,140));
        b.box.setScale(hov ? 1.05f : 1.f, hov ? 1.05f : 1.f);
    };
    styleBtn(_btnPvP,   0);
    styleBtn(_btnPvE,   1);
    styleBtn(_btnAIvAI, 2);
    styleBtn(_btnExit,  3);

    // Titel‑Welle
    _titleTime += 0.03f;
    float offset = std::sin(_titleTime)*5.f;
    float tx = (_win.getSize().x - _title.getLocalBounds().width)/2 - _title.getLocalBounds().left;
    _title.setPosition(tx, _top+10 + offset);
    _titleShadow.setPosition(tx+2, _top+12 + offset);

    // speichere BG für draw()
    _currentBg = bg1;
}

void StartPage::draw() {
    // 1) Gradient‑Hintergrund
    VertexArray grad(Quads, 4);
    grad[0].position = {0,0};
    grad[1].position = {float(_win.getSize().x),0};
    grad[2].position = {float(_win.getSize().x), float(_win.getSize().y)};
    grad[3].position = {0, float(_win.getSize().y)};
    Color top    = _currentBg;
    Color bottom = Color(top.r/2, top.g/2, top.b/2);
    grad[0].color = top; grad[1].color = top;
    grad[2].color = bottom; grad[3].color = bottom;
    _win.draw(grad);

    // 2) Partikel
    for(auto& p: _particles)
        _win.draw(p);

    // 3) Titel
    _win.draw(_titleShadow);
    _win.draw(_title);

    // 4) Buttons
    _win.draw(_btnPvP);
    _win.draw(_btnPvE);
    _win.draw(_btnAIvAI);
    _win.draw(_btnExit);
}
