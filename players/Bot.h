#pragma once
#include <string>
#include <algorithm>
#include <unordered_map>
#include "../engine/Board.h"

constexpr int MATE = 1e8;
constexpr int STALEMTATE = 0;
constexpr int INF = 1e9;
constexpr int DEPTH = 5;


enum class TTFlag {UPPERBOUND, LOWERBOUND, EXACT};
struct TTEntry{
    int score;
    int depth;
    TTFlag flag;
};

class Bot {

private:
    int evaluate(const Board& board) const;
    int minimax(Board& board, int depth, int alpha, int beta, bool isMaximizing) const;
    int getPieceSquareValue(char pieceId, int row, int col) const;
    void orderMoves(const Board& board, std::vector<std::string>& moves) const;

    mutable std::unordered_map<std::string, TTEntry> tt_;

public:
    std::string getMove(Board& board) const;

};
