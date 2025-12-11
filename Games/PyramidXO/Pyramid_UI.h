/**
 * @file Pyramid_UI.h
 * @brief User Interface for Pyramid Tic-Tac-Toe
 * @author Hossam Khero @hossammenem
 * @date 2025
 * @version 1.0
 *
 * @details
 * Handles user interaction for the Pyramid game. The UI must account for
 * the non-rectangular shape when prompting for moves, ensuring users
 * select valid coordinates within the pyramid structure.
 */

#pragma once

#include "../../BoardGame_Classes.h"

using namespace std;

/**
 * @class Pyramid_UI
 * @brief UI Handler for Pyramid Game
 */
class Pyramid_UI : public UI<char>
{
public:
    /**
     * @brief Constructs the UI
     */
    Pyramid_UI();
    ~Pyramid_UI() override = default;

    /**
     * @brief Creates a player
     * @param name Player name
     * @param symbol Player symbol
     * @param type PlayerType (Human/Computer)
     * @return Pointer to created Player
     */
    Player<char> *create_player(string &name, char symbol, PlayerType type) override;

    /**
     * @brief Prompts for a move
     * @param player The current player
     * @return Pointer to the Move object
     *
     * @details
     * - Human: Prompts for row and column. Checks against valid ranges for the pyramid.
     * - Computer: Calls Pyramid_AI to generate the move.
     */
    Move<char> *get_move(Player<char> *player) override;
};
