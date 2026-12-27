#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
#include "pieces/Piece.h"
#include "PieceColor.h"

constexpr int NCOL = 8;
constexpr int NROW = 8;

struct UndoState {
	std::pair<int, int> from{-1, -1};
	std::pair<int, int> to{-1, -1};
	std::unique_ptr<Piece> capturedPiece = nullptr;
	std::unique_ptr<Piece> promotedFrom = nullptr;

	bool isEnPassant = false;
	std::pair<int, int> epCapturedPos{-1, -1};

	bool isCastlingShort = false;
	bool isCastlingLong = false;
	bool isPromotion = false;

	PieceColor prevTurn = PieceColor::White;
	std::pair<int, int> prevWhiteKing{-1, -1};
	std::pair<int, int> prevBlackKing{-1, -1};
	bool prevCastleWhiteShort = true;
	bool prevCastleWhiteLong = true;
	bool prevCastleBlackShort = true;
	bool prevCastleBlackLong = true;
	std::pair<int, int> prevEnPassantTarget{-1, -1};
	int prevHalfMoveClock = 0;
	std::string last_move = "";

	std::string fenKeyAdded;
};

class Board
{
public:
	Board();
	Board(const Board& other);
	Board& operator=(const Board& other);

	std::pair<int, int> coordToIdx(const char* coord) const;
	std::pair<bool,std::string> movePiece(const char* move);
	PieceColor getTurn() const;

	bool inside(int x, int y) const;
	bool isEmptyCell(int x, int y) const;
	bool isFriendCell(int x, int y, PieceColor c) const;
	bool isEnemyCell(int x, int y, PieceColor c) const;
	bool isFiftyMoveDraw() const {return halfMoveClock_ >= 100;}

	bool isInCheck(PieceColor c) const;
	bool hasLegalMoves(PieceColor c);

	bool canCastleShort() const;
	bool canCastleLong() const;
	bool isSquareAttacked(int, int, PieceColor) const;
	bool threeRepeats() const;
	std::vector<std::string> getAllLegalMoves();

	const Piece* getPiece(int i, int j) const {
		if (!inside(i, j)) return nullptr;
		const Piece* piece = board_[i][j].get();
		if (!piece) return nullptr;
		return piece;
	}

	UndoState makeMove(const char* move);
	void unmakeMove(UndoState& undo);

	std::pair<int, int> getEnPassantTarget() const;
	char idAt(int i, int j) const;
	void printBoard() const;
	std::string getFENKey() const;

	int getValPiece(char ch) const;
	std::string getLastMove() const;

	const char* turnToText() const;

	~Board() = default;

private:
	std::unique_ptr<Piece> board_[NROW][NCOL];
	PieceColor turn_;
	std::unordered_map<std::string, int> repeticions_;
	std::pair<int, int> whiteKing_;
	std::pair<int, int> blackKing_;
	std::string last_move_;
	bool castleWhiteShort_ = true; // O-O
	bool castleWhiteLong_  = true; // O-O-O
	bool castleBlackShort_ = true; // O-O
	bool castleBlackLong_  = true; // O-O-O
	std::pair<int, int> enPassantTarget_;
	int halfMoveClock_;

	std::string coordToText(int i, int j) const;
	bool isMoveAchievable(const std::pair<int, int>& to, const std::vector<std::pair<int, int>>& moves) const;
	void updateKings(const std::pair<int, int>& from, const std::pair<int, int>& to);
	bool simulateMove(const std::pair<int, int>& org, const std::pair<int, int>& to);
	void handlePromotion(const std::pair<int, int>& pos, char promoPiece = 'q');
};
