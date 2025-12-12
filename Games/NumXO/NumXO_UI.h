
#pragma once

#include "../../BoardGame_Classes.h"
#include <set>

#define si std::set<int>

class NumXO_UI : public UI<int>
{
  public:
  NumXO_UI();
  ~NumXO_UI() override = default;

  Player<int> **setup_players() override;

  Player<int> *create_player(std::string &name, int num, PlayerType type) override;

  Move<int> *get_move(Player<int> *player) override;

  static void print_available_nums(si s);

  virtual void display_board_matrix(const vector<vector<int>>& matrix) const;
};
