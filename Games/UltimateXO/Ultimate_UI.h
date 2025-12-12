#pragma once
#include "../../BoardGame_Classes.h"

using namespace std;

class Ultimate_UI : public UI<char>
{

private:
    // // ANSI color codes for each small board (9 different colors)
    // const vector<string> board_colors = {
    //     "\033[48;5;17m", // Dark Blue (top-left)
    //     "\033[48;5;22m", // Dark Green (top-center)
    //     "\033[48;5;52m", // Dark Red (top-right)
    //     "\033[48;5;58m", // Dark Orange (middle-left)
    //     "\033[48;5;53m", // Purple (middle-center)
    //     "\033[48;5;54m", // Violet (middle-right)
    //     "\033[48;5;24m", // Cyan (bottom-left)
    //     "\033[48;5;94m", // Brown (bottom-center)
    //     "\033[48;5;89m"  // Magenta (bottom-right)
    // };
    // const string reset_color = "\033[0m";
    // const string text_color = "\033[97m"; // Bright white for text

    // // Helper function to get color for a cell
    // string get_cell_color(int row, int col) const;

public:
    Ultimate_UI();

    ~Ultimate_UI() {};

    Player<char> *create_player(string &name, char symbol, PlayerType type);

    virtual Move<char> *get_move(Player<char> *player);

    // Override display_board_matrix to show colored boards
    virtual void display_board_matrix(const vector<vector<char>> &matrix) const;
};