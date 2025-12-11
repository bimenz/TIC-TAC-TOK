#pragma once

#include "../../BoardGame_Classes.h"
#include "FourByFour_Board.h"
#include "FourByFour_Move.h"

using namespace std;

class FourByFour_UI : public UI<char> {
private:
    FourByFour_Board* game_board;

public:
    FourByFour_UI();
    ~FourByFour_UI() override = default;

    Player<char>* create_player(string& name, char symbol, PlayerType type) override;

    Move<char>* get_move(Player<char>* player) override;
    
    virtual void display_board_matrix(const vector<vector<char>> &matrix) const;
};
