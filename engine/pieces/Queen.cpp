#include "Queen.h"
#include "../Board.h"

Queen::Queen(PieceColor c) : Piece(c){
	id_ = (c == PieceColor::White)? 'Q' : 'q';
	base = 5;
}


std::vector<std::pair<int,int>> Queen::getMoves(int row, int col, const Board& board) const {
	const int di[] = {0, 0, -1, 1};
	const int dj[] = {1, -1, 0, 0};
	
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

	const int diagi[] = {-1, -1, 1, 1};
	const int diagj[] = {-1, 1, -1, 1};

	for (int k = 0; k<(int)std::size(diagi); ++k) {
		int i = row + diagi[k];
		int j = col + diagj[k];

		while (board.inside(i,j)) {
			if (board.isEmptyCell(i,j)) {
				moves.push_back({i,j});
			}

			else if (board.isEnemyCell(i,j,color_)) {
				moves.push_back({i,j});
				break;
			}

			else break;

			i += diagi[k];
			j += diagj[k];
		}
	}



	return moves;
}

char Queen::getId() const {
	return id_;
}
