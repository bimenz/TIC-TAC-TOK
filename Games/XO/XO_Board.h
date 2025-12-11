/**
 * @file XO_Board.h
 * @brief Implementation of the Standard 3x3 Tic-Tac-Toe
 * @author Default
 * @date 2025
 * @version 1.0
 *
 * @details
 * The classic Tic-Tac-Toe game.
 * - 3x3 Grid.
 * - Goal: Get 3 of your symbols in a row, column, or diagonal.
 */

#pragma once
#include "../../BoardGame_Classes.h"

using namespace std;

/**
 * @class X_O_Board
 * @brief Manages the standard Tic-Tac-Toe board
 */
class X_O_Board : public Board<char>
{
private:
    char blank_symbol = '.'; ///< Character used to represent an empty cell.

public:
    /** @brief Constructs a 3x3 board */
    X_O_Board();

    /** @brief Updates the board */
    bool update_board(Move<char> *move);

    /** @brief Checks for a standard 3-in-a-row win */
    bool is_win(Player<char> *player);

    /** @brief Returns false */
    bool is_lose(Player<char> *) { return false; };

    /** @brief Checks for draw (full board) */
    bool is_draw(Player<char> *player);

    /** @brief Checks if game is over */
    bool game_is_over(Player<char> *player);
};