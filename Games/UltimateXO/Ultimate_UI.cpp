#include <iostream>
#include <iomanip>
#include <cctype> // for toupper()
#include "Ultimate_UI.h"
#include "../../Display.h"

using namespace std;

Ultimate_UI::Ultimate_UI() : UI<char>("Welcome to Ultimate Tic Tac Toe", 3) {}

// string Ultimate_UI::get_cell_color(int row, int col) const
// {
//     // Determine which small board this cell belongs to
//     int board_row = row / 3;
//     int board_col = col / 3;
//     int board_index = board_row * 3 + board_col;

//     return board_colors[board_index];
// }

// void Ultimate_UI::display_board_matrix(const vector<vector<char>> &matrix) const
// {
//     if (matrix.empty() || matrix[0].empty())
//         return;

//     int rows = matrix.size();
//     int cols = matrix[0].size();

//     cout << "\n";

//     // Display column numbers
//     cout << "    ";
//     for (int j = 0; j < cols; j++)
//     {
//         if (j > 0 && j % 3 == 0)
//         {
//             cout << " ";
//         }
//         cout << " " << j << " ";
//         if (j < cols - 1 && (j + 1) % 3 != 0)
//         {
//             cout << " ";
//         }
//     }
//     cout << "\n\n";

//     for (int i = 0; i < rows; i++)
//     {
//         // Add spacing between mega-rows
//         if (i > 0 && i % 3 == 0)
//         {
//             cout << reset_color << "\n";
//         }

//         // Display row number
//         cout << " " << i << " ";
//         for (int j = 0; j < cols; j++)
//         {
//             // Add spacing between mega-columns
//             if (j > 0 && j % 3 == 0)
//             {
//                 cout << reset_color << " ";
//             }

//             // Get the color for this cell's board
//             string color = get_cell_color(i, j);

//             // Display the cell with color
//             cout << color << text_color << " " << matrix[i][j] << " " << reset_color;

//             // Add column separator within small boards
//             if (j < cols - 1 && (j + 1) % 3 != 0)
//             {
//                 cout << color << "|" << reset_color;
//             }
//         }
//         cout << "\n";

//         // Add row separator within small boards (but not between mega-rows)
//         if (i < rows - 1 && (i + 1) % 3 != 0)
//         {
//             cout << "   ";
//             for (int j = 0; j < cols; j++)
//             {
//                 if (j > 0 && j % 3 == 0)
//                 {
//                     cout << " ";
//                 }

//                 string color = get_cell_color(i, j);
//                 cout << color << "---" << reset_color;

//                 if (j < cols - 1 && (j + 1) % 3 != 0)
//                 {
//                     cout << color << "+" << reset_color;
//                 }
//             }
//             cout << "\n";
//         }
//     }
//     cout << reset_color << "\n";
// }

Player<char> *Ultimate_UI::create_player(string &name, char symbol, PlayerType type)
{
    // Create player based on type
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
         << " player: " << name << " (" << symbol << ")\n";

    return new Player<char>(name, symbol, type);
}

Move<char> *Ultimate_UI::get_move(Player<char> *player)
{
    int x, y;

    if (player->get_type() == PlayerType::HUMAN)
    {
        cout << "\nPlease enter your move x and y (0 to 8): ";
        cin >> x >> y;
    }
    else if (player->get_type() == PlayerType::COMPUTER)
    {
        x = rand() % player->get_board_ptr()->get_rows();
        y = rand() % player->get_board_ptr()->get_columns();
    }
    return new Move<char>(x, y, player->get_symbol());
}

void Ultimate_UI::display_board_matrix(const vector<vector<char>> &matrix) const
{
    Display::display_board(matrix, BoardShape::ULTIMATE, 'X', 'O', ' ', '#');
}
