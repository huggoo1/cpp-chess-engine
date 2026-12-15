#pragma once

#include <memory>
#include <utility>
#include <vector>
#include "Piece.h"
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
	bool inside (int x, int y) const;
	bool isEmptyCell (int x, int y) const;
	bool isFriendCell(int x, int y, Color c) const; 
	bool isEnemyCell(int x, int y, Color c) const; 
	void printBoard() const;	
	~Board() = default;
		
private:
	std::unique_ptr<Piece> board_[NROW][NCOL];
	Color turn_;
};
