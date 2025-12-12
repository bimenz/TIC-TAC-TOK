#include "FourByFour_AI.h"
#include <algorithm>

const int FourByFour_AI::INF = 1000000;
const int FourByFour_AI::DX[4] = {-1, 1, 0, 0};
const int FourByFour_AI::DY[4] = {0, 0, -1, 1};

bool FourByFour_AI::in_bounds(int x, int y) {
    return x >= 0 && x < 4 && y >= 0 && y < 4;
}

std::vector<FourByFour_Move> FourByFour_AI::generate_moves(
    const FourByFour_Board& board,
    char symbol
) {
    std::vector<FourByFour_Move> moves;
    auto grid = board.get_board_matrix();

    for (int x = 0; x < 4; ++x) {
        for (int y = 0; y < 4; ++y) {
            if (grid[x][y] != symbol) continue;

            for (int d = 0; d < 4; ++d) {
                int nx = x + DX[d];
                int ny = y + DY[d];

                if (in_bounds(nx, ny) && grid[nx][ny] == ' ') {
                    moves.emplace_back(x, y, nx, ny, symbol);
                }
            }
        }
    }

    return moves;
}

int FourByFour_AI::count_mobility(const FourByFour_Board& board, char symbol) {
    return static_cast<int>(generate_moves(board, symbol).size());
}

int FourByFour_AI::count_center_control(const FourByFour_Board& board, char symbol) {
    auto grid = board.get_board_matrix();
    int count = 0;

    // Center squares: (1,1), (1,2), (2,1), (2,2)
    if (grid[1][1] == symbol) ++count;
    if (grid[1][2] == symbol) ++count;
    if (grid[2][1] == symbol) ++count;
    if (grid[2][2] == symbol) ++count;

    return count;
}

int FourByFour_AI::count_threats(const FourByFour_Board& board, char symbol) {
    auto grid = board.get_board_matrix();
    int threats = 0;

    // Check all possible lines of 3
    // Horizontal lines
    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col <= 1; ++col) {
            int sym_count = 0;
            int empty_count = 0;

            for (int k = 0; k < 3; ++k) {
                char c = grid[row][col + k];
                if (c == symbol) ++sym_count;
                else if (c == ' ') ++empty_count;
            }

            // Two of ours + one empty = threat
            if (sym_count == 2 && empty_count == 1) ++threats;
        }
    }

    // Vertical lines
    for (int col = 0; col < 4; ++col) {
        for (int row = 0; row <= 1; ++row) {
            int sym_count = 0;
            int empty_count = 0;

            for (int k = 0; k < 3; ++k) {
                char c = grid[row + k][col];
                if (c == symbol) ++sym_count;
                else if (c == ' ') ++empty_count;
            }

            if (sym_count == 2 && empty_count == 1) ++threats;
        }
    }

    // Diagonal lines (top-left to bottom-right)
    for (int row = 0; row <= 1; ++row) {
        for (int col = 0; col <= 1; ++col) {
            int sym_count = 0;
            int empty_count = 0;

            for (int k = 0; k < 3; ++k) {
                char c = grid[row + k][col + k];
                if (c == symbol) ++sym_count;
                else if (c == ' ') ++empty_count;
            }

            if (sym_count == 2 && empty_count == 1) ++threats;
        }
    }

    // Anti-diagonal lines (top-right to bottom-left)
    for (int row = 0; row <= 1; ++row) {
        for (int col = 2; col < 4; ++col) {
            int sym_count = 0;
            int empty_count = 0;

            for (int k = 0; k < 3; ++k) {
                char c = grid[row + k][col - k];
                if (c == symbol) ++sym_count;
                else if (c == ' ') ++empty_count;
            }

            if (sym_count == 2 && empty_count == 1) ++threats;
        }
    }

    return threats;
}

bool FourByFour_AI::has_immediate_win(const FourByFour_Board& board, Player<char>* player) {
    if (!player) return false;

    char symbol = player->get_symbol();
    auto moves = generate_moves(board, symbol);

    for (const auto& move : moves) {
        FourByFour_Board next(board);
        next.update_board(const_cast<FourByFour_Move*>(&move));

        if (next.is_win(player)) {
            return true;
        }
    }

    return false;
}

int FourByFour_AI::evaluate(
    const FourByFour_Board& board,
    char max_symbol,
    char min_symbol
) {
    int score = 0;

    // Mobility difference
    int my_mobility = count_mobility(board, max_symbol);
    int opp_mobility = count_mobility(board, min_symbol);
    score += (my_mobility - opp_mobility);

    // Center control
    int my_center = count_center_control(board, max_symbol);
    int opp_center = count_center_control(board, min_symbol);
    score += 2 * (my_center - opp_center);

    // Threats (two-in-a-row with open third)
    int my_threats = count_threats(board, max_symbol);
    int opp_threats = count_threats(board, min_symbol);
    score += 3 * (my_threats - opp_threats);

    // Quick tactical cues: winning move available / threat against us
    // We use lightweight dummy players to reuse is_win.
    Player<char> max_p("max", max_symbol, PlayerType::COMPUTER);
    Player<char> min_p("min", min_symbol, PlayerType::COMPUTER);
    if (has_immediate_win(board, &max_p)) {
        return INF / 2; // strong incentive
    }
    if (has_immediate_win(board, &min_p)) {
        return -INF / 2; // urgent to defend
    }

    return score;
}

int FourByFour_AI::minimax(
    FourByFour_Board& board,
    Player<char>* me,
    Player<char>* opp,
    int depth,
    int alpha,
    int beta,
    bool maximizing,
    char max_symbol,
    char min_symbol
) {
    // Terminal checks based on the current board state.
    if (board.is_win(me)) {
        return INF - (DEFAULT_DEPTH - depth); // Prefer faster wins
    }

    if (board.is_win(opp)) {
        return -INF + (DEFAULT_DEPTH - depth); // Prefer slower losses
    }

    if (depth == 0) {
        return evaluate(board, max_symbol, min_symbol);
    }

    char current_symbol = maximizing ? max_symbol : min_symbol;
    std::vector<FourByFour_Move> moves = generate_moves(board, current_symbol);

    // If no moves, evaluate the static position.
    if (moves.empty()) {
        return evaluate(board, max_symbol, min_symbol);
    }

    if (maximizing) {
        int max_eval = -INF;

        for (const auto& move : moves) {
            FourByFour_Board next(board);
            next.update_board(const_cast<FourByFour_Move*>(&move));

            int eval = minimax(next, me, opp, depth - 1, alpha, beta,
                               false, max_symbol, min_symbol);

            max_eval = std::max(max_eval, eval);
            alpha = std::max(alpha, eval);

            if (beta <= alpha) {
                break; // Beta cutoff
            }
        }

        return max_eval;
    } else {
        int min_eval = INF;

        for (const auto& move : moves) {
            FourByFour_Board next(board);
            next.update_board(const_cast<FourByFour_Move*>(&move));

            int eval = minimax(next, me, opp, depth - 1, alpha, beta,
                               true, max_symbol, min_symbol);

            min_eval = std::min(min_eval, eval);
            beta = std::min(beta, eval);

            if (beta <= alpha) {
                break; // Alpha cutoff
            }
        }

        return min_eval;
    }
}

FourByFour_Move* FourByFour_AI::get_best_move(
    FourByFour_Board* board,
    Player<char>* me,
    Player<char>* opp,
    int depth
) {
    if (!board || !me || !opp) return nullptr;

    char my_symbol = me->get_symbol();
    char opp_symbol = opp->get_symbol();

    FourByFour_Board root = *board; // work on a copy
    std::vector<FourByFour_Move> moves = generate_moves(root, my_symbol);

    if (moves.empty()) {
        return nullptr;
    }

    FourByFour_Move best_move = moves[0];
    int best_score = -INF;
    int alpha = -INF;
    int beta = INF;

    for (const auto& move : moves) {
        FourByFour_Board next(root);
        next.update_board(const_cast<FourByFour_Move*>(&move));

        // Immediate win check
        if (next.is_win(me)) {
            return new FourByFour_Move(move);
        }

        // If the opponent has a direct winning reply, heavily penalize
        if (has_immediate_win(next, opp)) {
            continue; // prefer any move that avoids giving a 1-ply loss
        }

        int score = minimax(next, me, opp, depth - 1, alpha, beta,
                            false, my_symbol, opp_symbol);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }

        alpha = std::max(alpha, score);
    }

    return new FourByFour_Move(best_move);
}