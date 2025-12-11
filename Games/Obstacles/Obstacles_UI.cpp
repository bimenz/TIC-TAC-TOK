#include <iostream>
#include <iomanip>
#include <cctype> // for toupper()
#include "Obstacles_UI.h"
#include "../../Display.h"


using namespace std;

Obstacles_UI::Obstacles_UI() : UI<char>("Weclome to Obstacles TIC TAC TOE", 3) {}

Player<char> *Obstacles_UI::create_player(string &name, char symbol, PlayerType type)
{
    // Create player based on type
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
         << " player: " << name << " (" << symbol << ")\n";

    return new Player<char>(name, symbol, type);
}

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

// void Obstacles_UI::display_board_matrix(const vector<vector<char>>& matrix) const {
//     Display::display_board(matrix, BoardShape::ULTIMATE, 'X', 'O', '.');
// }
