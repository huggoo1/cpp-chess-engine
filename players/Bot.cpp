#include "Bot.h"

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
    bool isMaximizing = board.getTurn() == PieceColor::White;
    auto allMoves = board.getAllLegalMoves();

    if (allMoves.empty()) return "";

    orderMoves(board, allMoves);

    std::string best_move = allMoves[0];
    int best_score = (isMaximizing)? -INF : INF;

    int alpha = -INF;
    int beta = INF;

    if (isMaximizing){
        for (const auto& s : allMoves) {
            const char* m = s.c_str();

            UndoState undo = board.makeMove(m);
            int score = minimax(board, DEPTH-1, alpha, beta, !isMaximizing);
            board.unmakeMove(undo);

            if (score > best_score) {
                alpha = std::max(alpha, score);
                best_score = score;
                best_move = s;
            }
        }
    }

    else {
        for (const auto& s : allMoves) {
            const char* m = s.c_str();

            UndoState undo = board.makeMove(m);
            int score = minimax(board, DEPTH-1, alpha, beta, !isMaximizing);
            board.unmakeMove(undo);

            if (score < best_score) {
                beta = std::min(beta, score);
                best_score = score;
                best_move = s;
            }
        }
    }

    return best_move;
}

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

int Bot::minimax(Board& board, int depth, int alpha, int beta, bool isMaximizing) const {
    if (board.isFiftyMoveDraw() || board.threeRepeats()) return 0;


    int alphaOrg = alpha;
    int betaOrg = beta;

    uint64_t hash = board.getHash();
    size_t it = hash & TT_MASK;

    if(tt_[it].key == hash && tt_[it].flag != TTFlag::NONE && tt_[it].depth >= depth){
        const auto ref = &tt_[it];
        if (ref->flag == TTFlag::EXACT) {
            return ref->score;
        } else if (ref->flag == TTFlag::LOWERBOUND) {
            alpha = std::max(alpha, ref->score);
        } else if (ref->flag == TTFlag::UPPERBOUND) {
            beta = std::min(beta, ref->score);
        }
        if (alpha >= beta) {
            return ref->score;
        }
    }

    if (depth == 0) return evaluate(board);

    auto allMoves = board.getAllLegalMoves();
    if (allMoves.empty()) {
        if (board.isInCheck(board.getTurn())) return (isMaximizing)? -MATE - depth : MATE + depth;
        else return STALEMTATE;
    }

    orderMoves(board, allMoves);

    int bestScore = (isMaximizing)? -INF : INF;

    if (isMaximizing) {
        for (const std::string& s: allMoves) {
            const char* m = s.c_str();
            UndoState undo = board.makeMove(m);
            bestScore = std::max(bestScore, minimax(board, depth-1, alpha, beta, !isMaximizing));
            board.unmakeMove(undo);
            alpha = std::max(bestScore, alpha);
            if (alpha >= beta) break;
        }
    }
    else {
        for (const std::string& s: allMoves) {
            const char* m = s.c_str();
            UndoState undo = board.makeMove(m);
            bestScore = std::min(bestScore, minimax(board, depth-1, alpha, beta, !isMaximizing));
            board.unmakeMove(undo);
            beta = std::min(beta, bestScore);
            if (beta <= alpha) break;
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
    tt_[it] = {hash, bestScore, static_cast<int16_t>(depth), flag};

    return bestScore;

}

void Bot::orderMoves(const Board& board, std::vector<std::string>& moves) const {
    auto scoreMove = [&](const std::string& move) -> int {
        if (move.size() != 4) return 0; // O-O y O-O-O

        int fromCol = move[0] - 'a';
        int fromRow = 8 - (move[1] - '0');
        int toCol   = move[2] - 'a';
        int toRow   = 8 - (move[3] - '0');

        const Piece* attacker = board.getPiece(fromRow, fromCol);
        const Piece* victim   = board.getPiece(toRow, toCol);
        if (!attacker) return 0;

        int score = 0;

        if (victim) {
            // MVV-LVA: priorizar capturar piezas caras con piezas baratas
            score += 10 * board.getValPiece(victim->getId())
                   - board.getValPiece(attacker->getId());
        } else if ((attacker->getId() == 'P' || attacker->getId() == 'p') &&
                   std::make_pair(toRow, toCol) == board.getEnPassantTarget()) {
            // Captura al paso
            score += 10 * 100 - 100;
        }

        return score;
    };

    std::sort(moves.begin(), moves.end(), [&](const std::string& a, const std::string& b) {
        return scoreMove(a) > scoreMove(b);
    });
}
