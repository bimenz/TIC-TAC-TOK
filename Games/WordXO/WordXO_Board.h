/**
 * @file WordXO_Board.h
 * @brief Implementation of the Word Tic-Tac-Toe Board
 * @author Amar Ayman
 * @date 2025
 * @version 1.0
 *
 * @details
 * In this variant, the goal is typically to form a valid word (usually 3 letters)
 * horizontally, vertically, or diagonally. The board logic validates moves and checks
 * if the resulting placement creates a winning word according to a dictionary or rule set.
 */

#pragma once
#include "../../BoardGame_Classes.h"

/**
 * @class WordXO_Board
 * @brief Manages the Word Tic-Tac-Toe logic
 */
class WordXO_Board : public Board<char>
{

  char blank_symbol = ' '; ///< Empty cell representation

public:
  /**
   * @brief Constructs the Word XO Board
   */
  WordXO_Board();

  /**
   * @brief Updates the board with a character
   * @param move Pointer to Move object
   * @return true if valid
   */
  bool update_board(Move<char> *move) override;

  /**
   * @brief Checks if a winning word is formed
   * @param player Pointer to player
   * @return true if a valid word exists on a line
   */
  bool is_win(Player<char> *player) override;

  /** @brief Lose condition check (returns false) */
  bool is_lose(Player<char> *) override { return false; };

  /** @brief Draw condition check */
  bool is_draw(Player<char> *player) override;

  /** @brief Game Over check */
  bool game_is_over(Player<char> *player) override;
};