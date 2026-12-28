#include "Rook.h"
#include "../Board.h"

Rook::Rook(PieceColor c) : Piece(c){
	id_ = (c == PieceColor::White)? 'R' : 'r';
	base = 4;
}


std::vector<std::pair<int,int>> Rook::getMoves(int row, int col, const Board& board) const {
	const int dx[] = {1,2,3,4,5,6,7};
	std::vector<std::pair<int,int>> moves;

	bool noUpper = true;
	bool noLower = true;

	//Column
	for (int i : dx) {
		int i1 = row + i;
		int i2 = row - i;

		if (noUpper && (board.isEnemyCell(i1, col, color_) || board.isEmptyCell(i1, col))){
			moves.push_back({i1, col});
			if (board.isEnemyCell(i1, col, color_)) noUpper = false;
		}
		else 
			noUpper = false;

		if (noLower && (board.isEnemyCell(i2, col, color_) || board.isEmptyCell(i2, col))){
			if (board.isEnemyCell(i2, col, color_)) noLower = false;
			moves.push_back({i2, col});
		}
		else 
			noLower = false;

	}

	noUpper = true;
	noLower = true;

	//Row
	for (int j : dx) {
		int j1 = col + j;
		int j2 = col - j;

		if (noUpper && (board.isEnemyCell(row, j1, color_) || board.isEmptyCell(row, j1))) {
			moves.push_back({row, j1});
			if (board.isEnemyCell(row, j1, color_)) noUpper = false;
		}
		else
			noUpper = false;

		if (noLower && (board.isEnemyCell(row, j2, color_) || board.isEmptyCell(row, j2))){
			moves.push_back({row, j2});
			if (board.isEnemyCell(row, j2, color_)) noLower = false;
		}
		else noLower = false;
	}

	return moves;
}

char Rook::getId() const {
	return id_;
}
