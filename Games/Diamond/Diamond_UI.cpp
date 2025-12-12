#include <iostream>
#include <iomanip>
#include <cctype> // for toupper()
#include "Diamond_UI.h"
#include "../../Display.h"


using namespace std;

/**
 * The Diamond_UI constructor initializes a user interface for a Diamond Tic-Tac-Toe game with a
 * welcome message and a board size of 7.
 */
Diamond_UI::Diamond_UI() : UI<char>("Welcome to Diamond Tic-Tac-Toe!", 7) {}

/**
 * The function creates a player object with a specified name, symbol, and type in C++.
 *
 * @param name The `name` parameter is a reference to a string that represents the name of the player
 * being created.
 * @param symbol The `symbol` parameter represents the character symbol that will be used to represent
 * the player in the game. It could be any character such as 'X', 'O', '*', etc.
 * @param type The `type` parameter is of type `PlayerType`, which is an enum class representing the
 * type of player. It can have two possible values: `PlayerType::HUMAN` or `PlayerType::COMPUTER`.
 *
 * @return A pointer to a newly created `Player<char>` object with the specified `name`, `symbol`, and
 * `type`.
 */
Player<char> *Diamond_UI::create_player(string &name, char symbol, PlayerType type)
{
    // Create player based on type
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
    << " player: " << name << " (" << symbol << ")\n";
    
    return new Player<char>(name, symbol, type);
}

/**
 * The function `get_move` in the `Diamond_UI` class prompts a human player to enter a move or
 * generates a random move for a computer player and returns a `Move` object.
 *
 * @param player The `player` parameter is a pointer to an object of type `Player<char>`. This object
 * represents a player in a game, where `<char>` indicates the type of symbol the player is using
 * (e.g., 'X' or 'O'). The `Player` class likely contains information about
 *
 * @return A pointer to a new `Move<char>` object is being returned. The `Move` object is created using
 * the `x` and `y` coordinates provided by the player (if human) or generated randomly (if computer),
 * along with the player's symbol obtained from the `Player` object.
 */
Move<char> *Diamond_UI::get_move(Player<char> *player)
{
    int x, y;
    
    if (player->get_type() == PlayerType::HUMAN)
    {
        cout << "\nPlease enter your move x and y (0 to 6): ";
        cin >> x >> y;
    }
    else if (player->get_type() == PlayerType::COMPUTER)
    {
        x = rand() % player->get_board_ptr()->get_rows();
        y = rand() % player->get_board_ptr()->get_columns();
    }
    return new Move<char>(x, y, player->get_symbol());
}

void Diamond_UI::display_board_matrix(const vector<vector<char>>& matrix) const {
    Display::display_board(matrix, BoardShape::DIAMOND, 'X', 'O', ' ');
}