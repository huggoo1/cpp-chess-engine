#pragma once

#include <memory>
#include <vector>
#include <utility>
#include "../PieceColor.h"
class Board;

class Piece 
{
public:
	Piece (PieceColor c) : color_(c) {}
	
	virtual ~Piece() = default;
	virtual std::unique_ptr<Piece> clone() const = 0;
	
	PieceColor getColor () const {
		return color_;
	}
	
	PieceColor oppositeColor() const {
		return (color_ == PieceColor::White)? PieceColor::Black : PieceColor::White;
	}
	
	virtual std::vector<std::pair<int, int>> getMoves(int row, int col, const Board& board) const = 0;
	virtual char getId() const = 0;
	virtual uint8_t getZobristId() const = 0;

protected: 	
	PieceColor color_;
	char id_;
};
