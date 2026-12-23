#pragma once

#include <memory>
#include <utility>
#include <vector>
#include "pieces/Piece.h"
#include "PieceColor.h"

constexpr int NCOL = 8;
constexpr int NROW = 8;

/*
   -----------------------------
8  |   |   |   |   |   |   |   |
	   -----------------------------
7  |   |   |   |   |   |   |   |
   -----------------------------
6  |   |   |   |   |   |   |   |
   -----------------------------
5  |   |   |   |   |   |   |   |
   -----------------------------
4  |   |   |   |   |   |   |   |
   -----------------------------
3  |   |   |   |   |   |   |   |
   ----------------------------- 
2  |   |   |   |   |   |   |   | 
   -----------------------------
1  |   |   |   |   |   |   |   |
   -----------------------------
0  |   |   |   |   |   |   |   |
   ------------------------------
     a   b   c   d   e   f   g   h 


*/
class Board
{
public:
	Board();
	Board(const Board& other);
	Board& operator=(const Board& other);
	/**
	 * move[0] -> coord j origin
	 * move[1] -> coord i origin
	 * move[2] -> coord j destination
	 * move[3] -> coord i destination
	 * */
	bool movePiece(const char* move);
	PieceColor getTurn() const;

	bool inside (int x, int y) const;
	bool isEmptyCell (int x, int y) const;
	bool isFriendCell(int x, int y, PieceColor c) const;
	bool isEnemyCell(int x, int y, PieceColor c) const;

	bool isInCheck(PieceColor c) const;
	bool hasLegalMoves(PieceColor c);

	bool canCastleShort() const ;
	bool canCastleLong() const ;
	bool isSquareAttacked(int, int, PieceColor) const;
	std::vector<std::string> getAllLegalMoves();

	const Piece* getPiece(int i, int j) const {
		if (!inside(i,j)) return nullptr;
		const Piece* piece = board_[i][j].get();
		if (!piece) return nullptr;

		return piece;
	}

	std::pair<int,int> getEnPassantTarget() const;
	char idAt(int i, int j) const;
	void printBoard() const;	

	const char* turnToText() const;

	~Board() = default;
		
private:
	std::unique_ptr<Piece> board_[NROW][NCOL];
	PieceColor turn_;
	std::pair<int,int> whiteKing_;
	std::pair<int,int> blackKing_;
	bool castleWhiteShort_ = true; // O-O
	bool castleWhiteLong_  = true; // O-O-O
	bool castleBlackShort_ = true; // O-O
	bool castleBlackLong_  = true; // O-O-O
	std::pair<int,int> enPassantTarget_;

	std::pair<int,int> coordToIdx(const char* coord) const;
	std::string coordToText(int i, int j) const;
	bool isMoveAchievable(const std::pair<int,int>& to, const std::vector<std::pair<int,int>>& moves) const;
	void updateKings(const std::pair<int,int>& from, const std::pair<int,int>& to);
	bool simulateMove(const std::pair<int,int>& org, const std::pair<int,int>& to);
	void handlePromotion(const std::pair<int,int>& pos);
};
