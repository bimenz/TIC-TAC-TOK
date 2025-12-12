#include "Display.h"
#include <iostream>
#include <iomanip>
#include <cmath>

// Windows-specific includes for console handling
#ifdef _WIN32
#define RPC_NO_WINDOWS_H
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

using namespace std;

// ANSI Color Codes
const string Display::RESET = "\033[0m";
const string Display::BLUE_BG = "\033[44m";
const string Display::RED_TEXT = "\033[91m";
const string Display::GREEN_TEXT = "\033[92m";
const string Display::WHITE_TEXT = "\033[97m";
const string Display::YELLOW_TEXT = "\033[93m";
const string Display::CYAN_TEXT = "\033[96m";

// Box drawing characters (Unicode UTF-8 encoded)
const string Display::HORIZONTAL = "\xE2\x94\x80";   // ─
const string Display::VERTICAL = "\xE2\x94\x82";     // │
const string Display::CROSS = "\xE2\x94\xBC";        // ┼
const string Display::TOP_LEFT = "\xE2\x94\x8C";     // ┌
const string Display::TOP_RIGHT = "\xE2\x94\x90";    // ┐
const string Display::BOTTOM_LEFT = "\xE2\x94\x94";  // └
const string Display::BOTTOM_RIGHT = "\xE2\x94\x98"; // ┘
const string Display::T_DOWN = "\xE2\x94\xAC";       // ┬
const string Display::T_UP = "\xE2\x94\xB4";         // ┴
const string Display::T_RIGHT = "\xE2\x94\x9C";      // ├
const string Display::T_LEFT = "\xE2\x94\xA4";       // ┤

// Static initialization function to enable Windows console features
static void initialize_windows_console()
{
#ifdef _WIN32
    // Enable ANSI color codes in Windows 10+
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE)
    {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode))
        {
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
    }

    // Enable UTF-8 output
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

// Call this once at program start
static bool console_initialized = false;
static void ensure_console_initialized()
{
    if (!console_initialized)
    {
        initialize_windows_console();
        console_initialized = true;
    }
}

string Display::get_cell_color(char cell, char player1_symbol, char player2_symbol)
{
    if (cell == player1_symbol)
    {
        return RED_TEXT;
    }
    else if (cell == player2_symbol)
    {
        return GREEN_TEXT;
    }
    return WHITE_TEXT;
}

bool Display::is_valid_pyramid_cell(int row, int col)
{
    if (row == 0)
        return col == 2;
    if (row == 1)
        return col >= 1 && col <= 3;
    if (row == 2)
        return col >= 0 && col <= 4;
    return false;
}

bool Display::is_valid_diamond_cell(int row, int col)
{
    return (abs(row - 3) + abs(col - 3) <= 3);
}

void Display::display_rectangle(
    const vector<vector<char>> &board,
    char player1_symbol,
    char player2_symbol,
    char blank_symbol,
    char blocked_symbol)
{
    ensure_console_initialized();

    if (board.empty() || board[0].empty())
        return;

    int rows = board.size();
    int cols = board[0].size();

    cout << "\n";

    // Print column numbers
    cout << "   ";
    for (int j = 0; j < cols; j++)
    {
        cout << "  " << YELLOW_TEXT << j << RESET << " ";
    }
    cout << "\n";

    // Top border
    cout << "   " << CYAN_TEXT << TOP_LEFT;
    for (int j = 0; j < cols; j++)
    {
        cout << HORIZONTAL << HORIZONTAL << HORIZONTAL;
        if (j < cols - 1)
            cout << T_DOWN;
    }
    cout << TOP_RIGHT << RESET << "\n";

    // Print rows
    for (int i = 0; i < rows; i++)
    {
        cout << " " << YELLOW_TEXT << i << RESET << " " << CYAN_TEXT << VERTICAL << RESET;

        for (int j = 0; j < cols; j++)
        {
            char cell = board[i][j];

            if (cell == player1_symbol)
            {
                cout << RED_TEXT << " " << cell << " " << RESET;
            }
            else if (cell == player2_symbol)
            {
                cout << GREEN_TEXT << " " << cell << " " << RESET;
            }
            else if (cell == blocked_symbol)
            {
                cout << WHITE_TEXT << " " << cell << " " << RESET;
            }
            else
            {
                cout << "   ";
            }

            cout << CYAN_TEXT << VERTICAL << RESET;
        }
        cout << "\n";

        // Row separator or bottom border
        if (i < rows - 1)
        {
            cout << "   " << CYAN_TEXT << T_RIGHT;
            for (int j = 0; j < cols; j++)
            {
                cout << HORIZONTAL << HORIZONTAL << HORIZONTAL;
                if (j < cols - 1)
                    cout << CROSS;
            }
            cout << T_LEFT << RESET << "\n";
        }
        else
        {
            cout << "   " << CYAN_TEXT << BOTTOM_LEFT;
            for (int j = 0; j < cols; j++)
            {
                cout << HORIZONTAL << HORIZONTAL << HORIZONTAL;
                if (j < cols - 1)
                    cout << T_UP;
            }
            cout << BOTTOM_RIGHT << RESET << "\n";
        }
    }
    cout << "\n";
}

void Display::display_pyramid(
    const vector<vector<char>> &board,
    char player1_symbol,
    char player2_symbol,
    char blank_symbol)
{
    ensure_console_initialized();

    if (board.empty() || board[0].empty())
        return;

    int rows = board.size();
    int cols = board[0].size();

    cout << "\n";

    // Collect valid cells per row
    vector<vector<pair<int, char>>> pyramid_data;
    for (int i = 0; i < rows; i++)
    {
        vector<pair<int, char>> row_data;
        for (int j = 0; j < cols; j++)
        {
            if (is_valid_pyramid_cell(i, j))
            {
                row_data.push_back({j, board[i][j]});
            }
        }
        pyramid_data.push_back(row_data);
    }

    // Print column numbers for bottom row
    int max_cells = pyramid_data[2].size();
    cout << "     ";
    for (size_t i = 0; i < pyramid_data[2].size(); i++)
    {
        cout << " " << YELLOW_TEXT << pyramid_data[2][i].first << RESET << "  ";
    }
    cout << "\n\n";

    // Print pyramid
    for (size_t i = 0; i < pyramid_data.size(); i++)
    {
        int cells_in_row = pyramid_data[i].size();
        int spaces_before = (max_cells - cells_in_row) * 2;

        // Top border
        cout << "    ";
        for (int s = 0; s < spaces_before; s++)
            cout << " ";
        cout << CYAN_TEXT << TOP_LEFT;
        for (int j = 0; j < cells_in_row; j++)
        {
            cout << HORIZONTAL << HORIZONTAL << HORIZONTAL;
            if (j < cells_in_row - 1)
                cout << T_DOWN;
        }
        cout << TOP_RIGHT << RESET << "\n";

        // Data row
        cout << " " << YELLOW_TEXT << i << RESET << "  ";
        for (int s = 0; s < spaces_before; s++)
            cout << " ";
        cout << CYAN_TEXT << VERTICAL << RESET;

        for (int j = 0; j < cells_in_row; j++)
        {
            char cell = pyramid_data[i][j].second;

            if (cell == player1_symbol)
            {
                cout << RED_TEXT << " " << cell << " " << RESET;
            }
            else if (cell == player2_symbol)
            {
                cout << GREEN_TEXT << " " << cell << " " << RESET;
            }
            else
            {
                cout << "   ";
            }

            cout << CYAN_TEXT << VERTICAL << RESET;
        }
        cout << "\n";

        // Bottom border
        cout << "    ";
        for (int s = 0; s < spaces_before; s++)
            cout << " ";
        cout << CYAN_TEXT << BOTTOM_LEFT;
        for (int j = 0; j < cells_in_row; j++)
        {
            cout << HORIZONTAL << HORIZONTAL << HORIZONTAL;
            if (j < cells_in_row - 1)
                cout << T_UP;
        }
        cout << BOTTOM_RIGHT << RESET << "\n";
    }
    cout << "\n";
}

void Display::display_diamond(
    const vector<vector<char>> &board,
    char player1_symbol,
    char player2_symbol,
    char blank_symbol)
{
    ensure_console_initialized();

    if (board.empty() || board[0].empty())
        return;

    int rows = board.size();
    int cols = board[0].size();

    cout << "\n";

    // Collect valid cells per row
    vector<vector<pair<int, char>>> diamond_data;
    for (int i = 0; i < rows; i++)
    {
        vector<pair<int, char>> row_data;
        for (int j = 0; j < cols; j++)
        {
            if (is_valid_diamond_cell(i, j))
            {
                row_data.push_back({j, board[i][j]});
            }
        }
        diamond_data.push_back(row_data);
    }

    // Print column numbers for middle row
    int max_cells = diamond_data[3].size();
    cout << "      ";
    for (size_t i = 0; i < diamond_data[3].size(); i++)
    {
        cout << " " << YELLOW_TEXT << diamond_data[3][i].first << RESET << "  ";
    }
    cout << "\n\n";

    // Print diamond
    for (size_t i = 0; i < diamond_data.size(); i++)
    {
        int cells_in_row = diamond_data[i].size();
        int spaces_before = (max_cells - cells_in_row) * 2;

        // Top border
        cout << "    ";
        for (int s = 0; s < spaces_before; s++)
            cout << " ";
        cout << CYAN_TEXT << TOP_LEFT;
        for (int j = 0; j < cells_in_row; j++)
        {
            cout << HORIZONTAL << HORIZONTAL << HORIZONTAL;
            if (j < cells_in_row - 1)
                cout << T_DOWN;
        }
        cout << TOP_RIGHT << RESET << "\n";

        // Data row
        cout << " " << YELLOW_TEXT << i << RESET << "  ";
        for (int s = 0; s < spaces_before; s++)
            cout << " ";
        cout << CYAN_TEXT << VERTICAL << RESET;

        for (int j = 0; j < cells_in_row; j++)
        {
            char cell = diamond_data[i][j].second;

            if (cell == player1_symbol)
            {
                cout << RED_TEXT << " " << cell << " " << RESET;
            }
            else if (cell == player2_symbol)
            {
                cout << GREEN_TEXT << " " << cell << " " << RESET;
            }
            else
            {
                cout << "   ";
            }

            cout << CYAN_TEXT << VERTICAL << RESET;
        }
        cout << "\n";

        // Bottom border
        cout << "    ";
        for (int s = 0; s < spaces_before; s++)
            cout << " ";
        cout << CYAN_TEXT << BOTTOM_LEFT;
        for (int j = 0; j < cells_in_row; j++)
        {
            cout << HORIZONTAL << HORIZONTAL << HORIZONTAL;
            if (j < cells_in_row - 1)
                cout << T_UP;
        }
        cout << BOTTOM_RIGHT << RESET << "\n";
    }
    cout << "\n";
}

void Display::display_ultimate(
    const vector<vector<char>> &board,
    char player1_symbol,
    char player2_symbol,
    char blank_symbol,
    char blocked_symbol)
{
    ensure_console_initialized();

    if (board.empty() || board[0].empty())
        return;

    int rows = board.size();
    int cols = board[0].size();

    const vector<string> board_colors = {
        "\033[0m", "\033[0m", "\033[0m",
        "\033[0m", "\033[0m", "\033[0m",
        "\033[0m", "\033[0m", "\033[0m"};

    cout << "\n";

    // Print column numbers
    cout << "    ";
    for (int j = 0; j < cols; j++)
    {
        if (j > 0 && j % 3 == 0)
            cout << " ";
        cout << " " << YELLOW_TEXT << j << RESET << " ";
        if (j < cols - 1 && (j + 1) % 3 != 0)
            cout << " ";
    }
    cout << "\n\n";

    for (int i = 0; i < rows; i++)
    {
        if (i > 0 && i % 3 == 0)
            cout << "\n";

        cout << " " << YELLOW_TEXT << i << RESET << "  ";

        for (int j = 0; j < cols; j++)
        {
            if (j > 0 && j % 3 == 0)
                cout << " ";

            int board_index = (i / 3) * 3 + (j / 3);
            string bg_color = board_colors[board_index];

            char cell = board[i][j];

            if (cell == blocked_symbol)
            {
                cout << bg_color << CYAN_TEXT << " " << cell << " " << RESET;
            }
            else if (cell == player1_symbol)
            {
                cout << bg_color << RED_TEXT << " " << cell << " " << RESET;
            }
            else if (cell == player2_symbol)
            {
                cout << bg_color << GREEN_TEXT << " " << cell << " " << RESET;
            }
            else
            {
                cout << bg_color << "   " << RESET;
            }

            if (j < cols - 1 && (j + 1) % 3 != 0)
            {
                cout << bg_color << VERTICAL << RESET;
            }
        }
        cout << "\n";

        if (i < rows - 1 && (i + 1) % 3 != 0)
        {
            cout << "    ";
            for (int j = 0; j < cols; j++)
            {
                if (j > 0 && j % 3 == 0)
                    cout << " ";

                int board_index = (i / 3) * 3 + (j / 3);
                string bg_color = board_colors[board_index];

                cout << bg_color << HORIZONTAL << HORIZONTAL << HORIZONTAL << RESET;

                if (j < cols - 1 && (j + 1) % 3 != 0)
                {
                    cout << bg_color << CROSS << RESET;
                }
            }
            cout << "\n";
        }
    }
    cout << "\n";
}

void Display::display_numerical(
    const vector<vector<int>> &board,
    int blank_symbol)
{
    ensure_console_initialized();

    if (board.empty() || board[0].empty())
        return;

    int rows = board.size();
    int cols = board[0].size();

    cout << "\n";

    // Print column numbers
    cout << "   ";
    for (int j = 0; j < cols; j++)
    {
        cout << "  " << YELLOW_TEXT << j << RESET << " ";
    }
    cout << "\n";

    // Top border
    cout << "   " << CYAN_TEXT << TOP_LEFT;
    for (int j = 0; j < cols; j++)
    {
        cout << HORIZONTAL << HORIZONTAL << HORIZONTAL;
        if (j < cols - 1)
            cout << T_DOWN;
    }
    cout << TOP_RIGHT << RESET << "\n";

    // Print rows
    for (int i = 0; i < rows; i++)
    {
        cout << " " << YELLOW_TEXT << i << RESET << " " << CYAN_TEXT << VERTICAL << RESET;

        for (int j = 0; j < cols; j++)
        {
            int cell = board[i][j];

            if (cell == 0)
            {
                cout << "   ";
            }
            else if (cell % 2 == 1)
            {
                cout << RED_TEXT << " " << cell << " " << RESET;
            }
            else if (cell % 2 == 0)
            {
                cout << GREEN_TEXT << " " << cell << " " << RESET;
            }

            cout << CYAN_TEXT << VERTICAL << RESET;
        }
        cout << "\n";

        // Row separator or bottom border
        if (i < rows - 1)
        {
            cout << "   " << CYAN_TEXT << T_RIGHT;
            for (int j = 0; j < cols; j++)
            {
                cout << HORIZONTAL << HORIZONTAL << HORIZONTAL;
                if (j < cols - 1)
                    cout << CROSS;
            }
            cout << T_LEFT << RESET << "\n";
        }
        else
        {
            cout << "   " << CYAN_TEXT << BOTTOM_LEFT;
            for (int j = 0; j < cols; j++)
            {
                cout << HORIZONTAL << HORIZONTAL << HORIZONTAL;
                if (j < cols - 1)
                    cout << T_UP;
            }
            cout << BOTTOM_RIGHT << RESET << "\n";
        }
    }
    cout << "\n";
}

void Display::display_memory(
    const vector<vector<char>> &board,
    char blank_symbol)
{
    ensure_console_initialized();

    if (board.empty() || board[0].empty())
        return;

    int rows = board.size();
    int cols = board[0].size();

    cout << "\n";

    // Print column numbers
    cout << "   ";
    for (int j = 0; j < cols; j++)
    {
        cout << "  " << YELLOW_TEXT << j << RESET << " ";
    }
    cout << "\n";

    // Top border
    cout << "   " << CYAN_TEXT << TOP_LEFT;
    for (int j = 0; j < cols; j++)
    {
        cout << HORIZONTAL << HORIZONTAL << HORIZONTAL;
        if (j < cols - 1)
            cout << T_DOWN;
    }
    cout << TOP_RIGHT << RESET << "\n";

    // Print rows
    for (int i = 0; i < rows; i++)
    {
        cout << " " << YELLOW_TEXT << i << RESET << " " << CYAN_TEXT << VERTICAL << RESET;

        for (int j = 0; j < cols; j++)
        {
            char cell = board[i][j];

            if (cell != blank_symbol)
            {
                cout << WHITE_TEXT << " " << '@' << " " << RESET;
            }
            else
            {
                cout << "   ";
            }

            cout << CYAN_TEXT << VERTICAL << RESET;
        }
        cout << "\n";

        // Row separator or bottom border
        if (i < rows - 1)
        {
            cout << "   " << CYAN_TEXT << T_RIGHT;
            for (int j = 0; j < cols; j++)
            {
                cout << HORIZONTAL << HORIZONTAL << HORIZONTAL;
                if (j < cols - 1)
                    cout << CROSS;
            }
            cout << T_LEFT << RESET << "\n";
        }
        else
        {
            cout << "   " << CYAN_TEXT << BOTTOM_LEFT;
            for (int j = 0; j < cols; j++)
            {
                cout << HORIZONTAL << HORIZONTAL << HORIZONTAL;
                if (j < cols - 1)
                    cout << T_UP;
            }
            cout << BOTTOM_RIGHT << RESET << "\n";
        }
    }
    cout << "\n";
}

void Display::display_word(
    const vector<vector<char>> &board,
    char blank_symbol)
{
    ensure_console_initialized();

    if (board.empty() || board[0].empty())
        return;

    int rows = board.size();
    int cols = board[0].size();

    cout << "\n";

    // Print column numbers
    cout << "   ";
    for (int j = 0; j < cols; j++)
    {
        cout << "  " << YELLOW_TEXT << j << RESET << " ";
    }
    cout << "\n";

    // Top border
    cout << "   " << CYAN_TEXT << TOP_LEFT;
    for (int j = 0; j < cols; j++)
    {
        cout << HORIZONTAL << HORIZONTAL << HORIZONTAL;
        if (j < cols - 1)
            cout << T_DOWN;
    }
    cout << TOP_RIGHT << RESET << "\n";

    // Print rows
    for (int i = 0; i < rows; i++)
    {
        cout << " " << YELLOW_TEXT << i << RESET << " " << CYAN_TEXT << VERTICAL << RESET;

        for (int j = 0; j < cols; j++)
        {
            char cell = board[i][j];

            if (cell != blank_symbol)
            {
                cout << GREEN_TEXT << " " << cell << " " << RESET;
            }
            else
            {
                cout << "   ";
            }

            cout << CYAN_TEXT << VERTICAL << RESET;
        }
        cout << "\n";

        // Row separator or bottom border
        if (i < rows - 1)
        {
            cout << "   " << CYAN_TEXT << T_RIGHT;
            for (int j = 0; j < cols; j++)
            {
                cout << HORIZONTAL << HORIZONTAL << HORIZONTAL;
                if (j < cols - 1)
                    cout << CROSS;
            }
            cout << T_LEFT << RESET << "\n";
        }
        else
        {
            cout << "   " << CYAN_TEXT << BOTTOM_LEFT;
            for (int j = 0; j < cols; j++)
            {
                cout << HORIZONTAL << HORIZONTAL << HORIZONTAL;
                if (j < cols - 1)
                    cout << T_UP;
            }
            cout << BOTTOM_RIGHT << RESET << "\n";
        }
    }
    cout << "\n";
}

void Display::display_board(
    const vector<vector<char>> &board,
    BoardShape shape,
    char player1_symbol,
    char player2_symbol,
    char blank_symbol,
    char blocked_symbol)
{
    switch (shape)
    {
    case BoardShape::RECTANGLE:
        display_rectangle(board, player1_symbol, player2_symbol, blank_symbol);
        break;
    case BoardShape::PYRAMID:
        display_pyramid(board, player1_symbol, player2_symbol, blank_symbol);
        break;
    case BoardShape::DIAMOND:
        display_diamond(board, player1_symbol, player2_symbol, blank_symbol);
        break;
    case BoardShape::ULTIMATE:
        display_ultimate(board, player1_symbol, player2_symbol, blank_symbol, blocked_symbol);
        break;
    }
}