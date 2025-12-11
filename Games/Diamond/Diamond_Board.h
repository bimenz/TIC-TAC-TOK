/**
 * @file Diamond_Board.h
 * @brief Implementation of the Diamond Tic-Tac-Toe game board
 * @author Bimen Nagy @bimenz
 * @date 2025
 * @version 1.0
 *
 * @details
 * This class implements a variation of Tic-Tac-Toe played on a diamond-shaped
 * grid arrangement. It handles the specific validation logic required for
 * the non-standard board shape.
 *
 * @section rules Game Rules
 * - Board Shape: Diamond configuration (specific cells are valid, others invalid)
 * - Win Condition: Standard sequence connectivity (typically 3 or 4 in a row depending on grid size)
 * - Empty cells are represented by '.' instead of the standard space.
 */

#pragma once
#include "../../BoardGame_Classes.h"

using namespace std;

/**
 * @class Diamond_Board
 * @brief Manages the game logic and state for the Diamond game
 *
 * This class inherits from the generic Board class and specializes it for
 * the Diamond variant. It tracks the last move made to optimize win checking
 * and defines a specific blank symbol ('.').
 */
class Diamond_Board : public Board<char>
{
private:
    /**
     * @brief Character used to represent an empty cell on the board
     *
     * Unlike other variants that use ' ', this game uses '.' for better
     * visual distinction in the diamond shape.
     */
    char blank_symbol = '.';

    /**
     * @brief Stores the coordinates of the most recent move
     *
     * Used to optimize `is_win()` by checking for victory conditions
     * originating only from the newly placed piece.
     * Format: {row, col}
     */
    pair<int, int> lst_move;

public:
    /**
     * @brief Constructs the Diamond game board
     *
     * Initializes the grid structure and sets all valid cells to the
     * blank_symbol ('.').
     */
    Diamond_Board();

    /**
     * @brief Updates the board with a player's move
     * @param move Pointer to the Move object containing coordinates and symbol
     * @return true if the move is valid and applied, false otherwise
     *
     * @details
     * Validates that the move is within the valid "diamond" region of the
     * grid and that the target cell is currently empty ('.'). Updates
     * `lst_move` upon success.
     */
    bool update_board(Move<char> *move);

    /**
     * @brief Checks if the specified player has won
     * @param player Pointer to the player to check
     * @return true if the player has formed a winning sequence
     *
     * @details
     * Utilizes `lst_move` to perform a localized check around the last
     * placed piece, verifying diagonal, horizontal, and vertical connections.
     */
    bool is_win(Player<char> *player);

    /**
     * @brief Checks if the player has lost
     * @return Always false (Standard implementation where loss is implicit via opponent win)
     */
    bool is_lose(Player<char> *) { return false; };

    /**
     * @brief Checks if the game is a draw
     * @param player Pointer to a player (for context)
     * @return true if no moves are left and no winner exists
     */
    bool is_draw(Player<char> *player);

    /**
     * @brief Checks if the game has ended
     * @param player Pointer to the player
     * @return true if the game is over due to a win or a draw
     */
    bool game_is_over(Player<char> *player);
};