#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Window/Clipboard.hpp>
#include <vector>

/// Einfache Text-Box mit Caret, Selektion, Undo, Copy/Paste, Doppelklick‐Markierung
class TextField {
public:
    TextField(const sf::Font& font, unsigned charSize);

    /// Größe und Position der Box setzen
    void setPosition(sf::Vector2f pos);
    void setSize(sf::Vector2f size);

    /// aktuellen Text (z.B. FEN) setzen/lesen
    void setString(const std::string& s);
    std::string getString() const;

    /// Event-Handling, Update (Blink) und Draw mitgeben
    void handleEvent(const sf::Event& ev, const sf::RenderWindow& win);
    void update();
    void draw(sf::RenderTarget& rt) const;

private:
    // grafische Elemente
    sf::RectangleShape _box;
    sf::Text           _text;
    sf::RectangleShape _caret;

    // Status
    bool               _active    = false;
    std::size_t        _caretPos  = 0;
    std::size_t        _selStart  = 0;
    std::size_t        _selEnd    = 0;
    bool               _selecting = false;
    bool               _showCaret = true;

    // Undo-History
    std::vector<std::string> _history;

    // Doppel-Klick
    sf::Clock          _clickClock;
    int                _clickCount = 0;

    // Hilfen
    float caretPixelX(std::size_t pos) const;
    void  saveHistory();
};
