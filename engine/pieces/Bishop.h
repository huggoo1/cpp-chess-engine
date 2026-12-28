#pragma once

#include "Piece.h"
#include "../PieceColor.h"
#include <vector>
#include <utility>

class Bishop : public Piece {
public:
	Bishop (PieceColor c);
	~Bishop() override = default;  

	std::vector<std::pair<int, int>> getMoves(int r, int c, const Board& board) const override;
	char getId() const override;

	std::unique_ptr<Piece> clone() const override {
    return std::make_unique<Bishop>(*this);
	}

	uint8_t getZobristId() const override {
		return (color_ == PieceColor::White)? base+6 : base;
	}

private:
	char id_;
	uint8_t base;
};
