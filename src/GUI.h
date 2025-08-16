#pragma once
#include "Board.h"
#include <SFML/Graphics.hpp>
#include <string>

class GUI {
public:
    GUI();
    void run();

private:
    void processEvents();
    void update();
    void render();

    // actions
    void loadRandom();
    void applyHint();
    void solveBoard();
    void resetBoard();

    // input
    void handleMouseClick(float x,float y);
    void handleKey(sf::Event::KeyEvent key);
    void handleText(sf::Event::TextEvent text);

    // drawing
    void drawGrid(sf::RenderWindow& win);
    void drawButtons(sf::RenderWindow& win);
    void drawMessage(sf::RenderWindow& win);
    void showMessage(const std::string& msg,float seconds=2.0f);

    // window + assets
    sf::RenderWindow window_;
    sf::Font font_;

    struct Button { sf::Texture normal, hover; sf::Sprite sprite; sf::FloatRect box; };
    Button btnRandom, btnHint, btnSolve, btnReset;

    // game state
    Board board_;
    Board::Grid solution_{};
    bool haveSolution_ = false;
    bool playingRandom_ = false;
    int selR_ = 0, selC_ = 0;

    // message
    std::string message_;
    float msgSeconds_ = 0.f;
    sf::Clock msgClock_;
};
