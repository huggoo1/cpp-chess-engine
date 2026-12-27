#pragma once
#include <raylib.h>
#include <unordered_map>
#include "../engine/Board.h"

constexpr int ROWS = 8;
constexpr int COL = 8;

class RayLibView {
public:
    RayLibView(int);
    ~RayLibView();
    void drawBoard(const Board& board);
    void drawTurn(const char* turn);
    void drawLastMove(const Board& board);
    void drawAlert(const char* alert);
    void handleClick(Board& board);
private:

    std::string toCoord(int i, int j);

    std::unordered_map<char, Texture2D> textures_;
    int squareSize;
    std::pair<int,int> selected;
    std::string alertMsg_ = "";
    float alertTimer = 0.f;

    Font font_;
};
