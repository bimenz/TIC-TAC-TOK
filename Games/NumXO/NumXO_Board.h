#pragma once

#include "../../BoardGame_Classes.h"
#include <set>

#define si std::set<int>
class NumXO_Board final : public Board<int>
{
  int blank_symbol = 0; // empty cells
  si used_nums;

public:
  NumXO_Board();

  bool update_board(Move<int> *move) override;

  bool is_win(Player<int> *player) override;

  bool is_lose(Player<int> *) override { return false; };

  bool is_draw(Player<int> *player) override;

  bool game_is_over(Player<int> *player) override;

  bool is_num_available(int num) const;

  si get_available_nums(const Player<int> *player) const;
};
