#pragma once

#include "Piece.h"
#include "../PieceColor.h"
#include <vector>
#include <utility>

class Queen : public Piece {
public:
	Queen (PieceColor c);
	~Queen() override = default;  

	std::vector<std::pair<int, int>> getMoves(int r, int c, const Board& board) const override;
	char getId() const override;

	std::unique_ptr<Piece> clone() const override {
    return std::make_unique<Queen>(*this);
}

private:
	char id_;
};
