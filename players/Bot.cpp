#include "Bot.h"
#include <cstring>

namespace {
constexpr int PAWN_PST[8][8] = {
    {  0,   0,   0,   0,   0,   0,   0,   0},
    { 50,  50,  50,  50,  50,  50,  50,  50},
    { 10,  10,  20,  30,  30,  20,  10,  10},
    {  5,   5,  10,  25,  25,  10,   5,   5},
    {  0,   0,   0,  20,  20,   0,   0,   0},
    {  5,  -5, -10,   0,   0, -10,  -5,   5},
    {  5,  10,  10, -20, -20,  10,  10,   5},
    {  0,   0,   0,   0,   0,   0,   0,   0}
};

constexpr int KNIGHT_PST[8][8] = {
    {-50, -40, -30, -30, -30, -30, -40, -50},
    {-40, -20,   0,   0,   0,   0, -20, -40},
    {-30,   0,  10,  15,  15,  10,   0, -30},
    {-30,   5,  15,  20,  20,  15,   5, -30},
    {-30,   0,  15,  20,  20,  15,   0, -30},
    {-30,   5,  10,  15,  15,  10,   5, -30},
    {-40, -20,   0,   5,   5,   0, -20, -40},
    {-50, -40, -30, -30, -30, -30, -40, -50}
};

constexpr int BISHOP_PST[8][8] = {
    {-20, -10, -10, -10, -10, -10, -10, -20},
    {-10,   0,   0,   0,   0,   0,   0, -10},
    {-10,   0,   5,  10,  10,   5,   0, -10},
    {-10,   5,   5,  10,  10,   5,   5, -10},
    {-10,   0,  10,  10,  10,  10,   0, -10},
    {-10,  10,  10,  10,  10,  10,  10, -10},
    {-10,   5,   0,   0,   0,   0,   5, -10},
    {-20, -10, -10, -10, -10, -10, -10, -20}
};

constexpr int ROOK_PST[8][8] = {
    {  0,   0,   0,   0,   0,   0,   0,   0},
    {  5,  10,  10,  10,  10,  10,  10,   5},
    { -5,   0,   0,   0,   0,   0,   0,  -5},
    { -5,   0,   0,   0,   0,   0,   0,  -5},
    { -5,   0,   0,   0,   0,   0,   0,  -5},
    { -5,   0,   0,   0,   0,   0,   0,  -5},
    { -5,   0,   0,   0,   0,   0,   0,  -5},
    {  0,   0,   0,   5,   5,   0,   0,   0}
};

constexpr int QUEEN_PST[8][8] = {
    {-20, -10, -10,  -5,  -5, -10, -10, -20},
    {-10,   0,   0,   0,   0,   0,   0, -10},
    {-10,   0,   5,   5,   5,   5,   0, -10},
    { -5,   0,   5,   5,   5,   5,   0,  -5},
    {  0,   0,   5,   5,   5,   5,   0,  -5},
    {-10,   5,   5,   5,   5,   5,   0, -10},
    {-10,   0,   5,   0,   0,   0,   0, -10},
    {-20, -10, -10,  -5,  -5, -10, -10, -20}
};

constexpr int KING_MID_PST[8][8] = {
    {-30, -40, -40, -50, -50, -40, -40, -30},
    {-30, -40, -40, -50, -50, -40, -40, -30},
    {-30, -40, -40, -50, -50, -40, -40, -30},
    {-30, -40, -40, -50, -50, -40, -40, -30},
    {-20, -30, -30, -40, -40, -30, -30, -20},
    {-10, -20, -20, -20, -20, -20, -20, -10},
    { 20,  20,   0,   0,   0,   0,  20,  20},
    { 20,  30,  10,   0,   0,  10,  30,  20}
};
} // namespace

int Bot::getPieceSquareValue(char pieceId, int row, int col) const {
    switch (std::tolower(static_cast<unsigned char>(pieceId))) {
        case 'p': return PAWN_PST[row][col];
        case 'n': return KNIGHT_PST[row][col];
        case 'b': return BISHOP_PST[row][col];
        case 'r': return ROOK_PST[row][col];
        case 'q': return QUEEN_PST[row][col];
        case 'k': return KING_MID_PST[row][col];
        default:  return 0;
    }
}

std::string Bot::getMove(Board& board) const {

    //Clear killer moves
    std::memset(killerMoves_, 0, sizeof(killerMoves_));

    bool isMaximizing = board.getTurn() == PieceColor::White;
    auto allMoves = board.getAllLegalMoves();

    if (allMoves.empty()) return "";

    std::string best_move = allMoves[0];


    //Iterative Deeping
    for (int currdepth = 1; currdepth <= DEPTH; ++currdepth) {
        int alpha = -INF;
        int beta = INF;
        int best_score = isMaximizing ? -INF : INF;
        std::string curr_best = allMoves[0];

        orderMoves(board, allMoves, 0, best_move.c_str());

        //Max
        if (isMaximizing) {
            for (const auto& s : allMoves) {
                UndoState undo = board.makeMove(s.c_str());
                int score = minimax(board, currdepth - 1, alpha, beta, false, 1);
                board.unmakeMove(undo);

                if (score > best_score) {
                    best_score = score;
                    curr_best = s;
                }
                alpha = std::max(alpha, best_score);
            }
        }
        //Min
        else {
            for (const auto& s : allMoves) {
                UndoState undo = board.makeMove(s.c_str());
                int score = minimax(board, currdepth - 1, alpha, beta, true, 1);
                board.unmakeMove(undo);

                if (score < best_score) {
                    best_score = score;
                    curr_best = s;
                }
                beta = std::min(beta, best_score);
            }
        }

        best_move = curr_best;
    }

    return best_move;
}

//Material + PST
int Bot::evaluate(const Board& board) const {
    int score = 0;

    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            const Piece* piece = board.getPiece(i, j);
            if (!piece) continue;

            char id = piece->getId();
            int val = board.getValPiece(id);
            int pstRow = (piece->getColor() == PieceColor::White) ? i : 7 - i;
            int totalVal = val + getPieceSquareValue(id, pstRow, j);

            if (piece->getColor() == PieceColor::White) {
                score += totalVal;
            } else {
                score -= totalVal;
            }
        }
    }

    return score;
}

int Bot::minimax(Board& board, int depth, int alpha, int beta, bool isMaximizing, int ply) const {
    if (board.isFiftyMoveDraw() || board.threeRepeats()) return 0;
    if (depth == 0) return evaluate(board);


    int alphaOrg = alpha;
    int betaOrg = beta;

    //Check if other branch calculated that board
    uint64_t hash = board.getHash();
    size_t it = hash & TT_MASK;
    const char* ttMove = nullptr;
    if (tt_[it].key == hash && tt_[it].flag != TTFlag::NONE) {
        const TTEntry* ref = &tt_[it];

        if (ref->move[0] != '\0') {
            ttMove = ref->move;
        }

        if (ref->depth >= depth) {
            if (ref->flag == TTFlag::EXACT) {
                return ref->score;
            } else if (ref->flag == TTFlag::LOWERBOUND && ref->score >= beta) {
                return ref->score;
            } else if (ref->flag == TTFlag::UPPERBOUND && ref->score <= alpha) {
                return ref->score;
            }
        }
    }

    auto allMoves = board.getAllLegalMoves();
    if (allMoves.empty()) {
        if (board.isInCheck(board.getTurn())) return isMaximizing ? -MATE - depth : MATE + depth;
        return STALEMTATE;
    }

    orderMoves(board, allMoves, ply, ttMove);
    int bestScore = isMaximizing ? -INF : INF;
    std::string bestMove = allMoves[0];

    //Max
    if (isMaximizing) {
        for (const std::string& s : allMoves) {
            UndoState undo = board.makeMove(s.c_str());
            int score = minimax(board, depth - 1, alpha, beta, false, ply + 1);

            if (score > bestScore) {
                bestScore = score;
                bestMove = s;
            }

            alpha = std::max(bestScore, alpha);

            bool prunning = (alpha >= beta);
            if (prunning) {
                bool isKiller = (!undo.isPromotion && undo.capturedPiece == nullptr);
                if (isKiller && ply < MAX_PLY && (std::strcmp(killerMoves_[ply][0], s.c_str()) != 0)) {
                    std::memcpy(killerMoves_[ply][1], killerMoves_[ply][0], sizeof(killerMoves_[ply][0]));
                    std::strncpy(killerMoves_[ply][0], s.c_str(), 5);
                    killerMoves_[ply][0][5] = '\0';
                }
            }
            board.unmakeMove(undo);
            if (prunning) { break; }
        }
    }
    //Min
    else {
        for (const std::string& s : allMoves) {
            UndoState undo = board.makeMove(s.c_str());
            int score = minimax(board, depth - 1, alpha, beta, true, ply + 1);

            if (score < bestScore) {
                bestScore = score;
                bestMove = s;
            }
            beta = std::min(beta, bestScore);

            bool prunning = (alpha >= beta);
            if (prunning) {
                bool isKiller = (!undo.isPromotion && undo.capturedPiece == nullptr);
                if (isKiller && ply < MAX_PLY && (std::strcmp(killerMoves_[ply][0], s.c_str()) != 0)) {
                    std::memcpy(killerMoves_[ply][1], killerMoves_[ply][0], sizeof(killerMoves_[ply][0]));
                    std::strncpy(killerMoves_[ply][0], s.c_str(), 5);
                    killerMoves_[ply][0][5] = '\0';
                }
            }

            board.unmakeMove(undo);
            if (prunning) { break; }
        }
    }

    TTFlag flag;
    if (bestScore <= alphaOrg) {
        flag = TTFlag::UPPERBOUND;
    } else if (bestScore >= betaOrg) {
        flag = TTFlag::LOWERBOUND;
    } else {
        flag = TTFlag::EXACT;
    }


    //Update hash table
    TTEntry entry{hash, bestScore, static_cast<int16_t>(depth), flag, ""};
    std::strncpy(entry.move, bestMove.c_str(), sizeof(entry.move) - 1);
    entry.move[sizeof(entry.move) - 1] = '\0';
    if (tt_[it].key != hash || depth >= tt_[it].depth) {
        tt_[it] = entry;
    }
    return bestScore;
}

void Bot::orderMoves(const Board& board, std::vector<std::string>& moves, int ply, const char* ttMove) const {
    auto scoreMove = [&](const std::string& move) -> int {
        if (ttMove && move == ttMove) return 1000000;

        int score = 0;
        if (move.size() == 4) {
            int fromCol = move[0] - 'a';
            int fromRow = 8 - (move[1] - '0');
            int toCol   = move[2] - 'a';
            int toRow   = 8 - (move[3] - '0');

            const Piece* attacker = board.getPiece(fromRow, fromCol);
            const Piece* victim   = board.getPiece(toRow, toCol);
            if (!attacker) return 0;

            if (victim) {
                // MVV-LVA: priorizar capturar piezas caras con piezas baratas
                score = 10 * board.getValPiece(victim->getId()) - board.getValPiece(attacker->getId());
            } else if ((attacker->getId() == 'P' || attacker->getId() == 'p') &&
                       std::make_pair(toRow, toCol) == board.getEnPassantTarget()) {
                // Captura al paso
                score = 10 * 100 - 100;
            }
        }

        if (score == 0 && ply < MAX_PLY) {
            if (killerMoves_[ply][0][0] != '\0' && move == killerMoves_[ply][0]) return 90;
            if (killerMoves_[ply][1][0] != '\0' && move == killerMoves_[ply][1]) return 80;
        }

        return score;
    };

    std::vector<std::pair<int, std::string>> scored;
    scored.reserve(moves.size());
    for (auto& m : moves) {
        int s = scoreMove(m);
        scored.emplace_back(s, std::move(m));
    }
    std::sort(scored.begin(), scored.end(), [](const auto& a, const auto& b) {
        return a.first > b.first;
    });
    for (size_t i = 0; i < moves.size(); ++i) {
        moves[i] = std::move(scored[i].second);
    }
}
