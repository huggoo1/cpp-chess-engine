#pragma once

#include <vector>
#include <utility>
#include "../Color.h"

class Board;

class Piece 
{
public:
	Piece (Color c) : color_(c) {}
	
	virtual ~Piece() = default;
	
	Color getColor () const {
		return color_;
	}
	
	Color oppositeColor() const {
		return (color_ == Color::White)? Color::Black : Color::White; 
	}
	
	virtual std::vector<std::pair<int, int>> getMoves(int row, int col, const Board& board) const = 0;
	virtual char getId() const = 0;

protected: 	
	Color color_; 
	char id_;
};
