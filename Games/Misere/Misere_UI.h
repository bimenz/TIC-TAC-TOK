/**
 * @file Misere_UI.h
 * @brief User Interface for Misere Tic-Tac-Toe
 * @author Amar Ayman @3mortal-dev
 * @date 2025
 * @version 1.0
 *
 * @details
 * Handles user interactions for the Misere game. It prompts users for moves
 * and creates players, linking the specific AI logic if a computer player
 * is selected.
 */

#pragma once
#include <string>
#include "../../BoardGame_Classes.h"
#include "Misere_AI.h"

/**
 * @class Misere_UI
 * @brief UI Handler for Misere Tic-Tac-Toe
 */
class Misere_UI : public UI<char>
{
public:
  /**
   * @brief Constructs the UI
   */
  Misere_UI();

  /**
   * @brief Destroys the UI
   */
  ~Misere_UI() override = default;

  /**
   * @brief Creates a player for the Misere game
   * @param name Player's name
   * @param symbol Player's symbol ('X' or 'O')
   * @param type PlayerType (Human or Computer)
   * @return Pointer to the newly created Player object
   *
   * @details
   * If `type` is PlayerType::COMPUTER, this method initializes a player
   * capable of using the `Misere_AI` class for decision making.
   */
  Player<char> *create_player(string &name, char symbol, PlayerType type) override;

  /**
   * @brief Prompts the user for a move
   * @param player Pointer to the current player
   * @return Pointer to the Move object
   *
   * @details
   * - Human: Asks for row and column.
   * - Computer: Calls `Misere_AI::get_best_move`.
   */
  virtual Move<char> *get_move(Player<char> *player) override;
virtual void display_board_matrix(const vector<vector<char>> &matrix) const;

};
