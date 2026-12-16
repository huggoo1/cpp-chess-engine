#include "Game.h"
#include <iostream>

Game::Game(std::unique_ptr<Player> w, std::unique_ptr<Player> b) : whitePlayer_(std::move(w)), blackPlayer_(std::move(b)){}

void Game::run() {
	while (true) {
		board_.printBoard();
		Player* player = (board_.getTurn() == Color::White)? whitePlayer_.get() : blackPlayer_.get();

		std::string move = player->getMove(board_);

		if (move == "quit") 
			break;

		if (!board_.movePiece(move.c_str())) {
			std::cout << "Invalid movement, keep trying.\n";
		}
	}
}