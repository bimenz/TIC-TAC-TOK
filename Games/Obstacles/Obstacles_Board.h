/**
 * @file Obstacles_Board.h
 * @brief Implementation of the Obstacles Game Board
 * @author The Whole Team
 * @date 2025
 * @version 1.0
 *
 * @details
 * This class implements a board game variant (often played on a larger grid like 10x10)
 * where the goal is to form a specific sequence of symbols (e.g., 5 in a row).
 * The name "Obstacles" suggests players might encounter blocked cells or
 * the game involves placing pieces to obstruct opponents while building their own lines.
 *
 * @section mechanics Game Mechanics
 * - Grid-based gameplay.
 * - Players place symbols ('X' or 'O') to form connected lines.
 * - Uses optimized victory checking relative to the last move.
 */

#pragma once
#include "../../BoardGame_Classes.h"

using namespace std;

/**
 * @class Obstacles_Board
 * @brief Manages the game logic and grid for the Obstacles game
 *
 * Inherits from the generic Board class. It utilizes direction vectors to
 * efficiently check for winning conditions (consecutive sequences) immediately
 * after a move is made.
 */
class Obstacles_Board : public Board<char>
{
private:
    /**
     * @brief Character used to represent an empty cell
     */
    char blank_symbol = ' ';

    /**
     * @brief Stores the coordinates of the most recent move
     *
     * Used to optimize `is_win()` by only scanning the neighborhood of
     * the newly placed piece rather than the entire board.
     * Format: {row, col}
     */
    pair<int, int> last_move = {-1, -1};

    /**
     * @brief Direction vectors for win checking
     *
     * Used to iterate in 4 primary directions from the last move:
     * - {1, 0}: Vertical (Row + 1)
     * - {0, 1}: Horizontal (Col + 1)
     * - {1, 1}: Main Diagonal
     * - {1, -1}: Anti-Diagonal
     */
    int dx[4] = {1, 0, 1, 1};
    int dy[4] = {0, 1, 1, -1};

public:
    /**
     * @brief Constructs the Obstacles Game Board
     *
     * Initializes the grid dimensions (typically defined in the .cpp)
     * and sets all cells to `blank_symbol`.
     */
    Obstacles_Board();

    /**
     * @brief Updates the board with a new move
     * @param move Pointer to the Move object
     * @return true if the move is valid and applied, false otherwise
     *
     * @details
     * Validates that the target cell is empty and within bounds.
     * Updates `last_move` to the current coordinates upon success.
     */
    bool update_board(Move<char> *move);

    /**
     * @brief Checks if the specified player has won
     * @param player Pointer to the player to check
     * @return true if the player has formed the required sequence (e.g., 5 in a row)
     *
     * @details
     * Iterates through the 4 directions defined by `dx` and `dy`, starting
     * from `last_move`, to count consecutive identical symbols.
     */
    bool is_win(Player<char> *player);

    /**
     * @brief Checks if the player has lost
     * @return Always false (Standard implementation)
     */
    bool is_lose(Player<char> *) { return false; };

    /**
     * @brief Checks for a draw
     * @param player Pointer to the player
     * @return true if the board is full and no winner is found
     */
    bool is_draw(Player<char> *player);

    /**
     * @brief Checks if the game is over
     * @param player Pointer to the player
     * @return true if a win or draw condition is met
     */
    bool game_is_over(Player<char> *player);
};