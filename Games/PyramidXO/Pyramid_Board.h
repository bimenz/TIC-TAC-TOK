/**
 * @file Pyramid_Board.h
 * @brief Implementation of the Pyramid Tic-Tac-Toe Board
 * @author Hossam Khero @hossammenem
 * @date 2025
 * @version 1.0
 *
 * @details
 * This class implements a variation of Tic-Tac-Toe played on a pyramid-shaped board.
 * The board is conceptually a 3x5 grid, but only specific cells are valid to form
 * the pyramid structure.
 *
 * @section shape Board Shape
 * - Row 0: 1 cell (index 2)
 * - Row 1: 3 cells (indices 1, 2, 3)
 * - Row 2: 5 cells (indices 0, 1, 2, 3, 4)
 *
 * @section rules Game Rules
 * - Win Condition: Three identical symbols in a straight line (horizontal, vertical, or diagonal).
 * - Draw Condition: Board is full and no winner.
 */

#pragma once

#include "../../BoardGame_Classes.h"
#include <array>
#include <utility>
#include <vector>

using namespace std;

/**
 * @class Pyramid_Board
 * @brief Manages the geometry and logic of the Pyramid Tic-Tac-Toe game
 *
 * Inherits from the generic Board class. It overrides the rectangular grid logic
 * by using a `valid_cells` mask to enforce the pyramid shape.
 */
class Pyramid_Board : public Board<char>
{
private:
    char blank_symbol = '.'; ///< Symbol representing an empty cell

    /**
     * @brief Mask defining which cells in the 3x5 matrix are part of the pyramid
     *
     * true = valid cell (part of the pyramid), false = invalid void space.
     */
    vector<vector<bool>> valid_cells;

    /**
     * @brief Pre-calculated list of all winning line coordinates
     *
     * Stores arrays of 3 coordinates {{r1,c1}, {r2,c2}, {r3,c3}} that constitute a win.
     * This optimization avoids re-scanning the board geometry every check.
     */
    vector<array<pair<int, int>, 3>> winning_lines;

    /**
     * @brief Helper to check if a specific matrix coordinate is part of the pyramid
     * @param x Row index
     * @param y Column index
     * @return true if valid, false otherwise
     */
    bool is_valid_cell(int x, int y) const;

public:
    /**
     * @brief Constructs the Pyramid Board
     *
     * Initializes the 3x5 matrix, sets up the `valid_cells` mask, and
     * pre-calculates the `winning_lines`.
     */
    Pyramid_Board();

    /**
     * @brief Updates the board with a move
     * @param move Pointer to the Move object
     * @return true if the move is valid (inside pyramid and empty), false otherwise
     */
    bool update_board(Move<char> *move) override;

    /**
     * @brief Checks if a player has won
     * @param player Pointer to the player
     * @return true if the player occupies any of the `winning_lines`
     */
    bool is_win(Player<char> *player) override;

    /**
     * @brief Checks lose condition
     * @return Always false (Standard implementation)
     */
    bool is_lose(Player<char> *) override { return false; }

    /**
     * @brief Checks for a draw
     * @param player Pointer to the player
     * @return true if all valid cells are filled and no winner exists
     */
    bool is_draw(Player<char> *player) override;

    /**
     * @brief Checks if the game is over
     * @param player Pointer to the player
     * @return true if Win or Draw
     */
    bool game_is_over(Player<char> *player) override;
};
