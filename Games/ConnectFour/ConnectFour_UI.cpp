#include <iostream>
#include <iomanip>
#include <cctype> // for toupper()
#include "ConnectFour_UI.h"
#include "../../Display.h"

using namespace std;

/**
 * The ConnectFour_UI constructor initializes the UI with a welcome message for the Connect-Four game
 * and a board size of 7.
 */
ConnectFour_UI::ConnectFour_UI() : UI<char>("Welcome to Connect-Four!", 7) {}

/**
 * The function creates a player object based on the given name, symbol, and player type.
 *
 * @param name The `name` parameter is a string that represents the name of the player being created.
 * @param symbol The `symbol` parameter represents the character symbol associated with the player,
 * such as 'X' or 'O' in a game like Connect Four.
 * @param type The `type` parameter in the `create_player` function is of type `PlayerType`. It is used
 * to determine whether the player being created is a human player or a computer player.
 *
 * @return A pointer to a `Player<char>` object is being returned.
 */
Player<char> *ConnectFour_UI::create_player(string &name, char symbol, PlayerType type)
{
    // Create player based on type
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
         << " player: " << name << " (" << symbol << ")\n";

    return new Player<char>(name, symbol, type);
}

/**
 * The function `get_move` in the ConnectFour_UI class prompts a human player to choose a column or
 * generates a random column for a computer player, then returns a Move object with the chosen column
 * and player's symbol.
 *
 * @param player The `player` parameter is an object of type `Player<char>`, which represents a player
 * in a game of Connect Four. The `Player` class has methods such as `get_type()`, `get_board_ptr()`,
 * and `get_symbol()` that are used to retrieve information about the player
 *
 * @return A new Move object is being returned with a column index specified by the variable `y`, a row
 * index of -1, and the player's symbol.
 */
Move<char> *ConnectFour_UI::get_move(Player<char> *player)
{
    int y;

    if (player->get_type() == PlayerType::HUMAN)
    {
        cout << "\nPlease pick a column to put your piece (0 to 6): ";
        cin >> y;
    }
    else if (player->get_type() == PlayerType::COMPUTER)
    {
        y = rand() % player->get_board_ptr()->get_columns();
    }
    return new Move<char>(-1, y, player->get_symbol());
}

void ConnectFour_UI::display_board_matrix(const vector<vector<char>>& matrix) const {
    Display::display_board(matrix, BoardShape::RECTANGLE, 'X', 'O', ' ');
}