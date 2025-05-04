// gui/pages/GamePage_events.cpp
#include "GamePage.hpp"
#include "../../src/FEN.hpp"
#include <iostream>
#include <cstring>
#include <algorithm>
using namespace sf;
using namespace std;

namespace pages {

void GamePage::handleEvent(const sf::Event& ev) {

    _fenField.handleEvent(ev, _win);
    // 1) Immer Load / NewGame / Back Buttons verarbeiten
    if (ev.type == sf::Event::MouseButtonPressed) {
        auto p = _win.mapPixelToCoords({ev.mouseButton.x, ev.mouseButton.y});

        // Load
        if (_loadBtn.getGlobalBounds().contains(p)) {
            _gameOver = false;
            _winMessage.clear();
            std::string fen = _fenField.getString();
            // CRs entfernen
            fen.erase(std::remove(fen.begin(), fen.end(), '\r'), fen.end());
            // trim vorne/hinten
            auto l = fen.find_first_not_of(" \t\n");
            auto r = fen.find_last_not_of (" \t\n");
            fen = (l==std::string::npos? "" : fen.substr(l, r-l+1));
            // split Platzierung/Side
            auto sp = fen.find(' ');
            std::string placement = fen.substr(0, sp);
            std::string side      = (sp==std::string::npos? "" : fen.substr(sp+1));

            // Soldat ohne Höhe?
            if (hasSoldierWithoutHeight(placement)) {
                std::cerr<<"Ungültiges FEN: Soldat ohne Höhe\n";
                return;          // Abbrechen, nichts weiter tun
            }
            // Pad + Validate
            std::string fixedPlacement = padPlacement(placement);
            if (!validateFENPlacement(fixedPlacement)) {
                std::cerr<<"Ungültiges FEN-Format (Placement)\n";
                return;          // Abbrechen
            }
            // kompletten String bauen
            std::string toLoad = fixedPlacement + (side.empty() ? "" : " " + side);
            std::cerr << "[Load] versuche temporär zu laden: [" << toLoad << "]\n";

            // **1) Erst mal in ein temporäres Board laden**
            Board tmpBoard;
            if (!tmpBoard.loadFEN(toLoad)) {
                // Fehler – nichts tun außer Konsolenmeldung
                std::cerr << "Parser-Fehler bei loadFEN, Spiel bleibt unverändert\n";
                return;
            }

            // **2) Wenn erfolgreich, echtes Board und View updaten**
            _board = std::move(tmpBoard);
            std::string confirmed = _board.toFEN();
            _fenField.setString(confirmed);
            _side = _board.sideToMove();
            std::cout << "Erfolgreich geladen: [" << confirmed << "]\n";
            return;
        }

        // New Game
        if (_newGameBtn.getGlobalBounds().contains(p)) {
            _board.loadFEN(_startFen);
            _side = _board.sideToMove();
            _fenField.setString(_startFen);
            // Win‐State zurücksetzen
            _gameOver = false;
            _winMessage.clear();
            return;
        }
        // Back
        if (_backBtn.getGlobalBounds().contains(p)) {
            _active = false;
            return;
        }
    }

    // 2) Kein Draggen/Move mehr, sobald gewonnen
    if (_gameOver) return;

    // 3) Drag & Drop
    if (ev.type == sf::Event::MouseButtonPressed && !_dragging) {
        int sq = pixelToSq({ev.mouseButton.x, ev.mouseButton.y});
        _dragMovedCount = 0;
        _dragHoverTo    = -1;
        if (sq >= 0 && (_board.hasGuard(_side,sq) || _board.hasStack(_side,sq))) {
            _dragging    = true;
            _fromSq      = sq;
            computeLegal(sq);

            // entscheide Guard vs Stack
            _dragIsGuard = _board.hasGuard(_side, sq);

            // Farbe nach Spieler
            sf::Color dragCol = (_side == ::Color::Red ? sf::Color::Red : sf::Color::Blue);

            if (_dragIsGuard) {
                // ---------------- Wächter-Drag (Quadrat) ----------------
                _dragRect.setSize({ _TILE - 10.f, _TILE - 10.f });
                _dragRect.setOrigin(_dragRect.getSize().x/2.f, _dragRect.getSize().y/2.f);
                _dragRect.setFillColor(dragCol);
                _dragRect.setOutlineColor(sf::Color::Black);
                _dragRect.setOutlineThickness(2.f);
                _dragRect.setPosition(sqToPos(sq));
            } else {
                // ---------------- Stapel-Drag (Kreis) ----------------
                // Stapel‐Drag (Kreis + Text)
                int srcH = _board.heightAt(sq);
                _dragText.setString(std::to_string(srcH));
                _dragText.setOrigin(_dragText.getLocalBounds().width/2,
                                    _dragText.getLocalBounds().height/2 + _dragText.getLocalBounds().top);

                _dragShape.setRadius(_TILE/2.f - 4.f);
                _dragShape.setOrigin(_dragShape.getRadius(), _dragShape.getRadius());
                _dragShape.setFillColor(dragCol);
                _dragShape.setOutlineColor(sf::Color::Black);
                _dragShape.setOutlineThickness(2.f);
                _dragShape.setPosition(sqToPos(sq));

                _dragText.setString("");
            }
        }
    }
    else if (ev.type == sf::Event::MouseMoved && _dragging) {
        sf::Vector2f mpos(float(ev.mouseMove.x), float(ev.mouseMove.y));

        if (_dragIsGuard) {
            _dragRect.setPosition(mpos);
        } else {
            _dragShape.setPosition(mpos);

            // dynamisch Höhe berechnen, abhängig vom aktuellen Hover‑Ziel
            int toSq = pixelToSq({ev.mouseMove.x, ev.mouseMove.y});
            bool overLegal = false;

            for (auto &m : _legalMoves) {
                if (m.to == toSq) {
                    overLegal = true;
                    _dragHoverTo    = toSq;
                    _dragMovedCount = m.splitCount;
                    int destH = _board.heightAt(toSq);
                    int moved = m.splitCount;
                    bool enemyStack = _board.hasStack(_side == ::Color::Red   ? ::Color::Blue : ::Color::Red, toSq);                    
                    bool ownStack   = _board.hasStack(_side, toSq);
                    int finalH;
                    if (enemyStack)         finalH = moved;           // Capture
                    else if (ownStack)      finalH = destH + moved;   // same‑color stack
                    else                     finalH = moved;           // leer
                    _dragText.setString(std::to_string(finalH));
                    // zentriere Text
                    auto lb = _dragText.getLocalBounds();
                    _dragText.setOrigin(lb.width/2, lb.height/2 + lb.top);
                    _dragText.setPosition(mpos);
                    break;
                }
            }
            if (!overLegal) {
                // nicht über einem legalen Feld → keine Zahl anzeigen
                _dragText.setString("");
                _dragHoverTo    = -1;
                _dragMovedCount = 0;
            }
        }
    }
    //    Drop
    else if (ev.type==sf::Event::MouseButtonReleased && _dragging) {
        int toSq   = pixelToSq({ev.mouseButton.x,ev.mouseButton.y});
        int fromSq = _fromSq;
        bool applied = false;
        int us = int(_side), them = 1-us;

        // … innerhalb deines MouseButtonReleased-Zweigs …
        for (auto &m : _legalMoves) {
            if (m.to != toSq) continue;

            int us   = int(_side);
            int them = 1 - us;

            // Prüfe, ob wir hier gerade einen gegnerischen Wächter fangen würden:
            bool willCaptureGuard = _board.hasGuard(static_cast<::Color>(them), m.to);

            // Jetzt wenden wir den Zug an:
            if (_board.makeMove(m)) {
                applied = true;

                // FEN+Seite updaten
                _fenField.setString(_board.toFEN());
                _side = _board.sideToMove();

                // 1) Guard-Capture → Sieg
                if (willCaptureGuard) {
                    _gameOver   = true;
                    _winMessage = (us==0
                        ? "Rot hat den Wächter gefangen."
                        : "Blau hat den Wächter gefangen.");
                }
                // 2) Guard ins Ziel (Goal-Square) ziehen → Sieg
                else if (m.splitCount == 0) { // Wächter‐Move
                    if (us==0 && m.to == RED_GOAL_SQ) {
                        _gameOver   = true;
                        _winMessage = "Rot hat das Ziel erreicht.";
                    }
                    else if (us==1 && m.to == BLUE_GOAL_SQ) {
                        _gameOver   = true;
                        _winMessage = "Blau hat das Ziel erreicht.";
                    }
                }
            }
            break;
        }
        _dragging = false;
        _legalMoves.clear();
        _dragMovedCount = 0;
        _dragHoverTo    = -1;
    }
}


void GamePage::update() {
    _fenField.update();
}

} // namespace pages