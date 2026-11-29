#include <catch2/catch_test_macros.hpp>
#include <vector>

#include "computer.h"
#include "game.h"
#include "movegen.h"

namespace {
int sq(const char* name) { return (8 - (name[1] - '0')) * 8 + (name[0] - 'a'); }
}

TEST_CASE("the starting position is equal for both sides") {
    Board b = Board::startingPosition();
    CHECK(evaluate(b) == 0);
    b.sideToMove = Color::Black;
    CHECK(evaluate(b) == 0);
}

TEST_CASE("evaluation counts material from the side to move's point of view") {
    Board b = Board::fromFen("4k3/8/8/8/8/8/8/Q3K3 w - -");        // White has an extra queen
    CHECK(evaluate(b) == 900);
    b.sideToMove = Color::Black;
    CHECK(evaluate(b) == -900);
}

TEST_CASE("the computer takes a free queen") {
    Board b = Board::fromFen("4k3/8/8/3q4/8/8/8/3RK3 w - -");
    Move m = bestMove(b, 2);
    CHECK(m.from == sq("d1"));
    CHECK(m.to == sq("d5"));
}

TEST_CASE("the computer finds mate in one") {
    Board b = Board::fromFen("6k1/5ppp/8/8/8/8/8/R5K1 w - -");
    Move m = bestMove(b, 2);
    CHECK(m.from == sq("a1"));
    CHECK(m.to == sq("a8"));
}

TEST_CASE("the move returned is always legal") {
    Board b = Board::startingPosition();
    for (int depth = 1; depth <= 3; ++depth) {
        Move m = bestMove(b, depth);
        bool found = false;
        for (const Move& legal : generateLegal(b))
            if (legal.from == m.from && legal.to == m.to) found = true;
        CHECK(found);
    }
}

TEST_CASE("no legal move gives an empty move") {
    Board b = Board::fromFen("7k/5Q2/6K1/8/8/8/8/8 b - -");        // stalemate
    Move m = bestMove(b, 2);
    CHECK(m.from == 0);
    CHECK(m.to == 0);
}

TEST_CASE("two computers play only legal moves") {
    Game g;
    ComputerPlayer cp(2);
    for (int i = 0; i < 60 && g.status() == GameStatus::InProgress; ++i) {
        Move m = cp.chooseMove(g.board());
        REQUIRE(g.tryMove(m.from, m.to, m.promotion == PieceType::None ? PieceType::Queen : m.promotion));
    }
    SUCCEED();
}