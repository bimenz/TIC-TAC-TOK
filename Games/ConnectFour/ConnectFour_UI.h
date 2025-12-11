/**
 * @file ConnectFour_UI.h
 * @brief User Interface implementation for Connect Four
 * @author Bimen Nagy @bimenz
 * @date 2025
 * @version 1.0
 *
 * @details
 * This class handles the input/output for the Connect Four game.
 * Since Connect Four input is distinct (selecting a column rather than a specific cell),
 * this UI handles the prompt and validation specific to the 7-column layout.
 */

#pragma once
#include "../../BoardGame_Classes.h"

using namespace std;

/**
 * @class ConnectFour_UI
 * @brief Handles user interaction for the Connect Four game
 *
 * Inherits from the generic UI class to manage player creation and move input.
 */
class ConnectFour_UI : public UI<char>
{
public:
    /**
     * @brief Constructs a new ConnectFour_UI object
     */
    ConnectFour_UI();

    /**
     * @brief Destroys the ConnectFour_UI object
     */
    ~ConnectFour_UI() {};

    /**
     * @brief Creates a player for the Connect Four game
     * @param name Player's name
     * @param symbol Player's symbol ('X' or 'O')
     * @param type PlayerType (Human or Random/AI)
     * @return Pointer to the new Player object
     */
    Player<char> *create_player(string &name, char symbol, PlayerType type);

    /**
     * @brief Prompts the user for a move
     * @param player Pointer to the current player
     * @return Pointer to the Move object containing the selected column
     *
     * @note Even though the Move object typically stores (x, y), Connect 4 users
     * usually only input the column. This method should handle prompting for the
     * column index and packing it into the Move structure correctly for the Board
     * to process.
     */
    virtual Move<char> *get_move(Player<char> *player);
};