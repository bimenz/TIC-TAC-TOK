/**
 * @file Memory_Board.h
 * @brief Implementation of the Memory (Match-Match) game board
 * @author The Whole Team
 * @date 2025
 * @version 1.0
 *
 * @details
 * This class implements a grid-based Memory game where the objective is to
 * find matching pairs of symbols. The board consists of hidden values that
 * represent pairs.
 *
 * @section mechanics Game Mechanics
 * - The board is initialized with pairs of symbols in random positions.
 * - Players select cells to reveal their content.
 * - If two selected cells match, the player scores a point (or keeps the turn).
 * - If they do not match, they are hidden again.
 * - The game ends when all pairs are found.
 */

#pragma once
#include "../../BoardGame_Classes.h"

using namespace std;

/**
 * @class Memory_Board
 * @brief Manages the state and logic for the Memory game
 *
 * Inherits from the generic Board class. It handles the validation of moves
 * (flipping cards) and checking the game state (win/draw conditions based on pairs found).
 */
class Memory_Board : public Board<char>
{
private:
    /**
     * @brief Character used to represent an empty or hidden cell
     *
     * In the context of Memory, this might represent a slot that hasn't
     * been matched yet, or it serves as the initialization value.
     */
    char blank_symbol = ' ';

public:
    /**
     * @brief Constructs the Memory Game Board
     *
     * Initializes the grid dimensions and populates the board with
     * randomized pairs of symbols.
     */
    Memory_Board();

    /**
     * @brief Updates the board based on the player's selection
     * @param move Pointer to the Move object containing coordinates
     * @return true if the move is valid (e.g., cell not already matched), false otherwise
     *
     * @details
     * Handles the logic of "flipping" a card. It tracks the state of the
     * current turn (1st flip vs 2nd flip) and determines if a match occurred.
     */
    bool update_board(Move<char> *move);

    /**
     * @brief Checks if the specified player has won
     * @param player Pointer to the player to check
     * @return true if the player has the majority of matched pairs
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
     * @return true if all pairs are found and players have equal scores
     */
    bool is_draw(Player<char> *player);

    /**
     * @brief Checks if the game is over
     * @param player Pointer to the player
     * @return true if all pairs on the board have been matched/revealed
     */
    bool game_is_over(Player<char> *player);
};