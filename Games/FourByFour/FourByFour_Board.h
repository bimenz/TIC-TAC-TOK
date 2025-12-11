/**
 * @file FourByFour_Board.h
 * @brief Implementation of the 4x4 Game Board logic
 * @author Hossam A.Menem @hossammenem
 * @date 2025
 * @version 1.0
 *
 * @details
 * This class manages the state of a 4x4 grid. It handles board updates,
 * win detection logic involving dynamic winning lines, and tracking the
 * last move made for optimization.
 */

#pragma once

#include "../../BoardGame_Classes.h"
#include <array>
#include <utility>
#include <vector>

using namespace std;

/**
 * @class FourByFour_Board
 * @brief Manages the 4x4 board state and game rules
 *
 * Inherits from the generic Board class. It includes specialized logic for
 * generating winning lines on a 4x4 grid and validating moves that may
 * involve sliding or placing pieces.
 */
class FourByFour_Board : public Board<char>
{
private:
    char blank_symbol = '.';            ///< Symbol representing an empty cell
    pair<int, int> lst_move = {-1, -1}; ///< Stores coordinates of the last move executed

    /**
     * @brief Pre-calculates all possible winning lines
     * @return A vector of arrays, where each array contains coordinates of a winning line
     */
    vector<array<pair<int, int>, 3>> build_winning_lines();

    /**
     * @brief Checks if coordinates are within the 4x4 grid
     * @param x Row index
     * @param y Column index
     * @return true if 0 <= x,y < 4
     */
    bool is_within_bounds(int x, int y) const;

public:
    /**
     * @brief Constructs a new 4x4 Board
     * Initializes the grid with blank symbols.
     */
    FourByFour_Board();

    /**
     * @brief Updates the board with a specific move
     * @param move Pointer to a Move object (castable to FourByFour_Move)
     * @return true if the move was valid and executed
     */
    bool update_board(Move<char> *move) override;

    /**
     * @brief Checks if the specified player has won
     * @param player Pointer to the player
     * @return true if the player satisfies the winning condition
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
     * @return true if no moves are possible and no winner exists
     */
    bool is_draw(Player<char> *player) override;

    /**
     * @brief Checks if the game is over
     * @param player Pointer to the player
     * @return true if Win or Draw
     */
    bool game_is_over(Player<char> *player) override;

    /**
     * @brief Manually sets the last move tracker
     * @param x Row index
     * @param y Column index
     *
     * Useful for AI simulation when testing hypothetical moves.
     */
    void set_last_move(int x, int y)
    {
        lst_move = {x, y};
    }
};
