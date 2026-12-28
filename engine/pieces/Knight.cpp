#include "Knight.h"
#include "../Board.h"

Knight::Knight(PieceColor c) : Piece(c){
	id_ = (c == PieceColor::White)? 'N' : 'n';
	base = 2;
}


std::vector<std::pair<int,int>> Knight::getMoves(int row, int col, const Board& board) const {
	const int di[] = {-1, -2, -2, -1, 1, 2, 2, 1};
	const int dj[] = {-2, -1, 1, 2, 2, 1, -1, -2};
	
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

char Knight::getId() const {
	return id_;
}
