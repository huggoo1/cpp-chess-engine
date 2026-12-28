#pragma once
#include <string>
#include <algorithm>
#include "../engine/Board.h"

constexpr int MATE = 1e8;
constexpr int STALEMTATE = 0;
constexpr int INF = 1e9;
constexpr int DEPTH = 6;


enum class TTFlag : uint8_t {NONE=0, UPPERBOUND, LOWERBOUND, EXACT};
struct TTEntry{
    uint64_t key = 0;
    int score = 0;
    int16_t depth = -1;
    TTFlag flag = TTFlag::NONE;
    char move[6] = "";
};

class Bot {

private:
    int evaluate(const Board& board) const;
    int minimax(Board& board, int depth, int alpha, int beta, bool isMaximizing) const;
    int getPieceSquareValue(char pieceId, int row, int col) const;
    void orderMoves(const Board& board, std::vector<std::string>& moves, const char* ttMove = nullptr) const;

    static constexpr size_t TT_SIZE = 1 << 20; // 1.048.576 entradas (~16 MB)
    static constexpr uint64_t TT_MASK = TT_SIZE - 1;
    mutable std::vector<TTEntry> tt_;

public:
    std::string getMove(Board& board) const;
    Bot() : tt_(TT_SIZE){}

};
