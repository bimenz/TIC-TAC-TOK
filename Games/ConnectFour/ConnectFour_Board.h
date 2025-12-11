/**
 * @file ConnectFour_Board.h
 * @brief Implementation of the Connect Four game logic
 * @author Bimen Nagy @bimenz
 * @date 2025
 * @version 1.0
 *
 * @details
 * This class implements the standard 7x6 Connect Four game. Unlike standard Tic-Tac-Toe,
 * this game includes "gravity" logic where pieces drop to the lowest available
 * position in a selected column.
 *
 * @section rules Game Rules
 * - Board size: 7 columns x 6 rows
 * - Players take turns dropping a piece into one of the 7 columns.
 * - The piece falls to the lowest unoccupied slot in that column.
 * - Win condition: 4 consecutive symbols horizontally, vertically, or diagonally.
 * - Draw condition: The board is full (42 moves) with no winner.
 */

#pragma once
#include "../../BoardGame_Classes.h"

using namespace std;

/**
 * @class ConnectFour_Board
 * @brief Manages the 7x6 board and game logic for Connect Four
 *
 * This class handles the specific mechanics of Connect Four, particularly
 * the column-based movement where row selection is automatic based on
 * current column height.
 *
 * @par Win Checking Strategy
 * To optimize performance, this implementation checks for a win only
 * relative to the last move made, rather than scanning the entire board
 * every turn. It uses direction vectors (dx, dy) to check all 4 axes.
 */
class ConnectFour_Board : public Board<char>
{
private:
    /**
     * @brief Character representing an empty cell
     */
    char blank_symbol = ' ';

    /**
     * @brief Tracks the current height (next available row) for each column
     *
     * Array of size 7 (for 7 columns).
     * Height[i] stores the row index where the next piece in column i will land.
     * Initialized to 0. Increments after every move in that column.
     */
    int Height[7] = {0};

    /**
     * @brief Stores the coordinates of the most recent move
     * * Used by is_win() to optimize the victory check by only scanning
     * neighbors of the newly placed piece.
     * Format: {row, col}
     */
    pair<int, int> lst_move = {-1, -1};

    /**
     * @brief Direction vectors for win checking
     *
     * - dx: Change in row index
     * - dy: Change in column index
     * Represents: Horizontal, Vertical, Diagonal (\), and Anti-Diagonal (/)
     */
    int dx[4] = {1, 0, 1, 1};
    int dy[4] = {0, 1, 1, -1};

public:
    /**
     * @brief Constructs a 7x6 Connect Four board
     *
     * Initializes the grid, resets column heights, and sets up direction vectors.
     */
    ConnectFour_Board();

    /**
     * @brief Updates the board with a player's move considering gravity
     * @param move Pointer to the Move object (usually containing column selection)
     * @return true if the move is valid (column not full), false otherwise
     *
     * @par Gravity Logic
     * The move object might contain (x, y), but in Connect 4, the user primarily
     * selects the column (y). The row (x) is determined by the `Height` array.
     * This function updates the board matrix, increments the specific column's
     * height, and updates `lst_move`.
     */
    bool update_board(Move<char> *move);

    /**
     * @brief Checks if the last move resulted in a win
     * @param player Pointer to the player to check
     * @return true if 4 connected symbols are found involving the last move
     *
     * @details
     * Uses the `lst_move` and direction vectors (`dx`, `dy`) to scan outward
     * in all 4 directions (horizontal, vertical, two diagonals). It counts consecutive
     * identical symbols to see if the total reaches 4.
     */
    bool is_win(Player<char> *player);

    /**
     * @brief Checks if the player has lost
     * @return Always false (Standard Connect 4 does not have a specific "lose" condition strictly separate from opponent winning)
     */
    bool is_lose(Player<char> *) { return false; };

    /**
     * @brief Checks if the game is a draw
     * @param player Pointer to a player
     * @return true if the board is full (42 moves) and no winner exists
     */
    bool is_draw(Player<char> *player);

    /**
     * @brief Checks if the game has ended
     * @param player Pointer to the player
     * @return true if there is a win or a draw
     */
    bool game_is_over(Player<char> *player);
};