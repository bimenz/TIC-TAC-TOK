#pragma once

#include "../../BoardGame_Classes.h"
#include <array>
#include <utility>
#include <vector>

using namespace std;

class FourByFour_Board : public Board<char> {
private:
    char blank_symbol = '.';
    pair<int,int> lst_move={-1,-1};

    vector<array<pair<int, int>, 3>> build_winning_lines();

    bool is_within_bounds(int x, int y) const;

public:
    FourByFour_Board();

    bool update_board(Move<char>* move) override;

    bool is_win(Player<char>* player) override;

    bool is_lose(Player<char>*) override { return false; }

    bool is_draw(Player<char>* player) override;

    bool game_is_over(Player<char>* player) override;

    void set_last_move(int x, int y) {
        lst_move = {x, y};
    }
};
