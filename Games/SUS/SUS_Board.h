#pragma once

#include "../../BoardGame_Classes.h"
#include <map>

using namespace std;

class SUS_Board : public Board<char>
{
private:
    char blank_symbol = ' '; ///< Character used to represent an empty cell on the board.
    map<char, int> pl_sus_count = {{'S', 0}, {'U', 0}};
    int current_sus_count = 0;

public:
    SUS_Board();

    bool update_board(Move<char> *move);

    void count_sus(Player<char> *player);

    bool is_win(Player<char> *player);

    bool is_lose(Player<char> *);

    bool is_draw(Player<char> *player);

    bool game_is_over(Player<char> *player);
};