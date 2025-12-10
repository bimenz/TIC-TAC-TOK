#pragma once
#include "../../BoardGame_Classes.h"

class WordXO_Board : public Board<char>
{

  char blank_symbol = ' ';

public:
  WordXO_Board();

  bool update_board(Move<char> *move) override;

  bool is_win(Player<char> *player) override;

  bool is_lose(Player<char> *) override { return false; };

  bool is_draw(Player<char> *player) override;

  bool game_is_over(Player<char> *player) override;
};