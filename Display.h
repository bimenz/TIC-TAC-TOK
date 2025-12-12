#pragma once

#include <vector>
#include <string>
#include <functional>

using namespace std;

enum class BoardShape
{
    RECTANGLE,
    PYRAMID,
    DIAMOND,
    ULTIMATE // For Ultimate Tic-Tac-Toe with colored sub-boards
};

class Display
{
private:
    // ANSI Color Codes
    static const string RESET;
    static const string BLUE_BG;     // Board background
    static const string RED_TEXT;    // Player 1 (X)
    static const string GREEN_TEXT;  // Player 2 (O)
    static const string WHITE_TEXT;  // Neutral text
    static const string YELLOW_TEXT; // Highlights/special markers
    static const string CYAN_TEXT;   // Alternative color

    // Box drawing characters (Unicode)
    static const string HORIZONTAL;
    static const string VERTICAL;
    static const string CROSS;
    static const string TOP_LEFT;
    static const string TOP_RIGHT;
    static const string BOTTOM_LEFT;
    static const string BOTTOM_RIGHT;
    static const string T_DOWN;
    static const string T_UP;
    static const string T_RIGHT;
    static const string T_LEFT;

    // Helper functions
    static string get_cell_color(char cell, char player1_symbol, char player2_symbol);
    static bool is_valid_pyramid_cell(int row, int col);
    static bool is_valid_diamond_cell(int row, int col);

public:
    // Main display functions
    static void display_rectangle(
        const vector<vector<char>> &board,
        char player1_symbol = 'X',
        char player2_symbol = 'O',
        char blank_symbol = ' ',
        char blocked_symbol = '#');

    static void display_pyramid(
        const vector<vector<char>> &board,
        char player1_symbol = 'X',
        char player2_symbol = 'O',
        char blank_symbol = '.');

    static void display_diamond(
        const vector<vector<char>> &board,
        char player1_symbol = 'X',
        char player2_symbol = 'O',
        char blank_symbol = ' ');

    static void display_ultimate(
        const vector<vector<char>> &board,
        char player1_symbol = 'X',
        char player2_symbol = 'O',
        char blank_symbol = ' ',
        char blocked_symbol = '#');

    static void display_numerical(
        const vector<vector<int>> &board,
        int blank_symbol = 0);

    static void display_memory(
        const vector<vector<char>> &board,
        char blank_symbol = ' ');

    static void display_word(
        const vector<vector<char>> &board,
        char blank_symbol = ' ');

    // Generic display function
    static void display_board(
        const vector<vector<char>> &board,
        BoardShape shape,
        char player1_symbol = 'X',
        char player2_symbol = 'O',
        char blank_symbol = ' ',
        char blocked_symbol = '#');

    // Utility functions
    static void print_column_numbers(int cols, BoardShape shape = BoardShape::RECTANGLE);
    static void print_separator(int cols, bool is_first = false, bool is_last = false);
};