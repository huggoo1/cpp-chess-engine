#pragma once
#include "Piece.h"
#include "../Color.h"
#include <vector>
#include <utility>

class Pawn : public Piece {
public:
    Pawn (Color c);
    ~Pawn() override = default;
    std::vector<std::pair<int,int>> getMoves(int r, int c, const Board& board) const override;
    char getId() const override;

private: 
    int dir_ ;    
};