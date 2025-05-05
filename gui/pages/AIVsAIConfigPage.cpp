#include "AIVsAIConfigPage.hpp"
using namespace sf;

namespace pages {

AIVsAIConfigPage::AIVsAIConfigPage(RenderWindow& win, Font& font)
: _win(win)
, _font(font)
, _comboRed({150,30})
, _comboBlue({150,30})
, _btnStart({160,40})
{
    // VS-Label
    _vs.setFont(font);
    _vs.setCharacterSize(30);
    _vs.setString("VS");
    _vs.setFillColor(Color::Black);

    // KI-Rot Label
    _labelRed.setFont(font);
    _labelRed.setCharacterSize(24);
    _labelRed.setString("KI Rot");
    _labelRed.setFillColor(Color::Red);
    _labelRed.setPosition(50.f,100.f);

    // KI-Blau Label
    _labelBlue.setFont(font);
    _labelBlue.setCharacterSize(24);
    _labelBlue.setString("KI Blau");
    _labelBlue.setFillColor(Color::Blue);
    _labelBlue.setPosition(win.getSize().x - 200.f,100.f);

    // VS
    _vs.setPosition(win.getSize().x/2.f - 20.f,100.f);

    // ComboBoxes
    _comboRed.setPosition({50.f,140.f});
    _comboRed.addItem("Random");
    _comboRed.addItem("Alpha-Beta");
    _comboRed.select(0);

    _comboBlue.setPosition({win.getSize().x - 200.f,140.f});
    _comboBlue.addItem("Random");
    _comboBlue.addItem("Alpha-Beta");
    _comboBlue.select(0);

    // Start-Button + Text
    _btnStart.setPosition({win.getSize().x/2.f - 80.f,220.f});
    _lblStart = Text("Los", font, 20);
    _lblStart.setFillColor(Color::Black);
    auto lb = _lblStart.getLocalBounds();
    _lblStart.setPosition(
      _btnStart.getGlobalBounds().left + (_btnStart.getSize().x - lb.width)/2 - lb.left,
      _btnStart.getGlobalBounds().top  + (_btnStart.getSize().y - lb.height)/2 - lb.top
    );
}

AIVsAIConfigPage::Action AIVsAIConfigPage::handleEvent(const Event& ev) {
    if (ev.type == Event::MouseButtonReleased) {
        Vector2f p = _win.mapPixelToCoords({ev.mouseButton.x, ev.mouseButton.y});
        if (_btnStart.getGlobalBounds().contains(p))
            return Action::Start;
    }
    _comboRed.handleEvent(ev, _win);
    _comboBlue.handleEvent(ev, _win);
    return Action::None;
}

void AIVsAIConfigPage::draw() {
    _win.clear(Color(200,200,200));

    _win.draw(_labelRed);
    _win.draw(_labelBlue);
    _win.draw(_vs);

    _win.draw(_comboRed);
    _win.draw(_comboBlue);

    _win.draw(_btnStart);
    _win.draw(_lblStart);

    _win.display();
}

std::string AIVsAIConfigPage::redAIModel() const {
    return _comboRed.selected() == 0 ? "Random" : "Alpha-Beta";
}

std::string AIVsAIConfigPage::blueAIModel() const {
    return _comboBlue.selected() == 0 ? "Random" : "Alpha-Beta";
}

} // namespace pages
