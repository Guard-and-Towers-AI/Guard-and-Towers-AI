#include "GamePage.hpp"
#include <sstream>

using namespace sf;
using ::pages::GamePage;

namespace pages {
void GamePage::draw() {
    _win.clear({200,200,200});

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
    _win.draw(_newGameBtn);  _win.draw(_newGameLabel);
    _win.draw(_backBtn);     _win.draw(_backLabel);
    _win.draw(_modeLabel);

    // 7) Gewinnmeldung rechts in der Leiste mit automatischem Zeilenumbruch
    if (_gameOver && !_winMessage.empty()) {
        // maximal verfügbare Breite für die Meldung (Fensterbreite minus Spielfeld)
        float maxWidth = _win.getSize().x - (_M_L + 7*_TILE) - 40.f;

        // Versuch, in zwei Zeilen zu brechen
        std::string line1, line2;
        size_t mid = _winMessage.size()/2;
        size_t breakPos = _winMessage.find_last_of(' ', mid);
        if (breakPos != std::string::npos) {
            line1 = _winMessage.substr(0, breakPos);
            line2 = _winMessage.substr(breakPos+1);
        } else {
            line1 = _winMessage;
        }

        // Erster Text (Zeile 1) aus UTF‑8 → UTF‑32
        auto utf1 = sf::String::fromUtf8(line1.begin(), line1.end());
        sf::Text t1(utf1, _font, 28);
        t1.setFillColor(sf::Color::Black);
        auto lb1 = t1.getLocalBounds();
        t1.setPosition(
            _M_L + 7*_TILE + 50.f,
            (_win.getSize().y)/2.f - lb1.height - 5.f  - lb1.top
        );
        _win.draw(t1);

        // Zweiter Text (Zeile 2), falls vorhanden
        if (!line2.empty()) {
            auto utf2 = sf::String::fromUtf8(line2.begin(), line2.end());
            sf::Text t2(utf2, _font, 28);
            t2.setFillColor(sf::Color::Black);
            auto lb2 = t2.getLocalBounds();
            t2.setPosition(
                _M_L + 7*_TILE + 50.f,
                (_win.getSize().y)/2.f + 5.f - lb2.top
            );
            _win.draw(t2);
        }
    }

    // 8) Draw move‐history panel on the right
    float x0 = _M_L + 7*_TILE + HISTORY_PANEL_X_OFFSET;
    float y0 = _M_T;
    float panelW = 200.f;
    float panelH = 7*_TILE + _M_B - _M_T;

    // background
    sf::RectangleShape bg({ panelW, panelH });
    bg.setPosition(x0, y0);                 // use x0, not uiX
    bg.setFillColor({240,240,240});
    _win.draw(bg);

    // entries
    for (size_t i = 0; i < _history.size(); ++i) {
        const auto& e = _history[i];
        float y = y0 + HISTORY_PADDING + i * HISTORY_LINE_H - _historyScrollOffset;
        if (y + HISTORY_LINE_H < y0 || y > y0 + panelH) 
            continue;

        std::ostringstream ss;
        if (i == 0) ss << "Startpos";
        else {
            ss << i << ". "
               << (e.mover == ::Color::Red ? "R" : "B")
               << ": " << MoveGenerator::toString(e.move);
        }

        sf::Text txt(ss.str(), _font, 14);
        if (i == _selectedHistoryIndex)
            txt.setFillColor(sf::Color::Blue);
        else if (i > _selectedHistoryIndex)
            txt.setFillColor({150,150,150});
        else
            txt.setFillColor(sf::Color::Black);

        txt.setPosition(x0 + HISTORY_PADDING, y);  // use x0
        _win.draw(txt);
    }

    _win.display();
}
} // namespace pages