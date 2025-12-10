#pragma once
#include "../../BoardGame_Classes.h"

using namespace std;

class Memory_Board : public Board<char>
{
private:
    char blank_symbol = ' '; ///< Character used to represent an empty cell on the board.

public:
    Memory_Board();

    bool update_board(Move<char> *move);

    bool is_win(Player<char> *player);

    bool is_lose(Player<char> *) { return false; };

    bool is_draw(Player<char> *player);

    bool game_is_over(Player<char> *player);
};