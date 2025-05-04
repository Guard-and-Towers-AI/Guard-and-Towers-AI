#include "GamePage.hpp"
#include "../ui/TextField.hpp"
#include <iostream>
#include <string>
#include <vector>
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
        lbl.setFont(_font);
        lbl.setString(str);
        lbl.setCharacterSize(18);
        auto b = lbl.getLocalBounds();
        lbl.setPosition(
            x1 + (150.f - b.width)/2.f - b.left,
            y  + (30.f  - b.height)/2.f - b.top
        );
    };
    makeB(_newGameBtn,   _newGameLabel, "Neues Spiel",     _M_T);
    makeB(_backBtn,      _backLabel,    "Zurück zum Start", _M_T + 40.f);
}

void GamePage::handleEvent(const sf::Event& ev) {
    // 1) Immer ans TextField weiterleiten
    _fenField.handleEvent(ev, _win);

    // 2) Nur bei Mausklick Buttons behandeln
    if (ev.type == sf::Event::MouseButtonPressed) {
        auto p = _win.mapPixelToCoords({ev.mouseButton.x, ev.mouseButton.y});

        // --- Load-Button ---
        if (_loadBtn.getGlobalBounds().contains(p)) {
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

        // --- Neues Spiel ---
        else if (_newGameBtn.getGlobalBounds().contains(p)) {
            _board.loadFEN(_startFen);
            _side = _board.sideToMove();
            _fenField.setString(_startFen);
            std::cout<<"Neues Spiel: FEN = ["<<_startFen<<"]\n";
            return;
        }
        else if (_backBtn.getGlobalBounds().contains(p)) {
            _active = false;
            return;
        }
    }

    // 3) Drag & Drop nur, wenn FEN-Textfeld nicht aktiv ist
    bool textActive = false; // hier ggf. mit _fenField.isActive() ersetzen
    if (!textActive) {
        // Maus gedrückt → Drag starten
        if (ev.type == sf::Event::MouseButtonPressed && !_dragging) {
            int sq = pixelToSq({ev.mouseButton.x, ev.mouseButton.y});
            if (sq >= 0 && (_board.hasGuard(_side,sq) || _board.hasStack(_side,sq))) {
                _dragging = true;
                _fromSq = sq;
                computeLegal(sq);
                bool isG = _board.hasGuard(_side,sq);
                _dragShape.setFillColor(isG ? sf::Color::Red : sf::Color::Blue);
                _dragShape.setRadius(_TILE/2.f - 4.f);
                _dragShape.setOrigin(_dragShape.getRadius(), _dragShape.getRadius());
                _dragShape.setPosition(sqToPos(sq));
            }
        }
        // Maus bewegen → DragShape mitziehen
        else if (ev.type == sf::Event::MouseMoved && _dragging) {
            _dragShape.setPosition(float(ev.mouseMove.x), float(ev.mouseMove.y));
        }
        // Innerhalb GamePage::handleEvent, im Abschnitt „Drag & Drop“

        if (ev.type == sf::Event::MouseButtonReleased && _dragging) {
            int toSq   = pixelToSq({ev.mouseButton.x, ev.mouseButton.y});
            int fromSq = _fromSq;

            // Koordinaten als Text
            auto sqToStr = [&](int sq){
                return std::string()+char('A'+sq%7)+char('1'+sq/7);
            };
            std::cout << "Attempted move: " << sqToStr(fromSq)
                    << " → " << sqToStr(toSq);

            // Suche passenden Move
            bool applied = false;
            if (toSq >= 0) {
                for (auto& m : _legalMoves) {
                    if (m.to == toSq) {
                        std::cout << "   [LEGAL: " << MoveGenerator::toString(m) << "]\n";

                        // *** HIER WIRD der Zug wirklich ins Board eingetragen ***
                        if (_board.makeMove(m)) {
                            // nach einem Capture oder normalen Zug ist board up-to-date
                            _fenField.setString(_board.toFEN());
                            _side = _board.sideToMove();
                        } else {
                            // Falls makeMove aus irgendeinem Grund false liefert
                            std::cout << "   [ERROR: makeMove returned false]\n";
                        }
                        applied = true;
                        break;
                    }
                }
            }

            if (!applied) {
                std::cout << "   [ILLEGAL]\n";
            }

            // Dragging beenden und Rest löschen
            _dragging = false;
            _legalMoves.clear();
            return;
        }


    }
}


void GamePage::update() {
    _fenField.update();
    if (_board.isGameOver()) 
        _active = false;
}

void GamePage::draw() {
    _win.clear({200,200,200});

    // 1) Raster mit gelben Startfeldern D7 (y=0,x=3) und D1 (y=6,x=3)
    for(int y = 0; y < 7; ++y) {
        for(int x = 0; x < 7; ++x) {
            sf::RectangleShape cell({_TILE-2.f, _TILE-2.f});
            cell.setPosition(_M_L + x*_TILE + 1.f,
                             _M_T + y*_TILE + 1.f);

            // Standard-Hintergrund
            cell.setFillColor({220,220,220});
            // D7 und D1 gelb hervorheben:
            if ((y==0 || y==6) && x==3)
                cell.setFillColor({255,255,0});

            cell.setOutlineColor(sf::Color::Black);
            cell.setOutlineThickness(1.f);
            _win.draw(cell);
        }
    }

    // 2) Koordinatenbeschriftung
    // Zeilenzahlen links
    for(int y=0; y<7; ++y) {
        int num = 7 - y;
        sf::Text t(std::to_string(num), _font, 18);
        t.setFillColor(sf::Color::Black);
        auto lb = t.getLocalBounds();
        t.setPosition(_M_L - 30.f,
                      _M_T + y*_TILE + _TILE/2.f - lb.height/2.f - lb.top);
        _win.draw(t);
    }
    // Spaltenbuchstaben unten
    for(int x=0; x<7; ++x) {
        char c = 'A' + x;
        sf::Text t(std::string(1,c), _font, 18);
        t.setFillColor(sf::Color::Black);
        auto lb = t.getLocalBounds();
        t.setPosition(_M_L + x*_TILE + _TILE/2.f - lb.width/2.f - lb.left,
                      _M_T + 7*_TILE + 5.f);
        _win.draw(t);
    }

    // 3) Highlight legal moves (gefüllt / Ring)
    if (_dragging) {
        int us   = int(_side);
        int them = 1 - us;
        for (auto &m : _legalMoves) {
            // Bildschirm‐Koordinaten der Zelle
            sf::Vector2f cellPos = {
                _M_L + (m.to % 7)*_TILE,
                _M_T + (6 - m.to/7)*_TILE
            };

            bool isGuardCapture = _board.hasGuard((Color)them, m.to);
            bool isStackCapture = _board.hasStack((Color)them, m.to);
            bool isOwnStack     = (m.splitCount>0) && _board.hasStack((Color)us, m.to);

            if (isGuardCapture) {
                // volles Feld grün für Guard‐Capture
                sf::RectangleShape highlight({_TILE, _TILE});
                highlight.setPosition(cellPos);
                highlight.setFillColor({0,255,0,100});
                _win.draw(highlight);
            }
            else {
                // ansonsten wie gehabt Kreis‐Highlight
                sf::CircleShape h(_TILE/2.f - 4.f);
                h.setOrigin(h.getRadius(), h.getRadius());
                h.setPosition(
                    cellPos.x + _TILE/2.f,
                    cellPos.y + _TILE/2.f
                );

                if (isStackCapture || isOwnStack) {
                    // Ring für Stack‐Capture oder Same‐Color‐Stack
                    h.setFillColor(sf::Color::Transparent);
                    h.setOutlineColor({0,255,0,100});
                    h.setOutlineThickness(4.f);
                } else {
                    // gefüllter Kreis für leere Ziele / Guard‐Zug
                    h.setFillColor({0,255,0,100});
                    h.setOutlineThickness(0);
                }
                _win.draw(h);
            }
        }
    }

    // 4) Figuren zeichnen: Guards als Quadrat, Stacks als Kreis—jeweils mit schwarzer Kontur
    for(int sq=0; sq<49; ++sq) {
        bool drawPiece = false;
        sf::Color col;
        bool isGuard  = _board.hasGuard(Color::Red,   sq) || _board.hasGuard(Color::Blue, sq);
        bool isStack  = _board.hasStack(Color::Red,   sq) || _board.hasStack(Color::Blue, sq);
        if (isGuard || isStack) {
            drawPiece = true;
            // Farbe ermitteln
            if (_board.hasGuard(Color::Red, sq)   || _board.hasStack(Color::Red, sq))
                col = sf::Color::Red;
            else
                col = sf::Color::Blue;
        }
        if (!drawPiece) continue;

        auto pos = sqToPos(sq);
        if (isGuard) {
            // Wächter quadratisch
            sf::RectangleShape s({_TILE-10.f, _TILE-10.f});
            s.setOrigin(s.getSize().x/2.f, s.getSize().y/2.f);
            s.setPosition(pos);
            s.setFillColor(col);
            s.setOutlineColor(sf::Color::Black);
            s.setOutlineThickness(2.f);
            _win.draw(s);
        } else {
            // Stapel als Kreis mit Rand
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
                txt.setPosition(pos.x - lb2.width/2.f  - lb2.left,
                                pos.y - lb2.height/2.f - lb2.top);
                _win.draw(txt);
            }
        }
    }

    // 5) Drag-Shape ganz oben drauf
    if (_dragging) {
        _win.draw(_dragShape);
    }

    // 6) UI: TextField und Buttons
    _fenField.draw(_win);
    _win.draw(_loadBtn);    _win.draw(_loadLabel);
    _win.draw(_newGameBtn); _win.draw(_newGameLabel);
    _win.draw(_backBtn);    _win.draw(_backLabel);

    _win.display();
}
