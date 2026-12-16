#pragma once

#include "Piece.h"
#include "../Color.h"
#include <vector>
#include <utility>

class Knight : public Piece {
public:
	Knight (Color c);
	~Knight() override = default;  

	std::vector<std::pair<int, int>> getMoves(int r, int c, const Board& board) const override;
	char getId() const override;

private:
	char id_;
};