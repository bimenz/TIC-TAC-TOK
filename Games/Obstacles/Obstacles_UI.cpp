#include <iostream>
#include <iomanip>
#include <cctype> // for toupper()
#include "Obstacles_UI.h"
#include "../../Display.h"


using namespace std;

/**
 * @class Obstacles_UI
 * @brief User interface for the Obstacles Tic-Tac-Toe game variant.
 *
 * Obstacles_UI handles all user input and output for the Obstacles Tic-Tac-Toe game.
 * It manages player interaction for both human and computer players on a 6x6 board.
 * Obstacles are randomly placed during the game, making strategic play more challenging.
 *
 * @see Obstacles_Board for the game logic
 * @see UI for the base class
 */

/**
 * @brief Constructor for Obstacles_UI.
 *
 * Initializes the UI with a welcome message and sets the cell display width to 3.
 */
Obstacles_UI::Obstacles_UI() : UI<char>("Weclome to Obstacles TIC TAC TOE", 3) {}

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
Player<char> *Obstacles_UI::create_player(string &name, char symbol, PlayerType type)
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
 * - For HUMAN players: prompts for input of x and y coordinates (0-5 for 6x6 board)
 * - For COMPUTER players: generates random coordinates
 *
 * @param player Pointer to the current Player<char> whose turn it is.
 *               Cannot be nullptr.
 *
 * @return Pointer to a Move<char> object representing the player's move.
 *         The move contains the x-coordinate, y-coordinate, and the player's symbol.
 *         The caller is responsible for freeing this memory.
 *
 * @note For human players, input validation should be performed by the caller
 * @note For computer players, random coordinates are selected within the 6x6 board bounds
 * @note If a random move lands on an obstacle or occupied cell, it will be rejected by update_board()
 *
 * @see Move for the move class
 * @see PlayerType to check player type
 */
Move<char> *Obstacles_UI::get_move(Player<char> *player)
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

void Obstacles_UI::display_board_matrix(const vector<vector<char>>& matrix) const {
    Display::display_board(matrix, BoardShape::RECTANGLE, 'X', 'O', ' ', '#');
}
