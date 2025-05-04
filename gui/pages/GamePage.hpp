// gui/pages/GamePage.hpp
#pragma once
#include <SFML/Graphics.hpp>
#include "../ui/TextField.hpp"
#include "../src/Board.hpp"
#include "../src/MoveGenerator.hpp"
#include <vector>
#include <string>

class GamePage {
public:
    GamePage(sf::RenderWindow& win, sf::Font& font,
             float tile, int marginLeft, int marginTop, int marginBottom);

    bool isActive() const { return _active; }
    void handleEvent(const sf::Event& ev);
    void update();
    void draw();

private:
    // Rendering
    sf::RenderWindow& _win;
    sf::Font&         _font;

    // Spiel-Logik
    Board             _board;
    Color             _side;
    bool              _active   = true;

    // Drag & Drop
    bool              _dragging   = false;
    int               _fromSq     = -1;
    sf::CircleShape   _dragShape;
    std::vector<Move> _legalMoves;
    sf::RectangleShape _dragRect;
    bool               _dragIsGuard = false;
    sf::Text            _dragText;

    int _dragMovedCount = 0;  // wie viele Steine aktuell gezogen würden
    int _dragHoverTo    = -1; // über welchem Zielfeld wir gerade hovern

    // Layout
    float _TILE;
    int   _M_L, _M_T, _M_B;

    // FEN-Input
    TextField         _fenField;
    std::string       _startFen;    // Merkt sich die Anfangs-FEN

    // Buttons
    sf::RectangleShape _loadBtn, _newGameBtn, _backBtn;
    sf::Text           _loadLabel, _newGameLabel, _backLabel;

    // Hilfsfunktionen für Drag & Drop
    int            pixelToSq(sf::Vector2i pix) const;
    sf::Vector2f   sqToPos(int sq) const;
    void           computeLegal(int from);
    bool           isLegal(int to) const;




    // Win‐Condition
    bool        _gameOver    = false;
    std::string _winMessage;
};
