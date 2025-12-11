#include <iostream>
#include <iomanip>
#include <cctype>
#include "XO_UI.h"

using namespace std;

/**
 * @class XO_UI
 * @brief User interface for the standard Tic-Tac-Toe game variant.
 *
 * XO_UI handles all user input and output for the standard XO game.
 * It manages both human and computer player moves on the 3x3 board.
 *
 * @see XO_Board for the game logic
 * @see UI for the base class
 */

/**
 * @brief Constructor for XO_UI.
 *
 * Initializes the UI with the game title.
 */
XO_UI::XO_UI() : UI<char>("Weclome to FCAI X-O Game by Dr El-Ramly", 3) {}

/**
 * @brief Creates a player of the specified type.
 *
 * Factory method that creates either a human or computer player.
 *
 * @param name Reference to a string containing the player's name.
 * @param symbol The character symbol ('X' or 'O').
 * @param type The type of player (HUMAN or COMPUTER).
 *
 * @return Pointer to the newly created Player<char> object.
 */
Player<char> *XO_UI::create_player(string &name, char symbol, PlayerType type)
{
    // Create player based on type
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
         << " player: " << name << " (" << symbol << ")\n";

    return new Player<char>(name, symbol, type);
}

/**
 * @brief Retrieves the next move from a player.
 *
 * Gets the player's next move based on the player type:
 * - For HUMAN players: prompts for input of x and y coordinates (0-2)
 * - For COMPUTER players: generates random coordinates
 *
 * @param player Pointer to the current Player<char> whose turn it is.
 *
 * @return Pointer to a Move<char> representing the player's move.
 *         The move contains coordinates and the player's symbol (X or O).
 *
 * @see Move for the move class
 */
Move<char> *XO_UI::get_move(Player<char> *player)
{
    int x, y;

    if (player->get_type() == PlayerType::HUMAN)
    {
        cout << "\nPlease enter your move x and y (0 to 2): ";
        cin >> x >> y;
    }
    else if (player->get_type() == PlayerType::COMPUTER)
    {
        x = rand() % player->get_board_ptr()->get_rows();
        y = rand() % player->get_board_ptr()->get_columns();
    }
    return new Move<char>(x, y, player->get_symbol());
}