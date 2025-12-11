/**
 * @file Memory_UI.h
 * @brief User Interface for the Memory Game
 * @author The Whole Team
 * @date 2025
 * @version 1.0
 *
 * @details
 * This class handles the input/output for the Memory game.
 * It is distinct from other UIs because it must handle the "hidden" nature
 * of the board, displaying a mask (e.g., numbers or asterisks) instead of
 * the actual values until they are matched or currently being flipped.
 */

#pragma once
#include "../../BoardGame_Classes.h"

using namespace std;

/**
 * @class Memory_UI
 * @brief UI Handler for Memory Game
 */
class Memory_UI : public UI<char>
{
public:
    /**
     * @brief Constructs the Memory UI
     */
    Memory_UI();

    /**
     * @brief Destroys the Memory UI
     */
    ~Memory_UI() {};

    /**
     * @brief Creates a player for the Memory game
     * @param name Player's name
     * @param symbol Player's symbol (often used for score tracking here)
     * @param type PlayerType (Human or Computer)
     * @return Pointer to the new Player object
     */
    Player<char> *create_player(string &name, char symbol, PlayerType type);

    /**
     * @brief Prompts the user to select a cell to flip
     * @param player Pointer to the current player
     * @return Pointer to the Move object containing coordinates
     */
    Move<char> *get_move(Player<char> *player);

    /**
     * @brief Displays the board with hidden/revealed logic
     * @param matrix The actual board state
     *
     * @details
     * Overrides the default display to implement the "masking" feature.
     * - Matched pairs are shown as their symbols.
     * - Unmatched/Hidden cells are typically shown as indices or a placeholder
     * to allow the user to select them.
     */
    void display_board_matrix(const vector<vector<char>> &matrix) const;
};