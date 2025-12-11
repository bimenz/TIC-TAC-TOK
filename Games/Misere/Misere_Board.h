/**
 * @file Misere_Board.h
 * @brief Implementation of the Misere Tic-Tac-Toe Board
 * @author Amar Ayman @3mortal-dev
 * @date 2025
 * @version 1.0
 *
 * @details
 * This class implements the "Misere" (or "Inverse") variant of Tic-Tac-Toe.
 * In this game, the objective is inverted: the player who creates a line of
 * three symbols *loses* the game. The goal is to force the opponent to make
 * a 3-in-a-row connection.
 *
 * @section rules Game Rules
 * - Board Size: Standard 3x3
 * - Win Condition: None (you cannot win directly).
 * - Lose Condition: Forming 3 consecutive symbols (row, col, or diagonal).
 * - Draw Condition: Board is full and no one has formed a line.
 */

#pragma once

#include "../../BoardGame_Classes.h"

/**
 * @class Misere_Board
 * @brief Manages the 3x3 board for Misere Tic-Tac-Toe
 *
 * Inherits from the generic Board class. The key distinction in this implementation
 * is that `is_win()` always returns false, while `is_lose()` checks for the
 * standard Tic-Tac-Toe winning patterns.
 */
class Misere_Board : public Board<char>
{
private:
  /**
   * @brief Character used to represent an empty cell on the board.
   */
  char blank_symbol = '.';

public:
  /**
   * @brief Constructs a standard 3x3 Misere Board
   *
   * Initializes the grid and sets all cells to the blank_symbol ('.').
   */
  Misere_Board();

  /**
   * @brief Updates the board with a move
   * @param move Pointer to the Move object
   * @return true if the move is valid (within bounds and cell empty), false otherwise
   */
  bool update_board(Move<char> *move) override;

  /**
   * @brief Checks if the player has won
   * @return Always false
   *
   * @note In Misere play, you do not "win" by making a line. You win by
   * forcing the opponent to lose. Therefore, this function returns false,
   * and the game logic relies on `is_lose()`.
   */
  bool is_win(Player<char> *) override { return false; };

  /**
   * @brief Checks if the player has lost
   * @param player Pointer to the player to check
   * @return true if the player has formed 3 consecutive symbols
   *
   * @details
   * Scans rows, columns, and diagonals. If the current player has 3 in a row,
   * they lose the game immediately.
   */
  bool is_lose(Player<char> *player) override;

  /**
   * @brief Checks for a draw
   * @param player Pointer to the player
   * @return true if the board is full and no one has lost
   */
  bool is_draw(Player<char> *player) override;

  /**
   * @brief Checks if the game is over
   * @param player Pointer to the player
   * @return true if there is a "loss" or a draw
   */
  bool game_is_over(Player<char> *player) override;
};