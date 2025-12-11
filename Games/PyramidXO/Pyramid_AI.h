/**
 * @file Pyramid_AI.h
 * @brief AI Implementation for Pyramid Tic-Tac-Toe
 * @author Hossam Khero @hossammenem
 * @date 2025
 * @version 1.0
 *
 * @details
 * Implements a Minimax algorithm with Alpha-Beta pruning tailored for the
 * pyramid geometry. The evaluation function prioritizes lines that are
 * almost complete (2 out of 3 symbols) and center control.
 */

#ifndef PYRAMID_AI_H
#define PYRAMID_AI_H

#include "Pyramid_Board.h"
#include "../../BoardGame_Classes.h"
#include <vector>
#include <utility>

/**
 * @class Pyramid_AI
 * @brief Static AI engine for the Pyramid game
 */
class Pyramid_AI
{
public:
    static const int INF;               ///< Infinity value for scoring
    static const int DEFAULT_DEPTH = 9; ///< Recursion depth (9 covers most of the small board)

    /**
     * @brief Calculates the best move for the AI
     * @param board The current board state
     * @param me The AI player
     * @param opp The opponent
     * @param depth Search depth
     * @return Pointer to the best Move found
     */
    static Move<char> *get_best_move(
        Pyramid_Board *board,
        Player<char> *me,
        Player<char> *opp,
        int depth = DEFAULT_DEPTH);

private:
    /**
     * @brief Minimax recursive function
     * @param board Current board state
     * @param me AI player
     * @param opp Opponent
     * @param depth Remaining depth
     * @param alpha Alpha value (maximizer best)
     * @param beta Beta value (minimizer best)
     * @param maximizing true if current layer is maximizing
     * @param max_symbol AI symbol
     * @param min_symbol Opponent symbol
     * @return Heuristic score of the board
     */
    static int minimax(
        Pyramid_Board &board,
        Player<char> *me,
        Player<char> *opp,
        int depth,
        int alpha,
        int beta,
        bool maximizing,
        char max_symbol,
        char min_symbol);

    /**
     * @brief Generates all valid empty cells on the pyramid
     * @param board The board to scan
     * @return Vector of (row, col) pairs
     */
    static vector<pair<int, int>> generate_moves(const Pyramid_Board &board);

    /**
     * @brief Evaluates the board state
     * @return Score (positive for AI advantage, negative for opponent)
     */
    static int evaluate(
        Pyramid_Board &board,
        char max_symbol,
        char min_symbol);

    static bool is_valid_cell(int row, int col);

    /**
     * @brief Counts lines that have specific potential (e.g., 2 X's and 1 Empty)
     */
    static int count_line_potential(const Pyramid_Board &board, char symbol, char opp_symbol);

    /**
     * @brief Checks if a winning move is immediately available
     */
    static bool has_immediate_win(Pyramid_Board &board, Player<char> *player, char symbol);
};

#endif