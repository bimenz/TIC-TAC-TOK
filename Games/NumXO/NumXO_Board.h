/**
 * @file NumXO_Board.h
 * @brief Implementation of the Numerical Tic-Tac-Toe Board
 * @author The Whole Team
 * @date 2025
 * @version 1.0
 *
 * @details
 * This class implements the Numerical Tic-Tac-Toe variant.
 * Instead of X and O, players use numbers. One player uses odd numbers
 * (1, 3, 5, 7, 9) and the other uses even numbers (2, 4, 6, 8).
 *
 * @section rules Game Rules
 * - Board Size: 3x3
 * - Player 1: Uses Odd numbers (1, 3, 5, 7, 9).
 * - Player 2: Uses Even numbers (2, 4, 6, 8).
 * - Win Condition: Three numbers in a row, column, or diagonal sum to 15.
 * - Draw Condition: All cells filled without any line summing to 15.
 */

#pragma once

#include "../../BoardGame_Classes.h"
#include <set>

/** @brief Macro for set of integers to simplify type declarations */
#define si std::set<int>

/**
 * @class NumXO_Board
 * @brief Manages the board and logic for Numerical Tic-Tac-Toe
 *
 * Inherits from Board<int> (as the board stores integers). It tracks
 * used numbers to prevent duplicates and validates moves based on
 * available odd/even sets.
 */
class NumXO_Board final : public Board<int>
{
  /**
   * @brief Value representing an empty cell
   *
   * 0 is used because valid moves are strictly positive integers (1-9).
   */
  int blank_symbol = 0;

  /**
   * @brief Tracks all numbers currently placed on the board
   *
   * Used to validate that a player does not try to use a number that
   * has already been played.
   */
  si used_nums;

public:
  /**
   * @brief Constructs the Numerical Tic-Tac-Toe Board
   *
   * Initializes a 3x3 grid with 0s (blank_symbol).
   */
  NumXO_Board();

  /**
   * @brief Updates the board with a move
   * @param move Pointer to Move<int> containing the number and coordinates
   * @return true if move is valid (cell empty, number available, correct parity), false otherwise
   *
   * @details
   * Validates:
   * 1. Coordinates are within bounds.
   * 2. Cell is empty (0).
   * 3. Number has not been used yet.
   * 4. Number belongs to the player's set (Odd vs Even).
   */
  bool update_board(Move<int> *move) override;

  /**
   * @brief Checks if a player has won
   * @param player Pointer to the player
   * @return true if any row, column, or diagonal sums to 15
   */
  bool is_win(Player<int> *player) override;

  /**
   * @brief Checks if a player has lost
   * @return Always false (Standard implementation)
   */
  bool is_lose(Player<int> *) override { return false; };

  /**
   * @brief Checks for a draw
   * @param player Pointer to the player
   * @return true if board is full and no winning sum exists
   */
  bool is_draw(Player<int> *player) override;

  /**
   * @brief Checks if the game is over
   * @param player Pointer to the player
   * @return true if Win or Draw
   */
  bool game_is_over(Player<int> *player) override;

  /**
   * @brief Checks if a specific number is available for use
   * @param num The number to check
   * @return true if the number is not in `used_nums`
   */
  bool is_num_available(int num) const;

  /**
   * @brief Retrieves the set of numbers available to a specific player
   * @param player Pointer to the player
   * @return Set of integers (Odds for Player 1, Evens for Player 2) that haven't been used
   */
  si get_available_nums(const Player<int> *player) const;
};