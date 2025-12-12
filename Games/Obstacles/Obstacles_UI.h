/**
 * @file Obstacles_UI.h
 * @brief User Interface for the Obstacles Game
 * @author The Whole Team
 * @date 2025
 * @version 1.0
 *
 * @details
 * Handles user input and display for the Obstacles game variant.
 * Manages the creation of players and the retrieval of move coordinates.
 */

#pragma once
#include "../../BoardGame_Classes.h"

using namespace std;

/**
 * @class Obstacles_UI
 * @brief UI Handler for Obstacles Game
 */
class Obstacles_UI : public UI<char>
{
public:
    /**
     * @brief Constructs the Obstacles UI
     */
    Obstacles_UI();

    /**
     * @brief Destroys the Obstacles UI
     */
    ~Obstacles_UI() {};

    /**
     * @brief Creates a player for the Obstacles game
     * @param name Player's name
     * @param symbol Player's symbol ('X' or 'O')
     * @param type PlayerType (Human or Computer)
     * @return Pointer to the new Player object
     */
    Player<char> *create_player(string &name, char symbol, PlayerType type);

    /**
     * @brief Prompts the user for a move
     * @param player Pointer to the current player
     * @return Pointer to the Move object
     *
     * @details
     * Asks the user to input the coordinates (row and column) where they
     * wish to place their symbol.
     */
    virtual Move<char> *get_move(Player<char> *player);

    virtual void display_board_matrix(const vector<vector<char>> &matrix) const;
};