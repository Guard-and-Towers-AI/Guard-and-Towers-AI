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
    _loadLabel.setFillColor(sf::Color::Black);

    // NewGame / Back …
    float histX  = _M_L + 7*_TILE + PANEL_PADDING;
    float histY  = _M_T + TOP_BAR_H;
    float panelW = 200.f;
    float panelH = 7*_TILE + _M_B - _M_T - TOP_BAR_H - (40.f + 10.f); 
        // leave 40px for buttons + 10px gap

    // now the “New Game” / “Back” buttons go below the panel:
    float btnY   = histY + panelH + 10.f;  


    _newGameBtn = ui::Button({120,40});
    _newGameBtn.setPosition({ histX + 10.f, btnY });
    _newGameLabel = Text("Neues Spiel",_font,18);
    {
        auto lbNew = _newGameLabel.getLocalBounds();
        auto gb    = _newGameBtn.getGlobalBounds();
        _newGameLabel.setPosition(
            gb.left + (gb.width  - lbNew.width )/2 - lbNew.left,
            gb.top  + (gb.height - lbNew.height)/2 - lbNew.top
        );
        _newGameLabel.setFillColor(sf::Color::Black);
    }


    _backBtn = ui::Button({120,40});
    _backBtn.setPosition({ histX + 10.f + _newGameBtn.getSize().x + 20.f, btnY });
    _backLabel = Text("Back to Start",_font,18);
    {
        auto lbBack = _backLabel.getLocalBounds();
        auto gb     = _backBtn.getGlobalBounds();
        _backLabel.setPosition(
            gb.left + (gb.width  - lbBack.width )/2 - lbBack.left,
            gb.top  + (gb.height - lbBack.height)/2 - lbBack.top
        );
        _backLabel.setFillColor(sf::Color::Black);
    }

    // Drag‑Text style
    _dragText.setFont(_font);
    _dragText.setCharacterSize(18);
    _dragText.setFillColor(sf::Color::White);
    _dragText.setOutlineColor(sf::Color::Black);
    _dragText.setOutlineThickness(2.f);

    _modeLabel.setFont(_font);
    _modeLabel.setFillColor(sf::Color::Black);
    _modeLabel.setCharacterSize(20);
    setMode(Mode::HumanVsHuman);  // Default-Text initialisieren
}

void GamePage::reset() {
    // 1) Board wieder auf Start‐FEN setzen
    _board.loadFEN(_startFen);
    
    _history.clear();
    _history.emplace_back(Move{}, _startFen, _side);
    _selectedHistoryIndex = 0;

    // 2) Wenn wir im PvE‐Modus sind UND der Mensch eigentlich Blau spielen wollte,
    //    dann das Board sofort auf Blau‐Zug umstellen:
    if (_mode == Mode::HumanVsAI && !_humanIsRed) {
        // FEN-String holen, letztes Zeichen tauschen ('r' <-> 'b')
        std::string fen = _board.toFEN();
        fen.back() = 'b';
        _board.loadFEN(fen);
        _fenField.setString(fen);
        _side = ::Color::Blue;
    }
    else {
        _side = _board.sideToMove();
        _fenField.setString(_startFen);
    }

    // 3) Rest wie gehabt
    _gameOver    = false;
    _winMessage.clear();
    _dragging    = false;
    _legalMoves.clear();
    _active      = true;
}


void GamePage::setRedAI(std::unique_ptr<ai::AI> a) {
    _redAI = std::move(a);
}

void GamePage::setBlueAI(std::unique_ptr<ai::AI> a) {
    _blueAI = std::move(a);
}

void GamePage::swapSides() {
    // 1) die beiden AI‐Pointer tauschen (wichtig für AIVsAI)
    std::swap(_redAI, _blueAI);

    // 2) human side tauschen
    _side = static_cast<::Color>(1 - int(_side));

    // 3) interne Board‐Seite auf dieselbe Farbe setzen,
    //    damit MoveGenerator legalMoves für _side erzeugt.
    //    Wir nehmen einfach die aktuelle FEN, tauschen das letzte Zeichen
    //    ('r' <-> 'b') und laden sie neu:
    std::string fen = _board.toFEN();            // z.B. "… r"
    fen.back() = (_side == ::Color::Red ? 'r' : 'b');
    _board.loadFEN(fen);
    _fenField.setString(fen);
}


} // namespace pages
