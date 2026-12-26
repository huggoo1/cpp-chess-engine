#pragma once
#include <string>
#include <algorithm>
#include "../engine/Board.h"

constexpr int MATE = 1e8;
constexpr int STALEMTATE = 0;
constexpr int INF = 1e9;
constexpr int DEPTH = 4;

class Bot {

private:
    int evaluate(const Board& board) const;
    int minimax(Board& board, int depth, int alpha, int beta, bool isMaximizing) const;
    int getPieceSquareValue(char pieceId, int row, int col) const;
    void orderMoves(const Board& board, std::vector<std::string>& moves) const;
public:
    std::string getMove(Board& board) const;

};
