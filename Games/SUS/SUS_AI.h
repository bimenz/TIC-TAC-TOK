#pragma once

#include "SUS.h"
#include "../../AI_Struct.h"

namespace SUS
{

  /**
   * @class SUS_AI
   * @brief Static AI class for SUS Tic-Tac-Toe
   */
  class SUS_AI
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
    int minimax(SUS_Board *board, Player<char> *current_player, Player<char> *other_player, bool is_maximizing);

  public:
    /**
     * @brief Calculates the best move for the current player
     * @param board The current game board
     * @param player The AI player
     * @param opponent The human/other player
     * @return An AI_move structure containing the best move and its score
     */
    AI_move<char> get_best_move(SUS_Board *board, Player<char> *player, Player<char> *opponent);
  };

}