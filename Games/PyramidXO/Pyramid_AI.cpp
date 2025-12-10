#include "Pyramid_AI.h"
#include <climits>
#include <algorithm>
#include <array>

using namespace std;

const int Pyramid_AI::INF = 10000;

bool Pyramid_AI::is_valid_cell(int row, int col) {
    if (row == 0) return col == 2;
    if (row == 1) return col >= 1 && col <= 3;
    if (row == 2) return col >= 0 && col < 5;
    return false;
}

vector<pair<int, int>> Pyramid_AI::generate_moves(const Pyramid_Board& board) {
    vector<pair<int, int>> moves;
    auto matrix = board.get_board_matrix();
    
    for (int r = 0; r < board.get_rows(); ++r) {
        for (int c = 0; c < board.get_columns(); ++c) {
            if (is_valid_cell(r, c) && matrix[r][c] == '.') {
                moves.emplace_back(r, c);
            }
        }
    }
    return moves;
}

bool Pyramid_AI::has_immediate_win(Pyramid_Board& board, Player<char>* player, char symbol) {
    // Create a temporary player with the symbol to check win
    Player<char> temp_player("Temp", symbol, PlayerType::COMPUTER);
    return board.is_win(&temp_player);
}

int Pyramid_AI::count_line_potential(const Pyramid_Board& board, char symbol, char opp_symbol) {
    vector<array<pair<int, int>, 3>> winning_lines = {
        {{pair{0, 2}, pair{1, 2}, pair{2, 2}}},  // Vertical
        {{pair{0, 2}, pair{1, 1}, pair{2, 0}}},  // Diagonal left
        {{pair{0, 2}, pair{1, 3}, pair{2, 4}}},  // Diagonal right
        {{pair{1, 1}, pair{1, 2}, pair{1, 3}}},  // Middle horizontal
        {{pair{2, 0}, pair{2, 1}, pair{2, 2}}}, // Base horizontal 1
        {{pair{2, 1}, pair{2, 2}, pair{2, 3}}},  // Base horizontal 2
        {{pair{2, 2}, pair{2, 3}, pair{2, 4}}}   // Base horizontal 3
    };
    
    auto matrix = board.get_board_matrix();
    int score = 0;
    
    for (const auto& line : winning_lines) {
        int my_count = 0;
        int opp_count = 0;
        
        for (const auto& pos : line) {
            char cell = matrix[pos.first][pos.second];
            if (cell == symbol) my_count++;
            else if (cell == opp_symbol) opp_count++;
        }
        
        // Score based on line potential
        if (my_count == 3) score += 1000;  // Win
        else if (opp_count == 3) score -= 1000;  // Loss
        else if (my_count == 2 && opp_count == 0) score += 100;  // Two in a row, open
        else if (opp_count == 2 && my_count == 0) score -= 100;  // Block opponent
        else if (my_count == 1 && opp_count == 0) score += 10;    // One in a row
        else if (opp_count == 1 && my_count == 0) score -= 10;   // Opponent has one
    }
    
    return score;
}

int Pyramid_AI::evaluate(Pyramid_Board& board, char max_symbol, char min_symbol) {
    // Check for immediate wins/losses
    Player<char> temp_max("Temp", max_symbol, PlayerType::COMPUTER);
    Player<char> temp_min("Temp", min_symbol, PlayerType::COMPUTER);
    
    if (board.is_win(&temp_max)) return INF;
    if (board.is_win(&temp_min)) return -INF;
    if (board.is_draw(&temp_max)) return 0;
    
    // Evaluate based on line potential
    return count_line_potential(board, max_symbol, min_symbol);
}

int Pyramid_AI::minimax(
    Pyramid_Board& board,
    Player<char>* me,
    Player<char>* opp,
    int depth,
    int alpha,
    int beta,
    bool maximizing,
    char max_symbol,
    char min_symbol
) {
    // Base cases
    Player<char>* current = maximizing ? me : opp;
    char current_symbol = maximizing ? max_symbol : min_symbol;
    
    if (board.is_win(current)) {
        return maximizing ? INF - depth : -INF + depth;  // Prefer faster wins
    }
    
    Player<char>* other = maximizing ? opp : me;
    if (board.is_win(other)) {
        return maximizing ? -INF + depth : INF - depth;
    }
    
    if (board.is_draw(current) || depth == 0) {
        return evaluate(board, max_symbol, min_symbol);
    }
    
    vector<pair<int, int>> moves = generate_moves(board);
    if (moves.empty()) {
        return evaluate(board, max_symbol, min_symbol);
    }
    
    if (maximizing) {
        int best_score = -INF;
        for (const auto& move : moves) {
            Move<char> test_move(move.first, move.second, max_symbol);
            board.update_board(&test_move);
            
            int score = minimax(board, me, opp, depth - 1, alpha, beta, false, max_symbol, min_symbol);
            
            Move<char> undo_move(move.first, move.second, 0);
            board.update_board(&undo_move);
            
            best_score = max(best_score, score);
            alpha = max(alpha, score);
            if (beta <= alpha) break;
        }
        return best_score;
    } else {
        int best_score = INF;
        for (const auto& move : moves) {
            Move<char> test_move(move.first, move.second, min_symbol);
            board.update_board(&test_move);
            
            int score = minimax(board, me, opp, depth - 1, alpha, beta, true, max_symbol, min_symbol);
            
            Move<char> undo_move(move.first, move.second, 0);
            board.update_board(&undo_move);
            
            best_score = min(best_score, score);
            beta = min(beta, score);
            if (beta <= alpha) break;
        }
        return best_score;
    }
}

Move<char>* Pyramid_AI::get_best_move(
    Pyramid_Board* board,
    Player<char>* me,
    Player<char>* opp,
    int depth
) {
    char my_symbol = me->get_symbol();
    char opp_symbol = opp->get_symbol();
    
    vector<pair<int, int>> moves = generate_moves(*board);
    if (moves.empty()) {
        return nullptr;
    }
    
    int best_score = -INF;
    pair<int, int> best_move_pos = moves[0];
    
    // Check for immediate win
    for (const auto& move : moves) {
        Move<char> test_move(move.first, move.second, my_symbol);
        board->update_board(&test_move);
        
        if (has_immediate_win(*board, me, my_symbol)) {
            Move<char> undo_move(move.first, move.second, 0);
            board->update_board(&undo_move);
            return new Move<char>(move.first, move.second, my_symbol);
        }
        
        Move<char> undo_move(move.first, move.second, 0);
        board->update_board(&undo_move);
    }
    
    // Check for immediate block (opponent win)
    for (const auto& move : moves) {
        Move<char> test_move(move.first, move.second, opp_symbol);
        board->update_board(&test_move);
        
        if (has_immediate_win(*board, opp, opp_symbol)) {
            Move<char> undo_move(move.first, move.second, 0);
            board->update_board(&undo_move);
            return new Move<char>(move.first, move.second, my_symbol);
        }
        
        Move<char> undo_move(move.first, move.second, 0);
        board->update_board(&undo_move);
    }
    
    // Use minimax to find best move
    for (const auto& move : moves) {
        Move<char> test_move(move.first, move.second, my_symbol);
        board->update_board(&test_move);
        
        int score = minimax(*board, me, opp, depth - 1, -INF, INF, false, my_symbol, opp_symbol);
        
        Move<char> undo_move(move.first, move.second, 0);
        board->update_board(&undo_move);
        
        if (score > best_score) {
            best_score = score;
            best_move_pos = move;
        }
    }
    
    return new Move<char>(best_move_pos.first, best_move_pos.second, my_symbol);
}
