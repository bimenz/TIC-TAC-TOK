/**
 * @file WordXO_UI.h
 * @brief User Interface for Word Tic-Tac-Toe
 * @author Amar Ayman
 * @date 2025
 * @version 1.0
 *
 * @details
 * Handles input for the Word game. Distinct from standard XO because
 * players might be able to choose *any* letter, not just 'X' or 'O',
 * depending on the specific rules implementation.
 */

#pragma once
#include "../../BoardGame_Classes.h"

/**
 * @class WordXO_UI
 * @brief UI Handler for Word XO
 */
class WordXO_UI : public UI<char>
{
public:
  /** @brief Constructor */
  WordXO_UI();

  /** @brief Destructor */
  ~WordXO_UI() override = default;

  /**
   * @brief Set up players (potentially with custom logic for Word game)
   */
  Player<char> **setup_players() override;

  /**
   * @brief Create a player
   * @param name Name
   * @param symbol Symbol (might be variable in this game)
   * @param type Type
   * @return Player pointer
   */
  Player<char> *create_player(string &name, char symbol, PlayerType type) override;

  /**
   * @brief Get move from player
   * @param player Current player
   * @return Move pointer
   */
  Move<char> *get_move(Player<char> *player) override;

  virtual void display_board_matrix(const vector<vector<char>> &matrix) const;
};