#include <iostream>
#include <iomanip>
#include <cctype> // for toupper()
#include "SUS_UI.h"
#include "../../Display.h"

using namespace std;

SUS_UI::SUS_UI() : UI<char>("Welcome to SUSpicious", 3) {}

Player<char> *SUS_UI::create_player(string &name, char symbol, PlayerType type)
{
    // Create player based on type
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
         << " player: " << name << " (" << symbol << ")\n";

    return new Player<char>(name, symbol, type);
}

Player<char> **SUS_UI::setup_players()
{
    Player<char> **players = new Player<char> *[2];
    vector<string> type_options = {"Human", "Computer"};

    string nameS = get_player_name("Player S");
    PlayerType typeS = get_player_type_choice("Player S", type_options);
    players[0] = create_player(nameS, static_cast<char>('S'), typeS);

    string nameU = get_player_name("Player U");
    PlayerType typeO = get_player_type_choice("Player U", type_options);
    players[1] = create_player(nameU, static_cast<char>('U'), typeO);

    return players;
}

Move<char> *SUS_UI::get_move(Player<char> *player)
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

void SUS_UI::display_board_matrix(const vector<vector<char>>& matrix) const {
    Display::display_board(matrix, BoardShape::RECTANGLE, 'S', 'U', ' ');
}