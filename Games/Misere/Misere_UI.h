
#pragma once
#include <string>
#include "../../BoardGame_Classes.h"
#include "Misere_AI.h"

class Misere_UI : public UI<char>
{
public:
  Misere_UI();

  ~Misere_UI() override = default;

  Player<char> *create_player(string &name, char symbol, PlayerType type) override;

  virtual Move<char> *get_move(Player<char> *player) override;
virtual void display_board_matrix(const vector<vector<char>> &matrix) const;

};
