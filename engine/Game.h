#pragma once
#include "Board.h"
#include "players/Player.h"
#include <memory>

class Game {

public:

	Game(std::unique_ptr<Player> w, std::unique_ptr<Player> b);
	~Game() = default;

	void run();

private: 
	Board board_;
	std::unique_ptr<Player> whitePlayer_; 
	std::unique_ptr<Player> blackPlayer_; 

};