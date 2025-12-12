/**
 * @file INF_UI.h
 * @brief User Interface for Infinite Tic-Tac-Toe
 * @author The Whole Team
 * @date 2025
 * @version 1.0
 *
 * @details
 * Handles the I/O for the infinite game variant. It manages player
 * creation and captures moves from the user.
 */

#pragma once
#include "../../BoardGame_Classes.h"
using namespace std;

/**
 * @class INF_UI
 * @brief UI Handler for Infinite Tic-Tac-Toe
 */
class INF_UI : public UI<char>
{
public:
    /**
     * @brief Constructs the UI object
     */
    INF_UI();

    /**
     * @brief Destroys the UI object
     */
    ~INF_UI() {};

    /**
     * @brief Creates a player for the Infinite game
     * @param name Player's name
     * @param symbol Player's symbol
     * @param type PlayerType (Human or Computer)
     * @return Pointer to the new Player object
     */
    Player<char> *create_player(string &name, char symbol, PlayerType type);

    virtual Move<char>* get_move(Player<char>* player);
    virtual void display_board_matrix(const vector<vector<char>> &matrix) const;

};