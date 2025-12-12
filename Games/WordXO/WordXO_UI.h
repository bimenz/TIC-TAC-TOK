#pragma once
#include "../../BoardGame_Classes.h"

class WordXO_UI : public UI<char>
{
public:
  WordXO_UI();

  ~WordXO_UI() override = default;

  Player<char> **setup_players() override;

  Player<char> *create_player(string &name, char symbol, PlayerType type) override;

  Move<char> *get_move(Player<char> *player) override;

  virtual void display_board_matrix(const vector<vector<char>> &matrix) const;
};