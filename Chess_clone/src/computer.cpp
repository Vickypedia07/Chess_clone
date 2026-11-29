#include "computer.h"
#include "movegen.h"

#include <algorithm>
#include <random>
#include <vector>


namespace{
const int MATE = 100000;
const int INF = 1000000;

int pieceValue(PieceType t){
    switch(t){
        case PieceType::Pawn : return 100;
        case PieceType::Knight : return 320;
        case PieceType::Bishop : return 330;
        case PieceType::Rook : return 500;
        case PieceType::Queen : return 900;
        default : return 0;
    }
}



int centrality(int row, int col){
    const int dr = std::min(row,7-row);
    const int dc = std::min(col,7-col);

    return std::min(dr,dc);
}

int positionBonus(const Piece& p, int row, int col){
    switch(p.type){
        case PieceType::Pawn :{
            const int advance = (p.color == Color::White) ? 6-row : row-1;
            return (4*advance) + (3*centrality(row,col));
        }
        case PieceType::Knight : return 10*centrality(row,col);
        case PieceType::Bishop : return 5*centrality(row,col);
        default : return 0;
    }
}

//captures are prioritized on the basis of value. This helps in enhancing the alpha-beta pruning 
void orderMoves(const Board& b, std::vector<Move>& moves){
    auto key = [&b](const Move& m){
        int k = pieceValue(b.squares[m.to].type);
        if(m.promotion == PieceType::Queen) k+=800;
        return k;
    };
    std::stable_sort(moves.begin(), moves.end(),[&key](const Move& x, const Move& y) {return key(x)>key(y);});

}

int negamax(const Board& b, int depth, int alpha, int beta, int ply ){
    if(depth == 0) return evaluate(b);

    std::vector<Move> moves = generateLegal(b);
    if(moves.empty()) return inCheck(b,b.sideToMove) ? -MATE+ply : 0; //avoids checkmate for the side to move and stalemate
    if(b.halfmoveClock>=100) return 0; //fifty move limit exceeded

    orderMoves(b,moves);
    for(const Move& m : moves){
        const int score = -negamax(applyMove(b,m),depth-1,-beta,-alpha,ply+1);
        if(score >= beta) return beta; //no better score available beyond this point so prune other bracnhes
        if(score > alpha) alpha = score;
    }

    return alpha;
}

}

int evaluate(const Board& b){
    int score = 0;
    for(int i=0; i<64; ++i){
        const Piece p = b.squares[i];
        if(p.empty()) continue;
        const int value = pieceValue(p.type) + positionBonus(p,i/8,i%8); //value of the piece as well as postion of the current node
        score += (p.color == Color::White) ? value : -value; //+ve value for white pieces and -ve for black
    }
    return (b.sideToMove == Color::White) ? score : -score;
}

Move bestMove(const Board& b , int depth){
    std::vector<Move> moves = generateLegal(b);
    if(moves.empty()) return Move{}; //no more legal moves available
    
    static std::mt19937 rng{std::random_device{}()};
    std::shuffle(moves.begin(), moves.end(),rng); //shuffles the moves' order to avoid repeatition of identical moves 
    orderMoves(b,moves);

    Move best = moves.front();
    int alpha = -INF;
    for(const Move& m : moves){
        const int score = -negamax(applyMove(b,m),depth-1,-INF,-alpha,1);
        if(score>alpha){
            alpha = score;
            best = m; // stores which move gives the best score
        }
    }
    return best;
}