#include "engine/Game.h"
#include "engine/players/HumanPlayer.h"

int main() {
	auto white = std::make_unique<HumanPlayer>(Color::White);
	auto black = std::make_unique<HumanPlayer>(Color::Black);
	Game game(std::move(white), std::move(black));
	game.run();
}