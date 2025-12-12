#include <iostream>
#include <iomanip>
#include <cctype> // for toupper()
#include "Memory_UI.h"
#include "../../Display.h"

using namespace std;

Memory_UI::Memory_UI() : UI<char>("Weclome to Memory TIC TAK TOE", 3) {}

Player<char> *Memory_UI::create_player(string &name, char symbol, PlayerType type)
{
    // Create player based on type
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
         << " player: " << name << " (" << symbol << ")\n";

    return new Player<char>(name, symbol, type);
}

Move<char> *Memory_UI::get_move(Player<char> *player)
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

// void Memory_UI::display_board_matrix(const vector<vector<char>> &matrix) const
// {
//     if (matrix.empty() || matrix[0].empty())
//         return;

//     int rows = matrix.size();
//     int cols = matrix[0].size();

//     cout << "\n    ";
//     for (int j = 0; j < cols; ++j)
//         cout << setw(cell_width + 1) << j;
//     cout << "\n   " << string((cell_width + 2) * cols, '-') << "\n";

//     for (int i = 0; i < rows; ++i)
//     {
//         cout << setw(2) << i << " |";
//         for (int j = 0; j < cols; ++j)
//         {
//             char sym = ((matrix[i][j] == ' ')? ' ' : '@');
//             cout << setw(cell_width) << sym << " |";
//         }
//         cout << "\n   " << string((cell_width + 2) * cols, '-') << "\n";
//     }
//     cout << endl;
// }

void Memory_UI::display_board_matrix(const vector<vector<char>>& matrix) const {
    Display::display_board(matrix, BoardShape::RECTANGLE, 'X', 'X', ' ');
}
