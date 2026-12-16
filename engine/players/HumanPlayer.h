#pragma once
#include "Player.h"
#include "../Color.h"

class HumanPlayer : public Player {
public: 
	explicit HumanPlayer(Color c);
	~HumanPlayer() override = default;

	std::string getMove(const Board& board) const override; 		
};