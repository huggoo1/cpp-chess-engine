#include "Board.h"
#include "pieces/Pawn.h"
#include "pieces/Rook.h"
#include "pieces/Bishop.h"
#include "pieces/Knight.h"
#include "pieces/King.h"
#include "pieces/Queen.h"
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <iostream>

Board::Board() {
	turn_ = PieceColor::White;
	castleWhiteShort_ = true;
	castleWhiteLong_ = true;
	castleBlackShort_ = true;
	castleBlackLong_ = true;

	enPassantTarget_ = {-1, -1};

	for (int j = 0; j < NCOL; ++j) {
		board_[1][j] = std::make_unique<Pawn>(PieceColor::Black);
		board_[6][j] = std::make_unique<Pawn>(PieceColor::White);
	}

	board_[0][0] = std::make_unique<Rook>(PieceColor::Black);
	board_[0][7] = std::make_unique<Rook>(PieceColor::Black);
	board_[7][0] = std::make_unique<Rook>(PieceColor::White);
	board_[7][7] = std::make_unique<Rook>(PieceColor::White);

	board_[0][2] = std::make_unique<Bishop>(PieceColor::Black);
	board_[0][5] = std::make_unique<Bishop>(PieceColor::Black);
	board_[7][2] = std::make_unique<Bishop>(PieceColor::White);
	board_[7][5] = std::make_unique<Bishop>(PieceColor::White);

	board_[0][1] = std::make_unique<Knight>(PieceColor::Black);
	board_[0][6] = std::make_unique<Knight>(PieceColor::Black);
	board_[7][1] = std::make_unique<Knight>(PieceColor::White);
	board_[7][6] = std::make_unique<Knight>(PieceColor::White);

	board_[0][4] = std::make_unique<King>(PieceColor::Black);
	blackKing_ = {0, 4};
	board_[7][4] = std::make_unique<King>(PieceColor::White);
	whiteKing_ = {7, 4};

	board_[0][3] = std::make_unique<Queen>(PieceColor::Black);
	board_[7][3] = std::make_unique<Queen>(PieceColor::White);
}

Board::Board(const Board& other)
    : turn_(other.turn_),
      castleWhiteShort_(other.castleWhiteShort_),
      castleWhiteLong_(other.castleWhiteLong_),
      castleBlackShort_(other.castleBlackShort_),
      castleBlackLong_(other.castleBlackLong_),
      enPassantTarget_(other.enPassantTarget_),
      whiteKing_(other.whiteKing_),
      blackKing_(other.blackKing_) {
    for (int i = 0; i < NROW; ++i) {
        for (int j = 0; j < NCOL; ++j) {
            if (other.board_[i][j]) {
                board_[i][j] = other.board_[i][j]->clone();
            } else {
                board_[i][j] = nullptr;
            }
        }
    }
}

Board& Board::operator=(const Board& other) {
    if (this == &other) return *this;

    turn_ = other.turn_;
    castleWhiteShort_ = other.castleWhiteShort_;
    castleWhiteLong_ = other.castleWhiteLong_;
    castleBlackShort_ = other.castleBlackShort_;
    castleBlackLong_ = other.castleBlackLong_;
    enPassantTarget_ = other.enPassantTarget_;
    whiteKing_ = other.whiteKing_;
    blackKing_ = other.blackKing_;

    for (int i = 0; i < NROW; ++i) {
        for (int j = 0; j < NCOL; ++j) {
            if (other.board_[i][j]) {
                board_[i][j] = other.board_[i][j]->clone();
            } else {
                board_[i][j].reset();
            }
        }
    }
    return *this;
}

bool Board::isSquareAttacked(int row, int col, PieceColor attacker) const {
	int pawnDir = (attacker == PieceColor::White) ? 1 : -1;
	int pawnRow = row + pawnDir;
	char enemyPawnId = (attacker == PieceColor::White) ? 'P' : 'p';

	for (int dc : {-1, 1}) {
		int pawnCol = col + dc;
		if (inside(pawnRow, pawnCol)) {
			const Piece* p = board_[pawnRow][pawnCol].get();
			if (p && p->getId() == enemyPawnId) return true;
		}
	}

	for (int i = 0; i < NROW; ++i) {
		for (int j = 0; j < NCOL; ++j) {
			const Piece* piece = board_[i][j].get();
			if (!piece || piece->getColor() != attacker) continue;
			if (piece->getId() == 'P' || piece->getId() == 'p') continue;

			auto moves = piece->getMoves(i, j, *this);
			if (isMoveAchievable({row, col}, moves)) {
				return true;
			}
		}
	}

	return false;
}

bool Board::canCastleShort() const {
	int row = (turn_ == PieceColor::White) ? 7 : 0;
	PieceColor enemy = (turn_ == PieceColor::White) ? PieceColor::Black : PieceColor::White;
	bool hasRight = (turn_ == PieceColor::White) ? castleWhiteShort_ : castleBlackShort_;
	char rookId = (turn_ == PieceColor::White) ? 'R' : 'r';
	auto kingPos = (turn_ == PieceColor::White) ? whiteKing_ : blackKing_;

	if (!hasRight || kingPos != std::make_pair(row, 4)) return false;
	if (!board_[row][7] || board_[row][7]->getId() != rookId) return false;
	if (board_[row][5] != nullptr || board_[row][6] != nullptr) return false;

	return !isSquareAttacked(row, 4, enemy)
		&& !isSquareAttacked(row, 5, enemy)
		&& !isSquareAttacked(row, 6, enemy);
}

bool Board::canCastleLong() const {
	int row = (turn_ == PieceColor::White) ? 7 : 0;
	PieceColor enemy = (turn_ == PieceColor::White) ? PieceColor::Black : PieceColor::White;
	bool hasRight = (turn_ == PieceColor::White) ? castleWhiteLong_ : castleBlackLong_;
	char rookId = (turn_ == PieceColor::White) ? 'R' : 'r';
	auto kingPos = (turn_ == PieceColor::White) ? whiteKing_ : blackKing_;

	if (!hasRight || kingPos != std::make_pair(row, 4)) return false;
	if (!board_[row][0] || board_[row][0]->getId() != rookId) return false;
	if (board_[row][3] != nullptr || board_[row][2] != nullptr || board_[row][1] != nullptr) return false;

	return !isSquareAttacked(row, 4, enemy)
		&& !isSquareAttacked(row, 3, enemy)
		&& !isSquareAttacked(row, 2, enemy);
}

bool Board::inside(int x, int y) const {
	return (x >= 0 && x < NROW && y >= 0 && y < NCOL);
}

bool Board::isEmptyCell(int x, int y) const {
	if (!inside(x, y)) return false;
	return board_[x][y] == nullptr;
}

bool Board::isEnemyCell(int x, int y, PieceColor c) const {
	if (!inside(x, y) || board_[x][y] == nullptr) return false;
	return board_[x][y]->getColor() != c;
}

bool Board::isFriendCell(int x, int y, PieceColor c) const {
	if (!inside(x, y) || board_[x][y] == nullptr) return false;
	return board_[x][y]->getColor() == c;
}

void Board::printBoard() const {
	std::cout << "   ---------------------------------" << '\n';
	for (int i = 0; i < NROW; ++i) {
		int val = NROW - i;
		std::cout << val << "  |";
		for (int j = 0; j < NCOL; ++j) {
			if (board_[i][j] == nullptr)
				std::cout << "   |";
			else
				std::cout << ' ' << board_[i][j]->getId() << " |";
		}
		std::cout << '\n' << "   ---------------------------------" << '\n';
	}
	std::cout << "   |";
	for (int j = 0; j < NCOL; ++j) {
		std::cout << " " << (char)(j + 'a') << " |";
	}
	std::cout << '\n' << "   ---------------------------------" << '\n';
}

std::pair<int, int> Board::coordToIdx(const char* coord) const {
	return {NROW - (coord[1] - '0'), (coord[0] - 'a')};
}

bool Board::isMoveAchievable(const std::pair<int, int>& to, const std::vector<std::pair<int, int>>& moves) const {
	for (const auto& p : moves) {
		if (p == to) return true;
	}
	return false;
}

bool Board::movePiece(const char* move) {
	if (!move) {
		std::cout << "Is not a move\n";
		return false;
	}

	int row = (turn_ == PieceColor::White) ? 7 : 0;

	if (std::strcmp(move, "O-O") == 0) {
		if (!canCastleShort()) {
			std::cout << "Cannot castle short\n";
			return false;
		}
		board_[row][6] = std::move(board_[row][4]);
		board_[row][5] = std::move(board_[row][7]);

		if (turn_ == PieceColor::White) {
			whiteKing_ = {row, 6};
			castleWhiteShort_ = castleWhiteLong_ = false;
		} else {
			blackKing_ = {row, 6};
			castleBlackShort_ = castleBlackLong_ = false;
		}

		enPassantTarget_ = {-1, -1};
		turn_ = (turn_ == PieceColor::White) ? PieceColor::Black : PieceColor::White;
		return true;
	}

	if (std::strcmp(move, "O-O-O") == 0) {
		if (!canCastleLong()) {
			std::cout << "Cannot castle long\n";
			return false;
		}
		board_[row][2] = std::move(board_[row][4]);
		board_[row][3] = std::move(board_[row][0]);

		if (turn_ == PieceColor::White) {
			whiteKing_ = {row, 2};
			castleWhiteShort_ = castleWhiteLong_ = false;
		} else {
			blackKing_ = {row, 2};
			castleBlackShort_ = castleBlackLong_ = false;
		}

		enPassantTarget_ = {-1, -1};
		turn_ = (turn_ == PieceColor::White) ? PieceColor::Black : PieceColor::White;
		return true;
	}

	if (std::strlen(move) != 4) {
		std::cout << "Is not a move\n";
		return false;
	}

	std::pair<int, int> coordIni = coordToIdx(move);
	std::pair<int, int> coordEnd = coordToIdx(&move[2]);

	if (!inside(coordIni.first, coordIni.second) || !inside(coordEnd.first, coordEnd.second)) {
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

	auto moves = piece->getMoves(coordIni.first, coordIni.second, *this);
	if (!isMoveAchievable(coordEnd, moves)) {
		std::cout << "You can not achieve that position\n";
		return false;
	}

	if (!simulateMove(coordIni, coordEnd))
		return false;

	Piece* movedPiece = board_[coordEnd.first][coordEnd.second].get();
	bool isPawn = movedPiece && (movedPiece->getId() == 'P' || movedPiece->getId() == 'p');

	if (isPawn && std::abs(coordEnd.first - coordIni.first) == 2) {
		enPassantTarget_ = {(coordIni.first + coordEnd.first) / 2, coordIni.second};
	} else {
		enPassantTarget_ = {-1, -1};
	}

	if (coordIni == std::make_pair(7, 4)) castleWhiteShort_ = castleWhiteLong_ = false;
	if (coordIni == std::make_pair(0, 4)) castleBlackShort_ = castleBlackLong_ = false;
	if (coordIni == std::make_pair(7, 7) || coordEnd == std::make_pair(7, 7)) castleWhiteShort_ = false;
	if (coordIni == std::make_pair(7, 0) || coordEnd == std::make_pair(7, 0)) castleWhiteLong_ = false;
	if (coordIni == std::make_pair(0, 7) || coordEnd == std::make_pair(0, 7)) castleBlackShort_ = false;
	if (coordIni == std::make_pair(0, 0) || coordEnd == std::make_pair(0, 0)) castleBlackLong_ = false;

	handlePromotion(coordEnd);

	turn_ = (turn_ == PieceColor::White) ? PieceColor::Black : PieceColor::White;
	return true;
}

PieceColor Board::getTurn() const {
	return turn_;
}

void Board::updateKings(const std::pair<int, int>& from, const std::pair<int, int>& to) {
	if (turn_ == PieceColor::White && from == whiteKing_)
		whiteKing_ = to;
	else if (turn_ == PieceColor::Black && from == blackKing_)
		blackKing_ = to;
}

bool Board::isInCheck(PieceColor c) const {
	std::pair<int, int> kingPos = (c == PieceColor::White) ? whiteKing_ : blackKing_;
	PieceColor enemy = (c == PieceColor::White) ? PieceColor::Black : PieceColor::White;
	return isSquareAttacked(kingPos.first, kingPos.second, enemy);
}

bool Board::simulateMove(const std::pair<int, int>& org, const std::pair<int, int>& to) {
	std::pair<int, int> prevWhiteKing = whiteKing_;
	std::pair<int, int> prevBlackKing = blackKing_;

	const Piece* movingPiece = board_[org.first][org.second].get();
	bool isPawn = movingPiece && (movingPiece->getId() == 'P' || movingPiece->getId() == 'p');
	bool isEnPassant = isPawn && (to == enPassantTarget_);

	std::pair<int, int> epCapturedPos = {org.first, to.second};
	std::unique_ptr<Piece> epCaptured = nullptr;

	if (isEnPassant) {
		epCaptured = std::move(board_[epCapturedPos.first][epCapturedPos.second]);
	}

	updateKings(org, to);
	std::unique_ptr<Piece> captured = std::move(board_[to.first][to.second]);
	board_[to.first][to.second] = std::move(board_[org.first][org.second]);

	if (isInCheck(turn_)) {
		board_[org.first][org.second] = std::move(board_[to.first][to.second]);
		board_[to.first][to.second] = std::move(captured);
		if (isEnPassant) {
			board_[epCapturedPos.first][epCapturedPos.second] = std::move(epCaptured);
		}
		whiteKing_ = prevWhiteKing;
		blackKing_ = prevBlackKing;
		std::cout << "Illegal Move\n";
		return false;
	}

	return true;
}

bool Board::hasLegalMoves(PieceColor c) {
	std::pair<int, int> prevWhiteKing = whiteKing_;
	std::pair<int, int> prevBlackKing = blackKing_;

	for (int i = 0; i < NROW; ++i) {
		for (int j = 0; j < NCOL; ++j) {
			const Piece* piece = board_[i][j].get();
			if (!piece || piece->getColor() != c) continue;

			auto moves = piece->getMoves(i, j, *this);

			for (const auto& [x, y] : moves) {
				std::pair<int, int> coord = {i, j};

				if (c == PieceColor::White && coord == whiteKing_) whiteKing_ = {x, y};
				else if (c == PieceColor::Black && coord == blackKing_) blackKing_ = {x, y};

				bool isPawn = (piece->getId() == 'P' || piece->getId() == 'p');
				bool isEnPassant = isPawn && (std::make_pair(x, y) == enPassantTarget_);
				std::unique_ptr<Piece> epCaptured = nullptr;

				if (isEnPassant) {
					epCaptured = std::move(board_[i][y]);
				}

				std::unique_ptr<Piece> captured = std::move(board_[x][y]);
				board_[x][y] = std::move(board_[coord.first][coord.second]);

				bool isLegal = !isInCheck(c);

				board_[coord.first][coord.second] = std::move(board_[x][y]);
				board_[x][y] = std::move(captured);

				if (isEnPassant) {
					board_[i][y] = std::move(epCaptured);
				}

				whiteKing_ = prevWhiteKing;
				blackKing_ = prevBlackKing;

				if (isLegal) return true;
			}
		}
	}

	return false;
}

void Board::handlePromotion(const std::pair<int, int>& pos) {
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
	case 'q':
		board_[pos.first][pos.second] = std::make_unique<Queen>(piece->getColor());
		break;
	case 'r':
		board_[pos.first][pos.second] = std::make_unique<Rook>(piece->getColor());
		break;
	case 'n':
		board_[pos.first][pos.second] = std::make_unique<Knight>(piece->getColor());
		break;
	case 'b':
		board_[pos.first][pos.second] = std::make_unique<Bishop>(piece->getColor());
		break;
	default:
		board_[pos.first][pos.second] = std::make_unique<Queen>(piece->getColor());
		break;
	}
}

std::pair<int, int> Board::getEnPassantTarget() const {
	return enPassantTarget_;
}

char Board::idAt(int i, int j) const {
	if (!inside(i,j)) return '\0';
	const Piece* piece = board_[i][j].get();
	if (!piece) return '\0';

	return piece->getId();
}


const char* Board::turnToText() const {
    return (turn_ == PieceColor::White) ? "[White]" : "[Black]";
}

std::string Board::coordToText(int i, int j) const {
	char letter = (char)('a' + j);
	char number = (char)('0' + NROW - i);
	return {letter,number};
}


std::vector<std::string> Board::getAllLegalMoves()  {

	std::pair<int, int> prevWhiteKing = whiteKing_;
	std::pair<int, int> prevBlackKing = blackKing_;

	std::vector<std::string> res;

	for (int i = 0; i < NROW; ++i) {
		for (int j = 0; j < NCOL; ++j) {
			const Piece* piece = board_[i][j].get();
			if (!piece || piece->getColor() != turn_) continue;

			auto moves = piece->getMoves(i, j, *this);

			for (const auto& [x, y] : moves) {
				std::pair<int, int> coord = {i, j};

				if (turn_ == PieceColor::White && coord == whiteKing_) whiteKing_ = {x, y};
				else if (turn_ == PieceColor::Black && coord == blackKing_) blackKing_ = {x, y};

				bool isPawn = (piece->getId() == 'P' || piece->getId() == 'p');
				bool isEnPassant = isPawn && (std::make_pair(x, y) == enPassantTarget_);
				std::unique_ptr<Piece> epCaptured = nullptr;

				if (isEnPassant) {
					epCaptured = std::move(board_[i][y]);
				}

				std::unique_ptr<Piece> captured = std::move(board_[x][y]);
				board_[x][y] = std::move(board_[coord.first][coord.second]);

				bool isLegal = !isInCheck(turn_);

				board_[coord.first][coord.second] = std::move(board_[x][y]);
				board_[x][y] = std::move(captured);

				if (isEnPassant) {
					board_[i][y] = std::move(epCaptured);
				}

				whiteKing_ = prevWhiteKing;
				blackKing_ = prevBlackKing;

				if (isLegal){
					res.push_back(coordToText(i,j)+coordToText(x,y));
				}
			}
		}
	}

	if (canCastleShort()) res.push_back("O-O");
	if (canCastleLong())  res.push_back("O-O-O");

	return res;
}
