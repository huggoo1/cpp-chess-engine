#include "engine/Board.h"
#include "players/Bot.h"
#include <raylib.h>
#include "view/raylib-view.h"
#include <cstdlib>
#include <ctime>

#if defined(PLATFORM_WEB)
    #include <emscripten/emscripten.h>
#endif

const int SQUARE_SIZE = 100;
const int SIZE = 8 * SQUARE_SIZE;
const int OFFSET = 100;

struct GameState {
    Board board;
    RayLibView view;
    Bot bot;
    float timer = 0.0f;

    GameState() : view(SQUARE_SIZE) {}
};

void UpdateDrawFrame(void* arg) {
    GameState* state = static_cast<GameState*>(arg);
    Board& board = state->board;
    RayLibView& view = state->view;
    Bot& bot = state->bot;
    float& timer = state->timer;

    bool hasMoves = board.hasLegalMoves(board.getTurn());
    bool inCheck = board.isInCheck(board.getTurn());
    bool isCheckmate = (!hasMoves && inCheck);
    bool isStalemate = (!hasMoves && !inCheck) || board.threeRepeats();

    if (!isCheckmate && !isStalemate) {
        if (board.getTurn() == PieceColor::White) {
            view.handleClick(board);
            timer = 0.0f;
        } else {
            timer += GetFrameTime();
            if (timer >= 0.35f) {
                std::string m = bot.getMove(board);
                if (!m.empty()) {
                    board.movePiece(m.c_str());
                }
                timer = 0.0f;
            }
        }
    }

    // DRAW
    BeginDrawing();
    ClearBackground(BLACK);
    view.drawBoard(board);
    if (isCheckmate) view.drawTurn("CHECKMATE");
    else if (isStalemate) view.drawTurn("STALEMATE");
    else view.drawTurn(board.turnToText());
    EndDrawing();
}

int main() {
    InitWindow(SIZE, SIZE + OFFSET, "Chess Engine");
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    {
        GameState state;

#if defined(PLATFORM_WEB)
        // En web el navegador controla los FPS (fps = 0)
        emscripten_set_main_loop_arg(UpdateDrawFrame, &state, 0, 1);
#else
        SetTargetFPS(60);
        while (!WindowShouldClose()) {
            UpdateDrawFrame(&state);
        }
#endif
    }

    CloseWindow();
    return 0;
}
