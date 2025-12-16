/**
 * @file Ultimate_Board.h
 * @brief Declaration of the Ultimate (9x9) Tic-Tac-Toe Board
 * @author The Whole Team
 * @date 2025
 * @version 1.0
 *
 * @details
 * Ultimate Tic-Tac-Toe is played on a 3x3 grid of 3x3 sub-boards (9 sub-boards total).
 * Winning a sub-board grants the player that cell in the global "Mega Board".
 * The game is won by winning the Mega Board (getting 3 won sub-boards in a row).
 *
 * @section rules Special Rules
 * - The move in a sub-board dictates which sub-board the *next* player must play in.
 * - If a sub-board is full or already won, the player may choose any available sub-board.
 */

#pragma once

#include <vector>
#include "../../BoardGame_Classes.h"

using namespace std;

/**
 * @class Ultimate_Board
 * @brief Manages the complex state of the 9x9 Ultimate Tic-Tac-Toe game
 *
 * This class handles the logic for 9 individual 3x3 boards and one overarching
 * 3x3 "Mega Board". It tracks the active sub-board constraint based on the last move.
 */
class Ultimate_Board : public Board<char>
{
private:
    char blank_symbol = ' '; ///< Symbol for an empty cell

    /**
     * @brief Symbol used to mark cells that are not currently playable
     *
     * In the UI, this might be used to visually grey out sub-boards that are
     * not the active target for the current turn.
     */
    char can_not_play_symbol = '#';

    /**
     * @brief The Global Board (3x3)
     *
     * Tracks the winner of each of the 9 sub-boards.
     * Values: 'X', 'O', or ' ' (if sub-board is not yet won).
     */
    vector<vector<char>> mega_board = vector<vector<char>>(3, vector<char>(3, blank_symbol));
    vector<vector<int>> m_moves = vector<vector<int>>(3, vector<int>(3, 0));

    /**
     * @brief Tracks the coordinates of the last move
     *
     * Used to determine the valid sub-board for the next player's turn.
     * Format: {row, col} relative to the 9x9 grid.
     */
    pair<int, int> last_move = {0, 0};

public:
    /**
     * @brief Constructs the 9x9 Ultimate Board
     */
    Ultimate_Board();

    /**
     * @brief Updates the board with a move
     * @param move Pointer to the Move object
     * @return true if the move is valid according to Ultimate rules
     *
     * @details
     * Validates that the move is within the currently active sub-board (determined
     * by the previous move) and that the specific cell is empty. Updates the
     * state of the specific sub-board and checks if that sub-board has been won.
     */
    bool update_board(Move<char> *move);

    /**
     * @brief Checks if a player has won the Mega Board
     * @param player Pointer to the player
     * @return true if the player has won 3 sub-boards in a row
     */
    bool is_win(Player<char> *player);

    /**
     * @brief Checks lose condition
     * @return Always false (Standard implementation)
     */
    bool is_lose(Player<char> *) { return false; };

    /**
     * @brief Checks for a draw
     * @param player Pointer to the player
     * @return true if the game is stalled or full without a winner
     */
    bool is_draw(Player<char> *player);

    /**
     * @brief Checks if the game is over
     * @param player Pointer to the player
     * @return true if Win or Draw
     */
    bool game_is_over(Player<char> *player);
};