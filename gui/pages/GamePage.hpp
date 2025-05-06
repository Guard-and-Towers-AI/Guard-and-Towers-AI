#pragma once

#include <SFML/Graphics.hpp>
#include "../ui/TextField.hpp"
#include "../ui/Button.hpp"
#include "../../src/Board.hpp"
#include "../../src/MoveGenerator.hpp"
#include "../src/ai/AI.hpp"
#include <random>
#include <memory>

namespace pages {

// these used to be static in the .cpp — move them here:
constexpr int RED_GOAL_SQ  = 3;           // D1
constexpr int BLUE_GOAL_SQ = 6*7 + 3;     // D7


class GamePage {
    using AIptr = std::unique_ptr<ai::AI>;

public:
    GamePage(sf::RenderWindow& win, sf::Font& font, float tile, int mL, int mT, int mB);

    struct HistoryEntry {
        Move    move;
        std::string fen;
        ::Color mover;
        HistoryEntry() = default;
        HistoryEntry(const Move& m, const std::string& f, ::Color c)
        : move(m), fen(f), mover(c) {}
    };

    // in GamePage.hpp (inside class GamePage)
    static constexpr float      PANEL_WIDTH    = 300.f; // total width of the right panel
    static constexpr float      LINE_H         = 20.f;  // height of one history entry

    static constexpr float TOP_BAR_H        = 30.f;   // space for mode‐text  
    static constexpr float PANEL_PADDING    = 20.f;   // left/right padding of panel  
    static constexpr float HISTORY_PADDING  = 5.f;    // inner padding in history panel  
    static constexpr float HISTORY_LINE_H   = 20.f;   // height per entry  
    static constexpr float HISTORY_PANEL_X_OFFSET = 0.f; // we’ll add PANEL_PADDING later  
    


    enum class Mode { HumanVsHuman, HumanVsAI, AIVsAI};
    void setMode(Mode m) {
        _mode = m;

        if (m == Mode::HumanVsHuman) {
            _modeLabel.setString("Modus: Spieler vs. Spieler");
        } else if (m == Mode::HumanVsAI) {
            _modeLabel.setString("Modus: Spieler vs. KI");
        } else if (m == Mode::AIVsAI) {
            _modeLabel.setString("Modus: KI vs. KI");
        }

       _modeLabel.setFillColor(sf::Color::Black);
        _modeLabel.setCharacterSize(20);

        // 3) compute its final position (centered in the panel’s top bar)
        float panelX = _M_L + 7*_TILE + 20.f;
        float panelY = _M_T;
        auto tb = _modeLabel.getLocalBounds();
        float x = panelX + (PANEL_WIDTH - tb.width)/2.f - tb.left;
        float y = panelY + (TOP_BAR_H - tb.height)/2.f - tb.top;
        _modeLabel.setPosition(x, y);
    }
    void setHumanIsRed(bool humanRed) { _humanIsRed = humanRed; }
    bool humanIsRed() const           { return _humanIsRed; }
    void reset();                // restore start‐position, clear win‐state
    Mode mode() const           { return _mode; }
    // ───────────────────────────────────────────────────────────────────────────

    void setAIModel(std::unique_ptr<ai::AI> ai) {
        _ai = std::move(ai);
    }
    
    bool isActive() const { return _active; }
    void handleEvent(const sf::Event& ev);
    void update();
    void draw();

    void swapSides();            // tauscht _side und deine beiden AI-Zeiger
    void setRedAI(std::unique_ptr<ai::AI>);
    void setBlueAI(std::unique_ptr<ai::AI>);

private:

    std::vector<HistoryEntry> _history;
    int                      _selectedHistoryIndex = 0;  // aktuell angeklickte Position
    bool                     _branchPruned          = false; // wurde schon per Mensch-Zug gekürzt?

    float _historyScrollOffset = 0.f;

    // Window & layout
    sf::RenderWindow&   _win;
    sf::Font&           _font;
    float               _TILE;
    int                 _M_L, _M_T, _M_B;
    sf::Text _modeLabel;

    // Core game
    Board               _board;
    Color               _side;
    bool                _active = true;
    Mode                _mode   = Mode::HumanVsHuman;
    void runAIMove();
    std::unique_ptr<ai::AI> _ai;
    std::unique_ptr<ai::AI> _redAI;
    std::unique_ptr<ai::AI> _blueAI;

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
    bool _humanIsRed = true;

    // Helpers
    void computeLegal(int from);
    bool isLegal(int to) const;            // <<< add this
    int  pixelToSq(sf::Vector2i pix) const;
    sf::Vector2f sqToPos(int sq) const;
};

} // namespace pages
