#include "engine/Board.h"
#include "players/Bot.h"
#include <iostream>
#include <memory>
#include <sstream>
#include <string>

namespace {

std::string uciMoveToInternal(const Board& board, const std::string& uciMove) {
    if (uciMove.size() < 4) return uciMove;

    int fromCol = uciMove[0] - 'a';
    int fromRow = 8 - (uciMove[1] - '0');
    if (fromCol < 0 || fromCol > 7 || fromRow < 0 || fromRow > 7) {
        return uciMove.substr(0, 4);
    }

    const Piece* piece = board.getPiece(fromRow, fromCol);
    if (piece) {
        char id = piece->getId();
        if (id == 'K') {
            if (uciMove == "e1g1") return "O-O";
            if (uciMove == "e1c1") return "O-O-O";
        } else if (id == 'k') {
            if (uciMove == "e8g8") return "O-O";
            if (uciMove == "e8c8") return "O-O-O";
        }
    }

    // Board::makeMove usa 4 caracteres y corona automaticamente a dama
    return uciMove.substr(0, 4);
}

std::string internalMoveToUci(const Board& board, const std::string& move) {
    if (move.empty()) return "0000";

    if (move == "O-O") {
        return (board.getTurn() == PieceColor::White) ? "e1g1" : "e8g8";
    }
    if (move == "O-O-O") {
        return (board.getTurn() == PieceColor::White) ? "e1c1" : "e8c8";
    }

    if (move.size() == 4) {
        int fromCol = move[0] - 'a';
        int fromRow = 8 - (move[1] - '0');
        int toRow   = 8 - (move[3] - '0');
        if (fromCol >= 0 && fromCol <= 7 && fromRow >= 0 && fromRow <= 7) {
            const Piece* piece = board.getPiece(fromRow, fromCol);
            if (piece) {
                char id = piece->getId();
                if ((id == 'P' && toRow == 0) || (id == 'p' && toRow == 7)) {
                    return move + "q";
                }
            }
        }
    }

    return move;
}

} // namespace

int main() {
    auto board = std::make_unique<Board>();
    Bot bot;

    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream iss(line);
        std::string cmd;
        if (!(iss >> cmd)) continue;

        if (cmd == "uci") {
            std::cout << "id name rxgnar\n"
                      << "id author hugo molina\n"
                      << "uciok" << std::endl;
        } else if (cmd == "isready") {
            std::cout << "readyok" << std::endl;
        } else if (cmd == "ucinewgame") {
            board = std::make_unique<Board>();
        } else if (cmd == "position") {
            std::string token;
            if (!(iss >> token)) continue;

            if (token == "startpos") {
                board = std::make_unique<Board>();
                iss >> token; // Consume "moves" si existe
            } else if (token == "fen") {
                std::string fen;
                while (iss >> token && token != "moves") {
                    if (!fen.empty()) fen += ' ';
                    fen += token;
                }
                // Conecta aqui tu metodo para cargar FEN si lo tienes en Board.h
                // por ejemplo: board->loadFEN(fen);
            }

            if (token == "moves") {
                std::string move;
                while (iss >> move) {
                    std::string internal = uciMoveToInternal(*board, move);
                    board->makeMove(internal.c_str());
                }
            }
        } else if (cmd == "go") {
            std::string best = bot.getMove(*board);
            std::cout << "bestmove " << internalMoveToUci(*board, best) << std::endl;
        } else if (cmd == "quit") {
            break;
        }
    }

    return 0;
}
