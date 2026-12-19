#include "Board.h"
#include "pieces/Pawn.h"
#include "pieces/Rook.h"
#include "pieces/Bishop.h"
#include "pieces/Knight.h"
#include "pieces/King.h"	
#include "pieces/Queen.h"
#include <cstring>
#include <iostream>

Board::Board() {

	//Turn
	turn_ = Color::White;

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
	blackKing_ = {0,4}; 
	board_[7][4] = std::make_unique<King>(Color::White);
	whiteKing_ = {7,4};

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

std::pair<int,int> Board::coordToIdx(const char* coord) const {
	// 	   ROW, COLUMN
	return {NROW - (coord[1] - '0') , (coord[0] - 'a')};
}

bool Board::isMoveAchievable(const std::pair<int,int>& to, const std::vector<std::pair<int,int>>& moves) const {
	for (const auto& p : moves) {
		if (p == to) return true;
	}
	return false;
}

bool Board::movePiece(const char* move) {
	if (!move || std::strlen(move) != 4) {
		std::cout << "Is not a move\n";
		return false;
	}

	std::pair<int,int> coordIni = coordToIdx(move);
	std::pair<int,int> coordEnd = coordToIdx(&move[2]);

	if (!inside(coordIni.first, coordIni.second) || !inside(coordEnd.first, coordEnd.second)){
		std::cout << "Out of the board\n";
		return false;
	}

	Piece* piece = board_[coordIni.first][coordIni.second].get();
	if (!piece) {
		std::cout << "There is not a piece\n";
		return false;
	}

	if (piece->getColor() != turn_) {
		std::cout << "Not your piece\n";
		return false;
	}

	auto moves = piece -> getMoves(coordIni.first, coordIni.second, *this);	
	if (!isMoveAchievable(coordEnd, moves)){ 
		std::cout << "You can not achieve that position\n";
		return false;
	}

	if (!simulateMove(coordIni, coordEnd))
		return false;

	handlePromotion(coordEnd);

	//CHANGE TURN
	turn_ = (turn_ == Color::White) ? Color::Black : Color::White;
	return true;

}

Color Board::getTurn() const {
	return turn_;
}

void Board::updateKings(const std::pair<int,int>& from, const std::pair<int,int>& to) {
	if (turn_ == Color::White && from == whiteKing_)
		whiteKing_ = to;
	else if (turn_ == Color::Black && from == blackKing_)
		blackKing_ = to;
}


bool Board::isInCheck(Color c) const {
	std::pair<int,int> kingPos = (c == Color::White)? whiteKing_ : blackKing_;

	for (int i=0; i<NROW; ++i) {
		for (int j=0; j<NCOL; ++j) {
			const Piece* piece = board_[i][j].get();
			if (piece && piece->getColor() != c){
				auto moves = piece->getMoves(i,j,*this);
				if (isMoveAchievable(kingPos, moves))
					return true;
			}
		}
	}

	return false;
}

bool Board::simulateMove(const std::pair<int,int>& org, const std::pair<int,int>& to) {
    std::pair<int,int> prevWhiteKing = whiteKing_;
    std::pair<int,int> prevBlackKing = blackKing_;

    updateKings(org, to);
    std::unique_ptr<Piece> captured = std::move(board_[to.first][to.second]);
    board_[to.first][to.second] = std::move(board_[org.first][org.second]);

    if (isInCheck(turn_)) {
        board_[org.first][org.second] = std::move(board_[to.first][to.second]);
        board_[to.first][to.second] = std::move(captured);
        whiteKing_ = prevWhiteKing;
        blackKing_ = prevBlackKing;
        std::cout << "Illegal Move\n";
        return false;
    }

    return true;
}

bool Board::hasLegalMoves(Color c) {

	std::pair<int,int> prevWhiteKing = whiteKing_;
    std::pair<int,int> prevBlackKing = blackKing_;

	for (int i=0; i<NROW; ++i) {
		for (int j=0; j<NCOL; ++j) {
			const Piece* piece = board_[i][j].get();
			if (!piece || piece->getColor() != c) continue;

			auto moves = piece->getMoves(i,j,*this);

			for (const auto& [x,y] : moves) {
				std::pair<int,int> coord = {i,j};

				if (c == Color::White && coord == whiteKing_) whiteKing_ = {x,y};
				else if(c == Color::Black && coord == blackKing_) blackKing_ = {x,y};

				std::unique_ptr<Piece> captured = std::move(board_[x][y]);
				board_[x][y] = std::move(board_[coord.first][coord.second]);

				bool isLegal = !isInCheck(c);

				board_[coord.first][coord.second] = std::move(board_[x][y]);
				board_[x][y] = std::move(captured);
				whiteKing_ = prevWhiteKing;
				blackKing_ = prevBlackKing;

				if (isLegal) return true;
			}
		}
	}

	return false;
}

void Board::handlePromotion(const std::pair<int,int>& pos) {
	Piece* piece = board_[pos.first][pos.second].get();
	if (!piece) return;

	char id = piece->getId();
	bool isWhitePromo = (id == 'P' && pos.first == 0);
	bool isBlackPromo = (id == 'p' && pos.first == NROW - 1);

	if (!isBlackPromo && !isWhitePromo) return;
	char choice;
	std::cout << "Promote pawn to (q=Queen, r=Rook, b=Bishop, n=Knight): ";
	std::cin >> choice;

	switch (std::tolower(choice)) {
	case 'q' : 
		board_[pos.first][pos.second] = std::make_unique<Queen>(piece->getColor()); 
		break;

	case 'r' : 
		board_[pos.first][pos.second] = std::make_unique<Rook>(piece->getColor()); 
		break;

	case 'n' : 
		board_[pos.first][pos.second] = std::make_unique<Knight>(piece->getColor()); 
		break;

	case 'b' : 
		board_[pos.first][pos.second] = std::make_unique<Bishop>(piece->getColor()); 
		break;
	}
}
