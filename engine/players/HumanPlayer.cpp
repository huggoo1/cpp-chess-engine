#include "HumanPlayer.h"
#include "../Board.h"
#include <iostream>

HumanPlayer::HumanPlayer(Color c) : Player(c) {}

std::string HumanPlayer::getMove(const Board& board) const {
	std::string move;
	std::cout << ((color_ == Color::White)? "[White] " : "[Black] "); 
	if (!(std::cin >> move)) {
		return "quit";
	}

	return move;
}