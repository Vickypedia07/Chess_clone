#include "ui.h"
#include "movegen.h"
#include "game.h"
#include "computer.h"

#include <SFML/Graphics.hpp>

#include <string>
#include <optional>
#include <iostream>
#include <chrono>

namespace{

const int SQUARE = 80;
const unsigned BOARD_PX = 8*SQUARE;
const unsigned STATUS_H = 40;

const sf::Color LIGHT_SQ(240, 217, 181);
const sf::Color DARK_SQ(181, 136, 99);

const char32_t* glyphFor(PieceType t){
    switch(t){
        case PieceType::King : return U"\u265A";
        case PieceType::Queen : return U"\u265B";
        case PieceType::Rook : return U"\u265C";
        case PieceType::Bishop : return U"\u265D";
        case PieceType::Knight : return U"\u265E";
        case PieceType::Pawn : return U"\u265F";
        default : return U"";
    }
}

void drawBoard(sf::RenderWindow& window, const Board& board, const sf::Font& font) {
    sf::RectangleShape square(sf::Vector2f(SQUARE, SQUARE));
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            square.setPosition({static_cast<float>(c * SQUARE), static_cast<float>(r * SQUARE)});
            square.setFillColor((r + c) % 2 == 0 ? LIGHT_SQ : DARK_SQ);
            window.draw(square);

            const Piece p = board.at(r, c);
            if (p.empty()) continue;
            sf::Text text(font, sf::String(glyphFor(p.type)), 56);
            const bool white = p.color == Color::White;
            text.setFillColor(white ? sf::Color::White : sf::Color::Black);
            text.setOutlineColor(white ? sf::Color::Black : sf::Color::White);
            text.setOutlineThickness(1.5f);
            const sf::FloatRect b = text.getLocalBounds();           // centre the symbol in its square
            text.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
            text.setPosition({c * SQUARE + SQUARE / 2.f, r * SQUARE + SQUARE / 2.f});
            window.draw(text);
        }
    }
}

void highlight(sf::RenderWindow& window, int idx, sf::Color color){
    sf::RectangleShape r(sf::Vector2f(SQUARE, SQUARE));
    r.setPosition({static_cast<float>((idx%8)*SQUARE), static_cast<float>((idx/8)*SQUARE)});
    r.setFillColor(color);
    window.draw(r);
}

void dot(sf::RenderWindow& window, int idx){
    sf::CircleShape c(SQUARE/6.f);
    c.setFillColor(sf::Color(0,0,0,90));
    c.setOrigin({SQUARE/6.f,SQUARE/6.f});
    c.setPosition({(idx%8)*SQUARE + SQUARE/2.f,(idx/8)*SQUARE + SQUARE/2.f});
    window.draw(c);
}

void drawStatus(sf::RenderWindow& window, const sf::Font& font, const std::string& message) {
    sf::RectangleShape bar(sf::Vector2f(BOARD_PX, STATUS_H));
    bar.setPosition({0.f, static_cast<float>(BOARD_PX)});
    bar.setFillColor(sf::Color(40, 40, 40));
    window.draw(bar);

    sf::Text text(font, message, 22);
    text.setFillColor(sf::Color::White);
    text.setPosition({10.f, static_cast<float>(BOARD_PX) + 8.f});
    window.draw(text);
}

}

void runChess(Board board) {
    const Board start = board;
    Game game(start);
    ComputerPlayer computer(3);
    bool vsComputer = true;  //computer plays black pieces

    sf::RenderWindow window(sf::VideoMode({BOARD_PX, BOARD_PX + STATUS_H}), "CHESS");
    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.openFromFile("C:/Windows/Fonts/seguisym.ttf")) {
        std::cerr << "Could not load font\n";
        return;
    }

    auto updateTitle = [&](){
        std::string t ="CHESS - ";
        if(vsComputer) t += "vs computer, level " + std::to_string(computer.depth()-1) + " (M: two players, 1-3: level, R: restart)";

        else
            t += "two players (M: vs computer, R: restart)";
        window.setTitle(t);
    };
    updateTitle();

    std::optional<int> selected;

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::R) {
                    game = Game(start);  // restart
                    selected.reset();
                }else if(key->code == sf::Keyboard::Key::M){
                    vsComputer = !vsComputer;
                }else if(key->code == sf::Keyboard::Key::Num1){
                    computer.setDepth(2);
                }else if(key->code == sf::Keyboard::Key::Num2){
                    computer.setDepth(3);
                }else if(key->code == sf::Keyboard::Key::Num3){
                    computer.setDepth(4);
                }
                updateTitle();
            } else if (const auto* click = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (click->button != sf::Mouse::Button::Left) continue;
                if (game.status() != GameStatus::InProgress) continue;
                if(vsComputer && game.turn() == Color::Black) continue; // computer's turn
                const int col = click->position.x / SQUARE;
                const int row = click->position.y / SQUARE;
                if (row < 0 || row > 7 || col < 0 || col > 7) continue;
                const int idx = row * 8 + col;
                const Piece clicked = game.board().squares[idx];

                if (!clicked.empty() && clicked.color == game.turn()) {
                    selected = idx;
                } else if (selected) {
                    game.tryMove(*selected, idx);
                    selected.reset();
                }
            }
        }

        const bool think = vsComputer && game.status() == GameStatus::InProgress && game.turn() == Color::Black;

        window.clear();
        drawBoard(window, game.board(), font);
        if (!game.history().empty()) {   // show the last move
            highlight(window, game.history().back().from, sf::Color(120, 200, 120, 110));
            highlight(window, game.history().back().to, sf::Color(120, 200, 120, 110));
        }
        if (game.inCheck()) {   // red square under the king in check
            for (int i = 0; i < 64; ++i) {
                const Piece p = game.board().squares[i];
                if (p.type == PieceType::King && p.color == game.turn())
                    highlight(window, i, sf::Color(220, 50, 50, 150));
            }
        }
        if (selected) {
            highlight(window, *selected, sf::Color(255, 255, 0, 120));
            for (const Move& m : game.legalMoves())
                if (m.from == *selected) dot(window, m.to);
        }
        drawStatus(window, font,think ? "Computer is thinking..." : game.statusMessage());
        window.display();

        if(think){
            const auto t0 = std::chrono::steady_clock::now();
            const Move m = computer.chooseMove(game.board());
            const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-t0).count();
            game.tryMove(m.from,m.to,m.promotion == PieceType::None ? PieceType::Queen : m.promotion);
            selected.reset();
            std::cerr<<"Computer played "<<moveName(m) <<" (depth "<<computer.depth()<<", "<<ms<<" ms)\n";

        }
    }
}