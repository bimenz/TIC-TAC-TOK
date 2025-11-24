#pragma once

#include "../../BoardGame_Classes.h"
#include <set>
#include <iostream>

#define si std::set<int>
class NumXO_Board : public Board<int>
{
  int blank_symbol = 0; // empty cells
  si used_nums;

public:
  NumXO_Board();

  bool update_board(Move<int> *move);

  bool is_win(Player<int> *player);

  bool is_lose(Player<int> *) { return false; };

  bool is_draw(Player<int> *player);

  bool game_is_over(Player<int> *player);

  bool is_num_available(int num);

  si get_available_nums(Player<int> *player);
};
