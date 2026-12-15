#include "Board.h"
#include "Pawn.h"
#include "Rook.h"
#include "Bishop.h"
#include "Knight.h"
#include "King.h"	
#include "Queen.h"
#include <iostream>

Board::Board() {
	//Pawns
	for (int j=0; j<NCOL; ++j) {
		board_[1][j] = std::make_unique<Pawn>(Color::Black);
        board_[6][j] = std::make_unique<Pawn>(Color::White);
	}

	//Rooks
	board_[0][0] = std::make_unique<Rook>(Color::Black);
	board_[0][7] = std::make_unique<Rook>(Color::Black);
	board_[7][0] = std::make_unique<Rook>(Color::White);
	board_[7][7] = std::make_unique<Rook>(Color::White);

	//Bishops
	board_[0][2] = std::make_unique<Bishop>(Color::Black);
	board_[0][5] = std::make_unique<Bishop>(Color::Black);
	board_[7][2] = std::make_unique<Bishop>(Color::White);
	board_[7][5] = std::make_unique<Bishop>(Color::White);

	//Knights
	board_[0][1] = std::make_unique<Knight>(Color::Black);
	board_[0][6] = std::make_unique<Knight>(Color::Black);
	board_[7][1] = std::make_unique<Knight>(Color::White);
	board_[7][6] = std::make_unique<Knight>(Color::White);

	//King
	board_[0][4] = std::make_unique<King>(Color::Black);
	board_[7][4] = std::make_unique<King>(Color::White);

	//Quuen
	board_[0][3] = std::make_unique<Queen>(Color::Black);
	board_[7][3] = std::make_unique<Queen>(Color::White);

}

bool Board::inside(int x, int y) const {
	return (x >= 0 && x < NROW && y >= 0 && y < NCOL);
}

bool Board::isEmptyCell(int x, int y) const {
	if (!inside(x,y)) return false;
	return board_[x][y] == nullptr;
}

bool Board::isEnemyCell(int x, int y, Color c) const {
	if (!inside(x,y) || board_[x][y] == nullptr) return false;
	return board_[x][y]->getColor() != c;
}
bool Board::isFriendCell(int x, int y, Color c) const {
	if (!inside(x,y) || board_[x][y] == nullptr) return false;
	return board_[x][y]->getColor() == c;
}

void Board::printBoard() const {
	std::cout << "   ---------------------------------" << '\n';
	for (int i=0; i<NROW; ++i ){
		int val = NROW - i;
		std::cout << val << "  |"; 	 
		for (int j=0; j<NCOL; ++j) {
			if (board_[i][j] == nullptr) 
				std::cout << "   |";
			else 
				std::cout << ' ' << board_[i][j]->getId() << " |";
		}
		std::cout <<  '\n' << "   ---------------------------------" << '\n';
	}
	std::cout << "   |";
	for (int j=0; j<NCOL; ++j) {
		std::cout << " " <<(char)(j+'a')<< " |";
	}
	std::cout <<  '\n' << "   ---------------------------------" << '\n';
}