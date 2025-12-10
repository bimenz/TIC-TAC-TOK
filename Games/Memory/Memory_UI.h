#pragma once
#include "../../BoardGame_Classes.h"

using namespace std;

class Memory_UI : public UI<char>
{
public:
    Memory_UI();

    ~Memory_UI() {};

    Player<char> *create_player(string &name, char symbol, PlayerType type);

    Move<char> *get_move(Player<char> *player);

    void display_board_matrix(const vector<vector<char>> &matrix) const;
};