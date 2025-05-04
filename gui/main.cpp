// gui/main.cpp
#include <SFML/Graphics.hpp>
#include "GamePage.hpp"

enum class Mode { Start, PvP, Exit };

// einfacher Button…
struct Button {
    sf::RectangleShape box;
    sf::Text           label;
    bool contains(sf::Vector2f p) const {
        return box.getGlobalBounds().contains(p);
    }
};

static Button makeButton(const sf::Font& font,
                         const std::string& txt,
                         sf::Vector2f pos,
                         sf::Vector2f size)
{
    Button b;
    b.box.setPosition(pos);
    b.box.setSize(size - sf::Vector2f(4,4));
    b.box.setFillColor({180,180,180});
    b.box.setOutlineColor(sf::Color::Black);
    b.box.setOutlineThickness(2);
    b.label.setFont(font);
    b.label.setString(txt);
    b.label.setCharacterSize(20);
    auto lb = b.label.getLocalBounds();
    b.label.setPosition(
      pos.x + (size.x - lb.width)/2  - lb.left,
      pos.y + (size.y - lb.height)/2 - lb.top
    );
    return b;
}

int main(){
    // Layout‐Konstante
    const float TILE = 80.f;
    const int   M_L  = 60;
    const int   M_T  = 20;
    const int   M_B  = 140;   // erhöht damit Input weiter runter sitzt
    const unsigned W = M_L + int(7*TILE) + 500;
    const unsigned H = M_T + int(7*TILE) + M_B;

    // Fenster ohne Resize
    sf::RenderWindow window(
      {W,H},"Guard & Towers",
      sf::Style::Titlebar | sf::Style::Close
    );
    window.setFramerateLimit(60);
    // fixe View, damit selbst bei Resize (falls doch) nichts skaliert
    window.setView(sf::View({0,0,float(W),float(H)}));

    sf::Font font;
    if(!font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"))
        return 1;

    // Start‐Menu Buttons
    std::vector<Button> startBtns;
    startBtns.push_back(
      makeButton(font,"Spieler vs Spieler",{W/2-150,M_T+100},{300,50})
    );
    startBtns.push_back(
      makeButton(font,"Beenden",{W/2-150,M_T+180},{300,50})
    );

    Mode mode = Mode::Start;

    while(window.isOpen()){
        sf::Event ev;
        while(window.pollEvent(ev)){
            if(ev.type==sf::Event::Closed)
                window.close();

            if(ev.type==sf::Event::Resized){
                // View wieder zurücksetzen
                window.setView(sf::View({0,0,float(W),float(H)}));
            }

            if(mode==Mode::Start && ev.type==sf::Event::MouseButtonPressed){
                auto p = window.mapPixelToCoords({ev.mouseButton.x,ev.mouseButton.y});
                if(startBtns[0].contains(p)) mode = Mode::PvP;
                if(startBtns[1].contains(p)) window.close();
            }
        }

        window.clear({200,200,200});

        if(mode==Mode::Start){
            sf::Text title("Guard & Towers",font,40);
            auto tb = title.getLocalBounds();
            title.setPosition((W-tb.width)/2 - tb.left, M_T);
            window.draw(title);
            for(auto &b:startBtns){
                window.draw(b.box);
                window.draw(b.label);
            }
        }
        else if(mode==Mode::PvP){
            GamePage page(window,font,TILE,M_L,M_T,M_B);
            while(window.isOpen() && page.isActive()){
                sf::Event e;
                while(window.pollEvent(e)){
                    if(e.type==sf::Event::Closed)
                        window.close();
                    if(e.type==sf::Event::Resized)
                        window.setView(sf::View({0,0,float(W),float(H)}));
                    page.handleEvent(e);
                }
                page.update();
                window.clear({200,200,200});
                page.draw();
                window.display();
            }
            mode = Mode::Start;  // zurück
        }

        window.display();
    }

    return 0;
}
