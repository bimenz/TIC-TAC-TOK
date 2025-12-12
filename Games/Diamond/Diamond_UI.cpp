#include <iostream>
#include <iomanip>
#include <cctype> // for toupper()
#include "Diamond_UI.h"
#include "../../Display.h"


using namespace std;

Diamond_UI::Diamond_UI() : UI<char>("Weclome to the DIAMOND ARENA", 7) {}

Player<char> *Diamond_UI::create_player(string &name, char symbol, PlayerType type)
{
    // Create player based on type
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
    << " player: " << name << " (" << symbol << ")\n";
    
    return new Player<char>(name, symbol, type);
}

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