/**
 * @file FiveByFive_UI.h
 * @brief User Interface for the 5x5 Tic-Tac-Toe game
 * @author Youssef Saleh @nerdev1
 * @date 2025
 * @version 1.0
 *
 * @details
 * This class handles the input/output operations for the 5x5 Tic-Tac-Toe variant.
 * It is responsible for creating players and capturing their moves during the game.
 * It interacts with the user via the console to get grid coordinates and manage
 * the game flow.
 *
 * @section usage Usage
 * The GameManager uses this class to:
 * - Initialize players (Human vs Human, Human vs Random, etc.)
 * - Prompt users for moves (row and column indices)
 * - Display game messages
 *
 * @see FiveByFive_Board
 * @see UI
 */

#pragma once
#include "../../BoardGame_Classes.h"

using namespace std;

/**
 * @class FiveByFive_UI
 * @brief Handles user interaction for the 5x5 Tic-Tac-Toe game
 *
 * This class inherits from the generic UI class and provides specific
 * implementations for creating players and reading moves compatible with
 * the 5x5 grid structure.
 *
 * @par Responsibilities
 * - Player instantiation based on user selection
 * - Input validation for move coordinates
 * - Interfacing between the user and the game logic
 */
class FiveByFive_UI : public UI<char>
{
public:
    /**
     * @brief Constructs a new FiveByFive_UI object
     *
     * Initializes the UI handler for the 5x5 game.
     */
    FiveByFive_UI();

    /**
     * @brief Destroys the FiveByFive_UI object
     *
     * Cleans up any resources allocated by the UI.
     */
    ~FiveByFive_UI() {};

    /**
     * @brief Factory method to create player objects
     * @param name Reference to the player's name string
     * @param symbol The character symbol for the player ('X' or 'O')
     * @param type The type of player (Human or Random/AI)
     * @return Pointer to the newly created Player<char> object
     *
     * @details
     * Based on the PlayerType enum, this method instantiates the appropriate
     * player subclass:
     * - If type is Human, creates a human player that prompts for input.
     * - If type is Random, creates a random computer player.
     *
     * @note The returned pointer must be managed (deleted) by the caller
     * (usually the GameManager).
     */
    Player<char> *create_player(string &name, char symbol, PlayerType type);

    /**
     * @brief Retrieves a move from the specified player
     * @param player Pointer to the player whose turn it is
     * @return Pointer to a Move<char> object containing the chosen position
     *
     * @par Behavior
     * - For **Human Players**: Prompts the user to enter x (row) and y (column)
     * coordinates. It ensures the input format is correct before returning.
     * - For **AI/Random Players**: Logic is handled internally by the player class,
     * but this method facilitates the data transfer.
     *
     * @warning The returned Move object is dynamically allocated and must be
     * deleted after use to prevent memory leaks.
     */
    virtual Move<char> *get_move(Player<char> *player);
    virtual void display_board_matrix(const vector<vector<char>> &matrix) const;

};