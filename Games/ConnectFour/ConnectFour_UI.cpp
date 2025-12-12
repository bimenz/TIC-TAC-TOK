#include <iostream>
#include <iomanip>
#include <cctype>  // for toupper()
#include "ConnectFour_UI.h"
#include "../../Display.h"

using namespace std;

ConnectFour_UI::ConnectFour_UI() : UI<char>("THIS IS CONNECT FOUR", 7) {}

Player<char>* ConnectFour_UI::create_player(string& name, char symbol, PlayerType type) {
    // Create player based on type
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
        << " player: " << name << " (" << symbol << ")\n";

    return new Player<char>(name, symbol, type);
}

Move<char>* ConnectFour_UI::get_move(Player<char>* player) {
    int y;
    
    if (player->get_type() == PlayerType::HUMAN) {
        cout << "\nPlease pick a column to put your piece (0 to 6): ";
        cin >> y;
    }
    else if (player->get_type() == PlayerType::COMPUTER) {
        y = rand() % player->get_board_ptr()->get_columns();
    }
    return new Move<char>(-1, y, player->get_symbol());
}

void ConnectFour_UI::display_board_matrix(const vector<vector<char>>& matrix) const {
    Display::display_board(matrix, BoardShape::RECTANGLE, 'X', 'O', ' ');
}