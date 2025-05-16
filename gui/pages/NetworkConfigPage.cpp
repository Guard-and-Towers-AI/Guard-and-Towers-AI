#include "NetworkConfigPage.hpp"
#include "ai/AIRegistry.hpp"    // your registry of AIs
#include <iostream>

using namespace pages;
using sf::Vector2f;
static const sf::Color TEXT_COLOR(240,240,240);

NetworkConfigPage::NetworkConfigPage(sf::RenderWindow& win, const sf::Font& font)
: _win(win), _font(font)
, _combo({150,30})
, _btnDepthDec({30,30}), _btnDepthInc({30,30})
, _btnStart({160,40}), _btnBack({160,40})
{
    // --- background
    if (!_bgTex.loadFromFile("assets/config.png"))
        std::cerr<<"Could not load config.png\n";
    _bgSpr.setTexture(_bgTex);
    auto ws = _win.getSize();
    _bgSpr.setScale(float(ws.x)/_bgTex.getSize().x,
                    float(ws.y)/_bgTex.getSize().y);

    // --- button texture
    if (!_buttonTexture.loadFromFile("assets/button.png"))
        std::cerr<<"Could not load button.png\n";
    for (auto *b : {&_btnDepthDec, &_btnDepthInc, &_btnStart, &_btnBack})
        b->box.setTexture(&_buttonTexture);

    // --- AI combo
    _combo.setPosition({ws.x/2.f-75.f,150.f});
    for (auto const& ai: AIRegistry())
        _combo.addItem(ai.name);
    _combo.select(0);

    // --- texts & labels
    _lblTitle = sf::Text("Online Game Config", font, 32);
    _lblTitle.setFillColor(TEXT_COLOR);
    auto tb = _lblTitle.getLocalBounds();
    _lblTitle.setOrigin(tb.left+tb.width/2, tb.top+tb.height/2);
    _lblTitle.setPosition(ws.x/2.f, 60.f);

    _lblDepth = sf::Text("Tiefe:", font, 20);
    _lblDepth.setFillColor(TEXT_COLOR);
    _lblDepth.setPosition(ws.x/2.f - 140.f, 200.f);

    _txtDepth = sf::Text(std::to_string(_depthValue), font, 20);
    _txtDepth.setFillColor(TEXT_COLOR);
    _txtDepth.setPosition(ws.x/2.f + 60.f, 200.f);

    _lblDec = sf::Text("-", font,20);  _lblDec.setFillColor(TEXT_COLOR);
    _lblInc = sf::Text("+", font,20);  _lblInc.setFillColor(TEXT_COLOR);

    _lblStart = sf::Text("Start", font,18);  _lblStart.setFillColor(TEXT_COLOR);
    _lblBack  = sf::Text("Zurück",font,18);  _lblBack.setFillColor(TEXT_COLOR);

    // --- button positions
    _btnDepthDec.setPosition({ws.x/2.f - 15.f, 200.f});
    _btnDepthInc.setPosition({ws.x/2.f + 45.f, 200.f});
    _btnStart   .setPosition({ws.x/2.f +150.f, 350.f});
    _btnBack    .setPosition({ws.x/2.f -270.f, 350.f});

    auto centerLabel = [&](ui::Button& b, sf::Text& lbl){
      auto bb = b.getGlobalBounds();
      auto lb = lbl.getLocalBounds();
      lbl.setPosition(
        bb.left + (bb.width  - lb.width )/2 - lb.left,
        bb.top  + (bb.height - lb.height)/2 - lb.top
      );
    };
    centerLabel(_btnDepthDec,_lblDec);
    centerLabel(_btnDepthInc,_lblInc);
    centerLabel(_btnStart,  _lblStart);
    centerLabel(_btnBack,   _lblBack);
}

NetworkConfigPage::Action NetworkConfigPage::handleEvent(const sf::Event& ev) {
    _combo.handleEvent(ev, _win);

    if (ev.type==sf::Event::MouseButtonReleased) {
        auto p = _win.mapPixelToCoords({ev.mouseButton.x,ev.mouseButton.y});
        if (_btnDepthDec.getGlobalBounds().contains(p) && _depthValue>0) --_depthValue;
        if (_btnDepthInc.getGlobalBounds().contains(p))                    ++_depthValue;
        _txtDepth.setString(std::to_string(_depthValue));

        if (_btnStart.getGlobalBounds().contains(p)) return Action::Start;
        if (_btnBack .getGlobalBounds().contains(p)) return Action::Back;
    }
    return Action::None;
}

void NetworkConfigPage::draw() {
    _win.clear(sf::Color(30,30,40));
    _win.draw(_bgSpr);
    _win.draw(_lblTitle);
    _win.draw(_combo);
    _win.draw(_lblDepth);
    _win.draw(_btnDepthDec);  _win.draw(_lblDec);
    _win.draw(_btnDepthInc);  _win.draw(_lblInc);


    // irgendwo nach draw(_btnDepthDec) und draw(_btnDepthInc):
  // 1) berechne Minus-Button-Position
  auto decPos = _btnDepthDec.getGlobalBounds();   // sf::FloatRect left, top, width, height

  // 2) setze Origin des Textes auf seinen Mittelpunkt
  auto txtB = _txtDepth.getLocalBounds();
  _txtDepth.setOrigin(txtB.left + txtB.width/2.f,
                      txtB.top  + txtB.height/2.f);

  // 3) positioniere den Text genau zwischen den Buttons
  float x = decPos.left + decPos.width + ( _btnDepthInc.getGlobalBounds().left
            - (decPos.left + decPos.width) ) / 2.f;
  float y = decPos.top + decPos.height/2.f;
  _txtDepth.setPosition(x, y);

  // 4) zeichne den Text
  _win.draw(_txtDepth);


    _win.draw(_btnStart);     _win.draw(_lblStart);
    _win.draw(_btnBack);      _win.draw(_lblBack);
    // note: main loop calls window.display()
}
