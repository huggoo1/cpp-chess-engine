#pragma once
#include "../Color.h"
#include <string>

class Board;

class Player {
protected:
	Color color_;

public:
	explicit Player (Color c) : color_(c) {}
	virtual ~Player() = default;

	Color getColor() const { 
		return color_;
	}

	virtual std::string getMove(const Board& board) const = 0 ;
};