#include "Pawn.h"
#include "../Board.h"

Pawn::Pawn(Color c) : Piece(c) {
	dir_ = (c == Color::White)? -1 : 1;
	id_ = (color_ == Color::White)? 'P' : 'p';
}

std::vector<std::pair<int,int>> Pawn::getMoves(int row, int col, const Board& board) const {
	bool canMoveTwo = (color_ == Color::White && row == 6) || (color_ == Color::Black && row == 1);
	
	std::vector<std::pair<int,int>> moves;


	//Forward One Moves
	if (board.isEmptyCell(row+dir_, col)) {
		moves.push_back({row+dir_, col});
		
		//Forward Two Moves
		if (canMoveTwo && board.isEmptyCell(row + dir_ + dir_, col)) {
			moves.push_back({row+dir_+dir_, col});
		}
	}


	int i = row+dir_;
	int j1 = col-1; int j2 = col+1;

	//Eat 1
	if (board.isEnemyCell(i, j1, color_)) 
		moves.push_back({i, j1});

	//Eat 2
	if (board.isEnemyCell(i, j2, color_)) 
		moves.push_back({i, j2});

	return moves;
}	

char Pawn::getId() const {
	return id_;
}
