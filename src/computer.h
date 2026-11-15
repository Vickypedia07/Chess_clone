#pragma once
#include "board.h"
#include "move.h"


int evaluate(const Board& b);

Move bestMove(const Board& b, int depth);

class ComputerPlayer{
public:
    explicit ComputerPlayer(int depth = 3) : depth_(depth){}
    void setDepth(int depth){depth_ = depth;}
    int depth() const{return depth_;}
    Move chooseMove(const Board& b) const{return bestMove(b,depth_);}

private:
    int depth_;
};