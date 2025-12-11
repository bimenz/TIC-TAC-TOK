#pragma once
#include "../../BoardGame_Classes.h"
#include "map"

using namespace std;

class FiveByFive_Board : public Board<char>
{
private:
    char blank_symbol = ' '; ///< Character used to represent an empty cell on the board.
    map<char, int> player_connections = {{'X', 0}, {'O', 0}};
    int total_connections_count = 0;

public:
    FiveByFive_Board();

    bool update_board(Move<char> *move);

    void count_connections();

    bool is_win(Player<char> *player);

    bool is_lose(Player<char> *);

    bool is_draw(Player<char> *player);

    bool game_is_over(Player<char> *player);
};