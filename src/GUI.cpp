#include "GUI.h"
#include "Solver.h"
#include <iostream>

static bool loadTex(sf::Texture& t, const std::string& path){
    if(!t.loadFromFile(path)){ std::cerr << "Failed to load: " << path << "\n"; return false; }
    return true;
}

GUI::GUI()
: window_(sf::VideoMode(1000, 780), "Sudoku - SFML", sf::Style::Close)
{
    if(!font_.loadFromFile("assets/font.ttf")){
        std::cerr << "Missing assets/font.ttf (place a .ttf named font.ttf)\n";
    }

    loadTex(btnRandom.normal, "assets/random_normal.png");
    loadTex(btnRandom.hover,  "assets/random_hover.png");
    btnRandom.sprite.setTexture(btnRandom.normal);
    btnRandom.sprite.setPosition(780, 80);
    btnRandom.box = btnRandom.sprite.getGlobalBounds();

    loadTex(btnHint.normal, "assets/hint_normal.png");
    loadTex(btnHint.hover,  "assets/hint_hover.png");
    btnHint.sprite.setTexture(btnHint.normal);
    btnHint.sprite.setPosition(780, 170);
    btnHint.box = btnHint.sprite.getGlobalBounds();

    loadTex(btnSolve.normal, "assets/solve_normal.png");
    loadTex(btnSolve.hover,  "assets/solve_hover.png");
    btnSolve.sprite.setTexture(btnSolve.normal);
    btnSolve.sprite.setPosition(780, 260);
    btnSolve.box = btnSolve.sprite.getGlobalBounds();

    loadTex(btnReset.normal, "assets/reset_normal.png");
    loadTex(btnReset.hover,  "assets/reset_hover.png");
    btnReset.sprite.setTexture(btnReset.normal);
    btnReset.sprite.setPosition(780, 350);
    btnReset.box = btnReset.sprite.getGlobalBounds();

    board_.clear();
}

void GUI::run(){
    while(window_.isOpen()){
        processEvents();
        update();
        render();
    }
}

void GUI::processEvents(){
    sf::Event e;
    while(window_.pollEvent(e)){
        if(e.type == sf::Event::Closed) window_.close();
        else if(e.type == sf::Event::MouseMoved){
            auto m = sf::Mouse::getPosition(window_);
            btnRandom.sprite.setTexture(btnRandom.box.contains((float)m.x,(float)m.y) ? btnRandom.hover : btnRandom.normal);
            btnHint.sprite.setTexture(  btnHint.box.contains((float)m.x,(float)m.y)   ? btnHint.hover   : btnHint.normal);
            btnSolve.sprite.setTexture( btnSolve.box.contains((float)m.x,(float)m.y) ? btnSolve.hover  : btnSolve.normal);
            btnReset.sprite.setTexture( btnReset.box.contains((float)m.x,(float)m.y) ? btnReset.hover  : btnReset.normal);
        }
        else if(e.type == sf::Event::MouseButtonPressed){
            handleMouseClick(e.mouseButton.x, e.mouseButton.y);
        }
        else if(e.type == sf::Event::KeyPressed){
            handleKey(e.key);
        }
        else if(e.type == sf::Event::TextEntered){
            handleText(e.text);
        }
    }
}

void GUI::handleMouseClick(float x,float y){
    const float left = 40, top = 40, cell = 64;
    if (x >= left && x < left + 9*cell && y >= top && y < top + 9*cell){
        selC_ = int((x - left)/cell);
        selR_ = int((y - top)/cell);
        return;
    }

    sf::Vector2f p(x,y);
    if (btnRandom.box.contains(p)) loadRandom();
    else if (btnHint.box.contains(p)) applyHint();
    else if (btnSolve.box.contains(p)) solveBoard();
    else if (btnReset.box.contains(p)) resetBoard();
}

void GUI::handleKey(sf::Event::KeyEvent key){
    if (key.code == sf::Keyboard::Up)    selR_ = (selR_ + 8) % 9;
    if (key.code == sf::Keyboard::Down)  selR_ = (selR_ + 1) % 9;
    if (key.code == sf::Keyboard::Left)  selC_ = (selC_ + 8) % 9;
    if (key.code == sf::Keyboard::Right) selC_ = (selC_ + 1) % 9;
    if (key.code == sf::Keyboard::BackSpace || key.code == sf::Keyboard::Delete) board_.set(selR_, selC_, 0);

    if (key.code == sf::Keyboard::R) loadRandom();
    if (key.code == sf::Keyboard::H) applyHint();
    if (key.code == sf::Keyboard::S) solveBoard();
    if (key.code == sf::Keyboard::X) resetBoard();
}

void GUI::handleText(sf::Event::TextEvent text){
    if (text.unicode >= '1' && text.unicode <= '9'){
        int v = int(text.unicode - '0');
        if (!board_.set(selR_, selC_, v)) showMessage("Invalid move", 1.0f);
    }
    if (text.unicode == '0'){ board_.set(selR_, selC_, 0); }
}

void GUI::loadRandom(){
    auto bank = Board::puzzleBank();
    static std::size_t idx = 0;
    idx = (idx + 1) % bank.size(); // cycle through puzzles

    if (!board_.loadPreset(bank[idx])){
        showMessage("Puzzle invalid", 1.6f);
        playingRandom_ = false; haveSolution_ = false;
        return;
    }
    auto sol = Solver::solve(board_.getGrid());
    if (!sol){
        showMessage("Puzzle unsolvable", 1.6f);
        playingRandom_ = false; haveSolution_ = false;
        return;
    }
    solution_ = *sol;
    haveSolution_ = true;
    playingRandom_ = true;
    showMessage("Random puzzle loaded", 1.0f);
}

void GUI::applyHint(){
    if (!haveSolution_) { showMessage("No solution yet", 1.0f); return; }
    if (!board_.isEmpty(selR_, selC_)) { showMessage("Cell already filled", 1.0f); return; }
    int v = solution_[selR_][selC_];
    board_.set(selR_, selC_, v);
    showMessage("Hint placed", 0.8f);
}

void GUI::solveBoard(){
    auto sol = Solver::solve(board_.getGrid());
    if (!sol) { showMessage("Unsolvable!", 1.6f); return; }
    board_.setGrid(*sol);
    solution_ = *sol;
    haveSolution_ = true;
    playingRandom_ = false;
    showMessage("Solved", 1.0f);
}

void GUI::resetBoard(){
    board_.resetToOriginal();
    haveSolution_ = false;
    playingRandom_ = false;
    showMessage("Reset", 0.8f);
}

void GUI::showMessage(const std::string& msg,float seconds){
    message_ = msg; msgSeconds_ = seconds; msgClock_.restart();
}

void GUI::update(){
    if (!message_.empty() && msgClock_.getElapsedTime().asSeconds() > msgSeconds_) message_.clear();
}

void GUI::render(){
    window_.clear(sf::Color(245,243,238)); // warm bg
    drawGrid(window_);
    drawButtons(window_);
    drawMessage(window_);
    window_.display();
}

void GUI::drawGrid(sf::RenderWindow& win){
    const float left = 40, top = 40, cell = 64;

    // Board background
    sf::RectangleShape bg(sf::Vector2f(9*cell + 8, 9*cell + 8));
    bg.setPosition(left - 4, top - 4);
    bg.setFillColor(sf::Color(250,250,250));
    win.draw(bg);

    // Cells + numbers
    for(int r=0;r<9;++r){
        for(int c=0;c<9;++c){
            sf::RectangleShape rect(sf::Vector2f(cell-2, cell-2));
            rect.setPosition(left + c*cell + 1, top + r*cell + 1);
            rect.setFillColor(sf::Color::White);

            // selection
            if (r==selR_ && c==selC_) rect.setFillColor(sf::Color(200,220,255));

            // correctness feedback for random mode
            if (playingRandom_ && haveSolution_){
                int cur = board_.get(r,c);
                if (cur != 0){
                    if (cur == solution_[r][c]) rect.setFillColor(sf::Color(200,255,200));
                    else                       rect.setFillColor(sf::Color(255,200,200));
                }
            }

            // outline thicker for original clues
            if (board_.originalClues()[r][c] != 0){
                rect.setOutlineThickness(2);
                rect.setOutlineColor(sf::Color(40,90,180));
            }else{
                rect.setOutlineThickness(0);
            }

            win.draw(rect);

            int v = board_.get(r,c);
            if (v != 0){
                sf::Text txt(std::to_string(v), font_, 28);
                if (board_.originalClues()[r][c] != 0){
                    txt.setStyle(sf::Text::Bold);
                    txt.setFillColor(sf::Color(20,30,90));
                } else {
                    txt.setFillColor(sf::Color(70,70,70));
                }
                txt.setPosition(left + c*cell + 20, top + r*cell + 12);
                win.draw(txt);
            }
        }
    }

    // Grid lines (thin + thick 3x3)
    for(int i=0;i<=9;++i){
        sf::Color col = (i%3==0) ? sf::Color::Black : sf::Color(160,160,160);
        float thick = (i%3==0) ? 3.f : 1.f;

        sf::RectangleShape v(sf::Vector2f(thick, 9*cell + 4));
        v.setPosition(left + i*cell - thick/2, top - 2);
        v.setFillColor(col);
        win.draw(v);

        sf::RectangleShape h(sf::Vector2f(9*cell + 4, thick));
        h.setPosition(left - 2, top + i*cell - thick/2);
        h.setFillColor(col);
        win.draw(h);
    }
}

void GUI::drawButtons(sf::RenderWindow& win){
    win.draw(btnRandom.sprite);
    win.draw(btnHint.sprite);
    win.draw(btnSolve.sprite);
    win.draw(btnReset.sprite);

    auto label = [&](const char* s, float x, float y){
        sf::Text t(s, font_, 14); t.setFillColor(sf::Color::Black); t.setPosition(x,y); win.draw(t);
    };
    label("Random (R)", 780, 140);
    label("Hint (H)",   780, 230);
    label("Solve (S)",  780, 320);
    label("Reset (X)",  780, 410);
}

void GUI::drawMessage(sf::RenderWindow& win){
    if (message_.empty()) return;
    sf::RectangleShape bar(sf::Vector2f(900, 36));
    bar.setPosition(40, 700);
    bar.setFillColor(sf::Color(40,40,40,220));
    win.draw(bar);

    sf::Text t(message_, font_, 20);
    t.setFillColor(sf::Color::White);
    t.setPosition(50, 705);
    win.draw(t);
}
