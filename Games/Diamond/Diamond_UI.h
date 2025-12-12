/**
 * @file Diamond_UI.h
 * @brief User Interface implementation for the Diamond game
 * @author Bimen Nagy @bimenz
 * @date 2025
 * @version 1.0
 *
 * @details
 * This class handles the input/output operations specific to the Diamond
 * game variant. It manages player creation and coordinate input, ensuring
 * users understand the specific grid layout.
 */

#pragma once
#include "../../BoardGame_Classes.h"

using namespace std;

/**
 * @class Diamond_UI
 * @brief Handles user interaction for the Diamond Tic-Tac-Toe game
 *
 * Inherits from the generic UI class. It provides the mechanism to
 * create players and capture moves compatible with the diamond-shaped board.
 */
class Diamond_UI : public UI<char>
{
public:
    /**
     * @brief Constructs a new Diamond_UI object
     */
    Diamond_UI();

    /**
     * @brief Destroys the Diamond_UI object
     */
    ~Diamond_UI() {};

    /**
     * @brief Creates a player for the Diamond game
     * @param name Reference to the player's name
     * @param symbol The character symbol ('X', 'O', etc.)
     * @param type The type of player (Human or Random/AI)
     * @return Pointer to the newly created Player object
     */
    Player<char> *create_player(string &name, char symbol, PlayerType type);

    /**
     * @brief Prompts the user for a move
     * @param player Pointer to the current player
     * @return Pointer to the Move object containing the chosen coordinates
     *
     * @details
     * Prompts the user for row and column indices. Since the board is
     * diamond-shaped, the UI may need to handle specific coordinate
     * validation or user guidance to ensure they select valid cells.
     */
    virtual Move<char> *get_move(Player<char> *player);
    virtual void display_board_matrix(const vector<vector<char>> &matrix) const;
};