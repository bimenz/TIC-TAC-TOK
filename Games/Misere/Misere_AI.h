/**
 * @file Misere_AI.h
 * @brief AI Implementation for Misere Tic-Tac-Toe
 * @author Amar Ayman @3mortal-dev
 * @date 2025
 * @version 1.0
 *
 * @details
 * This class provides a Minimax algorithm specialized for the Misere variant.
 * Since the goal is to avoid 3-in-a-row, the scoring logic in Minimax is
 * inverted compared to standard games (or simply optimized to avoid `is_lose`).
 */

#pragma once

#include "Misere.h" // Assuming this includes Misere_Board.h and dependencies

/**
 * @struct AI_move
 * @brief Helper structure to store a move and its associated score
 *
 * Used by the Minimax algorithm to return the best move found for a specific
 * board state.
 *
 * @tparam any_type The type of the symbol (e.g., char)
 */
template <class any_type>
struct AI_move
{
  /** @brief Default constructor */
  AI_move() : move(nullptr), score(0) {}

  /** @brief Constructor with score only */
  AI_move(int Score) : score(Score) {}

  /** @brief Constructor with score and move pointer */
  AI_move(int Score, Move<char> *Move) : score(Score), move(Move) {}

  Move<char> *move; ///< Pointer to the move object
  int score;        ///< Score value (e.g., 10 for win, -10 for loss)
};

/**
 * @class Misere_AI
 * @brief Static AI class for Misere Tic-Tac-Toe
 */
class Misere_AI
{
private:
  /**
   * @brief Recursive Minimax algorithm
   * @param board The current board state
   * @param current_player The player currently analyzing moves
   * @param other_player The opponent
   * @param is_maximizing Boolean flag to toggle between maximizing and minimizing layers
   * @return The best score for the current board state
   *
   * @note Uses a boolean flag `is_maximizing` to handle the turn logic explicitly,
   * ensuring the algorithm correctly identifies who is trying to force a loss on whom.
   */
  int minimax(Misere_Board *board, Player<char> *current_player, Player<char> *other_player, bool is_maximizing);

public:
  /**
   * @brief Calculates the best move for the current player
   * @param board The current game board
   * @param player The AI player
   * @param opponent The human/other player
   * @return An AI_move structure containing the best move and its score
   */
  AI_move<char> get_best_move(Misere_Board *board, Player<char> *player, Player<char> *opponent);
};