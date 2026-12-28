#include "Pawn.h"
#include "../Board.h"

Pawn::Pawn(PieceColor c) : Piece(c) {
	dir_ = (c == PieceColor::White) ? -1 : 1;
	id_ = (color_ == PieceColor::White) ? 'P' : 'p';
	base = 1;
}

std::vector<std::pair<int, int>> Pawn::getMoves(int row, int col, const Board& board) const {
	bool canMoveTwo = (color_ == PieceColor::White && row == 6) || (color_ == PieceColor::Black && row == 1);
	std::vector<std::pair<int, int>> moves;

	if (board.isEmptyCell(row + dir_, col)) {
		moves.push_back({row + dir_, col});
		if (canMoveTwo && board.isEmptyCell(row + dir_ + dir_, col)) {
			moves.push_back({row + dir_ + dir_, col});
		}
	}

	int i = row + dir_;
	auto ep = board.getEnPassantTarget();

	for (int dc : {-1, 1}) {
		int j = col + dc;
		if (board.isEnemyCell(i, j, color_) || (ep.first == i && ep.second == j)) {
			moves.push_back({i, j});
		}
	}

	return moves;
}

char Pawn::getId() const {
	return id_;
}
