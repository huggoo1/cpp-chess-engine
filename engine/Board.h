#pragma once

#include <memory>
#include <utility>
#include <vector>
#include "pieces/Piece.h"
#include "Color.h"

constexpr int NROW = 8;
constexpr int NCOL = 8;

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
	/**
	 * move[0] -> coord j origin
	 * move[1] -> coord i origin
	 * move[2] -> coord j destination
	 * move[3] -> coord i destination
	 * */
	bool movePiece(const char* move);
	Color getTurn() const;

	bool inside (int x, int y) const;
	bool isEmptyCell (int x, int y) const;
	bool isFriendCell(int x, int y, Color c) const; 
	bool isEnemyCell(int x, int y, Color c) const;

	bool isInCheck(Color c) const;
	bool hasLegalMoves(Color c);

	void printBoard() const;	
	~Board() = default;
		
private:
	std::unique_ptr<Piece> board_[NROW][NCOL];
	Color turn_;
	std::pair<int,int> whiteKing_;
	std::pair<int,int> blackKing_;

	std::pair<int,int> coordToIdx(const char* coord) const;
	bool isMoveAchievable(const std::pair<int,int>& to, const std::vector<std::pair<int,int>>& moves) const;
	void updateKings(const std::pair<int,int>& from, const std::pair<int,int>& to);
	bool simulateMove(const std::pair<int,int>& org, const std::pair<int,int>& to);
	void handlePromotion(const std::pair<int,int>& pos);
};
