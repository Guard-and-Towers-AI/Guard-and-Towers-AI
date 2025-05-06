#include "GamePage.hpp"
#include <sstream>

using namespace sf;
using namespace std;
using ::pages::GamePage;



namespace pages {

static constexpr float HISTORY_LINE_H = 20.f;
    // height of one history entry (two lines: move + fen)
static constexpr float ENTRY_H = HISTORY_LINE_H * 2;


void GamePage::draw() {
    _win.clear({200,200,200}); 

    if (_gameOver && !_winMessage.empty()) {
        // UTF‑8 → SFML‑String (damit auch äöü klappt)
        sf::String utf8 = sf::String::fromUtf8(
            _winMessage.begin(), _winMessage.end()
        );
        sf::Text winTxt(utf8, _font, 24);               // etwas größere Schrift
        winTxt.setFillColor(sf::Color::Black);

        // Board‑Breite und linke Board‑Kante
        float boardW = 7 * _TILE;
        float boardX = _M_L;

        // Text‑Bounds
        auto tb = winTxt.getLocalBounds();

        // x so, dass Text zentriert über dem Board steht
        float x = boardX + (boardW - tb.width) * 0.5f - tb.left;
        // y 10 px über der oberen Board‑Kante
        float y = _M_T - tb.height - tb.top - 10.f;
        // clamp, damit er nicht aus dem Fenster läuft
        x = std::clamp(x, 5.f, float(_win.getSize().x) - tb.width - 5.f);
        y = std::max(5.f, y);

        winTxt.setPosition(x, y);
        _win.draw(winTxt);
    }

    // 1) Spielfeld‐Raster und gelbe Startfelder D7/D1
    for(int y = 0; y < 7; ++y) {
        for(int x = 0; x < 7; ++x) {
            sf::RectangleShape cell(sf::Vector2f(_TILE-2.f, _TILE-2.f));
            cell.setPosition(_M_L + x*_TILE + 1.f,
                             _M_T + y*_TILE + 1.f);
            // Standard‐Hintergrund
            cell.setFillColor({220,220,220});
            // D7 (oben) und D1 (unten) gelb highlighten
            if ((y==0 || y==6) && x==3)
                cell.setFillColor({255,255,0});
            cell.setOutlineColor(sf::Color::Black);
            cell.setOutlineThickness(1.f);
            _win.draw(cell);
        }
    }

    // 2) Koordinaten – alle in Schwarz
    for(int y = 0; y < 7; ++y) {
        sf::Text t(std::to_string(7 - y), _font, 18);
        t.setFillColor(sf::Color::Black);
        auto lb = t.getLocalBounds();
        t.setPosition(
            _M_L - 30.f,
            _M_T + y*_TILE + _TILE/2.f - lb.height/2.f - lb.top
        );
        _win.draw(t);
    }
    for(int x = 0; x < 7; ++x) {
        sf::Text t(std::string(1, char('A'+x)), _font, 18);
        t.setFillColor(sf::Color::Black);
        auto lb = t.getLocalBounds();
        t.setPosition(
            _M_L + x*_TILE + _TILE/2.f - lb.width/2.f - lb.left,
            _M_T + 7*_TILE + 5.f
        );
        _win.draw(t);
    }

    // 3) Highlight legal moves beim Draggen
    if (_dragging) {
        int us   = int(_side),
            them = 1 - us;
        for (auto &m : _legalMoves) {
            sf::Vector2f cellPos = {
                _M_L + (m.to % 7)*_TILE,
                _M_T + (6 - m.to/7)*_TILE
            };

            bool guardCap = _board.hasGuard(static_cast<::Color>(them), m.to);
            bool stackCap = _board.hasStack(static_cast<::Color>(them), m.to);
            bool ownStack = (m.splitCount > 0) && _board.hasStack(static_cast<::Color>(us), m.to);
            if (guardCap) {
                // volles, transparent‐grünes Rechteck
                sf::RectangleShape hl({_TILE, _TILE});
                hl.setPosition(cellPos);
                hl.setFillColor({0,255,0,100});
                _win.draw(hl);
            } else {
                // Kreis‐Highlight / Ring
                sf::CircleShape h(_TILE/2.f - 4.f);
                h.setOrigin(h.getRadius(), h.getRadius());
                h.setPosition(cellPos.x+_TILE/2.f,
                              cellPos.y+_TILE/2.f);
                if (stackCap || ownStack) {
                    h.setFillColor(sf::Color::Transparent);
                    h.setOutlineColor({0,255,0,100});
                    h.setOutlineThickness(4.f);
                } else {
                    h.setFillColor({0,255,0,100});
                    h.setOutlineThickness(0);
                }
                _win.draw(h);
            }
        }
    }

    // 4) Figuren: Guards = Quadrat, Stacks = Kreis + schwarzer Rand
    for (int sq = 0; sq < 49; ++sq) {
        bool isRedGuard  = _board.hasGuard(::Color::Red,   sq);
        bool isBlueGuard = _board.hasGuard(::Color::Blue,  sq);
        bool isRedStack   = _board.hasStack(::Color::Red,   sq);
        bool isBlueStack  = _board.hasStack(::Color::Blue,  sq);
        if (!(isRedGuard||isBlueGuard||isRedStack||isBlueStack))
            continue;

        sf::Vector2f pos = sqToPos(sq);
        sf::Color col = (isRedGuard||isRedStack)
                       ? sf::Color::Red
                       : sf::Color::Blue;

        if (isRedGuard||isBlueGuard) {
            sf::RectangleShape s({_TILE-10.f, _TILE-10.f});
            s.setOrigin(s.getSize().x/2.f, s.getSize().y/2.f);
            s.setPosition(pos);
            s.setFillColor(col);
            s.setOutlineColor(sf::Color::Black);
            s.setOutlineThickness(2.f);
            _win.draw(s);
        }
        if (isRedStack||isBlueStack) {
            sf::CircleShape c(_TILE/2.f - 4.f);
            c.setOrigin(c.getRadius(), c.getRadius());
            c.setPosition(pos);
            c.setFillColor(col);
            c.setOutlineColor(sf::Color::Black);
            c.setOutlineThickness(2.f);
            _win.draw(c);

            int h = _board.heightAt(sq);
            if (h > 0 && h < 255) {
                sf::Text txt(std::to_string(h), _font, 18);
                txt.setFillColor(sf::Color::White);
                auto lb2 = txt.getLocalBounds();
                txt.setPosition(
                  pos.x - lb2.width/2.f - lb2.left,
                  pos.y - lb2.height/2.f - lb2.top
                );
                _win.draw(txt);
            }
        }
    }

    // 4.5) Dynamisches Rest‑Stapelfeld an der Ursprungsposition
    if (_dragging && !_dragIsGuard && _dragHoverTo >= 0) {
        int from = _fromSq;
        int origH = _board.heightAt(from);
        int moved = _dragMovedCount;
        int remH  = origH - moved;

        // Kreis für den Rest‑Stack
        sf::CircleShape remC(_TILE/2.f - 4.f);
        remC.setOrigin(remC.getRadius(), remC.getRadius());
        remC.setPosition(sqToPos(from));
        sf::Color col = (_side == ::Color::Red ? sf::Color::Red : sf::Color::Blue);        remC.setFillColor(col);
        remC.setOutlineColor(sf::Color::Black);
        remC.setOutlineThickness(2.f);
        _win.draw(remC);

        // Zahl für die Rest‑Höhe (auch 0 anzeigen)
        sf::Text remTxt(std::to_string(remH), _font, 18);
        remTxt.setFillColor(sf::Color::White);
        auto lb = remTxt.getLocalBounds();
        remTxt.setPosition(
        remC.getPosition().x - lb.width/2.f  - lb.left,
        remC.getPosition().y - lb.height/2.f - lb.top
        );
        _win.draw(remTxt);
    }



    // 5) Drag‑Shape und Drag‑Text
    if (_dragging) {
        if (_dragIsGuard) {
            _win.draw(_dragRect);
            // kein Text beim Wächter
        } else {
            _win.draw(_dragShape);
            _win.draw(_dragText);
        }
    }

    // 6) UI: TextField & Buttons
    _fenField.draw(_win);
    _win.draw(_loadBtn);     _win.draw(_loadLabel);


    // rechtes Panel
    float histX  = _M_L + 7*_TILE + PANEL_PADDING;
    float histY  = _M_T;
    float panelW = _win.getSize().x - histX - PANEL_PADDING;  // volle Rest-Breite
    float panelH = 7*_TILE;                                   // genau Board‑Höhe


    // 2) draw the mode label (already positioned)
    _win.draw(_modeLabel);

    // 3) draw history
    for (size_t i = 0; i < _history.size(); ++i) {
        float y = histY + HISTORY_PADDING + i*ENTRY_H - _historyScrollOffset;
        
        if (y < histY || y > histY + panelH - ENTRY_H) continue;

        // 1) Hintergrund-Rechteck mit alternierender Farbe
        sf::RectangleShape entryBg;
        entryBg.setSize(sf::Vector2f(
            panelW - 2*HISTORY_PADDING,
            ENTRY_H
        ));

        entryBg.setPosition(histX + HISTORY_PADDING, y);
        // gerade Zeile hellgrau, ungerade dunkelgrau
        entryBg.setFillColor((i % 2 == 0)
            ? sf::Color(245,245,245)
            : sf::Color(200,200,200));
        entryBg.setSize({ panelW-2*HISTORY_PADDING, ENTRY_H });
        _win.draw(entryBg);

        // 2) Text ohne R:/B:-Präfix
        std::ostringstream ss;
        if (i == 0) {
            ss << "Startpos";
        } else {
            ss << i << ". " << MoveGenerator::toString(_history[i].move);
        }
        sf::Text txt(ss.str(), _font, 14);
        txt.setLineSpacing(1.1f);

        // 3) Textfarbe: ausgegraut für zukünftige,
        //    ansonsten nach mover Rot oder Blau
        if (i == 0) {
            txt.setFillColor(sf::Color::Black);                       // Startpos
        }
        else if (i <= _selectedHistoryIndex) {
            // alle gespielten Züge in deren Spielerfarbe
            txt.setFillColor(
              _history[i].mover == ::Color::Red
              ? sf::Color::Red
              : sf::Color::Blue
            );
        }
        else {
            // zukünftige (ausgegraute) Züge
            txt.setFillColor(sf::Color(150,150,150));
        }

        // 4) Position und zeichnen
        float txtX = histX + HISTORY_PADDING + 5.f;
        txt.setPosition(txtX, y);
        _win.draw(txt);

        // 5) Optional: FEN‑String in kleiner, schwarzer Schrift rechts anhängen
        if (i > 0) {
            sf::Text fenTxt(_history[i].fen, _font, 8);
            fenTxt.setFillColor(sf::Color::Black);
            // hinter dem Zug‑Text, kleinen Versatz
            float fx = histX+HISTORY_PADDING;           // links bündig
            float fy = y + HISTORY_LINE_H; 
            fenTxt.setPosition(fx, fy);
            _win.draw(fenTxt);
        }
    }
    // 4) draw the two buttons (they were positioned in ctor)
    _win.draw(_newGameBtn);  _win.draw(_newGameLabel);
    _win.draw(_backBtn);     _win.draw(_backLabel);


    _win.display();
}
} // namespace pages