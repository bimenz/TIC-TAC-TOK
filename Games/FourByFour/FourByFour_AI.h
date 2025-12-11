/**
 * @file FourByFour_AI.h
 * @brief Artificial Intelligence for the 4x4 game
 * @author Hossam A.Menem @hossammenem
 * @date 2025
 * @version 1.0
 *
 * @details
 * This class implements a Minimax algorithm with Alpha-Beta pruning to determining
 * the optimal move. It evaluates board states based on mobility, center control,
 * and immediate threats.
 */

#ifndef FOURXFOUR_AI_H
#define FOURXFOUR_AI_H

#include "FourByFour_Board.h"
#include "FourByFour_Move.h"
#include "../../BoardGame_Classes.h"
#include <vector>

/**
 * @class FourByFour_AI
 * @brief Static class providing AI decision making capabilities
 */
class FourByFour_AI
{
public:
    static const int INF;               ///< Infinity value for score comparison
    static const int DEFAULT_DEPTH = 6; ///< Default recursion depth for Minimax
    static const int DX[4];             ///< X-direction vectors for adjacency checks
    static const int DY[4];             ///< Y-direction vectors for adjacency checks

    /**
     * @brief Calculates the best move for the current board state
     * @param board Pointer to the current game board
     * @param me Pointer to the AI player
     * @param opp Pointer to the opponent player
     * @param depth Recursion depth (default is 6)
     * @return Pointer to the best calculated FourByFour_Move
     *
     * @warning The caller is responsible for deleting the returned pointer.
     */
    static FourByFour_Move *get_best_move(
        FourByFour_Board *board,
        Player<char> *me,
        Player<char> *opp,
        int depth = DEFAULT_DEPTH);

private:
    /**
     * @brief Minimax recursive algorithm with Alpha-Beta pruning
     * @param board The current board state
     * @param me AI player
     * @param opp Opponent player
     * @param depth Current depth remaining
     * @param alpha Alpha value for pruning (best already explored option along path to root)
     * @param beta Beta value for pruning (best already explored option along path to root)
     * @param maximizing Boolean flag (true if AI's turn, false if Opponent's)
     * @param max_symbol Symbol of the maximizing player
     * @param min_symbol Symbol of the minimizing player
     * @return The heuristic score of the board
     */
    static int minimax(
        FourByFour_Board &board,
        Player<char> *me,
        Player<char> *opp,
        int depth,
        int alpha,
        int beta,
        bool maximizing,
        char max_symbol,
        char min_symbol);

    /**
     * @brief Generates all legal moves for a given symbol
     * @param board The board to analyze
     * @param symbol The player's symbol
     * @return Vector of valid FourByFour_Move objects
     */
    static std::vector<FourByFour_Move> generate_moves(
        const FourByFour_Board &board,
        char symbol);

    /**
     * @brief Heuristic evaluation function
     * @return Integer score representing the favorability of the board state
     */
    static int evaluate(
        const FourByFour_Board &board,
        char max_symbol,
        char min_symbol);

    static bool in_bounds(int x, int y);
    static int count_mobility(const FourByFour_Board &board, char symbol);
    static int count_center_control(const FourByFour_Board &board, char symbol);
    static int count_threats(const FourByFour_Board &board, char symbol);
    static bool has_immediate_win(const FourByFour_Board &board, Player<char> *player);
};

#endif // FOURXFOUR_AI_H