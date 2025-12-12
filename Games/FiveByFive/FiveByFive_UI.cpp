#include <iostream>
#include <iomanip>
#include <cctype> // for toupper()
#include "FiveByFive_UI.h"
#include "../../Display.h"
using namespace std;

FiveByFive_UI::FiveByFive_UI() : UI<char>("Welcome to 5x5 Tic-Tac-Toe", 3) {}

/**
 * The function creates a player object based on the provided name, symbol, and player type.
 *
 * @param name The `name` parameter is a reference to a string that represents the name of the player
 * being created.
 * @param symbol The `symbol` parameter represents the character symbol that will be used to represent
 * the player in the game. It could be any character such as 'X', 'O', '*', etc.
 * @param type The `type` parameter is of type `PlayerType`, which is an enum class representing the
 * type of player - either `HUMAN` or `COMPUTER`.
 *
 * @return A pointer to a `Player<char>` object is being returned.
 */
Player<char> *FiveByFive_UI::create_player(string &name, char symbol, PlayerType type)
{
    // Create player based on type
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
         << " player: " << name << " (" << symbol << ")\n";

    return new Player<char>(name, symbol, type);
}

/**
 * The function `get_move` in the `FiveByFive_UI` class prompts a human player to enter their move
 * coordinates or generates random coordinates for a computer player and returns a `Move` object.
 *
 * @param player The `player` parameter is an object of type `Player<char>`. It represents a player in
 * a game, where `<char>` indicates the type of symbol the player is using (e.g., 'X' or 'O'). The
 * `Player` class likely contains information about the player, such
 *
 * @return A pointer to a `Move<char>` object is being returned.
 */
Move<char> *FiveByFive_UI::get_move(Player<char> *player)
{
    int x, y;

    if (player->get_type() == PlayerType::HUMAN)
    {
        cout << "\nPlease enter your move x and y (0 to 4): ";
        cin >> x >> y;
    }
    else if (player->get_type() == PlayerType::COMPUTER)
    {
        x = rand() % player->get_board_ptr()->get_rows();
        y = rand() % player->get_board_ptr()->get_columns();
    }
    return new Move<char>(x, y, player->get_symbol());
}

void FiveByFive_UI::display_board_matrix(const vector<vector<char>>& matrix) const {
    Display::display_board(matrix, BoardShape::RECTANGLE, 'X', 'O', ' ');
}