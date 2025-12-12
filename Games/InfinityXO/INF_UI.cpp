#include <iostream>
#include <iomanip>
#include <cctype> // for toupper()
#include "INF_UI.h"
#include "../../Display.h"

using namespace std;

/**
 * @class INF_UI
 * @brief User interface for the Infinity XO game variant.
 *
 * INF_UI handles all user input and output for the Infinity XO game.
 * It manages player interaction for both human and computer players,
 * and displays the game board and messages to the user.
 *
 * @see INF_Board for the game logic
 * @see UI for the base class
 */

/**
 * @brief Constructor for INF_UI.
 *
 * Initializes the UI with a welcome message and sets the cell display width to 3.
 */
INF_UI::INF_UI() : UI<char>("Weclome to INFINITY AND BEYOND", 3) {}

/**
 * @brief Creates a player of the specified type.
 *
 * Factory method that creates either a human or computer player based on the type parameter.
 * Prints a message confirming the player creation.
 *
 * @param name Reference to a string containing the player's name.
 * @param symbol The character symbol representing this player on the board (typically 'X' or 'O').
 * @param type The type of player to create (HUMAN or COMPUTER).
 *
 * @return Pointer to the newly created Player<char> object.
 *         The caller is responsible for freeing this memory.
 *
 * @see PlayerType for available player types
 * @see Player for the player class
 */
Player<char> *INF_UI::create_player(string &name, char symbol, PlayerType type)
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
 * - For HUMAN players: prompts for input of x and y coordinates
 * - For COMPUTER players: generates random coordinates and the player's symbol
 *
 * @param player Pointer to the current Player<char> whose turn it is.
 *               Cannot be nullptr.
 *
 * @return Pointer to a Move<char> object representing the player's move.
 *         The move contains the x-coordinate, y-coordinate, and the player's symbol.
 *         The caller is responsible for freeing this memory.
 *
 * @note For human players, input validation should be performed by the caller.
 * @note For computer players, random coordinates are selected within the board bounds.
 *
 * @see Move for the move class
 * @see PlayerType to check player type
 */
Move<char> *INF_UI::get_move(Player<char> *player)
{
    int x, y;

    if (player->get_type() == PlayerType::HUMAN)
    {
        cout << "\nPlease enter your move x and y (0 to 2): ";
        cin >> x >> y; ///< Read x and y coordinates from user input
    }
    else if (player->get_type() == PlayerType::COMPUTER)
    {
        // Generate random coordinates within board bounds
        x = rand() % player->get_board_ptr()->get_rows();
        y = rand() % player->get_board_ptr()->get_columns();
    }
    return new Move<char>(x, y, player->get_symbol());
}

void INF_UI::display_board_matrix(const vector<vector<char>>& matrix) const {
    Display::display_board(matrix, BoardShape::RECTANGLE, 'X', 'O', ' ');
}