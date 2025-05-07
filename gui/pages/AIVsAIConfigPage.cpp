// gui/pages/AIVsAIConfigPage.cpp

#include "AIVsAIConfigPage.hpp"
#include "AIRegistry.hpp"
#include <SFML/Graphics.hpp>
#include <cmath>

using namespace pages;

// ————— Dark‑Mode Style —————
static const sf::Color BG          (30,  30,  40);
static const sf::Color PANEL       (50,  50,  70);
static const sf::Color BTN_NORMAL  (100, 100, 140);
static const sf::Color BTN_HOVER   (140, 140, 180);
static const sf::Color TEXT_COLOR  (240, 240, 240);

AIVsAIConfigPage::AIVsAIConfigPage(sf::RenderWindow& win, const sf::Font& font)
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
    // VS‑Label
    _vsLabel.setFont(_font);
    _vsLabel.setCharacterSize(30);
    _vsLabel.setString("VS");
    _vsLabel.setFillColor(TEXT_COLOR);

    // KI‑Labels
    _labelRed.setFont(_font);
    _labelRed.setCharacterSize(24);
    _labelRed.setString("KI Rot");
    _labelRed.setFillColor(sf::Color::Red);

    _labelBlue = _labelRed;
    _labelBlue.setString("KI Blau");
    _labelBlue.setFillColor(sf::Color::Blue);

    // Depth‑Labels
    _labelDepthRed.setFont(_font);
    _labelDepthRed.setCharacterSize(16);
    _labelDepthRed.setString("Tiefe:");
    _labelDepthRed.setFillColor(TEXT_COLOR);

    _labelDepthBlue = _labelDepthRed;

    // Depth‑Values
    _txtDepthRed.setFont(_font);
    _txtDepthRed.setCharacterSize(16);
    _txtDepthRed.setFillColor(TEXT_COLOR);
    _txtDepthRed.setString(std::to_string(_depthValueRed));
    _txtDepthBlue = _txtDepthRed;

    // +/- Labels
    _lblDecRed.setFont(_font);
    _lblDecRed.setCharacterSize(20);
    _lblDecRed.setFillColor(TEXT_COLOR);
    _lblDecRed.setString("-");
    _lblIncRed = _lblDecRed;
    _lblIncRed.setString("+");

    _lblDecBlue = _lblDecRed;
    _lblIncBlue = _lblIncRed;

    // Start‑Button Label
    _lblStart.setFont(_font);
    _lblStart.setCharacterSize(18);
    _lblStart.setString("Los");
    _lblStart.setFillColor(TEXT_COLOR);

    // fill combos from global registry
    for (auto const& ai : ::AIRegistry()) {
        _comboRed.addItem(ai.name);
        _comboBlue.addItem(ai.name);
    }
    _comboRed.select(0);
    _comboBlue.select(0);
}

AIVsAIConfigPage::Action AIVsAIConfigPage::handleEvent(const sf::Event& ev) {
    _comboRed .handleEvent(ev, _win);
    _comboBlue.handleEvent(ev, _win);

    bool isRandR = (::AIRegistry()[_comboRed.selected()].name  == "ai::RandomAI");
    bool isRandB = (::AIRegistry()[_comboBlue.selected()].name == "ai::RandomAI");
    if (isRandR) _depthValueRed  = 0;
    if (isRandB) _depthValueBlue = 0;

    if (ev.type == sf::Event::MouseButtonReleased) {
        sf::Vector2f p = _win.mapPixelToCoords({ev.mouseButton.x, ev.mouseButton.y});
        if (_btnStart.contains(p))    return Action::Start;

        if (!isRandR) {
            if (_btnDecRed.contains(p)  && _depthValueRed>0) --_depthValueRed;
            if (_btnIncRed.contains(p)) ++_depthValueRed;
        }
        if (!isRandB) {
            if (_btnDecBlue.contains(p)  && _depthValueBlue>0) --_depthValueBlue;
            if (_btnIncBlue.contains(p)) ++_depthValueBlue;
        }
    }

    _txtDepthRed .setString(std::to_string(_depthValueRed));
    _txtDepthBlue.setString(std::to_string(_depthValueBlue));
    return Action::None;
}

void AIVsAIConfigPage::draw() {
    static float pulseTime = 0.f, vsTime = 0.f;
    static std::vector<sf::CircleShape> particles;
    if (particles.empty()) {
        for (int i = 0; i < 80; ++i) {
            sf::CircleShape p(1.5f);
            p.setPosition(std::rand() % _win.getSize().x, std::rand() % _win.getSize().y);
            p.setFillColor(sf::Color(200,200,255,100));
            particles.push_back(p);
        }
    }

    // 1) Hintergrund‑Gradient
    pulseTime += 0.015f;
    float t = (std::sin(pulseTime) + 1.f) * 0.5f;
    sf::Color top(
        sf::Uint8(BG.r    + (PANEL.r    - BG.r)    * t),
        sf::Uint8(BG.g    + (PANEL.g    - BG.g)    * t),
        sf::Uint8(BG.b    + (PANEL.b    - BG.b)    * t)
    );
    sf::VertexArray grad(sf::Quads,4);
    grad[0].position={0,0}; grad[1].position={float(_win.getSize().x),0};
    grad[2].position={float(_win.getSize().x),float(_win.getSize().y)};
    grad[3].position={0,float(_win.getSize().y)};
    grad[0].color = grad[1].color = top;
    grad[2].color = grad[3].color = sf::Color(
        sf::Uint8(top.r/2), sf::Uint8(top.g/2), sf::Uint8(top.b/2)
    );
    _win.draw(grad);

    // 2) Partikel
    for (auto& p : particles) {
        p.move(0,0.4f);
        if (p.getPosition().y > _win.getSize().y) p.setPosition(p.getPosition().x,0);
        _win.draw(p);
    }

    // 3) schwebender VS-Text
    vsTime += 0.025f;
    float yOff = std::sin(vsTime)*8.f;
    float vsX  = _win.getSize().x/2.f - _vsLabel.getLocalBounds().width/2.f;
    _vsLabel.setPosition(vsX, 100.f + yOff);
    _win.draw(_vsLabel);

    bool isRandR = (::AIRegistry()[_comboRed.selected()].name  == "ai::RandomAI");
    bool isRandB = (::AIRegistry()[_comboBlue.selected()].name == "ai::RandomAI");

    float winW   = float(_win.getSize().x);
    const float comboW=150, comboH=30, gap=20, btnSep=80, spinY=190;
    const float numShift=15, labelShift=30, leftX=50, rightX=winW-200;

    // — KI Rot —
    _labelRed.setPosition(leftX,100);   _win.draw(_labelRed);
    _comboRed.setPosition({leftX,140}); _win.draw(_comboRed);
    float x = leftX + comboW + gap;
    _labelDepthRed.setPosition(x+labelShift,160); _win.draw(_labelDepthRed);

    // Depth‑Zahl immer zeichnen
    {
      auto n = _txtDepthRed.getLocalBounds();
      _txtDepthRed.setOrigin(n.left,n.top);
      _txtDepthRed.setPosition(x + (btnSep-n.width)/2 + numShift, spinY + (comboH-n.height)/2 + 0);
      _win.draw(_txtDepthRed);
    }
    // Buttons nur wenn nicht Random
    if (!isRandR) {
        _btnDecRed.setPosition({x,spinY}); _btnDecRed.box.setFillColor(BTN_NORMAL); _win.draw(_btnDecRed);
        { auto r=_btnDecRed.getGlobalBounds(), b=_lblDecRed.getLocalBounds();
          _lblDecRed.setOrigin(b.left,b.top);
          _lblDecRed.setPosition(r.left+(r.width-b.width)/2, r.top+(r.height-b.height)/2);
        } _win.draw(_lblDecRed);

        _btnIncRed.setPosition({x+btnSep,spinY}); _btnIncRed.box.setFillColor(BTN_NORMAL); _win.draw(_btnIncRed);
        { auto r=_btnIncRed.getGlobalBounds(), b=_lblIncRed.getLocalBounds();
          _lblIncRed.setOrigin(b.left,b.top);
          _lblIncRed.setPosition(r.left+(r.width-b.width)/2, r.top+(r.height-b.height)/2);
        } _win.draw(_lblIncRed);
    }

    // — KI Blau —
    _labelBlue.setPosition(rightX,100);   _win.draw(_labelBlue);
    _comboBlue.setPosition({rightX,140}); _win.draw(_comboBlue);
    float x2 = rightX - gap - comboH - 75;  // blueShift
    _labelDepthBlue.setPosition(x2+labelShift,160); _win.draw(_labelDepthBlue);

    // Depth‑Zahl immer zeichnen
    {
      auto n = _txtDepthBlue.getLocalBounds();
      _txtDepthBlue.setOrigin(n.left,n.top);
      _txtDepthBlue.setPosition(x2 + (btnSep-n.width)/2 + numShift, spinY + (comboH-n.height)/2 + 0);
      _win.draw(_txtDepthBlue);
    }
    if (!isRandB) {
        _btnDecBlue.setPosition({x2,spinY}); _btnDecBlue.box.setFillColor(BTN_NORMAL); _win.draw(_btnDecBlue);
        { auto r=_btnDecBlue.getGlobalBounds(), b=_lblDecBlue.getLocalBounds();
          _lblDecBlue.setOrigin(b.left,b.top);
          _lblDecBlue.setPosition(r.left+(r.width-b.width)/2, r.top+(r.height-b.height)/2);
        } _win.draw(_lblDecBlue);

        _btnIncBlue.setPosition({x2+btnSep,spinY}); _btnIncBlue.box.setFillColor(BTN_NORMAL); _win.draw(_btnIncBlue);
        { auto r=_btnIncBlue.getGlobalBounds(), b=_lblIncBlue.getLocalBounds();
          _lblIncBlue.setOrigin(b.left,b.top);
          _lblIncBlue.setPosition(r.left+(r.width-b.width)/2, r.top+(r.height-b.height)/2);
        } _win.draw(_lblIncBlue);
    }

    // — Los‑Button —
    float sx = winW/2 - _btnStart.getSize().x/2;
    _btnStart.setPosition({sx,260}); _btnStart.box.setFillColor(BTN_NORMAL); _win.draw(_btnStart);
    { auto r=_btnStart.getGlobalBounds(), b=_lblStart.getLocalBounds();
      _lblStart.setOrigin(b.left,b.top);
      _lblStart.setPosition(r.left+(r.width-b.width)/2, r.top+(r.height-b.height)/2);
    } _win.draw(_lblStart);

    _win.display();
}
