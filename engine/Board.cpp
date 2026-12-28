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

uint64_t Zobrist::piece_keys[12][64];
uint64_t Zobrist::side_key = 0;
uint64_t Zobrist::castling_keys[16];
uint64_t Zobrist::en_passant_keys[8];

Board::Board() {
	turn_ = PieceColor::White;
	castleWhiteShort_ = true;
	castleWhiteLong_ = true;
	castleBlackShort_ = true;
	castleBlackLong_ = true;
	halfMoveClock_ = 0;
	last_move_ = "";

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

	Zobrist::init();
	currentHash = computeIniHash();

	hashHistory_.reserve(256);
	hashHistory_.push_back(currentHash);
}

Board::Board(const Board& other)
    : turn_(other.turn_),
      hashHistory_(other.hashHistory_),
      whiteKing_(other.whiteKing_),
      blackKing_(other.blackKing_),
      last_move_(other.last_move_),
      castleWhiteShort_(other.castleWhiteShort_),
      castleWhiteLong_(other.castleWhiteLong_),
      castleBlackShort_(other.castleBlackShort_),
      castleBlackLong_(other.castleBlackLong_),
      enPassantTarget_(other.enPassantTarget_),
      halfMoveClock_(other.halfMoveClock_),
      currentHash(other.currentHash) {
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
    hashHistory_ = other.hashHistory_;
    halfMoveClock_ = other.halfMoveClock_;
    last_move_ = other.last_move_;
    currentHash = other.currentHash;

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

uint64_t Board::computeIniHash()  {
	uint64_t hash = 0;
	for (int i=0; i<NROW; ++i) {
		for (int j=0; j<NCOL; ++j) {
			if (board_[i][j] != nullptr) {
				uint64_t id = board_[i][j]->getZobristId();
				int where = i * NCOL + j;
				hash ^= Zobrist::piece_keys[id][where];
			}
		}
	}

	if (turn_ == PieceColor::Black) {
		hash ^= Zobrist::side_key;
	}

	hash ^= Zobrist::castling_keys[getCastlingRightsMask()];

	if (enPassantTarget_.first != -1) {
		hash ^= Zobrist::en_passant_keys[enPassantTarget_.second];
	}

	return hash;

}

int Board::getCastlingRightsMask() const {
    int mask = 0;
    if (castleWhiteShort_) mask |= 1; // bit 0
    if (castleWhiteLong_)  mask |= 2; // bit 1
    if (castleBlackShort_) mask |= 4; // bit 2
    if (castleBlackLong_)  mask |= 8; // bit 3
    return mask;
}



bool Board::isSquareAttacked(int row, int col, PieceColor attacker) const {
    bool white = (attacker == PieceColor::White);

    // 1. Peones
    int pawnRow = row + (white ? 1 : -1);
    char pawnId = white ? 'P' : 'p';
    for (int dc : {-1, 1}) {
        int pawnCol = col + dc;
        if (inside(pawnRow, pawnCol)) {
            const Piece* p = board_[pawnRow][pawnCol].get();
            if (p && p->getId() == pawnId) return true;
        }
    }

    // 2. Caballos
    char knightId = white ? 'N' : 'n';
    static constexpr int KNIGHT_OFFSETS[8][2] = {
        {-2, -1}, {-2, 1}, {-1, -2}, {-1, 2},
        { 1, -2}, { 1, 2}, { 2, -1}, { 2, 1}
    };
    for (const auto& [dr, dc] : KNIGHT_OFFSETS) {
        int r = row + dr, c = col + dc;
        if (inside(r, c)) {
            const Piece* p = board_[r][c].get();
            if (p && p->getId() == knightId) return true;
        }
    }

    // 3. Rey enemigo
    char kingId = white ? 'K' : 'k';
    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) continue;
            int r = row + dr, c = col + dc;
            if (inside(r, c)) {
                const Piece* p = board_[r][c].get();
                if (p && p->getId() == kingId) return true;
            }
        }
    }

    // 4. Diagonales (Alfil / Dama)
    char bishopId = white ? 'B' : 'b';
    char queenId  = white ? 'Q' : 'q';
    static constexpr int DIAG_DIRS[4][2] = {{-1, -1}, {-1, 1}, {1, -1}, {1, 1}};
    for (const auto& [dr, dc] : DIAG_DIRS) {
        int r = row + dr, c = col + dc;
        while (inside(r, c)) {
            const Piece* p = board_[r][c].get();
            if (p) {
                char id = p->getId();
                if (id == bishopId || id == queenId) return true;
                break;
            }
            r += dr;
            c += dc;
        }
    }

    // 5. Rectas (Torre / Dama)
    char rookId = white ? 'R' : 'r';
    static constexpr int ORTHO_DIRS[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    for (const auto& [dr, dc] : ORTHO_DIRS) {
        int r = row + dr, c = col + dc;
        while (inside(r, c)) {
            const Piece* p = board_[r][c].get();
            if (p) {
                char id = p->getId();
                if (id == rookId || id == queenId) return true;
                break;
            }
            r += dr;
            c += dc;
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

std::string Board::getFENKey() const {
	std::string fen;
	fen.reserve(64);

	for (int i = 0; i < NROW; ++i) {
		int empty = 0;
		for (int j = 0; j < NCOL; ++j) {
			if (!board_[i][j]) {
				++empty;
			} else {
				if (empty > 0) {
					fen += std::to_string(empty);
					empty = 0;
				}
				fen += board_[i][j]->getId();
			}
		}
		if (empty > 0) fen += std::to_string(empty);
		if (i < NROW - 1) fen += '/';
	}

	fen += (turn_ == PieceColor::White) ? " w " : " b ";

	std::string castling;
	if (castleWhiteShort_) castling += 'K';
	if (castleWhiteLong_)  castling += 'Q';
	if (castleBlackShort_) castling += 'k';
	if (castleBlackLong_)  castling += 'q';
	fen += castling.empty() ? "-" : castling;

	fen += ' ';
	if (enPassantTarget_.first != -1) {
		fen += coordToText(enPassantTarget_.first, enPassantTarget_.second);
	} else {
		fen += '-';
	}

	return fen;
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

std::pair<bool, std::string> Board::movePiece(const char* move) {
	if (!move) {
		std::cout << "Is not a move\n";
		return {false,"Is not a move\n"};
	}

	if (std::strcmp(move, "O-O") == 0) {
		if (!canCastleShort()) {
			std::cout << "Cannot castle short\n";
			return {false,"Cannot castle short\n"};
		}
		makeMove(move);
		last_move_ = move;
		return {true,""};
	}

	if (std::strcmp(move, "O-O-O") == 0) {
		if (!canCastleLong()) {
			std::cout << "Cannot castle long\n";
			return {false,"Cannot castle long\n"};
		}
		makeMove(move);
		last_move_ = move;
		return {true,""};
	}

	if (std::strlen(move) != 4) {
		std::cout << "Is not a move\n";
		return {false,"Is not a move\n"};
	}

	std::pair<int, int> coordIni = coordToIdx(move);
	std::pair<int, int> coordEnd = coordToIdx(&move[2]);

	if (!inside(coordIni.first, coordIni.second) || !inside(coordEnd.first, coordEnd.second)) {
		std::cout << "Out of the board\n";
		return {false,"Out of the board\n"};
	}

	Piece* piece = board_[coordIni.first][coordIni.second].get();
	if (!piece) {
		std::cout << "There is not a piece\n";
		return {false,"There is not a piece\n"};
	}

	if (piece->getColor() != turn_) {
		std::cout << "Not your piece\n";
		return {false,"Not your piece\n"};
	}

	auto moves = piece->getMoves(coordIni.first, coordIni.second, *this);
	if (!isMoveAchievable(coordEnd, moves)) {
		std::cout << "You can not achieve that position\n";
		return {false,"You can not achieve that position\n"};
	}

	// Ejecutamos el movimiento y comprobamos si nos dejamos en jaque
	UndoState undo = makeMove(move);
	if (isInCheck(undo.prevTurn)) {
		unmakeMove(undo);
		std::cout << "Illegal Move\n";
		return {false,"Illegal Move\n"};
	}
	last_move_ = move;
	return {true,""};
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

void Board::handlePromotion(const std::pair<int, int>& pos, char promoPiece) {
	Piece* piece = board_[pos.first][pos.second].get();
	if (!piece) return;

	char id = piece->getId();
	bool isWhitePromo = (id == 'P' && pos.first == 0);
	bool isBlackPromo = (id == 'p' && pos.first == NROW - 1);

	if (!isBlackPromo && !isWhitePromo) return;

	switch (std::tolower(promoPiece)) {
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
	if (!inside(i, j)) return '\0';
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
	return {letter, number};
}

std::vector<std::string> Board::getAllLegalMoves() {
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

				if (isLegal) {
					res.push_back(coordToText(i, j) + coordToText(x, y));
				}
			}
		}
	}

	if (canCastleShort()) res.push_back("O-O");
	if (canCastleLong())  res.push_back("O-O-O");

	return res;
}


bool Board::threeRepeats() const {
    int count = 0;
    int limit = std::min(static_cast<int>(hashHistory_.size()), halfMoveClock_ + 1);
    for (int i = 1; i <= limit; ++i) {
        if (hashHistory_[hashHistory_.size() - i] == currentHash) {
            if (++count >= 3) return true;
        }
    }
    return false;
}

int Board::getValPiece(char ch) const{
	if ('p' == std::tolower(ch)) return 100;
	if ('n' == std::tolower(ch)) return 320;
	if ('b' == std::tolower(ch)) return 330;
	if ('r' == std::tolower(ch)) return 500;
	if ('q' == std::tolower(ch)) return 900;
	if ('k' == std::tolower(ch)) return 20000;
	return 0;
}

UndoState Board::makeMove(const char* move) {
	UndoState undo;
	undo.prevHash = currentHash; // <-- Guardar el hash previo
	undo.prevTurn = turn_;
	undo.prevWhiteKing = whiteKing_;
	undo.prevBlackKing = blackKing_;
	undo.prevCastleWhiteShort = castleWhiteShort_;
	undo.prevCastleWhiteLong = castleWhiteLong_;
	undo.prevCastleBlackShort = castleBlackShort_;
	undo.prevCastleBlackLong = castleBlackLong_;
	undo.prevEnPassantTarget = enPassantTarget_;
	undo.prevHalfMoveClock = halfMoveClock_;

	if (enPassantTarget_.first != -1) {
		currentHash ^= Zobrist::en_passant_keys[enPassantTarget_.second];
	}

	currentHash ^= Zobrist::castling_keys[getCastlingRightsMask()];

	int row = (turn_ == PieceColor::White) ? 7 : 0;

	if (std::strcmp(move, "O-O") == 0) {
		undo.isCastlingShort = true;
		undo.from = {row, 4};
		undo.to = {row, 6};

		uint8_t kingId = board_[row][4]->getZobristId();
		uint8_t rookId = board_[row][7]->getZobristId();
		currentHash ^= Zobrist::piece_keys[kingId][row * 8 + 4];
		currentHash ^= Zobrist::piece_keys[kingId][row * 8 + 6];
		currentHash ^= Zobrist::piece_keys[rookId][row * 8 + 7];
		currentHash ^= Zobrist::piece_keys[rookId][row * 8 + 5];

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
		halfMoveClock_++;
		turn_ = (turn_ == PieceColor::White) ? PieceColor::Black : PieceColor::White;

		currentHash ^= Zobrist::castling_keys[getCastlingRightsMask()];
		currentHash ^= Zobrist::side_key;

		hashHistory_.push_back(currentHash);
		return undo;
	}

	if (std::strcmp(move, "O-O-O") == 0) {
		undo.isCastlingLong = true;
		undo.from = {row, 4};
		undo.to = {row, 2};

		// Actualizar Zobrist de Rey y Torre
		uint8_t kingId = board_[row][4]->getZobristId();
		uint8_t rookId = board_[row][0]->getZobristId();
		currentHash ^= Zobrist::piece_keys[kingId][row * 8 + 4];
		currentHash ^= Zobrist::piece_keys[kingId][row * 8 + 2];
		currentHash ^= Zobrist::piece_keys[rookId][row * 8 + 0];
		currentHash ^= Zobrist::piece_keys[rookId][row * 8 + 3];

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
		halfMoveClock_++;
		turn_ = (turn_ == PieceColor::White) ? PieceColor::Black : PieceColor::White;

		// Encender nuevos derechos de enroque y cambiar turno
		currentHash ^= Zobrist::castling_keys[getCastlingRightsMask()];
		currentHash ^= Zobrist::side_key;

		hashHistory_.push_back(currentHash);
		return undo;
	}

	std::pair<int, int> from = coordToIdx(move);
	std::pair<int, int> to = coordToIdx(&move[2]);
	undo.from = from;
	undo.to = to;

	Piece* piece = board_[from.first][from.second].get();
	bool isPawnMove = piece && (piece->getId() == 'P' || piece->getId() == 'p');
	bool isEnPassant = isPawnMove && (to == enPassantTarget_);
	bool isCapture = (board_[to.first][to.second] != nullptr) || isEnPassant;

	// Apagar la pieza que se mueve de 'from'
	uint8_t movingId = piece->getZobristId();
	currentHash ^= Zobrist::piece_keys[movingId][from.first * 8 + from.second];

	if (isEnPassant) {
		undo.isEnPassant = true;
		undo.epCapturedPos = {from.first, to.second};
		// Apagar el peón enemigo capturado al paso
		uint8_t capId = board_[from.first][to.second]->getZobristId();
		currentHash ^= Zobrist::piece_keys[capId][from.first * 8 + to.second];
		undo.capturedPiece = std::move(board_[from.first][to.second]);
	} else {
		if (board_[to.first][to.second] != nullptr) {
			// Apagar la pieza capturada normal en 'to'
			uint8_t capId = board_[to.first][to.second]->getZobristId();
			currentHash ^= Zobrist::piece_keys[capId][to.first * 8 + to.second];
		}
		undo.capturedPiece = std::move(board_[to.first][to.second]);
	}

	updateKings(from, to);
	board_[to.first][to.second] = std::move(board_[from.first][from.second]);

	if (isPawnMove || isCapture) {
		halfMoveClock_ = 0;
	} else {
		halfMoveClock_++;
	}

	if (isPawnMove && std::abs(to.first - from.first) == 2) {
		enPassantTarget_ = {(from.first + to.first) / 2, from.second};
		// Encender el nuevo en passant
		currentHash ^= Zobrist::en_passant_keys[enPassantTarget_.second];
	} else {
		enPassantTarget_ = {-1, -1};
	}

	if (from == std::make_pair(7, 4)) castleWhiteShort_ = castleWhiteLong_ = false;
	if (from == std::make_pair(0, 4)) castleBlackShort_ = castleBlackLong_ = false;
	if (from == std::make_pair(7, 7) || to == std::make_pair(7, 7)) castleWhiteShort_ = false;
	if (from == std::make_pair(7, 0) || to == std::make_pair(7, 0)) castleWhiteLong_ = false;
	if (from == std::make_pair(0, 7) || to == std::make_pair(0, 7)) castleBlackShort_ = false;
	if (from == std::make_pair(0, 0) || to == std::make_pair(0, 0)) castleBlackLong_ = false;

	Piece* movedPiece = board_[to.first][to.second].get();
	if (movedPiece) {
		char id = movedPiece->getId();
		if ((id == 'P' && to.first == 0) || (id == 'p' && to.first == NROW - 1)) {
			undo.isPromotion = true;
			undo.promotedFrom = std::move(board_[to.first][to.second]);
			board_[to.first][to.second] = std::make_unique<Queen>(undo.promotedFrom->getColor());
			// Encender la Dama nueva en 'to' (no el peón)
			movingId = board_[to.first][to.second]->getZobristId();
		}
	}

	// Encender la pieza que llegó a 'to' (sea la original o la coronada)
	currentHash ^= Zobrist::piece_keys[movingId][to.first * 8 + to.second];

	// Encender los nuevos derechos de enroque y cambiar turno
	currentHash ^= Zobrist::castling_keys[getCastlingRightsMask()];
	currentHash ^= Zobrist::side_key;

	turn_ = (turn_ == PieceColor::White) ? PieceColor::Black : PieceColor::White;
	hashHistory_.push_back(currentHash);
	return undo;
}

void Board::unmakeMove(UndoState& undo) {
	hashHistory_.pop_back();
	turn_ = undo.prevTurn;
	whiteKing_ = undo.prevWhiteKing;
	blackKing_ = undo.prevBlackKing;
	castleWhiteShort_ = undo.prevCastleWhiteShort;
	castleWhiteLong_ = undo.prevCastleWhiteLong;
	castleBlackShort_ = undo.prevCastleBlackShort;
	castleBlackLong_ = undo.prevCastleBlackLong;
	enPassantTarget_ = undo.prevEnPassantTarget;
	halfMoveClock_ = undo.prevHalfMoveClock;
	currentHash = undo.prevHash;

	int row = (turn_ == PieceColor::White) ? 7 : 0;

	if (undo.isCastlingShort) {
		board_[row][4] = std::move(board_[row][6]);
		board_[row][7] = std::move(board_[row][5]);
		return;
	}

	if (undo.isCastlingLong) {
		board_[row][4] = std::move(board_[row][2]);
		board_[row][0] = std::move(board_[row][3]);
		return;
	}

	if (undo.isPromotion) {
		board_[undo.from.first][undo.from.second] = std::move(undo.promotedFrom);
	} else {
		board_[undo.from.first][undo.from.second] = std::move(board_[undo.to.first][undo.to.second]);
	}

	if (undo.isEnPassant) {
		board_[undo.to.first][undo.to.second].reset();
		board_[undo.epCapturedPos.first][undo.epCapturedPos.second] = std::move(undo.capturedPiece);
	} else {
		board_[undo.to.first][undo.to.second] = std::move(undo.capturedPiece);
	}
}

std::string Board::getLastMove() const {
	return last_move_;
}
