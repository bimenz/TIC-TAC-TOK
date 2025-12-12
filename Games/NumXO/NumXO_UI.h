/**
 * @file NumXO_UI.h
 * @brief User Interface for Numerical Tic-Tac-Toe
 * @author The Whole Team
 * @date 2025
 * @version 1.0
 *
 * @details
 * Handles I/O for the Numerical variant. Since players must choose both
 * a position AND a number, this UI is more complex than the standard one.
 * It manages the strict assignment of Odd numbers to Player 1 and Even
 * numbers to Player 2.
 */

#pragma once

#include "../../BoardGame_Classes.h"
#include <set>

/** @brief Macro for set of integers */
#define si std::set<int>

/**
 * @class NumXO_UI
 * @brief UI Handler for Numerical Tic-Tac-Toe
 */
class NumXO_UI : public UI<int>
{
public:
  /**
   * @brief Constructs the UI object
   */
  NumXO_UI();
  ~NumXO_UI() override = default;

  /**
   * @brief Custom setup for Numerical Players
   * @return Array of two Player pointers
   *
   * @details
   * Overrides the default setup because player symbols (numbers) are not
   * static characters like 'X' or 'O'.
   * - Player 1 is assigned ID 1 (representing Odd).
   * - Player 2 is assigned ID 2 (representing Even).
   */
  Player<int> **setup_players() override;

  /**
   * @brief Creates a player with a numeric identifier
   * @param name Player's name
   * @param num Player's ID/Symbol (1 for Odd, 2 for Even)
   * @param type PlayerType (Human/Computer)
   * @return Pointer to created Player
   */
  Player<int> *create_player(std::string &name, int num, PlayerType type) override;

  /**
   * @brief Prompts the user for a move
   * @param player Pointer to the current player
   * @return Pointer to Move<int>
   *
   * @details
   * 1. Displays available numbers for the player (Odds or Evens).
   * 2. Prompts for the number to place.
   * 3. Prompts for the coordinates (row, col).
   */
  Move<int> *get_move(Player<int> *player) override;

  /**
   * @brief Helper to print a set of available numbers
   * @param s The set of integers to display
   */
  static void print_available_nums(si s);

  virtual void display_board_matrix(const vector<vector<int>>& matrix) const;
};
