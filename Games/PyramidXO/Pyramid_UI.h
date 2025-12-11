#pragma once

#include "../../BoardGame_Classes.h"

using namespace std;

class Pyramid_UI : public UI<char> {
public:
    Pyramid_UI();
    ~Pyramid_UI() override = default;

    Player<char>* create_player(string& name, char symbol, PlayerType type) override;

    Move<char>* get_move(Player<char>* player) override;
    virtual void display_board_matrix(const vector<vector<char>> &matrix) const;
};
