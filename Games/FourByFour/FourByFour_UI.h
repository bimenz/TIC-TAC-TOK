/**
 * @file FourByFour_UI.h
 * @brief User Interface implementation for the 4x4 game
 * @author Hossam A.Menem @hossammenem
 * @date 2025
 * @version 1.0
 *
 * @details
 * Handles user interaction specific to the 4x4 game, which requires
 * selecting a source piece and a destination cell.
 */

#pragma once

#include "../../BoardGame_Classes.h"
#include "FourByFour_Board.h"
#include "FourByFour_Move.h"

using namespace std;

/**
 * @class FourByFour_UI
 * @brief UI Handler for 4x4 Game
 */
class FourByFour_UI : public UI<char>
{
private:
    FourByFour_Board *game_board; ///< Pointer to the specific 4x4 board

public:
    /**
     * @brief Constructs the UI and initializes board pointer
     */
    FourByFour_UI();
    ~FourByFour_UI() override = default;

    /**
     * @brief Factory method to create players
     * @param name Player name
     * @param symbol Player symbol
     * @param type Player type (Human/Computer)
     * @return Pointer to created Player
     */
    Player<char> *create_player(string &name, char symbol, PlayerType type) override;

    /**
     * @brief Prompts user for a move
     * @param player The current player
     * @return Pointer to a new Move object
     *
     * @details
     * For Human players: Prompts for Source X, Source Y, Dest X, Dest Y.
     * For Computer players: Calls the AI engine to generate a move.
     */
    Move<char> *get_move(Player<char> *player) override;
};