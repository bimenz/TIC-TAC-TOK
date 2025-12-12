/**
 * @file XO_UI.h
 * @brief User Interface for Standard Tic-Tac-Toe
 * @author Default
 * @date 2025
 * @version 1.0
 *
 * @details
 * Basic UI implementation for the 3x3 game.
 */

#pragma once
#include "../../BoardGame_Classes.h"

using namespace std;

/**
 * @class XO_UI
 * @brief UI Handler for Standard XO
 */
class XO_UI : public UI<char>
{
public:
    /** @brief Constructor */
    XO_UI();

    /** @brief Destructor */
    ~XO_UI() {};

    /** @brief Creates a standard player */
    Player<char> *create_player(string &name, char symbol, PlayerType type);

    /** @brief Gets coordinates for the move */
    virtual Move<char> *get_move(Player<char> *player);
};