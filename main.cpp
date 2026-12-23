#include "engine/Board.h"
#include "players/Bot.h"
#include <raylib.h>
#include "view/raylib-view.h"

const int SQUARE_SIZE = 100;
const int SIZE = 8 * SQUARE_SIZE;
const int OFFSET = 100;

int main() {
	InitWindow(SIZE, SIZE + OFFSET, "Chess Engine");
	SetTargetFPS(60);
	{

	Board board;
	RayLibView view(SQUARE_SIZE);
	Bot bot;

	std::srand(time(nullptr));

	while (!WindowShouldClose()){

		//CHECKMATE OR STALEMATE
		bool isCheckmate = (!board.hasLegalMoves(board.getTurn()) && board.isInCheck(board.getTurn()));
		bool isStalemate = (!board.hasLegalMoves(board.getTurn()) && !board.isInCheck(board.getTurn()));

		//MOVE

		if (board.getTurn() == PieceColor::White)
			view.handleClick(board);
		else
			board.movePiece(bot.getMove(board).c_str());


		//DRAWING
		BeginDrawing();
		ClearBackground(BLACK);
		view.drawBoard(board);
		if (isCheckmate) view.drawTurn("CHECKMATE");
		else if (isStalemate) view.drawTurn("STALEMATE");
		else view.drawTurn(board.turnToText());

		EndDrawing();
	}

	}

	CloseWindow();
	return 0;
}
