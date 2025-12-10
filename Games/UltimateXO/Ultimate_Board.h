#pragma once

#include <vector>
#include "../../BoardGame_Classes.h"

using namespace std;

class Ultimate_Board : public Board<char>
{
private:
    char blank_symbol = ' '; // Character used to represent an empty cell on the board.
    char can_not_play_symbol = '#';
    vector<vector<char>> mega_board = vector<vector<char>>(3, vector<char>(3, blank_symbol));
    pair<int, int> last_move = {0, 0};

public:
    Ultimate_Board();

    bool update_board(Move<char> *move);

    bool is_win(Player<char> *player);

    bool is_lose(Player<char> *) { return false; };

    bool is_draw(Player<char> *player);

    bool game_is_over(Player<char> *player);
};