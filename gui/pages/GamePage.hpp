#pragma once

#include <SFML/Graphics.hpp>
#include "../ui/TextField.hpp"
#include "../ui/Button.hpp"
#include "../../src/Board.hpp"
#include "../../src/MoveGenerator.hpp"

namespace pages {

// these used to be static in the .cpp — move them here:
constexpr int RED_GOAL_SQ  = 3;           // D1
constexpr int BLUE_GOAL_SQ = 6*7 + 3;     // D7

class GamePage {
public:
    GamePage(sf::RenderWindow& win, sf::Font& font, float tile, int mL, int mT, int mB);

    // ─── new public API ───────────────────────────────────────────────────────
    enum class Mode { HumanVsHuman, HumanVsAI, AIvsAI };
    void setMode(Mode m)        { _mode = m; }
    void reset();                // restore start‐position, clear win‐state
    Mode mode() const           { return _mode; }
    // ───────────────────────────────────────────────────────────────────────────

    bool isActive() const { return _active; }
    void handleEvent(const sf::Event& ev);
    void update();
    void draw();

private:
    // Window & layout
    sf::RenderWindow&   _win;
    sf::Font&           _font;
    float               _TILE;
    int                 _M_L, _M_T, _M_B;

    // Core game
    Board               _board;
    Color               _side;
    bool                _active = true;
    Mode                _mode   = Mode::HumanVsHuman;

    // UI widgets
    ui::TextField       _fenField;
    ui::Button          _loadBtn, _newGameBtn, _backBtn;
    sf::Text            _loadLabel, _newGameLabel, _backLabel;

    // Drag‑and‑drop
    bool                _dragging    = false;
    int                 _fromSq      = -1;
    sf::CircleShape     _dragShape;
    sf::RectangleShape  _dragRect;
    bool                _dragIsGuard = false;
    sf::Text            _dragText;
    int                 _dragHoverTo = -1;
    int                 _dragMovedCount = 0;

    // Move generation & win
    std::vector<Move>   _legalMoves;
    bool                _gameOver    = false;
    std::string         _winMessage;
    std::string         _startFen;

    // Helpers
    void computeLegal(int from);
    bool isLegal(int to) const;            // <<< add this
    int  pixelToSq(sf::Vector2i pix) const;
    sf::Vector2f sqToPos(int sq) const;
};

} // namespace pages
