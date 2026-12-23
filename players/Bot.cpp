#include "Bot.h"

std::string Bot::getMove(Board& board) const{
    auto moves = board.getAllLegalMoves();
    if (moves.empty()) return "";
    return moves[std::rand() % moves.size()];
}
