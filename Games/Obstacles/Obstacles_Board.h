#pragma once
#include "../../BoardGame_Classes.h"

using namespace std;

class Obstacles_Board : public Board<char>
{
private:
    char blank_symbol = ' '; // Character used to represent an empty cell on the board.
    pair<int, int> last_move = {-1, -1};
    int dx[4] = {1, 0, 1, 1};
    int dy[4] = {0, 1, 1, -1};

public:
    Obstacles_Board();

    bool update_board(Move<char> *move);

    bool is_win(Player<char> *player);

    bool is_lose(Player<char> *) { return false; };

    bool is_draw(Player<char> *player);

    bool game_is_over(Player<char> *player);
};