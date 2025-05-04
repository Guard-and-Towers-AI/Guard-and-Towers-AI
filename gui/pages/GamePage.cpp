#include "GamePage.hpp"
#include "../ui/TextField.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <cstring>
#include <cctype>

static constexpr int RED_GOAL_SQ  = 3;   // D1
static constexpr int BLUE_GOAL_SQ = 6*7 + 3; // D7

static int countRowFields(const std::string& row) {
    int cnt = 0;
    for (size_t i = 0; i < row.size();) {
        // 1) Guard-Token (RG, BG)
        if (i+1 < row.size() && (row.substr(i,2) == "RG" || row.substr(i,2) == "BG")) {
            cnt += 1;
            i += 2;
        }
        // 2) Freifeld‐Ziffer (einzelnes Digit)
        else if (std::isdigit(row[i])) {
            int d = row[i] - '0';
            if (d < 1 || d > 7) {
                // ungültige Freifelder-Zahl
                return 100; // großer Wert, führt später zum Error
            }
            cnt += d;
            i += 1;
        }
        // 3) Soldier-Token (r oder b) + genau ein Height‐Digit
        else if (row[i]=='r' || row[i]=='b') {
            cnt += 1;
            i += 1;
            // skip genau eine Height‐Ziffer, falls vorhanden
            if (i < row.size() && std::isdigit(row[i])) {
                i += 1;
            }
        }
        else {
            // unbekanntes Token, aber zählen wir als 1 Feld
            cnt += 1;
            i += 1;
        }
    }
    return cnt;
}




// Split-Hilfe
static std::vector<std::string> split(const std::string& s, char sep) {
    std::vector<std::string> out;
    size_t start = 0, pos;
    while ((pos = s.find(sep, start)) != std::string::npos) {
        out.push_back(s.substr(start, pos - start));
        start = pos + 1;
    }
    out.push_back(s.substr(start));
    return out;
}

static std::string padPlacement(const std::string& placement) {
    auto rows = split(placement, '/');
    for (auto& r : rows) {
        if (r.empty()) {
            r = "7";
            continue;
        }
        int cnt = countRowFields(r);
        int missing = 7 - cnt;
        if (missing > 0) {
            // statt r += std::to_string(missing);
            // schwenken wir um auf missing Mal '1' anzuhängen
            r.append(missing, '1');
        }
    }
    // wieder zusammenkleben
    std::string out;
    for (size_t i = 0; i < rows.size(); ++i) {
        if (i) out += '/';
        out += rows[i];
    }
    return out;
}

// prüft, ob irgendwo ein 'r' oder 'b' ohne direkt folgendes Digit steht
static bool hasSoldierWithoutHeight(const std::string& placement) {
    for (size_t i = 0; i < placement.size(); ++i) {
        char c = placement[i];
        if (c=='r' || c=='b') {
            // Ende oder nächstes Zeichen kein Digit und nicht Slash
            if (i+1 >= placement.size()
             || (!std::isdigit(placement[i+1]) && placement[i+1] != '/')) {
                return true;
            }
        }
    }
    return false;
}

// Gültige Guards
static bool isGuardToken(const std::string& tok) {
    return tok == "RG" || tok == "BG";
}

// Gültige Soldier-Chars
static bool isSoldierChar(char c) {
    return c=='r' || c=='b';
}

static bool validateFENPlacement(const std::string& placement) {
    auto rows = split(placement, '/');
    if (rows.size() != 7) {
        std::cerr << "[validateFEN] Fehler: Es wurden " << rows.size()
                  << " statt 7 Reihen gefunden\n";
        return false;
    }

    for (size_t idx = 0; idx < rows.size(); ++idx) {
        auto row = rows[idx];
        if (row.empty()) row = "7";

        std::cerr << "[validateFEN] Reihe " << idx << ": '" << row << "'\n";
        int count = 0;

        for (size_t i = 0; i < row.size();) {
            // Guard?
            if (i+1 < row.size() &&
                (row.substr(i,2) == "RG" || row.substr(i,2) == "BG")) {
                std::cerr<<"  Guard-Token '"<<row.substr(i,2)<<"' an pos "<<i<<"\n";
                count += 1;
                i += 2;
            }
            // Freifelder-Ziffer
            else if (std::isdigit(row[i])) {
                int d = row[i] - '0';
                std::cerr<<"  Freifelder "<<d<<" an pos "<<i<<"\n";
                if (d < 1 || d > 7) {
                    std::cerr<<"    -> ungültige Anzahl Felder\n";
                    return false;
                }
                count += d;
                i += 1;
            }
            // Soldier (r/b) + eine Height‐Ziffer
            else if (row[i]=='r' || row[i]=='b') {
                std::cerr<<"  Soldier '"<<row[i]<<"' an pos "<<i<<"\n";
                count += 1;
                i += 1;
                if (i < row.size() && std::isdigit(row[i])) {
                    std::cerr<<"    Höhe '"<<row[i]<<"' skip\n";
                    i += 1;
                }
            }
            else {
                std::cerr<<"    -> ungültiges Zeichen '"<<row[i]
                         <<"' an pos "<<i<<"\n";
                return false;
            }

            std::cerr<<"    kumuliert: "<<count<<" Felder\n";
            if (count > 7) {
                std::cerr<<"    -> zu viele Felder in Reihe "<<idx<<"\n";
                return false;
            }
        }
    }
    return true;
}

// ---------------- Hilfsfunktionen für Drag&Drop ----------------

int GamePage::pixelToSq(sf::Vector2i pix) const {
    int x = pix.x - _M_L;
    int y = pix.y - _M_T;
    int f = x / int(_TILE);
    int r = 6 - (y / int(_TILE));
    if (f < 0 || f > 6 || r < 0 || r > 6) return -1;
    return r * 7 + f;
}

sf::Vector2f GamePage::sqToPos(int sq) const {
    int r = sq / 7, f = sq % 7;
    return {
        _M_L + f * _TILE + _TILE/2.f,
        _M_T + (6 - r) * _TILE + _TILE/2.f
    };
}

void GamePage::computeLegal(int from) {
    _legalMoves.clear();
    std::vector<Move> all;
    MoveGenerator::generate(_board, all);
    for (auto& m : all)
        if (m.from == from)
            _legalMoves.push_back(m);
}

bool GamePage::isLegal(int to) const {
    for (auto& m : _legalMoves)
        if (m.to == to)
            return true;
    return false;
}

GamePage::GamePage(sf::RenderWindow& win, sf::Font& font,
                   float tile, int mL, int mT, int mB)
: _win(win)
, _font(font)
, _TILE(tile)
, _M_L(mL)
, _M_T(mT)
, _M_B(mB)
, _fenField(font, 18)
{
    // 1) Starteinstellung laden
    const std::string initial = "r1r11RG1r1r1/2r11r12/3r13/7/3b13/2b11b12/b1b11BG1b1b1 r";
    if (!_board.loadFEN(initial))
        std::cerr << "Fehler beim Laden der Start-FEN\n";
    _side = _board.sideToMove();

    // 2) Start-FEN merken
    _startFen = _board.toFEN();

     // 3) TextField mit der Start-FEN befüllen
    float y0 = _M_T + 7*_TILE + 30;
    _fenField.setPosition({ float(_M_L), y0 });
    _fenField.setSize({ _TILE*7.1f, 30.f });
    _fenField.setString(_startFen);

    // Load-Button
    _loadBtn.setSize({80.f,30.f});
    _loadBtn.setPosition(_M_L, y0 + 35.f);
    _loadBtn.setFillColor({180,180,180});
    _loadBtn.setOutlineColor(sf::Color::Black);
    _loadBtn.setOutlineThickness(1.f);
    _loadLabel.setFont(_font);
    _loadLabel.setString("Load");
    _loadLabel.setCharacterSize(18);
    {
        auto lb = _loadLabel.getLocalBounds();
        _loadLabel.setPosition(
            _loadBtn.getPosition().x + (80.f - lb.width)/2.f - lb.left,
            _loadBtn.getPosition().y + (30.f - lb.height)/2.f - lb.top
        );
    }

    // Buttons rechts: Neues Spiel & Zurück
    float x1 = _M_L + 7*_TILE + 20.f;
    auto makeB = [&](sf::RectangleShape& box, sf::Text& lbl, const char* str, float y){
        box.setSize({150.f,30.f});
        box.setPosition(x1, y);
        box.setFillColor({180,180,180});
        box.setOutlineColor(sf::Color::Black);
        box.setOutlineThickness(1.f);

        // utf‑8 → sf::String (UTF‑32)  
        auto utf = sf::String::fromUtf8(str, str + std::strlen(str));
        lbl.setString(utf);
        lbl.setFont(_font);
        lbl.setCharacterSize(18);

        auto b = lbl.getLocalBounds();
        lbl.setPosition(
            x1 + (150.f - b.width)/2.f - b.left,
            y  + (30.f  - b.height)/2.f - b.top
        );
    };

    // jetzt mit u8"" aufrufen:
    makeB(_newGameBtn, _newGameLabel, u8"Neues Spiel",     _M_T);
    makeB(_backBtn,    _backLabel,    u8"Zurück zum Start", _M_T + 40.f);

    // Reset Win‐State
    _gameOver    = false;
    _winMessage.clear();

    // Drag‑Text vorbereiten
    _dragText.setFont(_font);
    _dragText.setCharacterSize(18);
    _dragText.setFillColor(sf::Color::White);
    _dragText.setOutlineColor(sf::Color::Black);
    _dragText.setOutlineThickness(2.f);

}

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
            sf::Color dragCol = (_side == Color::Red ? sf::Color::Red : sf::Color::Blue);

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
                    bool enemyStack = _board.hasStack(_side==Color::Red?Color::Blue:Color::Red, toSq);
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
            bool willCaptureGuard = _board.hasGuard(static_cast<Color>(them), m.to);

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

void GamePage::draw() {
    _win.clear({200,200,200});

    // 1) Spielfeld‐Raster und gelbe Startfelder D7/D1
    for(int y = 0; y < 7; ++y) {
        for(int x = 0; x < 7; ++x) {
            sf::RectangleShape cell({_TILE-2.f, _TILE-2.f});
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

            bool guardCap = _board.hasGuard((Color)them, m.to);
            bool stackCap = _board.hasStack((Color)them, m.to);
            bool ownStack = (m.splitCount>0) && _board.hasStack((Color)us, m.to);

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
        bool isRedGuard   = _board.hasGuard(Color::Red,   sq);
        bool isBlueGuard  = _board.hasGuard(Color::Blue,  sq);
        bool isRedStack   = _board.hasStack(Color::Red,   sq);
        bool isBlueStack  = _board.hasStack(Color::Blue,  sq);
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
        sf::Color col = (_side == Color::Red ? sf::Color::Red : sf::Color::Blue);
        remC.setFillColor(col);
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


    // EINZIGER display‐Aufruf
    _win.display();
}
