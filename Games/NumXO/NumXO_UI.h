
#pragma once

#include "../../BoardGame_Classes.h"
class NumXO_UI : public UI<int>
{
  public:
  NumXO_UI();
  ~NumXO_UI() override = default;

  Player<int> **setup_players() override;

  Player<int> *create_player(std::string &name, int symbol, PlayerType type);

  virtual Move<int> *get_move(Player<int> *player);
};
