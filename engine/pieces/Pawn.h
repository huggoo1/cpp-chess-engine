#pragma once
#include "Piece.h"
#include "../PieceColor.h"
#include <vector>
#include <utility>

class Pawn : public Piece {
public:
    Pawn (PieceColor c);
    ~Pawn() override = default;
    std::vector<std::pair<int,int>> getMoves(int r, int c, const Board& board) const override;
    char getId() const override;

    std::unique_ptr<Piece> clone() const override {
    return std::make_unique<Pawn>(*this);
}

private: 
    int dir_ ;    
};
