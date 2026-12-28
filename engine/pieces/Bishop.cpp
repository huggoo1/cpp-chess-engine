#include "Bishop.h"
#include "../Board.h"

Bishop::Bishop(PieceColor c) : Piece(c){
	id_ = (c == PieceColor::White)? 'B' : 'b';
	base = 3;
}


std::vector<std::pair<int,int>> Bishop::getMoves(int row, int col, const Board& board) const {
	const int di[] = {-1, -1, 1, 1};
	const int dj[] = {-1, 1, -1, 1};
	
	std::vector<std::pair<int,int>> moves;

	for (int k = 0; k<(int)std::size(di); ++k) {
		int i = row + di[k];
		int j = col + dj[k];

		while (board.inside(i,j)) {
			if (board.isEmptyCell(i,j)) {
				moves.push_back({i,j});
			}

			else if (board.isEnemyCell(i,j,color_)) {
				moves.push_back({i,j});
				break;
			}

			else break;

			i += di[k];
			j += dj[k];
		}
	}

	return moves;
}

char Bishop::getId() const {
	return id_;
}
