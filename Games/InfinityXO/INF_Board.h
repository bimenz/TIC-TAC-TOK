/**
 * @file INF_Board.h
 * @brief Implementation of the Infinite Tic-Tac-Toe Board
 * @author The Whole Team
 * @date 2025
 * @version 1.0
 *
 * @details
 * This class implements a variant of Tic-Tac-Toe where the board can theoretically
 * go on indefinitely, or more commonly, maintains a limited number of active pieces.
 *
 * @section mechanics Game Mechanics
 * - Unlike standard Tic-Tac-Toe, pieces may not be permanent.
 * - A queue data structure is typically used to track move order.
 * - When the board reaches a certain capacity or a player exceeds their token limit,
 * the oldest move is removed to make space for the new one.
 */

#pragma once
#include "../../BoardGame_Classes.h"
#include <queue>

using namespace std;

/**
 * @class INF_Board
 * @brief Manages the logic for the Infinite Tic-Tac-Toe game
 *
 * This class inherits from the generic Board and adds specific data structures
 * (queue) to handle the First-In-First-Out (FIFO) nature of piece removal
 * often found in infinite variants.
 */
class INF_Board : public Board<char>
{
private:
    /**
     * @brief Character used to represent an empty cell
     */
    char blank_symbol = '.';

    /**
     * @brief Queue to track the history of moves
     *
     * Stores coordinates {x, y} of moves in the order they were made.
     * This allows the game to identify and remove the oldest piece when necessary.
     */
    queue<pair<int, int>> q;

    /**
     * @brief Counter for the current number of active moves
     */
    int count = 0;

public:
    /**
     * @brief Constructs an Infinite Board
     *
     * Initializes the board dimensions and internal structures.
     */
    INF_Board();

    /**
     * @brief Updates the board with a new move
     * @param move Pointer to the Move object
     * @return true if the move is valid, false otherwise
     *
     * @details
     * Validates the move and places the symbol. If the game rules dictate
     * a maximum number of pieces (e.g., 3 per player), this method is responsible
     * for removing the oldest piece (popping from `q` and clearing the cell)
     * before adding the new one.
     */
    bool update_board(Move<char> *move);

    /**
     * @brief Checks if a player has won
     * @param player Pointer to the player to check
     * @return true if the winning condition is met
     */
    bool is_win(Player<char> *player);

    /**
     * @brief Checks if a player has lost
     * @return Always false (Standard implementation)
     */
    bool is_lose(Player<char> *) { return false; };

    /**
     * @brief Checks for a draw
     * @param player Pointer to the player
     * @return true if the game ends in a draw
     *
     * @note In "Infinite" variants, draws are rare or impossible depending
     * on the specific ruleset, as pieces keep cycling.
     */
    bool is_draw(Player<char> *player);

    /**
     * @brief Checks if the game is over
     * @param player Pointer to the player
     * @return true if a win condition is met
     */
    bool game_is_over(Player<char> *player);
};