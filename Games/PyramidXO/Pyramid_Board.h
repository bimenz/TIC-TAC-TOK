#pragma once

#include "../../BoardGame_Classes.h"
#include <array>
#include <utility>
#include <vector>

using namespace std;

class Pyramid_Board : public Board<char> {
private:
    char blank_symbol = '.';
    vector<vector<bool>> valid_cells;
    vector<array<pair<int, int>, 3>> winning_lines;

    bool is_valid_cell(int x, int y) const;

public:
    Pyramid_Board();

    bool update_board(Move<char>* move) override;

    bool is_win(Player<char>* player) override;

    bool is_lose(Player<char>*) override { return false; }

    bool is_draw(Player<char>* player) override;

    bool game_is_over(Player<char>* player) override;
};

