#include "GamePage.hpp"
#include "../../src/FEN.hpp"
#include <iostream>
#include <algorithm>
#include <cstring>

// bring back these four from your original monolith:
int pages::GamePage::pixelToSq(sf::Vector2i pix) const {
    int x = pix.x - _M_L, y = pix.y - _M_T;
    int f = x / int(_TILE), r = 6 - (y / int(_TILE));
    if (f<0||f>6||r<0||r>6) return -1;
    return r*7 + f;
}
sf::Vector2f pages::GamePage::sqToPos(int sq) const {
    int r = sq/7, f = sq%7;
    return { _M_L+f*_TILE+_TILE/2.f, _M_T+(6-r)*_TILE+_TILE/2.f };
}
void pages::GamePage::computeLegal(int from) {
    _legalMoves.clear();
    std::vector<Move> all;
    MoveGenerator::generate(_board, all);
    for(auto&m:all) if(m.from==from) _legalMoves.push_back(m);
}
bool pages::GamePage::isLegal(int to) const {
    for(auto&m:_legalMoves) if(m.to==to) return true;
    return false;
}


using namespace sf;
using namespace std;

namespace pages {

GamePage::GamePage(RenderWindow& win, Font& font,
                   float tile, int mL, int mT, int mB)
: _win(win)
, _font(font)
, _TILE(tile), _M_L(mL), _M_T(mT), _M_B(mB)
, _fenField(font,18)
{
    // -- alles, was vorher in Deinem ctor war: FEN laden, Buttons bauen, Labels zentrieren, Drag‑Text style --
    const string initial = "r1r11RG1r1r1/2r11r12/3r13/7/3b13/2b11b12/b1b11BG1b1b1 r";
    if(!_board.loadFEN(initial)) cerr<<"FEN load error\n";
    _side = _board.sideToMove();
    _startFen = _board.toFEN();

    float y0 = _M_T + 7*_TILE + 30;
    _fenField.setPosition({float(_M_L),y0});
    _fenField.setSize({ _TILE*7.1f,30 });
    _fenField.setString(_startFen);

    // Load‑Button
    _loadBtn = ui::Button({80,30});
    _loadBtn.setPosition({float(_M_L),y0+35});
    _loadLabel = Text("Load",_font,18);
    auto lb = _loadLabel.getLocalBounds();
    _loadLabel.setPosition(_M_L + (80 - lb.width)/2 - lb.left,
                           y0+35 + (30-lb.height)/2 - lb.top);

    // NewGame / Back …
    _newGameBtn = ui::Button({150,30});
    _newGameBtn.setPosition({ _M_L+7*_TILE+20.f, float(_M_T) });
    _newGameLabel = Text("Neues Spiel",_font,18);
    lb = _newGameLabel.getLocalBounds();
    _newGameLabel.setPosition(
      _newGameBtn.getGlobalBounds().left + (_newGameBtn.getSize().x - lb.width)/2 - lb.left,
      _newGameBtn.getGlobalBounds().top  + (_newGameBtn.getSize().y - lb.height)/2 - lb.top
    );
    _backBtn = ui::Button({150,30});
    _backBtn.setPosition({ _M_L+7*_TILE+20.f, float(_M_T+40) });
    _backLabel = Text("Zurück zum Start",_font,18);
    lb = _backLabel.getLocalBounds();
    _backLabel.setPosition(
      _backBtn.getGlobalBounds().left + (_backBtn.getSize().x - lb.width)/2 - lb.left,
      _backBtn.getGlobalBounds().top  + (_backBtn.getSize().y - lb.height)/2 - lb.top
    );

    // Drag‑Text style
    _dragText.setFont(_font);
    _dragText.setCharacterSize(18);
    _dragText.setFillColor(sf::Color::White);
    _dragText.setOutlineColor(sf::Color::Black);
    _dragText.setOutlineThickness(2.f);
}

void GamePage::reset() {
    _board.loadFEN(_startFen);
    _side = _board.sideToMove();
    _fenField.setString(_startFen);
    _gameOver = false;
    _winMessage.clear();
    // you may also want to clear dragging state, legal moves, etc.
    _dragging = false;
    _legalMoves.clear();
}

} // namespace pages
