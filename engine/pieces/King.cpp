#include "King.h"
#include "../Board.h"

King::King(PieceColor c) : Piece(c){
	id_ = (c == PieceColor::White)? 'K' : 'k';
	base = 6;
}


std::vector<std::pair<int,int>> King::getMoves(int row, int col, const Board& board) const {
	const int di[] = {-1, -1, -1, 1, 1, 1, 0, 0};
	const int dj[] = {-1, -0, 1, -1, 0, 1, -1, 1};
	
	std::vector<std::pair<int,int>> moves;

	for (int k = 0; k<(int)std::size(di); ++k) {
		int i = row + di[k];
		int j = col + dj[k];

		if (board.isEmptyCell(i,j) || board.isEnemyCell(i,j,color_)) {
			moves.push_back({i,j});
		}
	}

	return moves;
}

char King::getId() const {
	return id_;
}
