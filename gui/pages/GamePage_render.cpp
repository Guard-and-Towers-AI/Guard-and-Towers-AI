#include "GamePage.hpp"
#include <sstream>
#include <cmath>  // for std::max, std::clamp if needed

using namespace sf;
using namespace std;

namespace pages {

// Höhe einer History-Zeile (zwei Zeilen: Move + FEN)
static constexpr float ENTRY_H = GuiStyle::HISTORY_LINE_H * 2;

void GamePage::draw() {
    // 1) Gesamt‑Hintergrund
    _win.clear(GuiStyle::BG);

    // 2) Win‑Message (falls Spiel vorbei)
    if (_gameOver && !_winMessage.empty()) {
        sf::String utf8 = sf::String::fromUtf8(
            _winMessage.begin(), _winMessage.end()
        );
        sf::Text winTxt(utf8, _font, 24);
        winTxt.setFillColor(GuiStyle::TEXT);

        float boardW = 7 * _TILE;
        float boardX = _M_L;
        auto tb = winTxt.getLocalBounds();
        float x = boardX + (boardW - tb.width) * 0.5f - tb.left;
        float y = _M_T - tb.height - tb.top - 10.f;
        x = std::clamp(x, 5.f, float(_win.getSize().x) - tb.width - 5.f);
        y = std::max(5.f, y);

        winTxt.setPosition(x, y);
        _win.draw(winTxt);
    }

    // 3) Spielfeld‑Raster und gelbe Startfelder D7/D1
    for (int y = 0; y < 7; ++y) {
        for (int x = 0; x < 7; ++x) {
            sf::RectangleShape cell(sf::Vector2f(_TILE-2.f, _TILE-2.f));
            cell.setPosition(_M_L + x*_TILE + 1.f,
                             _M_T + y*_TILE + 1.f);
            cell.setFillColor({220,220,220});
            if ((y==0 || y==6) && x==3)
                cell.setFillColor({255,255,0});
            cell.setOutlineColor(sf::Color::Black);
            cell.setOutlineThickness(1.f);
            _win.draw(cell);
        }
    }

    // 4) Koordinaten (links und unten)
    for (int y = 0; y < 7; ++y) {
        sf::Text t(std::to_string(7 - y), _font, 18);
        t.setFillColor(GuiStyle::TEXT);
        auto lb = t.getLocalBounds();
        t.setPosition(
            _M_L - 30.f,
            _M_T + y*_TILE + _TILE/2.f - lb.height/2.f - lb.top
        );
        _win.draw(t);
    }
    for (int x = 0; x < 7; ++x) {
        sf::Text t(std::string(1, char('A'+x)), _font, 18);
        t.setFillColor(GuiStyle::TEXT);
        auto lb = t.getLocalBounds();
        t.setPosition(
            _M_L + x*_TILE + _TILE/2.f - lb.width/2.f - lb.left,
            _M_T + 7*_TILE + 5.f
        );
        _win.draw(t);
    }

    // 5) Legal‑Move‑Highlight beim Draggen
    if (_dragging) {
        int us = int(_side), them = 1 - us;
        for (auto &m : _legalMoves) {
            sf::Vector2f pos = {
                _M_L + (m.to % 7)*_TILE,
                _M_T + (6 - m.to/7)*_TILE
            };
            bool guardCap = _board.hasGuard(static_cast<::Color>(them), m.to);
            bool stackCap = _board.hasStack(static_cast<::Color>(them), m.to);
            bool ownStack = (m.splitCount>0)
                         && _board.hasStack(static_cast<::Color>(us), m.to);

            if (guardCap) {
                sf::RectangleShape hl(sf::Vector2f(_TILE, _TILE));
                hl.setPosition(pos);
                hl.setFillColor({0,255,0,100});
                _win.draw(hl);
            } else {
                sf::CircleShape hl(_TILE/2.f - 4.f);
                hl.setOrigin(hl.getRadius(), hl.getRadius());
                hl.setPosition(pos.x+_TILE/2.f, pos.y+_TILE/2.f);
                if (stackCap||ownStack) {
                    hl.setFillColor(sf::Color::Transparent);
                    hl.setOutlineColor({0,255,0,100});
                    hl.setOutlineThickness(4.f);
                } else {
                    hl.setFillColor({0,255,0,100});
                    hl.setOutlineThickness(0);
                }
                _win.draw(hl);
            }
        }
    }

    // 6) Figuren zeichnen
    for (int sq = 0; sq < 49; ++sq) {
        bool isRG = _board.hasGuard(::Color::Red,   sq);
        bool isBG = _board.hasGuard(::Color::Blue,  sq);
        bool isRS = _board.hasStack(::Color::Red,   sq);
        bool isBS = _board.hasStack(::Color::Blue,  sq);
        if (!(isRG||isBG||isRS||isBS)) continue;

        sf::Vector2f p = sqToPos(sq);
        sf::Color col = (isRG||isRS) ? sf::Color::Red : sf::Color::Blue;

        if (isRG||isBG) {
            sf::RectangleShape g(sf::Vector2f(_TILE-10.f, _TILE-10.f));
            g.setOrigin(g.getSize().x/2.f, g.getSize().y/2.f);
            g.setPosition(p);
            g.setFillColor(col);
            g.setOutlineColor(sf::Color::Black);
            g.setOutlineThickness(2.f);
            _win.draw(g);
        }
        if (isRS||isBS) {
            sf::CircleShape s(_TILE/2.f - 4.f);
            s.setOrigin(s.getRadius(), s.getRadius());
            s.setPosition(p);
            s.setFillColor(col);
            s.setOutlineColor(sf::Color::Black);
            s.setOutlineThickness(2.f);
            _win.draw(s);

            int h = _board.heightAt(sq);
            if (h > 0) {
                sf::Text ht(std::to_string(h), _font, 18);
                ht.setFillColor(GuiStyle::TEXT);
                auto lb = ht.getLocalBounds();
                ht.setPosition(
                  p.x - lb.width/2.f - lb.left,
                  p.y - lb.height/2.f - lb.top
                );
                _win.draw(ht);
            }
        }
    }

    // 7) Rest‑Stack beim Draggen
    if (_dragging && !_dragIsGuard && _dragHoverTo >= 0) {
        int from = _fromSq;
        int origH = _board.heightAt(from);
        int moved = _dragMovedCount;
        int remH  = origH - moved;

        sf::CircleShape rem(_TILE/2.f - 4.f);
        rem.setOrigin(rem.getRadius(), rem.getRadius());
        rem.setPosition(sqToPos(from));
        sf::Color c = (_side==::Color::Red ? sf::Color::Red : sf::Color::Blue);
        rem.setFillColor(c);
        rem.setOutlineColor(sf::Color::Black);
        rem.setOutlineThickness(2.f);
        _win.draw(rem);

        sf::Text rt(std::to_string(remH), _font, 18);
        rt.setFillColor(GuiStyle::TEXT);
        auto lb = rt.getLocalBounds();
        rt.setPosition(
          rem.getPosition().x - lb.width/2.f - lb.left,
          rem.getPosition().y - lb.height/2.f - lb.top
        );
        _win.draw(rt);
    }

    // 8) Drag‑Shape & Text
    if (_dragging) {
        if (_dragIsGuard) {
            _win.draw(_dragRect);
        } else {
            _win.draw(_dragShape);
            _win.draw(_dragText);
        }
    }

    // 9) FEN‑Field & Load‑Button
    _fenField.draw(_win);
    _win.draw(_loadBtn);
    _win.draw(_loadLabel);

    // 10) History‑Panel Hintergrund
    float histX  = _M_L + 7*_TILE + GuiStyle::PANEL_PADDING;
    float histY  = _M_T;
    float panelW = _win.getSize().x - histX - GuiStyle::PANEL_PADDING;
    float panelH = 7*_TILE;
    sf::RectangleShape panelBg(sf::Vector2f(panelW, panelH));
    panelBg.setPosition(histX, histY);
    panelBg.setFillColor(GuiStyle::PANEL);
    _win.draw(panelBg);


    // 11) Mode‑Label oben rechts über dem Spielbrett zeichnen
    auto lb = _modeLabel.getLocalBounds();
    _modeLabel.setOrigin(
        lb.left + lb.width/2.f,
        lb.top  + lb.height/2.f
    );

    float centerX = _M_L + 7*_TILE/2.f + 440.f;
    float centerY = _M_T - 20.f;
    _modeLabel.setPosition(centerX, centerY);

    // 4) Zeichnen
    _win.draw(_modeLabel);


    // 12) History‑Einträge
    for (size_t i = 0; i < _history.size(); ++i) {
        float y = histY + GuiStyle::HISTORY_PADDING + i*ENTRY_H - _historyScrollOffset;
        if (y < histY || y > histY + panelH - ENTRY_H) continue;

        // Hintergrund
        sf::RectangleShape eb(sf::Vector2f(panelW - 2*GuiStyle::HISTORY_PADDING, ENTRY_H));
        eb.setPosition(histX + GuiStyle::HISTORY_PADDING, y);
        eb.setFillColor((i%2==0)?GuiStyle::ENTRY_EVEN:GuiStyle::ENTRY_ODD);
        _win.draw(eb);

        // Move‑Text
        std::ostringstream ss;
        ss << (i==0 ? "Startpos"
                   : std::to_string(i)+". "+ MoveGenerator::toString(_history[i].move));
        sf::Text txt(ss.str(), _font, 14);
        if (i == 0) {
            txt.setFillColor(GuiStyle::TEXT);
        } else if (i <= _selectedHistoryIndex) {
            txt.setFillColor(
                _history[i].mover==::Color::Red ? sf::Color::Red
                                                : sf::Color::Blue
            );
        } else {
            txt.setFillColor(sf::Color(150,150,150));
        }
        txt.setPosition(histX + GuiStyle::HISTORY_PADDING + 5.f, y);
        _win.draw(txt);

        // FEN‑String unterhalb des Moves, nur für Einträge >0
        if (i > 0) {
            sf::Text fenTxt(_history[i].fen, _font, 8);
            fenTxt.setFillColor(GuiStyle::TEXT);
            float fx = histX + GuiStyle::HISTORY_PADDING;
            float fy = y + GuiStyle::HISTORY_LINE_H;
            fenTxt.setPosition(fx, fy);
            _win.draw(fenTxt);
        }
    }

    // 13) NewGame / Back‑Buttons
    _win.draw(_newGameBtn);
    _win.draw(_newGameLabel);
    _win.draw(_backBtn);
    _win.draw(_backLabel);

    // 14) Frame abschließen
    _win.display();
}

} // namespace pages
