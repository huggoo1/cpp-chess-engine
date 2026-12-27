#include "raylib-view.h"
#include <iostream>

RayLibView::RayLibView(int square_size) : squareSize(square_size) {
    textures_['P'] = LoadTexture("assets/white-pawn.png");
    textures_['R'] = LoadTexture("assets/white-rook.png");
    textures_['N'] = LoadTexture("assets/white-knight.png");
    textures_['B'] = LoadTexture("assets/white-bishop.png");
    textures_['Q'] = LoadTexture("assets/white-queen.png");
    textures_['K'] = LoadTexture("assets/white-king.png");

    textures_['p'] = LoadTexture("assets/black-pawn.png");
    textures_['r'] = LoadTexture("assets/black-rook.png");
    textures_['n'] = LoadTexture("assets/black-knight.png");
    textures_['b'] = LoadTexture("assets/black-bishop.png");
    textures_['q'] = LoadTexture("assets/black-queen.png");
    textures_['k'] = LoadTexture("assets/black-king.png");

    font_ = LoadFontEx("assets/BodoniFLF-Bold.ttf", 48, nullptr, 0);
    SetTextureFilter(font_.texture, TEXTURE_FILTER_BILINEAR);

    for (auto& [k, tex] : textures_) {
        SetTextureFilter(tex, TEXTURE_FILTER_BILINEAR);
    }

    selected = {-1, -1};
}

RayLibView::~RayLibView() {
    for (auto& [k, t] : textures_) {
        UnloadTexture(t);
    }

    UnloadFont(font_);
}

void RayLibView::drawBoard(const Board& board) {
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            Color c = ((i + j) % 2 == 0) ? RAYWHITE : DARKGRAY;
            DrawRectangle(j * squareSize, i * squareSize, squareSize, squareSize, c);

            if (selected.first == i && selected.second == j) {
                DrawRectangle(j * squareSize, i * squareSize, squareSize, squareSize, Fade(GREEN, 0.5f));
            }
        }
    }

    drawLastMove(board);

    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            char ch = board.idAt(i, j);
            if (ch != '\0') {
                Texture2D tex = textures_.at(ch);
                Rectangle src = {0.0f, 0.0f, (float)tex.width, (float)tex.height};
                Rectangle dest = {
                    (float)(j * squareSize),
                    (float)(i * squareSize),
                    (float)squareSize,
                    (float)squareSize
                };
                DrawTexturePro(tex, src, dest, {0.0f, 0.0f}, 0.0f, WHITE);
            }
        }
    }

    if (selected.first != -1 && selected.second != -1) {
        const Piece* piece = board.getPiece(selected.first, selected.second);
        if (piece) {
            auto moves = piece->getMoves(selected.first, selected.second, board);
            for (const auto& [mi, mj] : moves) {
                int centerX = mj * squareSize + squareSize / 2;
                int centerY = mi * squareSize + squareSize / 2;
                DrawCircle(centerX, centerY, 10.0f, Fade(RED, 0.7f));
            }

            if (piece->getId() == 'K' && selected.first == 7 && selected.second == 4) {
                if (board.canCastleShort()) {
                    DrawCircle(6 * squareSize + squareSize / 2, 7 * squareSize + squareSize / 2, 10.0f, Fade(RED, 0.7f));
                }
                if (board.canCastleLong()) {
                    DrawCircle(2 * squareSize + squareSize / 2, 7 * squareSize + squareSize / 2, 10.0f, Fade(RED, 0.7f));
                }
            } else if (piece->getId() == 'k' && selected.first == 0 && selected.second == 4) {
                if (board.canCastleShort()) {
                    DrawCircle(6 * squareSize + squareSize / 2, 0 * squareSize + squareSize / 2, 10.0f, Fade(RED, 0.7f));
                }
                if (board.canCastleLong()) {
                    DrawCircle(2 * squareSize + squareSize / 2, 0 * squareSize + squareSize / 2, 10.0f, Fade(RED, 0.7f));
                }
            }
        }
    }

    if (alertTimer > 0.0f && !alertMsg_.empty()) {
        alertTimer -= GetFrameTime();
        drawAlert(alertMsg_.c_str());
    }
}

void RayLibView::drawTurn(const char* msg) {
    float fontSize = 40.0f;
    float spacing = 1.0f;

    Vector2 textSize = MeasureTextEx(font_, msg, fontSize, spacing);

    float boardHeight = 8.0f * squareSize;
    float panelHeight = GetScreenHeight() - boardHeight;

    Vector2 pos = {
        50.f,
        boardHeight + (panelHeight - textSize.y) / 2.0f
    };

    DrawTextEx(font_, msg, pos, fontSize, spacing, RAYWHITE);
}

std::string RayLibView::toCoord(int i, int j) {
    char letter = static_cast<char>('a' + j);
    char number = static_cast<char>('0' + (ROWS - i));
    return {letter, number};
}

void RayLibView::handleClick(Board& board) {
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        Vector2 click = GetMousePosition();
        int i = static_cast<int>(click.y) / squareSize;
        int j = static_cast<int>(click.x) / squareSize;

        if (!board.inside(i, j)) return;

        if (selected.first == -1 && selected.second == -1) {
            const Piece* p = board.getPiece(i, j);
            if (p && p->getColor() == board.getTurn()) {
                selected = {i, j};
            }
        } else {
            if (selected == std::make_pair(i, j)) {
                selected = {-1, -1};
                return;
            }

            const Piece* targetPiece = board.getPiece(i, j);
            if (targetPiece && targetPiece->getColor() == board.getTurn()) {
                selected = {i, j};
                return;
            }

            std::string org = toCoord(selected.first, selected.second);
            std::string dst = toCoord(i, j);
            std::string move = org + dst;

            const Piece* selectedPiece = board.getPiece(selected.first, selected.second);
            if (selectedPiece && (selectedPiece->getId() == 'K' || selectedPiece->getId() == 'k')) {
                if (move == "e1g1" || move == "e8g8") move = "O-O";
                else if (move == "e1c1" || move == "e8c8") move = "O-O-O";
            }

            auto result = board.movePiece(move.c_str());

            if (!result.first) {
                alertMsg_ = result.second;
                alertTimer = 2.0f;
            }
            else {
                alertMsg_.clear();
                alertTimer = 0.f;
            }

            selected = {-1, -1};
        }
    }
}

void RayLibView::drawLastMove(const Board& board) {
    std::string last_move = board.getLastMove();
    if (last_move.empty()) return;

    if (last_move == "O-O") {
        int row = (board.getTurn() == PieceColor::White) ? 0 : 7;
        DrawRectangle(4 * squareSize, row * squareSize, squareSize, squareSize, Fade(YELLOW, 0.5f));
        DrawRectangle(6 * squareSize, row * squareSize, squareSize, squareSize, Fade(YELLOW, 0.5f));
        return;
    }

    if (last_move == "O-O-O") {
        int row = (board.getTurn() == PieceColor::White) ? 0 : 7;
        DrawRectangle(4 * squareSize, row * squareSize, squareSize, squareSize, Fade(YELLOW, 0.5f));
        DrawRectangle(2 * squareSize, row * squareSize, squareSize, squareSize, Fade(YELLOW, 0.5f));
        return;
    }

    if (last_move.size() != 4) return;

    auto org = board.coordToIdx(&last_move[0]);
    auto dst = board.coordToIdx(&last_move[2]);

    DrawRectangle(org.second * squareSize, org.first * squareSize, squareSize, squareSize, Fade(YELLOW, 0.5f));
    DrawRectangle(dst.second * squareSize, dst.first * squareSize, squareSize, squareSize, Fade(YELLOW, 0.5f));
}

void RayLibView::drawAlert(const char* alert) {
    float fontSize = 30.0f;
    float spacing = 1.0f;

    Vector2 textSize = MeasureTextEx(font_, alert, fontSize, spacing);

    float boardWidth = 8.0f * squareSize;
    float boardHeight = 8.0f * squareSize;
    float panelHeight = GetScreenHeight() - boardHeight;

    Vector2 pos = {
        boardWidth - textSize.x - 20.0f,
        boardHeight + (panelHeight - textSize.y) / 2.0f
    };

    DrawTextEx(font_, alert, pos, fontSize, spacing, RED);
}
